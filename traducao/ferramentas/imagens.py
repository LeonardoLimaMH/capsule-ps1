#!/usr/bin/env python3
"""Texto desenhado como imagem nos .CVT: lê páginas, paletas e sprites, redesenha palavras e regrava o arquivo.

Cabeçalho do CVT (ponteiros absolutos a partir de 0x4C; o primeiro é a base de carga):
  seção 1: lista de imagens {u32 flags; u16 x, y; s16 w; u16 h; dados} (0x100 = LZ, 0x200 = 8 bpp, 0x400 = não carrega);
  seção 3: paletas (mesmo cabeçalho, 16 cores por linha);
  seção 5: sprites {u32 n; u32; u32 *partes}, parte de 36 bytes
           {u32 pos (x | y << 16); u32 *imagem; u32 *paleta; u16 attr, u, v, ?, w, h; u32 tpage; u16 cx, cy; u32}.
Cada palavra das telas é um ou mais retângulos (u, v, w, h) de uma página de 128x128 (4 bpp). A tradução troca só
os pixels dentro desses retângulos, então o código e as coordenadas dos sprites não mudam.

As palavras usam a paleta da fonte (preenchimento 1..9, contorno 0xA), então as letras latinas da fonte grande
(`fonte_latina.celula_grande`, duas letras por 14 px) entram com os mesmos índices. Para outras cores, o grupo
pode dizer `cores={valor da fonte: índice}`.
"""
import struct

import cvt
import fonte_latina
from fonte import lz


class Arquivo:
    def __init__(self, dados):
        self.b = bytes(dados)
        self.base = struct.unpack_from("<I", self.b, 0x4C)[0]

    def secao(self, k):
        b, base = self.b, self.base
        o = struct.unpack_from("<I", b, 0x4C + 4 * k)[0]
        out = []
        if not o:
            return out
        o -= base
        while o + 4 <= len(b):
            p = struct.unpack_from("<I", b, o)[0]
            o += 4
            if p == 0xFFFFFFFF or not base <= p < base + len(b):
                break
            out.append(p - base)
        return out

    def imagens(self):
        """[(offset, flags, x, y, w, h, tamanho do registro, pixels)]"""
        out = []
        for r in self.secao(1):
            fl, x, y, w, h = struct.unpack_from("<IHHhH", self.b, r)
            if fl & 0x400:
                out.append((r, fl, x, y, w, h, 12, b""))
                continue
            n = w * h // (1 if fl & 0x200 else 2)
            if fl & 0x100:
                t = 12 + cvt.tamanho_lz(self.b, r + 12)
                d = lz(self.b, r + 12)
            else:
                t, d = 12 + n, self.b[r + 12:r + 12 + n]
            out.append((r, fl, x, y, w, h, t, bytes(d[:n])))
        return out

    def paginas(self):
        """{offset do registro: bytearray} das páginas 128x128 de 4 bpp que o jogo carrega."""
        return {r: bytearray(d) for r, fl, x, y, w, h, t, d in self.imagens()
                if not fl & 0x600 and (w, h) == (128, 128)}

    def pagina_em(self, x, y):
        rs = [r for r, fl, px, py, w, h, t, d in self.imagens() if (px, py) == (x, y) and not fl & 0x600]
        if len(rs) != 1:
            raise KeyError(f"página {x},{y}: {len(rs)} registros")
        return rs[0]

    def partes(self):
        b, base = self.b, self.base
        out = []
        for k, e in enumerate(self.secao(5)):
            n, _, pp = struct.unpack_from("<III", b, e)
            if not base <= pp < base + len(b) or n > 256:
                continue
            pp -= base
            for i in range(n):
                a, im, cl, at, u, v, f3, w, h, tp, cx, cy = struct.unpack_from("<IIIHHHHHHIHH", b, pp + 36 * i)
                x, y = a & 0xFFFF, a >> 16
                out.append(dict(ent=k, parte=i, x=x - 0x10000 if x & 0x8000 else x, y=y - 0x10000 if y & 0x8000 else y,
                                img=im - base, u=u, v=v, w=w, h=h, attr=at, cx=cx, cy=cy))
        return out

    def regravar(self, novas):
        """Troca os pixels das imagens {offset do registro: pixels} e corrige os ponteiros do arquivo."""
        imgs = self.imagens()
        dentro = [(r + 12, r + t) for r, fl, x, y, w, h, t, d in imgs]   # dados de imagem: não são ponteiros
        ptrs = []
        for o in range(0, len(self.b) // 4 * 4, 4):
            v = struct.unpack_from("<I", self.b, o)[0]
            if self.base <= v <= self.base + len(self.b) and not any(a <= o < z for a, z in dentro):
                ptrs.append(o)
        trocas = []
        for r, fl, x, y, w, h, t, d in imgs:
            if r in novas:
                pix = bytes(novas[r])
                corpo = cvt.comprimir(pix) if fl & 0x100 else pix
                velho = t + (-t) % 4
                trocas.append((r, velho, self.b[r:r + 12] + corpo + b"\0" * ((-(12 + len(corpo))) % 4)))
        out, mapa, pos, delta = bytearray(), [], 0, 0
        for o, velho, novo in sorted(trocas):
            out += self.b[pos:o]
            mapa.append((pos, delta))
            out += novo
            delta += len(novo) - velho
            pos = o + velho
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


def pixel(p, x, y):
    v = p[y * 64 + x // 2]
    return (v >> 4) if x & 1 else v & 15


def por_pixel(p, x, y, val):
    q = y * 64 + x // 2
    p[q] = (p[q] & 0x0F) | (val << 4) if x & 1 else (p[q] & 0xF0) | val


def texto(t, escala=1):
    """Matriz (lista de linhas) com o texto na fonte grande: 7 px por letra, 14 de altura (vezes `escala`)."""
    if len(t) % 2:
        t += " "
    cels = [fonte_latina.celula_grande(t[i:i + 2]) for i in range(0, len(t), 2)]
    m = [sum((c[r] for c in cels), []) for r in range(14)]
    # tira colunas vazias das pontas
    cols = [j for j in range(len(m[0])) if any(m[r][j] for r in range(14))]
    if cols:
        m = [row[cols[0]:cols[-1] + 1] for row in m]
    if escala > 1:
        m = [[v for v in row for _ in range(escala)] for row in m for _ in range(escala)]
    return m


def aplicar_grupo(pags, g, problemas, nome):
    """g = dict(pag=offset do registro, rets=[[(u, v, w, h), ...] por linha da tela], texto=str ou [str por linha],
    escala=1, alinhar='centro'|'esquerda', fundo=índice ou None (= o mais comum na borda), cores={})."""
    p = pags[g["pag"]]
    linhas = g["rets"]
    textos = g["texto"] if isinstance(g["texto"], list) else [g["texto"]]
    if len(textos) != len(linhas):
        problemas.append(f"{nome}: {len(textos)} linhas de texto para {len(linhas)} linhas de retângulos")
        return
    for rets, t in zip(linhas, textos):
        W = sum(r[2] for r in rets)
        H = min(r[3] for r in rets)
        borda = [pixel(p, u + i, v) for u, v, w, h in rets for i in range(w)] + \
                [pixel(p, u + i, v + h - 1) for u, v, w, h in rets for i in range(w)]
        fundo = g.get("fundo")
        if fundo is None:
            fundo = max(set(borda), key=borda.count)
        m = texto(t, g.get("escala", 1)) if t else [[0]]
        th, tw = len(m), len(m[0])
        if tw > W or th > H:
            problemas.append(f"{nome}: '{t}' tem {tw}x{th} px, cabem {W}x{H}")
            continue
        x0 = (W - tw) // 2 if g.get("alinhar", "centro") == "centro" else g.get("margem", 1)
        y0 = (H - th + 1) // 2 + g.get("dy", 0)
        cores = g.get("cores", {})
        cx = 0
        for u, v, w, h in rets:
            for yy in range(h):
                for xx in range(w):
                    X, Y = cx + xx - x0, yy - y0
                    val = m[Y][X] if 0 <= Y < th and 0 <= X < tw else 0
                    por_pixel(p, u + xx, v + yy, cores.get(val, val) if val else fundo)
            cx += w


def aplicar(dados, grupos, problemas, nome):
    """Aplica os grupos de um arquivo. Cada grupo usa `pagina=(x, y)` (registro único) ou `pag=offset`."""
    arq = Arquivo(dados)
    pags = arq.paginas()
    mexidas = set()
    for k, g in enumerate(grupos):
        g = dict(g)
        if "pagina" in g:
            try:
                g["pag"] = arq.pagina_em(*g["pagina"])
            except KeyError as e:
                problemas.append(f"{nome}: {e}")
                continue
        aplicar_grupo(pags, g, problemas, f"{nome}#{k}")
        mexidas.add(g["pag"])
    return arq.regravar({r: pags[r] for r in mexidas}) if mexidas else bytes(dados)
