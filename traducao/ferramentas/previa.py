#!/usr/bin/env python3
"""Prévia de textos como o jogo desenha: lê os códigos gravados nos arquivos de saída e a fonte do FIRST.CVT de
saída, e desenha com avanço fixo (14 px na fonte grande, 10 px na pequena), <N> = linha nova, <P> = página nova.
Serve para conferir a versão traduzida sem emulador. Precisa de Pillow.

Uso: python3 previa.py --dir build/lang-en --planilha traducao/work/textos_jp.tsv --ids id1 id2 ... --saida p.png
"""
import argparse
import csv
import pathlib
import struct
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import cvt  # noqa: E402
import idioma  # noqa: E402
import realocar  # noqa: E402
from inserir import BASE, FONTE  # noqa: E402

COR = {0xA: (24, 24, 40)}
for _v in range(1, 10):
    COR[_v] = (255 - _v * 14, 255 - _v * 12, 255 - _v * 6)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--dir", required=True)
    ap.add_argument("--planilha", default="traducao/work/textos_jp.tsv")
    ap.add_argument("--ids", nargs="+", required=True)
    ap.add_argument("--saida", required=True)
    ap.add_argument("--escala", type=int, default=3)
    a = ap.parse_args()
    from PIL import Image, ImageDraw
    d = pathlib.Path(a.dir)
    arq = cvt.CVT((d / FONTE[1]).read_bytes(), FONTE[2])
    pags = {x: arq.imagem(x, 384) for x in idioma.PAGINAS_G + idioma.PAGINAS_P}
    rows = {r["id"]: r for r in csv.DictReader(open(a.planilha, encoding="utf-8"), delimiter="\t",
                                                quoting=csv.QUOTE_NONE)}

    def glifo(i, pequena):
        if pequena:
            x, k, n, por = idioma.PAGINAS_P[i // 144], i % 144, 10, 12
        else:
            x, k, n, por = idioma.PAGINAS_G[i // 81], i % 81, 14, 9
        gx, gy = (k % por) * n, (k // por) * n
        pix = pags[x]
        return [[(pix[(gy + r) * 64 + (gx + c) // 2] >> (4 * ((gx + c) & 1))) & 15 for c in range(n)]
                for r in range(n)]

    S = a.escala
    blocos = []
    for i in a.ids:
        r = rows[i]
        buf = (d / BASE[r["arquivo"]][1]).read_bytes()
        off, cap = int(r["offset"], 16), int(r["unidades"])
        if r["bits"] == "16" and (r["tipo"] == "msg" or r["arquivo"].startswith("chsrf")):   # pode ter sido realocada: segue o ponteiro, lê até <FIM>
            off = realocar.novo_lugar(r, pathlib.Path(BASE[r["arquivo"]][0]).read_bytes(), buf)
            cap = 0
            while 2 * (cap + 1) + off <= len(buf) and struct.unpack_from("<H", buf, off + 2 * cap)[0] != 0xFFEE:
                cap += 1
            cap += 1
        if r["bits"] == "8":
            codes = list(buf[off:off + cap])
        else:
            codes = list(struct.unpack_from("<%dH" % cap, buf, off))
        if r["tipo"] == "tecnica_desc":   # o jogo quebra a linha na célula indicada pela tabela do ETC
            arq, o = idioma.DESC_TABELA
            idx = (int(r["endereco"], 16) - idioma.DESC_BASE) // idioma.DESC_PASSO
            k = (d / BASE[arq][1]).read_bytes()[o + idx]
            codes = codes[:k] + [0xFFF0] + codes[k:]
        k = (r["arquivo"], r["endereco"])
        pequena = ("fonte=pequena" in r.get("desenho", "") or k in idioma.PEQUENA_END) and k not in idioma.GRANDE_END
        passo = 10 if pequena else 14
        linhas, cur, k = [[]], None, 0
        while k < len(codes):
            c = codes[k]
            if c == 0xFFEE:
                break
            if c in (0xFFE0, 0xFFF1):
                k += 2
                continue
            if c == 0xFFF0:
                linhas.append([])
            elif c == 0xFFEB:
                linhas.append(None)
                linhas.append([])
            elif c == 0xFFEF:              # meio espaço (7 px)
                linhas[-1].append(-1)
            elif c in (0xFFE2, 0xFFE3, 0xFFE4, 0xFFF2, 0xFFF3):
                k += 1
            elif c < 0xFF00:
                linhas[-1].append(c)
            k += 1
        w = max([sum(passo // 2 if c < 0 else passo for c in x) for x in linhas if x] + [1])
        h = len(linhas) * (passo + 4)
        im = Image.new("RGB", ((w + 8) * S, (h + 20) * S), (52, 70, 128))
        ImageDraw.Draw(im).text((4, 2), f"{i}  ({r['tipo']}, {cap} unid.)", fill=(255, 255, 160))
        y = 18
        for ln in linhas:
            if ln is None:
                ImageDraw.Draw(im).line((0, y * S - 2, im.width, y * S - 2), fill=(200, 120, 120))
                continue
            px = 0
            for c in ln:
                px += passo // 2 if c < 0 else passo
                if c <= 0:
                    continue
                x = px - passo
                for rr, row in enumerate(glifo(c, pequena)):
                    for cc, v in enumerate(row):
                        if v:
                            x0, y0 = (4 + x + cc) * S, (y + rr) * S
                            im.paste(COR.get(v, (255, 0, 255)), (x0, y0, x0 + S, y0 + S))
            y += passo + 4
        blocos.append(im)
    W = max(b.width for b in blocos)
    out = Image.new("RGB", (W, sum(b.height for b in blocos)), (30, 30, 30))
    y = 0
    for b in blocos:
        out.paste(b, (0, y))
        y += b.height
    out.save(a.saida)
    print(a.saida, out.size)


if __name__ == "__main__":
    main()
