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

    def pagina_em(self, x, y, n=None):
        """Registro da página em (x, y); `n` escolhe entre vários registros no mesmo lugar (0 = o primeiro)."""
        rs = [r for r, fl, px, py, w, h, t, d in self.imagens() if (px, py) == (x, y) and not fl & 0x600]
        if n is None and len(rs) != 1 or n is not None and n >= len(rs):
            raise KeyError(f"página {x},{y}: {len(rs)} registros")
        return rs[n or 0]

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


def texto(t, escala=1, gap=2, fonte="grande", grosso=1, aneis=None):
    """Matriz (lista de linhas) com o texto em espaçamento proporcional: cada letra ocupa a sua largura mais `gap`
    colunas (espaço = 3). Fonte grande: 14 linhas; pequena: 10. O contorno e o degradê saem de
    `fonte_latina.estilizar`, como na fonte do jogo."""
    tab, alt, lin0 = (fonte_latina.GRANDE, 14, 1) if fonte == "grande" else (fonte_latina.PEQUENA, 10, 0)
    cols = []  # colunas do traço (listas de 0/1 com `alt` linhas)
    for k, ch in enumerate(t):
        if ch == " ":
            cols += [[0] * alt for _ in range(3 + gap)]
            continue
        top, rows = tab[ch]   # letras acentuadas: ainda não (fase 7)
        w = max(len(r) for r in rows)
        bloco = [[0] * alt for _ in range(w)]
        for i, r in enumerate(rows):
            for j, x in enumerate(r):
                if x == "#":
                    bloco[j][lin0 + top + i] = 1
        if cols and k and t[k - 1] != " ":
            cols += [[0] * alt for _ in range(gap)]
        cols += bloco
    if not cols:
        return [[0]]
    if grosso > 1:   # traço mais grosso: amplia o desenho antes do contorno
        cols = [[v for v in c for _ in range(grosso)] for c in cols for _ in range(grosso)]
        alt *= grosso
    cols = [[0] * alt] + cols + [[0] * alt]   # margem para o contorno
    m = [[cols[c][r] for c in range(len(cols))] for r in range(alt)]
    if aneis:   # brilho em anéis: o traço recebe aneis[0], cada distância d (em pixels) recebe aneis[d]
        n = len(aneis) - 1
        m = [[0] * n + row + [0] * n for row in m]
        m = [[0] * len(m[0]) for _ in range(n)] + m + [[0] * len(m[0]) for _ in range(n)]
        H, W = len(m), len(m[0])
        dist = [[0 if m[y][x] else None for x in range(W)] for y in range(H)]
        borda = [(y, x) for y in range(H) for x in range(W) if m[y][x]]
        for d in range(1, n + 1):
            novo = []
            for y, x in borda:
                for dy in (-1, 0, 1):
                    for dx in (-1, 0, 1):
                        yy, xx = y + dy, x + dx
                        if 0 <= yy < H and 0 <= xx < W and dist[yy][xx] is None:
                            dist[yy][xx] = d
                            novo.append((yy, xx))
            borda = novo
        m = [[aneis[dist[y][x]] if dist[y][x] is not None else 0 for x in range(W)] for y in range(H)]
    else:
        m = fonte_latina.estilizar(m)
    while len(m) > 1 and not any(m[0]):
        m = m[1:]
    while len(m) > 1 and not any(m[-1]):
        m = m[:-1]
    if escala > 1:
        m = [[v for v in row for _ in range(escala)] for row in m for _ in range(escala)]
    return m


def vertical(t, fonte="grande", passo=None):
    """Letras empilhadas (uma por linha, centralizadas), para rótulos verticais."""
    ms = [texto(ch, fonte=fonte) for ch in t]
    w = max(len(m[0]) for m in ms)
    passo = passo or max(len(m) for m in ms) - 1
    out = [[0] * w for _ in range(passo * (len(ms) - 1) + len(ms[-1]))]
    for k, m in enumerate(ms):
        x0 = (w - len(m[0])) // 2
        for r, row in enumerate(m):
            for c, v in enumerate(row):
                if v:
                    out[k * passo + r][x0 + c] = v
    return out


def largura(t, **k):
    """Largura em pixels do texto desenhado (com o contorno)."""
    return len(texto(t, **k)[0]) if t.strip() else 0


def cores_auto(p, rets, fundo):
    """Cores do texto original no retângulo: contorno = a cor mais comum encostada no fundo; preenchimento = as
    outras, da mais comum para a menos comum. Devolve o mapa {valor da fonte: índice}."""
    from collections import Counter
    px = {}
    for u, v, w, h in rets:
        for y in range(h):
            for x in range(w):
                px[(u + x, v + y)] = pixel(p, u + x, v + y)
    borda, resto = Counter(), Counter()
    for (x, y), c in px.items():
        if c == fundo:
            continue
        viz = [px.get((x + dx, y + dy), fundo) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))]
        (borda if fundo in viz else resto)[c] += 1
    if not borda:
        return {}
    contorno = borda.most_common(1)[0][0]
    resto.pop(contorno, None)
    ch = [c for c, _ in resto.most_common(3)] or [contorno]
    c1, c2, c3 = (ch + ch + ch)[:3]
    return {0xA: contorno, 3: c1, 5: c1, 2: c2, 7: c3}


def aplicar_grupo(pags, g, problemas, nome):
    """g = dict(pag=offset do registro, rets=[[(u, v, w, h), ...] por linha da tela], texto=str ou [str por linha],
    escala=1, alinhar='centro'|'esquerda'|'direita', margem=0, dy=0, sombra=índice, fundo=índice ou None (= o mais comum na borda),
    cores={valor da fonte: índice})."""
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
        if g.get("vertical"):
            m = vertical(t, g.get("fonte", "grande"), g.get("passo"))
        else:
            m = texto(t, g.get("escala", 1), g.get("gap", 2), g.get("fonte", "grande"), g.get("grosso", 1),
                      g.get("aneis")) if t else [[0]]
        if g.get("sombra") is not None:   # sombra 1 px para baixo e para a direita (valor 16 no mapa)
            m = [row + [0] for row in m] + [[0] * (len(m[0]) + 1)]
            m = [[m[y][x] or (16 if y and x and m[y - 1][x - 1] and m[y - 1][x - 1] != 16 else 0)
                  for x in range(len(m[0]))] for y in range(len(m))]
        th, tw = len(m), len(m[0])
        if tw > W or th > H:
            problemas.append(f"{nome}: '{t}' tem {tw}x{th} px, cabem {W}x{H}")
            continue
        al = g.get("alinhar", "centro")
        x0 = (W - tw) // 2 if al == "centro" else W - tw - g.get("margem", 0) if al == "direita" else g.get("margem", 0)
        y0 = (H - th + 1) // 2 + g.get("dy", 0)
        cores = g.get("cores", {})
        if cores == "auto":
            cores = cores_auto(p, rets, fundo)
        if g.get("sombra") is not None:
            cores = {**cores, 16: g["sombra"]}
        cx = 0
        for u, v, w, h in rets:
            for yy in range(h):
                for xx in range(w):
                    X, Y = cx + xx - x0, yy - y0
                    val = m[Y][X] if 0 <= Y < th and 0 <= X < tw else 0
                    por_pixel(p, u + xx, v + yy, cores.get(val, val) if val else fundo)
            cx += w


def mover(dados, arq, sprite, pos, problemas, nome):
    """Muda a posição (x, y) de uma parte de sprite: sprite=(entrada da seção 5, parte)."""
    e, i = sprite
    ents = arq.secao(5)
    if e >= len(ents):
        problemas.append(f"{nome}: sprite {sprite} não existe")
        return
    n, _, pp = struct.unpack_from("<III", arq.b, ents[e])
    if i >= n:
        problemas.append(f"{nome}: sprite {sprite} não existe")
        return
    x, y = pos
    struct.pack_into("<hh", dados, pp - arq.base + 36 * i, x, y)


PARTE = 36   # tamanho de uma parte de sprite


def _partes_da_entrada(arq, ent):
    n, _, pp = struct.unpack_from("<III", arq.b, arq.secao(5)[ent])
    pp -= arq.base
    out = []
    for i in range(n):
        o = pp + PARTE * i
        x, y = struct.unpack_from("<hh", arq.b, o)
        im = struct.unpack_from("<I", arq.b, o + 4)[0] - arq.base
        u, v, f3, w, h = struct.unpack_from("<HHHHH", arq.b, o + 14)
        out.append(dict(o=o, x=x, y=y, img=im, u=u, v=v, w=w, h=h))
    return out


def relayout(b, arq, pags, rl, problemas, nome):
    """Redistribui palavras montadas com pedaços compartilhados (kanji usados por várias palavras).
    rl = dict(limpar=[((x, y, n), (u, v, w, h)), ...], palavras=[dict(ent=k, texto=..., [opções de aplicar_grupo]),
    ...], fundo=0, cores=...). Limpa as áreas, escreve cada palavra numa tira livre da página da sua primeira parte
    e reaponta as partes da entrada: a primeira mostra a palavra inteira (centralizada onde a palavra original
    estava, ou `x` dado), as outras apontam para um pixel transparente. Devolve os registros de página mexidos."""
    livres = {}
    mexidas = set()
    fundo = rl.get("fundo", 0)
    for pg, (u, v, w, h) in rl["limpar"]:
        r = arq.pagina_em(*pg)
        for yy in range(h):
            for xx in range(w):
                por_pixel(pags[r], u + xx, v + yy, fundo)
        livres.setdefault(r, []).append(dict(u=u, v=v, w=w, h=h, cx=u + 1, cy=v + 1, linha=0))
        mexidas.add(r)
    vazio = {r: (fs[0]["u"], fs[0]["v"]) for r, fs in livres.items()}   # o canto (u, v) fica sempre vazio   # pixel transparente de cada página

    def reservar(f, tw, th):
        """Prateleiras: palavras lado a lado; quando não cabe, desce uma linha."""
        if f["cx"] + tw > f["u"] + f["w"]:
            f["cx"], f["cy"], f["linha"] = f["u"] + 1, f["cy"] + f["linha"] + 1, 0
        if f["cx"] + tw > f["u"] + f["w"] or f["cy"] + th > f["v"] + f["h"]:
            return None
        pos = (f["cx"], f["cy"])
        f["cx"] += tw + 1
        f["linha"] = max(f["linha"], th)
        return pos
    for pal in rl["palavras"]:
        g = {**rl, **pal}
        partes = _partes_da_entrada(arq, pal["ent"])
        alvo = [p for p in partes if p["img"] in livres]
        if not alvo:
            problemas.append(f"{nome}: entrada {pal['ent']} não usa as páginas limpas")
            continue
        m = texto(pal["texto"], g.get("escala", 1), g.get("gap", 2), g.get("fonte", "grande"), g.get("grosso", 1))
        th, tw = len(m), len(m[0])
        H = max(g.get("altura", 0), th)
        lugar = None
        for p in alvo:
            for f in livres[p["img"]]:
                pos = reservar(f, tw, H)
                if pos:
                    lugar = (p, pos)
                    break
            if lugar:
                break
        if not lugar:
            problemas.append(f"{nome}: sem espaço para '{pal['texto']}' ({tw}x{H})")
            continue
        p, (u0, v0) = lugar
        cores = g.get("cores", {})
        y0 = (H - th) // 2
        for yy in range(th):
            for xx in range(tw):
                val = m[yy][xx]
                if val:
                    por_pixel(pags[p["img"]], u0 + xx, v0 + y0 + yy, cores.get(val, val))
        # posição na tela: centro da palavra original (ou x dado), mesma linha de base
        x_ini = min(q["x"] for q in partes)
        x_fim = max(q["x"] + q["w"] for q in partes)
        x = g.get("x", (x_ini + x_fim) // 2 - tw // 2 if g.get("alinhar", "centro") == "centro" else x_ini)
        y = p["y"] + (p["h"] - H) // 2
        struct.pack_into("<hh", b, p["o"], x, y)
        struct.pack_into("<HH", b, p["o"] + 14, u0, v0)
        struct.pack_into("<HH", b, p["o"] + 20, tw, H)
        for q in partes:
            if q is p:
                continue
            vr = q["img"] if q["img"] in vazio else p["img"]
            if q["img"] not in vazio:
                problemas.append(f"{nome}: parte de outra página na entrada {pal['ent']}")
            struct.pack_into("<HH", b, q["o"] + 14, *vazio[vr])
            struct.pack_into("<HH", b, q["o"] + 20, 1, 1)
    return mexidas


def aplicar(dados, grupos, problemas, nome, mapa=None):
    """Aplica os grupos de um arquivo. Cada grupo usa `pagina=(x, y)` ou `(x, y, n)` (n-ésimo registro nesse lugar);
    um grupo `sprite=(entrada, parte), pos=(x, y)` só muda a posição de uma parte.
    `mapa` {pixels originais: pixels novos} traduz também as páginas iguais às já editadas (de qualquer arquivo);
    as páginas editadas aqui entram nele. Devolve os bytes novos."""
    arq = Arquivo(dados)
    movidos = [g for g in grupos if "sprite" in g]
    if movidos:
        b = bytearray(dados)
        for g in movidos:
            mover(b, arq, g["sprite"], g["pos"], problemas, nome)
        arq = Arquivo(b)
        dados = bytes(b)
    grupos = [g for g in grupos if "sprite" not in g]
    pags = arq.paginas()
    orig = {r: bytes(p) for r, p in pags.items()}
    mexidas = set()
    rls = [g["relayout"] for g in grupos if "relayout" in g]
    if rls:
        b = bytearray(dados)
        for rl in rls:
            mexidas |= relayout(b, arq, pags, rl, problemas, nome)
        dados = bytes(b)
        novo_arq = Arquivo(b)
        novo_arq.b = bytes(b)
        arq = novo_arq
        pags2 = arq.paginas()   # mesmos offsets: os registros não mudaram de lugar
        for r in pags:
            pags2[r][:] = pags[r]
        pags = pags2
    grupos = [g for g in grupos if "relayout" not in g]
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
    if mapa is not None:
        for r in mexidas:
            velho, novo = orig[r], bytes(pags[r])
            if mapa.get(velho, novo) != novo:
                problemas.append(f"{nome}: página {r:#x} já foi traduzida de outro jeito em outro arquivo")
            mapa[velho] = novo
        for r, p in orig.items():
            if r not in mexidas and p in mapa:
                pags[r][:] = mapa[p]
                mexidas.add(r)
    return arq.regravar({r: pags[r] for r in mexidas}) if mexidas else bytes(dados)
