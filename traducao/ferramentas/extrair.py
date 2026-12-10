#!/usr/bin/env python3
"""Extrai todo o texto do jogo (índices de glifo) para uma planilha TSV, para a tradução.

Onde procura:
  - texto u16 (rótulos, mensagens 0xFFEE): trechos de valores válidos dentro dos símbolos de dados
    (dlabel D_...) do YUUGI.EXE, SLPM e overlays ETC/RAISE/CHESS;
  - falas dos adversários: CHSRF*.BIN (u32 quantidade + mensagens 0xFFEE);
  - texto u8 (nomes de monstro, tipos, estados): tabelas conhecidas (TABELAS_U8) e uma varredura
    genérica de bytes, marcada com confiança baixa.
Cada linha tem uma confiança (alta/baixa): baixa = provável tabela de números lida como texto.

Os bytes vêm da imagem original em disc/ (nunca versionada); a saída vai para traducao/work/
(ignorada no git). Uso: python3 traducao/ferramentas/extrair.py [--root .] [--out traducao/work/textos_jp.tsv]
"""
import argparse
import collections
import pathlib
import re
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import codigo  # noqa: E402
import glifos  # noqa: E402

BIN = {"yuugi": "YUUGI.EXE", "slpm": "SLPM_860.96", "etc": "MASTER/PSF/ETC.BIN",
       "raise": "MASTER/PSF/RAISE.BIN", "chess": "MASTER/PSF/CHESS.BIN"}
LINE = re.compile(r"/\*\s+([0-9A-F]+)\s+(8[0-9A-F]{7})(?:\s+[0-9A-F]+)?\s+\*/\s+\.(word|short|half|byte|ascii|asciz)\s+(.*)")
SIZE = {"word": 4, "short": 2, "half": 2, "byte": 1}

# (overlay, endereço, passo, bytes do texto, quantidade, tipo) — texto u8 terminado em 0 (ou no fim do campo)
TABELAS_U8 = [
    ("yuugi", 0x80063940, 60, 8, 103, "nome_monstro"),
    ("yuugi", 0x8006D670, 8, 8, 3, "tipo_monstro"),
    ("yuugi", 0x8006388C, 4, 4, 2, "sim_nao"),
    ("etc", 0x800B2DC4, 4, 4, 6, "estado"),
    ("chess", 0x80100F40, 8, 8, 1, "rotulo_u8"),
    # achados no 2º teste em emulador (fase 6), por uma varredura de bytes com pares de glifos das mensagens:
    ("yuugi", 0x8006B1FD, 14, 8, 12, "apelido_padrao"),   # D_8006B1FC: {u8 monstro; u8 apelido[8]; 5 bytes} x12
    ("chess", 0x80100C68, 8, 8, 12, "apelido_chess"),     # D_80100C68[2][6][8]: apelidos das peças (chess.c)
    ("yuugi", 0x8006DB35, 14, 8, 49, "apelido_cpu"),     # fim de D_8006DB10: {u8 monstro; u8 apelido[8]; 5 bytes} x49
                                                          # (peças dos adversários e do conjunto básico; HUD do chess)
    ("chess", 0x800979F8, 12, 9, 1, "pergunta_u8"),       # func_800A14EC copia 9 bytes p/ a pilha: これでいいですか？
    ("raise", 0x800F14DC, 4, 4, 6, "estado_u8"),          # げんき/はらぺこ/ねむい/ねている/びょうき/いえで (ptrs D_800F14F4)
]


# (overlay, endereço, passo, quantidade, [(deslocamento, unidades u16, tipo)]) — campos u16 de tamanho fixo
TABELAS_U16 = [
    ("yuugi", 0x8006B2A4, 0x58, 103, [(0, 8, "tecnica_nome"), (24, 32, "tecnica_desc")]),  # Mon88: técnica de cada monstro
    # achados no teste em emulador (fase 6): listas de campos de 5 unidades que a heurística não viu
    ("raise", 0x800F00E8, 10, 14, [(0, 5, "rotulo_fixo")]),   # objetos do jardim: いえ, 木, 岩, 花だん ... おわり
    ("raise", 0x800F0228, 10, 5, [(0, 5, "rotulo_fixo")]),    # tipos de casa e de árvore: わらぶき ... 小さい木
    ("yuugi", 0x8006D6E8, 10, 9, [(0, 5, "rotulo_fixo")]),    # opções (func_8002EC70, n=5): サウンド ... EXIT
    ("yuugi", 0x8006D744, 8, 3, [(0, 4, "rotulo_fixo")]),     # opções: モノラル, ステレオ, OFF (índice * 8 bytes)
]


def symbols(root, ovl):
    """[(nome, offset_no_arquivo, endereço, tamanho)] de todos os símbolos de dados do overlay."""
    out = []
    for f in sorted((root / "asm" / ovl / "data").glob("*.s")):
        cur = None
        for line in f.read_text(errors="replace").splitlines():
            s = line.strip()
            if s.startswith("dlabel "):
                cur = [s.split()[1], None, None, 0]
            elif s.startswith("enddlabel") and cur:
                if cur[1] is not None:
                    out.append(tuple(cur))
                cur = None
            elif cur is not None:
                m = LINE.search(s)
                if m:
                    off, addr, kind = int(m.group(1), 16), int(m.group(2), 16), m.group(3)
                    n = SIZE.get(kind) or len(m.group(4))
                    if cur[1] is None:
                        cur[1], cur[2] = off, addr
                    cur[3] = off + n - cur[1]
    return out


def glyphs_of(codes):
    """Só os glifos (sem códigos de controle nem seus parâmetros)."""
    out, i = [], 0
    while i < len(codes):
        c = codes[i]
        if c >= 0xFF00:
            i += 1 + glifos.CTRL.get(c, ("", 0))[1]
            continue
        out.append(c)
        i += 1
    return out


def confidence(codes, kind):
    g = [c for c in glyphs_of(codes) if c not in (0, 0xFFFF)]
    if len(g) < 2:
        return None
    letters = sum(1 for c in g if 1 <= c <= 203 or 243 <= c <= glifos.MAX_GLYPH)
    if letters < 2:
        return None
    small = sum(1 for c in g if c <= 10) / len(g)          # 1..10 = ぁあぃいぅうぇえぉお: números pequenos
    zeros = sum(1 for c in glyphs_of(codes) if c == 0) / max(1, len(glyphs_of(codes)))
    run = max((len(list(grp)) for _, grp in __import__("itertools").groupby(g)), default=0)
    distinct = len(set(g)) / len(g)
    if kind == "msg":
        ok = small < 0.5
    else:
        ok = small < 0.35 and zeros < 0.5 and run < 4 and (distinct > 0.4 or len(g) < 6) and letters * 3 >= len(g) * 2
    # tabela de teste da fonte do YUUGI (cada kanji repetido em ordem): não é texto do jogo
    if len(g) > 20 and sum(1 for a, b in zip(g, g[1:]) if a == b) > len(g) // 3:
        ok = False
    return "alta" if ok else "baixa"


def u16_pieces(codes):
    """Trechos de valores válidos (glifo ou código com parâmetros) -> [(início, fim)]."""
    out, i, start = [], 0, None
    while i < len(codes):
        c = codes[i]
        valid = c <= glifos.MAX_GLYPH or c in glifos.CTRL
        if valid and start is None:
            start = i
        if not valid:
            if start is not None:
                out.append((start, i))
            start = None
            i += 1
            continue
        i += 1 + (glifos.CTRL[c][1] if c in glifos.CTRL else 0)
    if start is not None:
        out.append((start, min(i, len(codes))))
    return out


def split_msgs(codes, base):
    """Divide em mensagens terminadas em 0xFFEE; tira zeros das pontas. -> [(pos, codes)]."""
    out, cur, cs = [], [], base
    i = 0
    while i < len(codes):
        c = codes[i]
        if not cur and c == 0:
            i += 1
            cs = base + i
            continue
        cur.append(c)
        if c in glifos.CTRL:
            for _ in range(glifos.CTRL[c][1]):
                i += 1
                if i < len(codes):
                    cur.append(codes[i])
        i += 1
        if c == 0xFFEE:
            out.append((cs, cur))
            cur, cs = [], base + i
    while cur and cur[-1] in (0, 0xFFFF):
        cur.pop()
    if cur:
        out.append((cs, cur))
    return out


# ァィゥェォッャュョヮヵヶ
SMALL_KATA = tuple(i for i, ch in enumerate(glifos.TABLE) if ch in "ァィゥェォッャュョヮヵヶ")


def bigrams(g):
    return [(a, b) for a, b in zip(g, g[1:]) if a and b]


def rate_labels(rows, root):
    """Confiança dos rótulos u16 pela fração de pares de glifos que também aparecem nas mensagens e falas."""
    model = collections.Counter()
    corpus = [r for r in rows if r["tipo"] == "msg" and r["confianca"] == "alta"]
    for f in sorted((root / "disc/MASTER/PSF").glob("CHSRF*.BIN")):
        b = f.read_bytes()
        corpus.append({"codigos": " ".join("%X" % c for c in struct.unpack("<%dH" % (len(b) // 2), b))})
    for r in corpus:
        model.update(set(bigrams(glyphs_of([int(x, 16) for x in r["codigos"].split()]))))
    for r in rows:
        if r["tipo"] != "rotulo" or r["confianca"] != "alta":
            continue
        g = [c for c in glyphs_of([int(x, 16) for x in r["codigos"].split()]) if c != 0xFFFF]
        bg = bigrams(g)
        if not bg:
            r["confianca"] = "baixa"
            continue
        seen = sum(1 for x in bg if model[x] >= 1) / len(bg)
        nz = [c for c in g if c]
        alt = len(g) >= 6 and all(c == 0 for c in g[1::2])       # "見 果 験 正": tabela, não texto
        whole = "+" not in r["simbolo"]
        rep = any(a == b for a, b in zip(nz, nz[1:]) if a not in (166, 214, 215))
        hira = any(1 <= c <= 81 for c in nz)
        katak = any(82 <= c <= 165 for c in nz)
        shortmix = len(nz) <= 6 and hira and katak and seen < 0.67
        ends_small = nz and nz[-1] in (1, 3, 5, 7, 9)
        has_kanji = any(243 <= c <= glifos.MAX_GLYPH for c in nz)
        if whole and not alt and not rep and not shortmix and not ends_small and len(nz) >= 2 and (
                seen >= 0.34 or (has_kanji and hira and seen >= 0.15)):
            r["confianca"] = "alta"
            continue
        kata = all(82 <= c <= 167 or c in (0, 214) for c in g) and len(nz) >= 2
        kata = kata and nz[0] not in SMALL_KATA + (166, 162) and sum(c in SMALL_KATA for c in nz) * 2 <= len(nz)
        kanji = sum(1 for c in nz if 243 <= c <= glifos.MAX_GLYPH)
        kana = sum(1 for c in nz if 1 <= c <= 167)
        breaks = any(c in (0xFFF0, 0xFFEB) for c in [int(x, 16) for x in r["codigos"].split()])
        ok = (seen >= 0.6 and len(nz) >= 2) or kata or (kanji and kana * 2 >= len(nz) and seen >= 0.35) \
            or (breaks and seen >= 0.35) or (kanji and seen >= 0.5)
        # pedaço curto no meio de um símbolo grande, ou glifo repetido (メメメ, ババ): só com pares conhecidos
        if breaks and len(nz) >= 5 and seen >= 0.25 and not alt:
            ok = True
        inner = "+" in r["simbolo"] and len(nz) < 5
        rep = any(a == b for a, b in zip(nz, nz[1:]) if a not in (166, 214, 215))
        if ok and (inner or rep) and seen < 0.75:
            ok = False
        r["confianca"] = "alta" if ok else "baixa"


def row(src, sym, addr, kind, conf, units, codes, width, offset):
    return {"arquivo": src, "simbolo": sym, "endereco": "%08X" % addr, "offset": "%X" % offset, "tipo": kind, "confianca": conf,
            "unidades": units, "bits": width, "codigos": " ".join("%X" % c for c in codes),
            "jp": glifos.decode(codes)}


def extract(root):
    rows, taken = [], collections.defaultdict(set)
    for ovl, rel in BIN.items():
        data = (root / "disc" / rel).read_bytes()
        for name, off, addr, size in symbols(root, ovl):
            if size < 4 or off % 2:
                continue
            raw = data[off:off + size]
            codes = list(struct.unpack("<%dH" % (len(raw) // 2), raw[:len(raw) // 2 * 2]))
            for a, b in u16_pieces(codes):
                for pos, msg in split_msgs(codes[a:b], a):
                    kind = "msg" if msg[-1] == 0xFFEE else "rotulo"
                    conf = confidence(msg, kind)
                    if conf is None:
                        continue
                    sym = f"{name}+{pos * 2:X}" if pos else name
                    rows.append(row(ovl, sym, addr + pos * 2, kind, conf, len(msg), msg, 16, off + pos * 2))
                    taken[ovl].update(range(addr + pos * 2, addr + pos * 2 + len(msg) * 2))
    # tabelas u8 conhecidas
    known = collections.defaultdict(set)
    for ovl, addr, step, width, count, kind in TABELAS_U8:
        data = (root / "disc" / BIN[ovl]).read_bytes()
        syms = symbols(root, ovl)
        base = syms[0][2] - syms[0][1]
        for k in range(count):
            a = addr + k * step
            b = data[a - base:a - base + width]
            txt = list(b.split(b"\0")[0])
            rows.append(row(ovl, f"{kind}[{k}]", a, kind, "alta", width, txt, 8, a - base))
        known[ovl].update(range(addr, addr + step * count))  # a tabela inteira (registros de dados, não texto)
    for ovl, addr, step, count, fields in TABELAS_U16:
        data = (root / "disc" / BIN[ovl]).read_bytes()
        syms = symbols(root, ovl)
        base = syms[0][2] - syms[0][1]
        for k in range(count):
            for d, units, kind in fields:
                a = addr + k * step + d
                codes = list(struct.unpack("<%dH" % units, data[a - base:a - base + 2 * units]))
                while codes and codes[-1] == 0:
                    codes.pop()
                rows.append(row(ovl, f"{kind}[{k}]", a, kind, "alta", units, codes, 16, a - base))
        known[ovl].update(range(addr, addr + step * count))
    # rótulos: nota pela língua (pares de glifos vistos nas mensagens/falas, que são confiáveis)
    rate_labels(rows, root)
    # quem usa cada texto no código; desenhado por func_8001F1A8 com u16=1 => é texto com certeza
    usos = codigo.Usos(root)
    for r in rows:
        refs, draws = usos.of(r["arquivo"], r["simbolo"])
        r["uso"] = ", ".join(refs[:4]) + (f" (+{len(refs) - 4})" if len(refs) > 4 else "")
        r["desenho"] = "; ".join(f"n={n} u16={w} fonte={fo} em {fn}" for n, w, fo, fn in draws[:3])
        if "+" in r["simbolo"] and r["desenho"]:
            r["desenho"] = "símbolo base: " + r["desenho"]
        elif any(w == "1" for _, w, _, _ in draws) and r["bits"] == 16 and r["confianca"] == "baixa":
            r["confianca"] = "alta"
    # correções manuais (revisao.tsv: id, texto|nao_texto, motivo)
    rev = pathlib.Path(__file__).with_name("revisao.tsv")
    if rev.exists():
        fix = {}
        for line in rev.read_text(encoding="utf-8").splitlines():
            if line and not line.startswith("#"):
                k, v = line.split("	")[:2]
                fix[k] = v
        for r in rows:
            v = fix.get(f"{r['arquivo']}:{r['simbolo']}")
            if v:
                r["confianca"] = "alta" if v == "texto" else "baixa"
    # remove u16 que na verdade eram tabelas u8 conhecidas
    rows = [r for r in rows if not r["simbolo"].startswith("D_") or not known[r["arquivo"]] & set(
        range(int(r["endereco"], 16), int(r["endereco"], 16) + 2 * int(r["unidades"])))]
    # falas
    for f in sorted((root / "disc/MASTER/PSF").glob("CHSRF*.BIN")):
        b = f.read_bytes()
        codes = list(struct.unpack("<%dH" % (len(b) // 2), b))
        for pos, msg in split_msgs(codes[2:], 2):
            if msg[-1] == 0xFFEE:
                rows.append(row(f.stem.lower(), f"{f.stem}+{pos * 2:X}", 0x8011A000 + pos * 2, "fala", "alta",
                                len(msg), msg, 16, pos * 2))
    return rows


COLS = ["id", "arquivo", "simbolo", "endereco", "offset", "tipo", "confianca", "bits", "unidades", "codigos", "jp", "uso", "desenho", "en", "pt", "nota"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--root", default=".")
    ap.add_argument("--out", default="traducao/work/textos_jp.tsv")
    a = ap.parse_args()
    root = pathlib.Path(a.root).resolve()
    rows = extract(root)
    out = pathlib.Path(a.out)
    out.parent.mkdir(parents=True, exist_ok=True)
    with out.open("w", encoding="utf-8") as fh:
        fh.write("\t".join(COLS) + "\n")
        for r in rows:
            r["id"] = f"{r['arquivo']}:{r['endereco']}"
            fh.write("\t".join(str(r.get(c, "")) for c in COLS) + "\n")
    kinds = collections.Counter((r["arquivo"][:5], r["tipo"], r["confianca"]) for r in rows)
    print(f"{len(rows)} textos -> {out}")
    for k, v in sorted(kinds.items()):
        print(f"  {k[0]:6} {k[1]:13} {k[2]:5} {v}")
    unk = collections.Counter(c for r in rows if r["confianca"] == "alta"
                              for c in map(lambda x: int(x, 16), r["codigos"].split())
                              if 243 <= c <= glifos.MAX_GLYPH and c not in glifos.KANJI)
    if unk:
        print("glifos sem transcrição em textos de confiança alta:", dict(unk.most_common(40)))


if __name__ == "__main__":
    main()
