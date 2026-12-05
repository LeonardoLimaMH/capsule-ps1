"""Extrai as páginas da fonte (FIRST.CVT; o V_ASC.CVT é uma versão antiga que o jogo não carrega) para PNG em
escala de cinza, só para análise local.
Uso: python3 font_dump.py <FIRST.CVT> <dir_saida>"""
import struct, sys, zlib, pathlib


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
            dst.append(c); o += 1
        elif not c & 0x80:
            off = src[o + 1] | ((c & 3) << 8)
            o += 2
            cnt = (c >> 2) + 2
            for _ in range(cnt + 1):
                dst.append(dst[-off])
        else:
            o += 1
            if not c & 0x40:
                off = (c & 0xF) + 1
                cnt = (c >> 4) - 7
                for _ in range(cnt + 1):
                    dst.append(dst[-off])
            else:
                if c == 0xFF:
                    break
                cnt = c - 0xB9
                dst += src[o:o + cnt + 1]
                o += cnt + 1
    return bytes(dst), o


def png(path, w, h, rows):
    raw = b''.join(b'\x00' + r for r in rows)
    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)
    data = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 0, 0, 0, 0)) \
        + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b'')
    open(path, 'wb').write(data)


b = open(sys.argv[1], 'rb').read()
out = pathlib.Path(sys.argv[2]); out.mkdir(exist_ok=True)
pages = []
for o in range(0, len(b) - 12, 4):
    fl, x, y, w, h = struct.unpack('<IHHhH', b[o:o + 12])
    if (fl & 0xFF) == 0 and x in range(320, 1024, 32) and y == 384 and w == 128 and h == 128:
        pages.append((o, fl, x, y, w, h))
for (o, fl, x, y, w, h) in pages:
    if fl & 0x100:
        pix, _ = lz(b, o + 12)
    else:
        pix = b[o + 12:o + 12 + w * h // 2]
    S = 3  # escala para ver melhor
    rows = []
    for yy in range(h):
        line = bytearray()
        for xx in range(w):
            v = pix[(yy * w + xx) // 2] if (yy * w + xx) // 2 < len(pix) else 0
            v = (v >> 4) if xx & 1 else (v & 0xF)
            line += bytes([255 - v * 17]) * S
        rows += [bytes(line)] * S
    png(out / f'page_x{x}.png', w * S, h * S, rows)
    print(hex(o), hex(fl), x, y, w, h, len(pix))
