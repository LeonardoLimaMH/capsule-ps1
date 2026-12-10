#!/usr/bin/env python3
"""Monta a imagem BIN/CUE traduzida a partir do BIN original do usuário.

Uso: disco.py --original <jogo.bin> --build build/lang-en --saida <saida.bin> [--disc disc]

Como funciona:
- copia o BIN original setor a setor (2352 bytes, MODE2/2352);
- cada arquivo de `--build` que difere do disco extraído (`--disc`) é regravado:
  - se cabe nos setores que o original ocupava, fica no mesmo LBA;
  - se não cabe, vai para o fim do disco (LBA novo);
- corrige o registro de diretório ISO9660 (LBA e tamanho) e o tamanho do volume no PVD;
- corrige a tabela de carga do YUUGI.EXE ({destino, tamanho, LBA, modo}): o jogo carrega a maior parte
  dos arquivos por ela, sem passar pelo ISO9660;
- recalcula EDC/ECC (ECMA-130) de cada setor Mode 2 Form 1 regravado;
- áudio e vídeo (XA/STR, Form 2) não são tocados.

Nada do jogo vai para o git: o BIN gerado fica fora do repositório.
"""
import argparse
import os
import pathlib
import shutil
import struct

SETOR = 2352
DADOS = 2048
EXE_VRAM, EXE_HDR = 0x80010000, 0x800
BLOCOS_TABELA = [(0x8006E994, 373), (0x800701C4, 27)]   # ver tools/disc_catalog.py

# ---------------------------------------------------------------- EDC/ECC (ECMA-130)
_F = [0] * 256
_B = [0] * 256
_EDC = [0] * 256
for _i in range(256):
    _j = (_i << 1) ^ (0x11D if _i & 0x80 else 0)
    _F[_i] = _j & 0xFF
    _B[_i ^ _F[_i]] = _i
    _e = _i
    for _ in range(8):
        _e = (_e >> 1) ^ (0xD8018001 if _e & 1 else 0)
    _EDC[_i] = _e


def edc(dados):
    e = 0
    for b in dados:
        e = (e >> 8) ^ _EDC[(e ^ b) & 0xFF]
    return e


def _ecc(src, maiores, menores, mult, inc, dst, o_dst):
    tam = maiores * menores
    for maior in range(maiores):
        idx = (maior >> 1) * mult + (maior & 1)
        a = b = 0
        for _ in range(menores):
            t = src[idx]
            idx += inc
            if idx >= tam:
                idx -= tam
            a ^= t
            b ^= t
            a = _F[a]
        a = _B[_F[a] ^ b]
        dst[o_dst + maior] = a
        dst[o_dst + maior + maiores] = a ^ b


def selar_form1(s):
    """Recalcula EDC e ECC de um setor Mode 2 Form 1 (o cabeçalho conta como zero no ECC)."""
    struct.pack_into("<I", s, 0x818, edc(s[0x10:0x818]))
    cab = bytes(s[0xC:0x10])
    s[0xC:0x10] = b"\0\0\0\0"
    _ecc(s[0xC:], 86, 24, 2, 86, s, 0x81C)
    _ecc(s[0xC:], 52, 43, 86, 88, s, 0x8C8)
    s[0xC:0x10] = cab


def bcd(n):
    return (n // 10) * 16 + n % 10


def setor_novo(lba, dados, submodo):
    s = bytearray(SETOR)
    s[0:12] = b"\x00" + b"\xff" * 10 + b"\x00"
    a = lba + 150
    s[12:16] = bytes([bcd(a // 4500), bcd(a // 75 % 60), bcd(a % 75), 2])
    s[16:24] = bytes([0, 0, submodo, 0]) * 2
    s[24:24 + DADOS] = dados.ljust(DADOS, b"\0")
    selar_form1(s)
    return s


# ---------------------------------------------------------------- ISO9660
class Imagem:
    def __init__(self, caminho):
        self.f = open(caminho, "r+b")

    def ler(self, lba):
        self.f.seek(lba * SETOR)
        return bytearray(self.f.read(SETOR))

    def gravar(self, lba, s):
        self.f.seek(lba * SETOR)
        self.f.write(s)

    def total(self):
        self.f.seek(0, 2)
        return self.f.tell() // SETOR

    def arquivos(self):
        """{caminho: (lba do setor do diretório, offset do registro no setor, lba, tamanho)}"""
        pvd = self.ler(16)[24:24 + DADOS]
        raiz = pvd[156:156 + 34]
        out = {}
        self._dir(struct.unpack_from("<I", raiz, 2)[0], struct.unpack_from("<I", raiz, 10)[0], "", out)
        return out

    def _dir(self, lba, tam, pasta, out):
        for k in range((tam + DADOS - 1) // DADOS):
            d = self.ler(lba + k)[24:24 + DADOS]
            o = 0
            while o < DADOS and d[o]:
                ln = d[o]
                nome = d[o + 33:o + 33 + d[o + 32]]
                if nome not in (b"\0", b"\1"):
                    nome = nome.decode("ascii").split(";")[0]
                    cam = f"{pasta}/{nome}" if pasta else nome
                    elba, etam = struct.unpack_from("<I", d, o + 2)[0], struct.unpack_from("<I", d, o + 10)[0]
                    if d[o + 25] & 2:
                        self._dir(elba, etam, cam, out)
                    else:
                        out[cam] = (lba + k, o, elba, etam)
                o += ln


def corrigir_tabela(exe, lba_velho, tam_velho, lba_novo, tam_novo):
    """Registros da tabela de carga do YUUGI.EXE que apontam para o arquivo: LBA novo e, quando o registro
    carregava o arquivo inteiro, tamanho novo. Devolve quantos registros mudaram."""
    n = 0
    for vram, qtd in BLOCOS_TABELA:
        base = vram - EXE_VRAM + EXE_HDR
        for i in range(qtd):
            o = base + 16 * i
            dest, tam, lba, modo = struct.unpack_from("<4I", exe, o)
            if lba != lba_velho:
                continue
            struct.pack_into("<I", exe, o + 8, lba_novo)
            if tam == tam_velho:
                struct.pack_into("<I", exe, o + 4, tam_novo)
            n += 1
    return n


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--original", required=True)
    ap.add_argument("--build", required=True)
    ap.add_argument("--disc", default="disc")
    ap.add_argument("--saida", required=True)
    a = ap.parse_args()

    build, disc = pathlib.Path(a.build), pathlib.Path(a.disc)
    mudados = {}
    for f in sorted(build.rglob("*")):
        if f.is_file():
            rel = f.relative_to(build).as_posix()
            if (disc / rel).read_bytes() != f.read_bytes():
                mudados[rel] = bytearray(f.read_bytes())
    print(f"{len(mudados)} arquivos mudados")

    shutil.copyfile(a.original, a.saida)
    img = Imagem(a.saida)
    arqs = img.arquivos()
    fim = img.total()

    # primeiro decide os LBAs (a tabela do YUUGI.EXE precisa deles antes de o YUUGI.EXE ser gravado)
    plano = {}
    for rel, dados in mudados.items():
        dlba, doff, lba, tam = arqs[rel]
        cabe = (len(dados) + DADOS - 1) // DADOS <= (tam + DADOS - 1) // DADOS
        if not cabe:
            plano[rel] = (fim, tam)
            fim += (len(dados) + DADOS - 1) // DADOS
        else:
            plano[rel] = (lba, tam)
    exe_rel = "YUUGI.EXE"
    if exe_rel not in mudados:
        mudados[exe_rel] = bytearray((disc / exe_rel).read_bytes())
        plano[exe_rel] = (arqs[exe_rel][2], arqs[exe_rel][3])
    exe = mudados[exe_rel]
    for rel, (lba_novo, _) in plano.items():
        lba, tam = arqs[rel][2], arqs[rel][3]
        n = corrigir_tabela(exe, lba, tam, lba_novo, len(mudados[rel]))
        movido = " (movido para o fim)" if lba_novo != lba else ""
        print(f"  {rel:28s} {tam:>8d} -> {len(mudados[rel]):>8d} bytes, LBA {lba_novo}{movido}, "
              f"{n} registro(s) da tabela")

    for rel, dados in mudados.items():
        dlba, doff, lba, tam = arqs[rel]
        lba_novo, _ = plano[rel]
        nsec = (len(dados) + DADOS - 1) // DADOS
        for k in range(nsec):
            sub = 0x89 if k == nsec - 1 else 0x08
            img.gravar(lba_novo + k, setor_novo(lba_novo + k, bytes(dados[k * DADOS:(k + 1) * DADOS]), sub))
        if lba_novo == lba:   # sobra dos setores antigos: zerada
            for k in range(nsec, (tam + DADOS - 1) // DADOS):
                img.gravar(lba + k, setor_novo(lba + k, b"", 0x08))
        s = img.ler(dlba)
        o = 24 + doff
        struct.pack_into("<I", s, o + 2, lba_novo)
        struct.pack_into(">I", s, o + 6, lba_novo)
        struct.pack_into("<I", s, o + 10, len(dados))
        struct.pack_into(">I", s, o + 14, len(dados))
        selar_form1(s)
        img.gravar(dlba, s)

    total = img.total()
    if total < fim:
        for k in range(total, fim):
            img.gravar(k, setor_novo(k, b"", 0x08))
    pvd = img.ler(16)
    struct.pack_into("<I", pvd, 24 + 80, max(fim, total))
    struct.pack_into(">I", pvd, 24 + 84, max(fim, total))
    selar_form1(pvd)
    img.gravar(16, pvd)
    img.f.close()

    cue = os.path.splitext(a.saida)[0] + ".cue"
    with open(cue, "w", newline="\r\n") as c:
        c.write(f'FILE "{os.path.basename(a.saida)}" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n')
    print(f"gravado: {a.saida} ({max(fim, total)} setores) e {cue}")


if __name__ == "__main__":
    main()
