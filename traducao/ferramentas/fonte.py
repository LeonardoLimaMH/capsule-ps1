#!/usr/bin/env python3
"""Fonte do jogo: lê as páginas 4 bpp dos arquivos .CVT e gera folhas ampliadas e numeradas dos glifos (PNG).

A fonte grande (14x14, 81 glifos por página) usa as páginas da tabela D_80063770 (VRAM x=320..608 e 768, 800; y=384).
FIRST.CVT (carregado no boot) traz as páginas 0-9 (glifos 0..809); END*.CVT trazem as páginas 10-11 (glifos 810..971,
nomes dos créditos). V_ASC.CVT é uma versão antiga da fonte que não está na tabela de carga.

Uso: python3 fonte.py <arquivo.CVT> [<outro.CVT> ...] --de 243 --ate 322 --saida folha.png   (precisa de Pillow)
"""
import argparse
import struct

PAGINAS = [320, 352, 384, 416, 448, 480, 512, 544, 576, 608, 768, 800]


def lz(src, o):
    """Descompressor do jogo (func_8001A8C0)."""
    dst = bytearray()
    flags = 0
    while True:
        flags >>= 1
        if not flags & 0x100:
            flags = src[o] | 0xFF00
            o += 1
        c = src[o]
        if not flags & 1:
            dst.append(c)
            o += 1
        elif not c & 0x80:
            off = src[o + 1] | ((c & 3) << 8)
            o += 2
            for _ in range((c >> 2) + 3):
                dst.append(dst[-off])
        else:
            o += 1
            if not c & 0x40:
                off = (c & 0xF) + 1
                for _ in range((c >> 4) - 6):
                    dst.append(dst[-off])
            else:
                if c == 0xFF:
                    break
                n = c - 0xB9 + 1
                dst += src[o:o + n]
                o += n
    return bytes(dst)


def paginas(caminho):
    """{x_vram: pixels 4 bpp} das imagens 128x128 em y=384 do arquivo."""
    b = open(caminho, "rb").read()
    out = {}
    for o in range(0, len(b) - 12, 4):
        fl, x, y, w, h = struct.unpack("<IHHhH", b[o:o + 12])
        if (fl & 0xFF) == 0 and fl < 0x10000 and not fl & 0x600 and y == 384 and x in PAGINAS and w == 128 and h == 128:
            out.setdefault(x, lz(b, o + 12) if fl & 0x100 else b[o + 12:o + 12 + 8192])
    return out


def glifo(pags, i):
    """14x14 valores de 0..15 do glifo i (None se a página não está carregada)."""
    x = PAGINAS[i // 81]
    if x not in pags:
        return None
    pix, k = pags[x], i % 81
    gx, gy = (k % 9) * 14, (k // 9) * 14
    g = []
    for r in range(14):
        for c in range(14):
            q = ((gy + r) * 128 + gx + c) // 2
            v = pix[q] if q < len(pix) else 0
            g.append((v >> 4) if (gx + c) & 1 else v & 15)
    return g


def folha(pags, de, ate, saida, colunas=10, escala=6):
    from PIL import Image, ImageDraw
    n = ate - de + 1
    cw, ch = 14 * escala + 8, 14 * escala + 22
    im = Image.new("L", (colunas * cw, ((n + colunas - 1) // colunas) * ch), 255)
    d = ImageDraw.Draw(im)
    for j in range(n):
        i = de + j
        ox, oy = (j % colunas) * cw + 4, (j // colunas) * ch + 18
        d.text((ox, oy - 16), str(i), fill=0)
        g = glifo(pags, i) or [0] * 196
        for r in range(14):
            for c in range(14):
                v = g[r * 14 + c]
                if v:
                    d.rectangle([ox + c * escala, oy + r * escala, ox + c * escala + escala - 1,
                                 oy + r * escala + escala - 1], fill=max(0, 255 - v * 17))
        d.rectangle([ox - 1, oy - 1, ox + 14 * escala, oy + 14 * escala], outline=200)
    im.save(saida)


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("cvt", nargs="+", help="arquivos .CVT, na ordem de carga (os últimos sobrescrevem)")
    ap.add_argument("--de", type=int, default=243)
    ap.add_argument("--ate", type=int, default=322)
    ap.add_argument("--saida", default="folha.png")
    a = ap.parse_args()
    pags = {}
    for f in a.cvt:
        pags.update(paginas(f))
    folha(pags, a.de, a.ate, a.saida)
    print(a.saida)
