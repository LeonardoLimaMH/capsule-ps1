#!/usr/bin/env python3
"""Arquivos .CVT (imagens do jogo): leitura, compressor LZ compatível com func_8001A8C0 e regravação.

Layout (FIRST.CVT): cabeçalho de texto "KONAMI ... PSXCVT" + tabela de ponteiros absolutos (o arquivo é carregado
em `base`, 0x80110000 no FIRST.CVT); os registros de imagem `{u32 flags; u16 x, y; s16 w; u16 h; dados}`; e no fim
uma tabela com o ponteiro de cada registro. Bit 0x100 de flags = dados comprimidos em LZ.

Se toda imagem nova cabe no espaço da antiga, cada uma fica no mesmo lugar (completada com zeros): o código acessa
partes de alguns CVT por endereço fixo. Se alguma cresce, tudo depois dela anda e `regravar()` corrige todo ponteiro
absoluto que aponta para dentro do arquivo.
"""
import struct

from fonte import lz


def tamanho_lz(src, o):
    """Bytes consumidos pelo fluxo LZ que começa em `o`."""
    s, flags = o, 0
    while True:
        flags >>= 1
        if not flags & 0x100:
            flags = src[o] | 0xFF00
            o += 1
        c = src[o]
        if not flags & 1:
            o += 1
        elif not c & 0x80:
            o += 2
        else:
            o += 1
            if c & 0x40:
                if c == 0xFF:
                    return o - s
                o += c - 0xB8


def comprimir(data):
    """LZ do jogo com escolha ótima (programação dinâmica, custo em bits).
    Comandos: literal (1 byte), cópia curta (1 byte: dist 1..16, tam 2..5), cópia longa (2 bytes: dist 1..1023,
    tam 3..34), sequência de literais (1+n bytes, n 8..70), fim (0xFF). Cada comando gasta 1 bit de flag."""
    n = len(data)
    INF = 1 << 60
    cost = [INF] * (n + 1)
    choice = [None] * (n + 1)
    cost[n] = 0
    # posições anteriores por prefixo de 2 bytes
    pos2 = {}
    cands = [None] * n
    for i in range(n):
        if i + 1 < n:
            k = data[i:i + 2]
            lst = pos2.setdefault(k, [])
            cands[i] = [j for j in reversed(lst) if i - j <= 1023][:64]
            lst.append(i)
        else:
            cands[i] = []
    for i in range(n - 1, -1, -1):
        best, bc = cost[i + 1] + 9, ("lit",)
        for m in range(8, min(70, n - i) + 1):
            c = cost[i + m] + 9 + 8 * m
            if c < best:
                best, bc = c, ("run", m)
        for j in cands[i]:
            d = i - j
            L = 0
            while i + L < n and L < 34 and data[j + L] == data[i + L]:
                L += 1
            if d <= 16:
                for m in range(2, min(5, L) + 1):
                    c = cost[i + m] + 9
                    if c < best:
                        best, bc = c, ("curta", d, m)
            for m in range(3, L + 1):
                c = cost[i + m] + 17
                if c < best:
                    best, bc = c, ("longa", d, m)
        cost[i], choice[i] = best, bc
    cmds, i = [], 0
    while i < n:
        c = choice[i]
        if c[0] == "lit":
            cmds.append((0, bytes([data[i]])))
            i += 1
        elif c[0] == "run":
            m = c[1]
            cmds.append((1, bytes([0xB8 + m]) + data[i:i + m]))
            i += m
        elif c[0] == "curta":
            _, d, m = c
            cmds.append((1, bytes([((m + 6) << 4) | 0x80 | (d - 1)])))
            i += m
        else:
            _, d, m = c
            cmds.append((1, bytes([((m - 3) << 2) | (d >> 8), d & 0xFF])))
            i += m
    cmds.append((1, b"\xFF"))
    out = bytearray()
    for k in range(0, len(cmds), 8):
        grp = cmds[k:k + 8]
        out.append(sum(bit << b for b, (bit, _) in enumerate(grp)))
        for _, payload in grp:
            out += payload
    assert lz(bytes(out), 0) == bytes(data)
    return bytes(out)


class CVT:
    def __init__(self, dados, base):
        self.b = bytes(dados)
        self.base = base

    def ponteiros(self):
        """Offsets (no arquivo) das palavras que são ponteiros absolutos para dentro do arquivo."""
        b, B = self.b, self.base
        out = []
        for o in range(0, len(b) // 4 * 4, 4):
            v = struct.unpack_from("<I", b, o)[0]
            if B <= v <= B + len(b):
                out.append(o)
        return out

    def registros(self):
        """{offset do registro: (flags, x, y, w, h, tamanho total)} para os registros apontados pela tabela."""
        alvos = sorted({struct.unpack_from("<I", self.b, o)[0] - self.base for o in self.ponteiros()})
        regs = {}
        for o in alvos:
            if o + 12 > len(self.b):
                continue
            fl, x, y, w, h = struct.unpack_from("<IHHhH", self.b, o)
            if fl & 0xFFFF00FF or w <= 0 or h <= 0:
                continue
            if fl & 0x100:
                t = tamanho_lz(self.b, o + 12)
            else:
                t = w * h * (1 if fl & 0x200 else 0) or w * h // 2
            regs[o] = (fl, x, y, w, h, 12 + t)
        return regs

    def imagem(self, x, y):
        for o, (fl, rx, ry, w, h, t) in self.registros().items():
            if (rx, ry) == (x, y):
                d = self.b[o + 12:o + t]
                return lz(d, 0) if fl & 0x100 else d
        raise KeyError((x, y))

    def regravar(self, novas):
        """Troca os dados das imagens {(x, y): pixels} (comprimindo de novo) e devolve o arquivo novo."""
        regs = self.registros()
        ptrs = self.ponteiros()
        trocas = []  # (offset antigo, tamanho antigo, bytes novos)
        for o, (fl, x, y, w, h, t) in sorted(regs.items()):
            if (x, y) in novas:
                pix = novas[(x, y)]
                corpo = comprimir(pix) if fl & 0x100 else bytes(pix)
                pad = (-(12 + len(corpo))) % 4
                velho_pad = (-t) % 4
                trocas.append((o, t + velho_pad, self.b[o:o + 12] + corpo + b"\0" * pad))
        if all(len(n) <= v for _, v, n in trocas):   # tudo cabe: nada anda (ver imagens.Arquivo.regravar)
            trocas = [(o, v, n + b"\0" * (v - len(n))) for o, v, n in trocas]
        out = bytearray()
        mapa = []  # (início antigo, deslocamento)
        pos, delta = 0, 0
        for o, t_velho, novo in trocas:
            out += self.b[pos:o]
            mapa.append((pos, delta))
            out += novo
            delta += len(novo) - t_velho
            pos = o + t_velho
        mapa.append((pos, delta))
        out += self.b[pos:]

        def novo_off(v):
            d = 0
            for ini, dd in mapa:
                if v >= ini:
                    d = dd
            return v + d

        for o in ptrs:
            v = struct.unpack_from("<I", self.b, o)[0] - self.base
            struct.pack_into("<I", out, novo_off(o), self.base + novo_off(v))
        return bytes(out)
