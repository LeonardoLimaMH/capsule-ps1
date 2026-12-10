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

ASSINATURA = b"KONAMI KCE-SJ"   # começo de todo .CVT


def partes_pacote(b):
    """[(início, fim)] de cada CVT dentro de um arquivo. Alguns arquivos são pacotes de vários CVT colados
    (CHESS3 = CHESS0+CHESS+CHESS2+CH_SEL+FIELD_00..11; RAISE3 = RAISE+RAISE2; END1 = END+C_FI11_1+C_FI11_2): o
    jogo carrega o pacote inteiro e usa cada parte num endereço fixo, então as partes não podem mudar de lugar."""
    offs = [0]
    o = b.find(ASSINATURA, 1)
    while o >= 0:
        offs.append(o)
        o = b.find(ASSINATURA, o + 1)
    return list(zip(offs, offs[1:] + [len(b)]))


def copiar_area(dst, src, pagina, ret, orig=None):
    """Copia os pixels de `ret` (u, v, w, h) da página `pagina` (x, y[, n]) do CVT `src` para o mesmo lugar do CVT
    `dst` (as duas páginas ocupam o mesmo lugar na VRAM). Devolve os bytes novos de `dst`. Com `orig` (o `dst` do
    disco), o arquivo é refeito a partir dele numa regravação só, com todas as páginas que mudaram: assim a sobra de
    uma página que encolheu compensa outra que cresceu."""
    a_s, a_d = Arquivo(src), Arquivo(dst)
    ps = a_s.paginas()[a_s.pagina_em(*pagina)]
    r = a_d.pagina_em(*pagina)
    pd = a_d.paginas()
    u, v, w, h = ret
    for yy in range(v, v + h):
        for xx in range(u, u + w):
            por_pixel(pd[r], xx, yy, pixel(ps, xx, yy))
    if orig is None:
        return a_d.regravar({r: pd[r]})
    a_o = Arquivo(orig)
    po = a_o.paginas()
    assert len(po) == len(pd)
    return a_o.regravar({a: pd[b] for a, b in zip(sorted(po), sorted(pd)) if pd[b] != po[a]})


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
        inicios = sorted(r for r, *_ in imgs)
        for r, fl, x, y, w, h, t, d in imgs:
            if r in novas:
                pix = bytes(novas[r])
                corpo = cvt.comprimir(pix) if fl & 0x100 else pix
                velho = t + (-t) % 4
                # zeros até o próximo registro (sobra de uma regravação anterior no mesmo lugar) também são dele
                prox = next((q for q in inicios if q > r), None)
                if prox is not None and not any(self.b[r + velho:prox]):
                    velho = prox - r
                trocas.append((r, velho, self.b[r:r + 12] + corpo + b"\0" * ((-(12 + len(corpo))) % 4)))
        # se toda imagem nova cabe no espaço da antiga, cada uma fica no MESMO lugar (completada com zeros) e nada
        # mais anda: o código dos overlays acessa partes de alguns CVT por endereço fixo (ex.: RAISE2 dentro do
        # RAISE3), e deslocar o resto travava o Breed Mode no "Now Loading" (2º teste em emulador). Se alguma cresce,
        # o arquivo é compactado (tudo anda e os ponteiros são corrigidos), como antes
        if all(len(n) <= v for _, v, n in trocas):
            trocas = [(o, v, n + b"\0" * (v - len(n))) for o, v, n in trocas]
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


# sinais que só as imagens usam (a fonte do jogo não precisa deles)
EXTRA = {
    "grande": {"[": (1, ["###", "#..", "#..", "#..", "#..", "#..", "#..", "#..", "#..", "#..", "###"]),
               "]": (1, ["###", "..#", "..#", "..#", "..#", "..#", "..#", "..#", "..#", "..#", "###"])},
    "pequena": {"[": (1, ["##", "#.", "#.", "#.", "#.", "#.", "##"]),
                "]": (1, ["##", ".#", ".#", ".#", ".#", ".#", "##"])},
}


def texto(t, escala=1, gap=2, fonte="grande", grosso=1, aneis=None, aparar=True):
    """Matriz (lista de linhas) com o texto em espaçamento proporcional: cada letra ocupa a sua largura mais `gap`
    colunas (espaço = 3). Fonte grande: 14 linhas; pequena: 10. O contorno e o degradê saem de
    `fonte_latina.estilizar`, como na fonte do jogo."""
    tab, alt, lin0 = (fonte_latina.GRANDE, 14, 1) if fonte == "grande" else (fonte_latina.PEQUENA, 10, 0)
    cols = []  # colunas do traço (listas de 0/1 com `alt` linhas)
    for k, ch in enumerate(t):
        if ch == " ":
            cols += [[0] * alt for _ in range(3 + gap)]
            continue
        top, rows = tab[ch] if ch in tab else EXTRA[fonte][ch]   # letras acentuadas: ainda não (fase 7)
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
    while aparar and len(m) > 1 and not any(m[0]):
        m = m[1:]
    while aparar and len(m) > 1 and not any(m[-1]):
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


def mover(dados, arq, sprite, pos, problemas, nome, tam=None):
    """Muda a posição (x, y) de uma parte de sprite: sprite=(entrada da seção 5, parte); `tam`=(w, h) muda também
    o tamanho do recorte."""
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
    if tam:
        struct.pack_into("<HH", dados, pp - arq.base + 36 * i + 20, *tam)


PARTE = 36   # tamanho de uma parte de sprite

# CVT copiados dentro de executáveis: (executável na saída, offset, CVT). O Load Game do título usa a cópia do
# OPT_DT que fica no YUUGI.EXE (D_80065390, mesma base 0x80110000), não o arquivo do disco
EMBUTIDOS = [("YUUGI.EXE", 0x55B90, "OPT_DT.CVT")]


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
        livres.setdefault(r, []).append(dict(u=u, v=v, w=w, h=h, linhas=[], topo=v + 1))
        mexidas.add(r)
    limpas = set(livres)
    vazio = {r: (fs[0]["u"], fs[0]["v"]) for r, fs in livres.items()}   # o canto (u, v) fica sempre vazio
    # `extra`: áreas já vazias (e sem uso) de outras páginas, para os pedaços que não cabem
    for pg, (u, v, w, h) in rl.get("extra", []):
        r = arq.pagina_em(*pg)
        livres.setdefault(r, []).append(dict(u=u, v=v, w=w, h=h, linhas=[], topo=v + 1))
        mexidas.add(r)
    lugar_img = {r: (x, y) for r, fl, x, y, w, h, t, d in arq.imagens()}
    # `esconder` {(x, y) da página: (u, v) de um pixel transparente}: partes da frase em páginas que não dá
    # para editar (residentes, de outro arquivo) passam a mostrar só esse pixel
    esconder = {r: uv for r, xy in lugar_img.items() for k, uv in rl.get("esconder", {}).items() if xy == tuple(k)}

    def reservar(f, tw, th):
        """Prateleiras: tenta as linhas já abertas (altura suficiente e sobra de largura); senão abre outra."""
        for ln in f["linhas"]:
            if ln["h"] >= th and ln["x"] + tw <= f["u"] + f["w"]:
                pos = (ln["x"], ln["y"])
                ln["x"] += tw + 1
                return pos
        if f["topo"] + th > f["v"] + f["h"] or f["u"] + 1 + tw > f["u"] + f["w"]:
            return None
        ln = dict(y=f["topo"], h=th, x=f["u"] + 1 + tw + 1)
        f["linhas"].append(ln)
        f["topo"] += th + 1
        return (f["u"] + 1, ln["y"])
    feitos = {}   # pedaço já desenhado -> (página, u, v, w, h): frases diferentes podem dividir o mesmo pedaço

    # reserva antes os pedaços maiores (encaixe melhor nas prateleiras)
    def _estilo(g):
        return (g.get("escala", 1), g.get("gap", 2), g.get("fonte", "grande"), g.get("grosso", 1))

    def _chave(t, g, H):
        return (t, _estilo(g), H, g.get("fundo_peca"))
    pedidos = {}
    for pal in rl["palavras"]:
        g = {**rl, **pal}
        segs = [s if isinstance(s, str) else s[0] for s in (pal.get("segmentos") or [pal["texto"]])]
        ms = [texto(t, *_estilo(g), aparar=False) for t in segs]
        H = max([g.get("altura", 0)] + [len(m) for m in ms])
        alvo = [p for p in _partes_da_entrada(arq, pal["ent"]) if p["img"] in limpas]
        for t, m in zip(segs, ms):
            pedidos.setdefault(_chave(t, g, H), (m, alvo[0]["img"] if alvo else None, g))
    for chave, (m, pg0, g) in sorted(pedidos.items(), key=lambda kv: -len(kv[1][0][0])):
        if pg0 is None:
            continue
        th, tw = len(m), len(m[0])
        H = chave[2]
        lugar = None
        for pg_r in [pg0] + ([r for r in livres if r != pg0] if g.get("outra_pagina") else []):
            for f in livres[pg_r]:
                pos = reservar(f, tw, H)
                if pos:
                    lugar = (pg_r, pos)
                    break
            if lugar:
                break
        if not lugar:
            continue   # o aviso sai abaixo, na frase que usa o pedaço
        pg_r, (u0, v0) = lugar
        cores = g.get("cores", {})
        y0 = (H - th) // 2
        if g.get("fundo_peca") is not None:   # peça com fundo próprio (botões)
            for yy in range(H):
                for xx in range(tw):
                    por_pixel(pags[pg_r], u0 + xx, v0 + yy, g["fundo_peca"])
        for yy in range(th):
            for xx in range(tw):
                val = m[yy][xx]
                if val:
                    por_pixel(pags[pg_r], u0 + xx, v0 + y0 + yy, cores.get(val, val))
        feitos[chave] = (pg_r, u0, v0)

    for pal in rl["palavras"]:
        g = {**rl, **pal}
        partes = _partes_da_entrada(arq, pal["ent"])
        alvo = sorted([p for p in partes if p["img"] in limpas], key=lambda p: (p["y"], p["x"]))
        ocultas = [p for p in partes if p["img"] in esconder]
        if not alvo:
            problemas.append(f"{nome}: entrada {pal['ent']} não usa as páginas limpas")
            continue
        segs = pal.get("segmentos") or [pal["texto"]]
        segs = [s if isinstance(s, tuple) else (s, None) for s in segs]
        if len(segs) > len(alvo):
            problemas.append(f"{nome}: entrada {pal['ent']} tem {len(alvo)} partes para {len(segs)} pedaços")
            continue
        estilo = (g.get("escala", 1), g.get("gap", 2), g.get("fonte", "grande"), g.get("grosso", 1))
        desenhos = []
        for t, xs in segs:
            m = texto(t, *estilo, aparar=False)
            desenhos.append((t, xs, m))
        H = max([g.get("altura", 0)] + [len(m) for _, _, m in desenhos])
        espaco = g.get("espaco", 4)
        total = sum(len(m[0]) for _, _, m in desenhos) + espaco * (len(desenhos) - 1)
        x_ini = min(q["x"] for q in alvo + ocultas)
        x_fim = max(q["x"] + q["w"] for q in alvo + ocultas)
        x = g.get("x", (x_ini + x_fim) // 2 - total // 2 if g.get("alinhar", "centro") == "centro" else x_ini)
        usados = []
        for (t, xs, m), p in zip(desenhos, alvo):
            th, tw = len(m), len(m[0])
            chave = _chave(t, g, H)
            if chave not in feitos:
                problemas.append(f"{nome}: sem espaço para '{t}' ({tw}x{H})")
                break
            pg_r, u0, v0 = feitos[chave]
            if pg_r != p["img"]:   # pedaço noutra página: a parte passa a apontar para ela (registro e lugar na VRAM)
                struct.pack_into("<I", b, p["o"] + 4, pg_r + arq.base)
                struct.pack_into("<HH", b, p["o"] + 24, *lugar_img[pg_r])
            px = x if xs is None else xs
            y = p["y"] + (p["h"] - H) // 2
            struct.pack_into("<hh", b, p["o"], px, y)
            struct.pack_into("<HH", b, p["o"] + 14, u0, v0)
            struct.pack_into("<HH", b, p["o"] + 20, tw, H)
            usados.append(p["o"])
            x = px + tw + espaco
        for q in ocultas:
            struct.pack_into("<HH", b, q["o"] + 14, *esconder[q["img"]])
            struct.pack_into("<HH", b, q["o"] + 20, 1, 1)
        for q in partes:
            if q["o"] in usados:
                continue
            if q["img"] not in vazio:
                if q in alvo:
                    problemas.append(f"{nome}: parte sem página limpa na entrada {pal['ent']}")
                continue
            if q not in alvo:
                continue
            struct.pack_into("<HH", b, q["o"] + 14, *vazio[q["img"]])
            struct.pack_into("<HH", b, q["o"] + 20, 1, 1)
    return mexidas


def peca(pc):
    """Pedaço de texto cortado na altura real das letras: devolve (matriz, linhas cortadas em cima). A linha de base
    é a mesma de `texto(aparar=False)`, então pedaços diferentes ficam alinhados."""
    m = texto(pc["texto"], pc.get("escala", 1), pc.get("gap", 1), pc.get("fonte", "grande"), pc.get("grosso", 1),
              aparar=False)
    linhas = [i for i, r in enumerate(m) if any(r)]
    return m[linhas[0]:linhas[-1] + 1], linhas[0]


def desenhar_pecas(arq, pags, pecas, problemas, nome):
    """Desenha pedaços (dict(texto, pagina=(x, y), u, v, cores, ...)) em áreas vazias; devolve as páginas mexidas.
    Serve para a página residente do FIRST, que os sprites de outros arquivos passam a usar (grupo `frase`)."""
    mexidas = set()
    for pc in pecas:
        r = arq.pagina_em(*pc["pagina"])
        m, _ = peca(pc)
        cores = pc.get("cores", {})
        for yy, row in enumerate(m):
            for xx, val in enumerate(row):
                if pixel(pags[r], pc["u"] + xx, pc["v"] + yy):
                    problemas.append(f"{nome}: '{pc['texto']}' cobre pixel usado em {pc['pagina']} "
                                     f"({pc['u'] + xx}, {pc['v'] + yy})")
                    break
                if val:
                    por_pixel(pags[r], pc["u"] + xx, pc["v"] + yy, cores.get(val, val))
            else:
                continue
            break
        mexidas.add(r)
    return mexidas


def frase(b, arq, fr, problemas, nome):
    """Reaponta partes de uma entrada para pedaços já desenhados (`desenhar_pecas`), em qualquer página.
    fr = dict(ent, usar=[chave], pecas=[pedaço], esconder=[chave], depois=[chave], x=None, espaco=4,
    transparente={(x, y): (u, v)}). Chave = (x, y, u, v) ou (x, y, u, v, w) da página e do recorte da parte.
    `usar` recebe os pedaços em ordem; `depois` (ex.: um dígito) vem logo após; `esconder` vira um pixel vazio."""
    lugar = {r: (x, y) for r, fl, x, y, w, h, t, d in arq.imagens()}
    registro = {}
    for r, xy in lugar.items():
        registro.setdefault(xy, r)
    partes = _partes_da_entrada(arq, fr["ent"])

    def achar(ch):
        for p in partes:
            k = lugar.get(p["img"], (None, None)) + (p["u"], p["v"], p["w"], p["x"])
            if k[:len(ch)] == tuple(ch):
                return p
        problemas.append(f"{nome}: entrada {fr['ent']} sem a parte {ch}")
        return None
    usar = [achar(k) for k in fr["usar"]]
    esconder = [achar(k) for k in fr.get("esconder", [])]
    depois = [achar(k) for k in fr.get("depois", [])]
    if None in usar + esconder + depois:
        return
    espaco = fr.get("espaco", 4)
    pcs = [peca(pc) for pc in fr["pecas"]]
    total = sum(len(m[0]) for m, _ in pcs) + espaco * (len(pcs) - 1)
    total += sum(espaco // 2 + p["w"] for p in depois)
    todas = usar + esconder + depois
    x_ini, x_fim = min(p["x"] for p in todas), max(p["x"] + p["w"] for p in todas)
    x = fr.get("x", (x_ini + x_fim) // 2 - total // 2)
    y0 = usar[0]["y"] + (usar[0]["h"] - 14) // 2
    for p, pc, (m, dy) in zip(usar, fr["pecas"], pcs):
        struct.pack_into("<hh", b, p["o"], x, y0 + dy)
        struct.pack_into("<I", b, p["o"] + 4, registro[tuple(pc["pagina"])] + arq.base)
        struct.pack_into("<HH", b, p["o"] + 14, pc["u"], pc["v"])
        struct.pack_into("<HH", b, p["o"] + 20, len(m[0]), len(m))
        struct.pack_into("<HH", b, p["o"] + 24, *pc["pagina"])
        x += len(m[0]) + espaco
    x -= espaco - espaco // 2
    for p in depois:
        struct.pack_into("<hh", b, p["o"], x, p["y"])
        x += p["w"]
    for p in esconder:
        struct.pack_into("<HH", b, p["o"] + 14, *fr["transparente"][lugar[p["img"]]])
        struct.pack_into("<HH", b, p["o"] + 20, 1, 1)


def faixa8(b, arq, g, problemas, nome):
    """Texto em páginas de 8 bpp sem compressão (flag 0x200), editadas direto nos bytes do arquivo.
    g = dict(paginas=[(x, y), ...] lado a lado (128 px cada), rect=(x, y, w, h) nessa faixa, texto, fundo=índice
    ou padrao=((x, y), (u, v, w, h)) (azulejo repetido que refaz o fundo), cores, alinhar, margem, dy e as opções
    de `texto`)."""
    dados = {}
    for r, fl, x, y, w, h, t, d in arq.imagens():
        if (x, y) in [tuple(p) for p in g["paginas"]]:
            if fl & 0x300 != 0x200:
                problemas.append(f"{nome}: página {(x, y)} não é 8 bpp sem compressão")
                return
            dados[(x, y)] = r + 12
    pags = [dados[tuple(p)] for p in g["paginas"]]

    def ler(x, y):
        return b[pags[x // 128] + y * 128 + x % 128]

    def gravar(x, y, v):
        b[pags[x // 128] + y * 128 + x % 128] = v
    X, Y, W, H = g["rect"]
    if "padrao" in g:
        (px, py), (u, v, tw, th) = g["padrao"]
        o = dados[(px, py)]
        azulejo = [[b[o + (v + j) * 128 + u + i] for i in range(tw)] for j in range(th)]
        for yy in range(Y, Y + H):
            for xx in range(X, X + W):
                gravar(xx, yy, azulejo[(yy - v) % th][(xx - u) % tw])
    else:
        for yy in range(Y, Y + H):
            for xx in range(X, X + W):
                gravar(xx, yy, g.get("fundo", 0))
    m = texto(g["texto"], g.get("escala", 1), g.get("gap", 2), g.get("fonte", "grande"), g.get("grosso", 1),
              g.get("aneis"))
    th, tw = len(m), len(m[0])
    if tw > W or th > H:
        problemas.append(f"{nome}: '{g['texto']}' tem {tw}x{th} px, cabem {W}x{H}")
        return
    al = g.get("alinhar", "centro")
    x0 = X + ((W - tw) // 2 if al == "centro" else W - tw - g.get("margem", 0) if al == "direita" else g.get("margem", 0))
    y0 = Y + (H - th) // 2 + g.get("dy", 0)
    cores = g.get("cores", {})
    for yy, row in enumerate(m):
        for xx, val in enumerate(row):
            if val:
                gravar(x0 + xx, y0 + yy, cores.get(val, val))


def partes_fixas(b, arq, lista, problemas, nome):
    """Reaponta partes de sprite para um lugar dado: lista de (entrada, parte, (x, y) da página na VRAM, u, v, w, h,
    pos ou None). Serve para repetir num arquivo a troca que um re-layout fez noutro arquivo com a mesma tabela de
    sprites, quando este não tem a página (registro só de referência, flag 0x400) para o re-layout limpar."""
    regs = arq.imagens()
    for ent, k, pg, u, v, w, h, pos in lista:
        partes = _partes_da_entrada(arq, ent)
        if k >= len(partes):
            problemas.append(f"{nome}: entrada {ent} não tem a parte {k}")
            continue
        rs = sorted((fl & 0x400 != 0, r) for r, fl, x, y, *_ in regs if (x, y) == tuple(pg))
        if not rs:
            problemas.append(f"{nome}: sem registro de imagem em {pg}")
            continue
        o = partes[k]["o"]
        struct.pack_into("<I", b, o + 4, rs[0][1] + arq.base)
        struct.pack_into("<HH", b, o + 24, *pg)
        struct.pack_into("<HH", b, o + 14, u, v)
        struct.pack_into("<HH", b, o + 20, w, h)
        if pos is not None:
            struct.pack_into("<hh", b, o, *pos)


SPRITES = ("sprite", "frase", "faixa8", "partes")


def aplicar_sprites(dados, grupos, problemas, nome):
    """Só os grupos que mexem na tabela de sprites (sprite/frase/faixa8/partes), sem tocar nos pixels. Também usado
    depois das COPIAS: a cópia que refaz o arquivo a partir do disco perde essas mudanças."""
    movidos = [g for g in grupos if any(k in g for k in SPRITES)]
    if not movidos:
        return dados
    arq = Arquivo(dados)
    b = bytearray(dados)
    for g in movidos:
        if "partes" in g:
            partes_fixas(b, arq, g["partes"], problemas, nome)
        elif "faixa8" in g:
            faixa8(b, arq, g["faixa8"], problemas, nome)
        elif "frase" in g:
            frase(b, arq, g["frase"], problemas, nome)
        else:
            mover(b, arq, g["sprite"], g["pos"], problemas, nome, g.get("tam"))
    return bytes(b)


def aplicar(dados, grupos, problemas, nome, mapa=None):
    """Aplica os grupos de um arquivo. Cada grupo usa `pagina=(x, y)` ou `(x, y, n)` (n-ésimo registro nesse lugar);
    um grupo `sprite=(entrada, parte), pos=(x, y)` só muda a posição de uma parte.
    `mapa` {pixels originais: pixels novos} traduz também as páginas iguais às já editadas (de qualquer arquivo);
    as páginas editadas aqui entram nele. Devolve os bytes novos."""
    dados = aplicar_sprites(dados, grupos, problemas, nome)
    arq = Arquivo(dados)
    grupos = [g for g in grupos if "sprite" not in g and "frase" not in g and "faixa8" not in g and "partes" not in g]
    pags = arq.paginas()
    orig = {r: bytes(p) for r, p in pags.items()}
    mexidas = set()
    for g in [g for g in grupos if "pecas" in g]:
        mexidas |= desenhar_pecas(arq, pags, g["pecas"], problemas, nome)
    grupos = [g for g in grupos if "pecas" not in g]
    rls = [g["relayout"] for g in grupos if "relayout" in g]
    so_aqui = set()   # páginas com re-layout: dependem dos sprites deste arquivo, não se propagam
    if rls:
        b = bytearray(dados)
        for rl in rls:
            so_aqui |= relayout(b, arq, pags, rl, problemas, nome)
        mexidas |= so_aqui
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
        for r in mexidas - so_aqui:
            velho, novo = orig[r], bytes(pags[r])
            if mapa.get(velho, novo) != novo:
                problemas.append(f"{nome}: página {r:#x} já foi traduzida de outro jeito em outro arquivo")
            mapa[velho] = novo
        for r, p in orig.items():
            if r not in mexidas and p in mapa:   # (as páginas com re-layout já estão em `mexidas`)
                pags[r][:] = mapa[p]
                mexidas.add(r)
    return arq.regravar({r: pags[r] for r in mexidas}) if mexidas else bytes(dados)
