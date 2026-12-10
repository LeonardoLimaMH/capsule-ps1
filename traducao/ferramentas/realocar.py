"""Realocação de mensagens nas versões traduzidas: deixa um texto ficar maior que o original.

- Mensagens (tipo msg, terminadas em <FIM>) que o jogo só alcança por tabelas de ponteiros (coluna `uso` só com
  "tabela D_..."): as traduções de um mesmo arquivo são redistribuídas no espaço somado das originais, e cada
  ponteiro (palavra alinhada igual ao endereço antigo) passa a apontar para o lugar novo. Um texto só entra se
  tiver pelo menos um ponteiro e nenhum ponteiro apontar para o meio dele.
- Falas CHSRF: o arquivo inteiro é regravado com os tamanhos novos, refazendo a tabela de ponteiros do fim.
  Limite conservador de tamanho: 0xA80 bytes (o maior original tem 2412). A tabela de carga põe o arquivo em
  0x8011A000, e o CHESS usa 0x8011AA80 para outros dados (func_8009A75C). Confirmar no emulador (fase 6).
"""
import struct

CHSRF_MAX = 0x8011AA80 - 0x8011A000


def _palavras(buf):
    n = len(buf) // 4
    return struct.unpack_from("<%dI" % n, buf, 0)


def movel(r):
    usos = [u.strip() for u in r["uso"].split(",") if u.strip()]
    return r["tipo"] == "msg" and r["bits"] == "16" and usos and all(u.startswith("tabela ") for u in usos)


# RAISE func_800D1CC4: 1ª unidade das mensagens do sistema (D_800E9038) diz como montar o texto:
# FFF8 = texto puro; FFF7 = nome/espécie/número + texto (a partir de <ED>); FFFA = "あーっ！" + nome + resto.
CABECALHOS = (0xFFF7, 0xFFF8, 0xFFFA)


def realocar(buf, itens, avisos):
    """itens: [(linha, códigos)] traduzidos de um arquivo, que não precisam caber no lugar original.
    Grava no `buf` e devolve os itens que não puderam ser realocados (ficam para o fluxo normal)."""
    if not itens:
        return []
    base = int(itens[0][0]["endereco"], 16) - int(itens[0][0]["offset"], 16)
    words = _palavras(buf)
    ws = set(words)
    ini, orig = {}, {}
    for r, codes in itens:
        a = int(r["endereco"], 16)
        fim = a + 2 * int(r["unidades"])
        cab = struct.unpack_from("<H", buf, a - 2 - base)[0] if a - 2 - base >= 0 else None
        if a not in ws and (a - 2) in ws and cab in CABECALHOS:
            # mensagem do sistema do RAISE: a tabela aponta para o cabeçalho (FFF7/FFF8/FFFA) antes do texto
            orig[a - 2] = codes
            a, codes = a - 2, [cab] + list(codes)
        ini[a] = (r, codes, fim)
    refs, dentro = {}, set()
    lo, hi = min(ini), max(v[2] for v in ini.values())
    for k, w in enumerate(words):
        if lo <= w < hi:
            if w in ini:
                refs.setdefault(w, []).append(4 * k)
            else:
                dentro.add(w)
    ok, resto = [], []
    for a, (r, codes, fim) in sorted(ini.items()):
        if a in refs and not any(a < d < fim for d in dentro):
            ok.append((a, fim, r, codes))
        else:
            resto.append((r, orig.get(a, codes)))
    while ok:
        regioes = []
        for a, fim, _, _ in ok:
            if regioes and a - regioes[-1][1] <= 2 and not any(regioes[-1][1] <= d < a for d in dentro):
                regioes[-1][1] = fim
            else:
                regioes.append([a, fim])
        livre = [list(x) for x in regioes]
        lugar, falhou = {}, []
        for a, fim, r, codes in sorted(ok, key=lambda t: -len(t[3])):
            tam = 2 * len(codes)
            for reg in livre:
                if reg[1] - reg[0] >= tam:
                    lugar[a] = reg[0]
                    reg[0] += tam
                    break
            else:
                falhou.append(a)
        if not falhou:
            break
        # o que não coube fica no lugar original (o fluxo normal avisa se não couber lá) e tenta de novo
        pior = max(falhou, key=lambda a: len(ini[a][1]) * 2 - (ini[a][2] - a))
        resto.append((ini[pior][0], orig.get(pior, ini[pior][1])))
        ok = [t for t in ok if t[0] != pior]
    if not ok:
        return resto
    for a, b in regioes:
        buf[a - base:b - base] = bytes(b - a)
    for a, fim, r, codes in ok:
        novo = lugar[a]
        struct.pack_into("<%dH" % len(codes), buf, novo - base, *codes)
        for o in refs[a]:
            struct.pack_into("<I", buf, o, novo)
    return resto


CHSRF_BASE = 0x80120000
# YUUGI.EXE D_80065310[0..7] (offset no arquivo, quantidade): endereço da tabela de ponteiros de cada CHSRF
CHSRF_TABELAS_YUUGI = (0x55B10, 8)


def chsrf_tabela(buf):
    """(u16 do arquivo, offset da tabela, [offset de cada mensagem]) de um CHSRF."""
    u = struct.unpack("<%dH" % (len(buf) // 2), buf[:len(buf) // 2 * 2])
    ultimo = max(2 * i + 2 for i, x in enumerate(u) if x == 0xFFEE)
    tab = (ultimo + 3) & ~3
    ptrs = []
    while tab + 4 * len(ptrs) + 4 <= len(buf):
        p = struct.unpack_from("<I", buf, tab + 4 * len(ptrs))[0]
        if not CHSRF_BASE <= p < CHSRF_BASE + tab:
            break
        ptrs.append(p - CHSRF_BASE)
    if not ptrs or ptrs[0] != 4:
        raise ValueError("CHSRF com formato inesperado (tabela de ponteiros)")
    return u, tab, ptrs


def novo_lugar(r, original, novo):
    """Offset atual (no arquivo traduzido) de um texto que pode ter sido realocado; None se não mudou de regra."""
    off = int(r["offset"], 16)
    if r["arquivo"].startswith("chsrf"):
        velhos = chsrf_tabela(original)[2]
        return chsrf_tabela(novo)[2][velhos.index(off)] if off in velhos else off
    if not movel(r):
        return off
    a = int(r["endereco"], 16)
    base = a - off
    ws = _palavras(original)
    for k, w in enumerate(ws):
        if w == a:
            return struct.unpack_from("<I", novo, 4 * k)[0] - base
    for k, w in enumerate(ws):                 # mensagem com cabeçalho (RAISE): a tabela aponta 2 bytes antes
        if w == a - 2:
            return struct.unpack_from("<I", novo, 4 * k)[0] + 2 - base
    return off


def chsrf(original, linhas_codigos):
    """Regrava um CHSRF com as falas novas {offset no arquivo: códigos}.
    Formato: u32 (número do personagem) + mensagens (cada uma começa alinhada a 4) + tabela com o ponteiro
    absoluto (base 0x80120000) de cada mensagem + 2 palavras finais. A tabela é refeita com os endereços novos."""
    u, tab, ptrs = chsrf_tabela(original)
    cauda = original[tab + 4 * len(ptrs):]
    out = bytearray(original[:4])
    novos = []
    for o in ptrs:
        f = o
        while u[f // 2] != 0xFFEE:
            f += 2
        novos.append(CHSRF_BASE + len(out))
        if o in linhas_codigos:
            out += struct.pack("<%dH" % len(linhas_codigos[o]), *linhas_codigos[o])
        else:
            out += original[o:f + 2]
        out += bytes((-len(out)) % 4)
    out += struct.pack("<%dI" % len(novos), *novos) + cauda
    return bytes(out), len(ptrs)
