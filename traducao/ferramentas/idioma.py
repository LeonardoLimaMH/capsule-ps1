"""Codificação dos textos traduzidos (alfabeto latino) e geração da fonte da versão traduzida.

Como funciona, sem mexer no código do jogo:
- o jogo avança 14 px por glifo (fonte grande). Cada glifo novo traz DUAS letras de 7 px ("pares"). Assim, um texto
  latino ocupa metade das células, e um campo de 8 unidades comporta 16 letras;
- os pares usados pela tradução recebem índices de glifo que eram de kana/kanji (inúteis na versão traduzida);
- os textos u8 (nomes de monstros etc.) só alcançam os índices 1..255; seus pares ficam nos índices de kana (1..165);
- a fonte pequena (10 px) recebe a mesma dupla no mesmo índice, em miniatura (letras de até 4 px): os
  textos u8 são desenhados com as duas fontes (espécie, tipo e estado nas fichas do monstro usam a pequena);
- quebra de linha automática pela largura da janela (em células) e páginas novas quando passam as linhas da janela.

Glifos que continuam como no original (podem ser usados no texto traduzido): espaço (0), 0-9 de largura cheia
(194..203; o jogo desenha números com eles), ☆ (221) e ↓ (238), que o código desenha por número, e as mãos (802..804).
Todo o resto (kana, ー 〜, A-Z de largura cheia, símbolos, kanji) pode ter sido trocado pelos pares.
Textos u8 têm só 1..255; para caberem, o alinhamento das palavras é escolhido para reaproveitar pares (escolher_u8).
"""
import re

import fonte_latina
import glifos

# glifos que o código desenha por número fixo: dígitos 0xC2+n (194..203), ☆ 0xDD (221), ↓ 0xEE (238), mãos 802..804
MANTIDOS = {0, 221, 238, 802, 803, 804} | set(range(194, 204))
# letras largas A..Z (168..193): ficam com o desenho original nas duas fontes. Os apelidos das peças (tabelas u8
# "apelido_*") são desenhados com a fonte PEQUENA no HUD do chess e copiados para mensagens da fonte grande; no
# japonês o kana tem o mesmo índice nas duas fontes. Com as letras largas o apelido (em maiúsculas, até 8 letras)
# sai certo nas duas, e os nomes digitados no teclado ABC também (2º teste em emulador)
LETRAS_LARGAS = set(range(168, 194))
MANTIDOS |= LETRAS_LARGAS
TIPOS_LARGOS = ("apelido_padrao", "apelido_chess", "apelido_cpu")
# símbolos de botão/seta (♧ ○ △ □ × ％ → ← ↑) e o ©: nenhum código usa esses números, então quando a tradução
# usa {n} o desenho original é copiado para uma vaga livre da fonte (não ocupa índice fixo)
MOVEIS = {224, 226, 227, 228, 229, 234, 235, 236, 237, 658}
# YUUGI func_80022F80/func_80023050 copiam a cor do ovo até achar 0x219 (卵): na tradução é um marcador vazio.
FIXOS = {0x219: None}
# teclado de nomes (RAISE D_800F03A0, 3 páginas de 7x17): o apelido é u8 e aparece nas duas fontes. Na fonte
# pequena os índices >= 166 nunca são trocados (o símbolo original fica); na grande, o índice do símbolo guarda o
# par "símbolo + espaço", que os textos já usam. Assim ！？。ー do teclado saem como ! ? . - sem gastar índice.
# ー (0xA6) também é o que func_800BD4D0 põe nas posições vazias do nome.
TECLADO_PARES = {0xDB: "! ", 0xDA: "? ", 0xD3: ". ", 0xA6: "- "}
FIXOS.update(TECLADO_PARES)
# tabela do teclado em RAISE.BIN: 3 páginas (かな, カナ, ABC) de 7 linhas x 17 colunas, 1 byte por tecla (0 = vazia).
# Na tradução as 3 páginas ficam iguais: A-Z, os símbolos que existem nas duas fontes e 0-9 (o apelido é u8 e
# aparece na fonte pequena do chess, que só tem as letras largas; kana e minúsculas não funcionariam)
TECLADO = dict(arquivo="raise", offset=0x58BA0, paginas=3, linhas=7, colunas=17)
_TECLADO_PAGINA = [
    list(range(0xA8, 0xB9)),                                   # A..Q
    list(range(0xB9, 0xC2)) + [0] * 8,                         # R..Z
    [0] * 17,
    [0xDB, 0xDA, 0xD3, 0xA6, 0xF0, 0xDE, 0xDD] + [0] * 10,     # ! ? . - & ♥ ☆
    [0] * 17,
    [0] * 17,
    list(range(0xC2, 0xCC)) + [0] * 7,                         # 0..9
]


def teclado(dados, problemas):
    t = TECLADO
    b = dados[t["arquivo"]]
    n = t["paginas"] * t["linhas"] * t["colunas"]
    velho = bytes(b[t["offset"]:t["offset"] + n])
    if velho[:3] != bytes([0x02, 0x04, 0x06]) or velho[-17:-7] != bytes(range(0xC2, 0xCC)):
        problemas.append("teclado: a tabela do RAISE não está onde se esperava")
        return
    novo = bytes(c for _ in range(t["paginas"]) for linha in _TECLADO_PAGINA for c in linha)
    assert len(novo) == n
    b[t["offset"]:t["offset"] + n] = novo


# ♡ (0xDE) e ＆ (0xF0) não têm par equivalente: ficam com o desenho original nas duas fontes
TECLADO_MANTIDOS = {0xDE, 0xF0}
MANTIDOS |= TECLADO_MANTIDOS
# glifos que o código escreve com número fixo (addiu $v0, $zero, n; sh $v0): no build traduzido o número da
# instrução é trocado pelo índice do par (None = célula vazia, índice 0). (arquivo, offset no arquivo, n, par)
#  - RAISE func_800D1CC4, mensagem FFFA (monstro fugiu): "あーっ！" antes do nome -> "Oh, no! "
#  - CHESS func_8009F98C, estado do atributo: "アップ"/"ダウン" e "中、あと N ターン" -> "UP"/"DOWN" e "for N turns"
CODIGO_FIXO = [
    ("raise", 0x3A5A0, 0x02, "Oh"), ("raise", 0x3A5AC, 0xA6, ", "),
    ("raise", 0x3A5BC, 0x23, "no"), ("raise", 0x3A5CC, 0xDB, "! "),
    # unidades 10..12 da linha: "  UP  " / " DOWN "
    ("chess", 0x83C8, 0x53, None), ("chess", 0x83D4, 0x74, "UP"), ("chess", 0x83E0, 0x88, None),
    ("chess", 0x83E4, 0x71, " D"), ("chess", 0x83F0, 0x57, "OW"), ("chess", 0x83F8, 0xA2, "N "),
    # unidades 13..20: "    for N turns" (N = unidade 17)
    ("chess", 0x840C, 0x2A3, None), ("chess", 0x8418, 0xD2, None), ("chess", 0x8420, 0x02, "fo"),
    ("chess", 0x8428, 0x28, "r "),
    ("chess", 0x8440, 0x70, " t"), ("chess", 0x8448, 0xA6, "ur"), ("chess", 0x8450, 0xA2, "ns"),
]
# glifos fixos em dados (u16 fora de qualquer texto da planilha): (arquivo, offset, valor original, par)
#  - ETC D_800B385C "第" antes do número do campeão (func_800A90DC/func_800A9650): " #"
DADO_FIXO = [("etc", 0x1C05C, 0x32E, " #"),
             # YUUGI D_8006D7CC "匹" depois do número de monstros do Zoo (func_80031EF0, x 0x78): vazio
             ("yuugi", 0x5DFCC, 0x158, None),
             # CHESS D_80100F08 "／" entre dois números na ficha da peça (func_800AA15C, fonte grande)
             ("chess", 0x69708, 0x288, "/ ")]
# trocas de instrução no build traduzido: (arquivo, offset, palavra original, palavra nova, motivo)
CODIGO_TROCA = [
    # YUUGI: "セーブ"/"ロード" (3 unidades) + "します。"/"できませんでした。" a x -0x34. "Save"/"Load" ocupam 2
    # células: o resto da frase vem uma célula antes (x -0x42), para não ficar um buraco ("Load  .")
    ("yuugi", 0x20380, 0x2404FFCC, 0x2404FFBE, "Save + data"),
    ("yuugi", 0x20B88, 0x2404FFCC, 0x2404FFBE, "Load + data"),
    ("yuugi", 0x217FC, 0x2404FFCC, 0x2404FFBE, "Save/Load + failed"),
    ("yuugi", 0x21914, 0x2404FFCC, 0x2404FFBE, "Save/Load + failed"),
    # ETC func que desenha o nome do campo (D_800B2BE0): fonte pequena -> grande (2 letras por célula)
    ("etc", 0x7CE4, 0x00C03821, 0x24070001, "nome do campo na fonte grande"),
    # ETC func_8009F384: número do campo (func_8001F35C) a x -0x48, logo depois das 8 células de "フィールドNO．".
    # "Field" ocupa 3 células: o número vem para x -0x76 (sem o buraco de 5 células)
    ("etc", 0x7C54, 0x2404FFB8, 0x2404FF8A, "número do campo logo depois de Field"),
    # CHESS func_800EECC0 "ミス": fonte pequena -> grande ("Miss" = 2 células)
    ("chess", 0x5782C, 0x00003821, 0x24070001, "Miss na fonte grande"),
    # RAISE func_800D1CC4 (3 cópias): monstro sem apelido = dígito + "番のモンスター" (8 unidades a partir de
    # D_800F1CEC). Na tradução: copia 7 unidades a partir de 800F1CEE e o dígito vai para a última ("Monster No.N")
    ("raise", 0x3A6F0, 0xA4821CEC, 0xA4821CFA, "dígito no fim"),
    ("raise", 0x3A714, 0x24871CEC, 0x24871CEE, "cópia começa no texto"),
    ("raise", 0x3A738, 0x28C20008, 0x28C20007, "copia 7 unidades"),
    ("raise", 0x3A95C, 0xA4821CEC, 0xA4821CFA, "dígito no fim"),
    ("raise", 0x3A980, 0x24871CEC, 0x24871CEE, "cópia começa no texto"),
    ("raise", 0x3A9A4, 0x28C20008, 0x28C20007, "copia 7 unidades"),
    ("raise", 0x3ABB8, 0xA4821CEC, 0xA4821CFA, "dígito no fim"),
    ("raise", 0x3ABDC, 0x24871CEC, 0x24871CEE, "cópia começa no texto"),
    ("raise", 0x3AC00, 0x28C20008, 0x28C20007, "copia 7 unidades"),
]
# Por idioma: as tabelas acima são as do inglês. Outro idioma troca os pares dos glifos fixos (mesmas instruções)
# e tira as trocas de posição que só servem à largura dos rótulos em inglês. usar_idioma() é chamado pelo inserir.py
# antes de montar a fonte.
#  - pt: "Ah, não!" antes do nome do monstro que fugiu; " SOBE "/"DESCE " e "por N turnos" (o dígito fica centrado
#    na célula, então "tu" vem logo depois dele); "Salvar"/"Abrir" têm 3 células como o japonês: o resto da frase
#    fica na posição original
FIXO_IDIOMA = {"pt": {
    ("raise", 0x3A5A0): "Ah", ("raise", 0x3A5AC): ", ", ("raise", 0x3A5BC): "nã", ("raise", 0x3A5CC): "o!",
    ("chess", 0x83C8): " S", ("chess", 0x83D4): "OB", ("chess", 0x83E0): "E ",
    ("chess", 0x83E4): "DE", ("chess", 0x83F0): "SC", ("chess", 0x83F8): "E ",
    ("chess", 0x8420): "po", ("chess", 0x8428): "r ",
    ("chess", 0x8440): "tu", ("chess", 0x8448): "rn", ("chess", 0x8450): "os"}}
TROCA_FORA = {"pt": {"Save + data", "Load + data", "Save/Load + failed"}}
# trocas só deste idioma. pt: "Abrir" tem 5 letras e "Salvar" 6; o rótulo vira " Abrir" (3 células, começa com meia
# célula vazia) para o resto da frase, que vem logo depois do rótulo, não ficar com espaço duplo (onde o rótulo pode
# ser um ou outro, " Abrir falhou." fica meia célula para dentro). Onde o rótulo é sempre "Abrir", rótulo e frase
# voltam meia célula (7 px): "Abrir dados." alinhado com a linha de baixo e "Agora: Abrir" com um espaço só
TROCA_EXTRA = {"pt": [
    ("yuugi", 0x20B54, 0x2404FFA0, 0x2404FF99, "Abrir + dados: rótulo meia célula à esquerda"),
    ("yuugi", 0x20B88, 0x2404FFCC, 0x2404FFC5, "Abrir + dados: frase meia célula à esquerda"),
    ("yuugi", 0x20878, 0x2404FFD8, 0x2404FFD1, "Agora: Abrir: rótulo meia célula à esquerda"),
]}


def usar_idioma(idioma):
    """Ajusta CODIGO_FIXO e CODIGO_TROCA para o idioma (o inglês usa as tabelas como estão)."""
    m = FIXO_IDIOMA.get(idioma, {})
    CODIGO_FIXO[:] = [(a, o, n, m.get((a, o), par)) for a, o, n, par in CODIGO_FIXO]
    fora = TROCA_FORA.get(idioma, set())
    CODIGO_TROCA[:] = [t for t in CODIGO_TROCA if t[4] not in fora] + TROCA_EXTRA.get(idioma, [])


# desenhados com a fonte grande sem a planilha saber (ver CODIGO_TROCA)
GRANDE_END = {("chess", "801021B4")}
# listas com tabela de tamanhos: endereço do texto -> (endereço da tabela, formato, unidades por item, itens)
#  - RAISE D_800EFA04: terrenos do canteiro, 4 unidades cada, tamanho em D_800EFA3C (func_800BB814)
TAMANHOS = {("raise", "800EFA04"): (0x800EFA3C, "<H", 4, 7)}
# nomes de campo do ETC: ponteiros D_800B2BE0, tamanhos D_800B2BB4 (s32), x D_800B2B9C (s16); textos
# reempacotados em 0x800B28E0..0x800B294C (sem terminador). O x mantém o centro (célula pequena 10 px -> 14 px)
CAMPOS_ETC = dict(ptr=0x800B2BE0, tam=0x800B2BB4, x=0x800B2B9C, n=11, area=(0x800B28E0, 0x800B294C))
# símbolos que o código desenha com a fonte PEQUENA por número: × (0xE5, CHESS D_80100D04/D_80100D10) e os ícones
# 276..287 (espada, escudo, bota, coração e tipos do painel da peça no chess). A fonte pequena espelha os pares da
# grande (ver Fonte.paginas): esses índices não recebem miniatura, e os pares que a fonte pequena usa não vão para eles.
PEQUENA_SIMBOLOS = {0xE5} | set(range(276, 288))
POOL_U8 = [i for i in range(1, 256)
           if i not in MANTIDOS and i not in FIXOS and i not in PEQUENA_SIMBOLOS]   # alcançáveis por textos u8
# a fonte pequena tem 288 glifos (2 páginas de 144): os pares de textos da fonte pequena ficam abaixo disso
LIMITE_PEQUENA = 288
POOL = [i for i in range(256, 810) if i not in MANTIDOS and i not in FIXOS]   # o resto (só textos u16)
PAGINAS_G = [320, 352, 384, 416, 448, 480, 512, 544, 576, 608]  # FIRST.CVT, fonte grande (81 glifos por página)
PAGINAS_P = [640, 672]                                          # fonte pequena (144 por página)

# janelas de mensagem: (arquivo, tipo) -> (células por linha, linhas por página); medidas no texto japonês
JANELAS = {("chsrf", "fala"): (17, 3), ("etc", "msg"): (21, 3), ("raise", "msg"): (16, 3), ("chess", "msg"): (21, 3),
           ("yuugi", "msg"): (15, 2)}

LATINO = set(fonte_latina.CARACTERES)
_TAG = re.compile(r"<[^<>]+>|\{\d+\}")
QUEBRAS = (0xFFF0, 0xFFEB)


class Erro(ValueError):
    pass


# rótulos (sem <FIM>) desenhados pela janela de mensagens: pedaços de mensagens longas (tutorial do CHESS, falas do
# fim do ETC) separados por códigos que a planilha não conhece (FFE8, FFF9). Ficam no lugar; quebra automática.
JANELA_TABELAS = {"D_80101818", "D_80101B66", "D_80101B88", "D_80101B8C", "D_80101BA4",
                  "D_800AD58C", "D_800AD8F8", "D_800ADBF4", "D_800ADED4", "D_800AEE7C"}


# espaço real de cada texto de algumas tabelas (a planilha só conhece o tamanho do japonês). O resto do registro
# no original é zero; o inserir confere. D_800B241C: nomes de monstro do ETC, registros de 10 unidades,
# desenhados com 9 células (func_800A4AC8 -> func_8001F1A8(..., 1, 9, 2)).
CAPACIDADE_TABELA = {("etc", "D_800B241C"): 9}
# por endereço: tribos do YUUGI (D_8006D60C, 10 itens de 5 unidades; a planilha só vê 48, as 2 seguintes são zero)
CAPACIDADE_END = {("yuugi", "8006D60C"): 50}
# desenhados com a fonte pequena sem a planilha saber: tribos (func_8001F7A4 -> func_8001EC74, 10 px)
PEQUENA_END = {("yuugi", "8006D60C")}


def capacidade(r):
    cap = max(int(r["unidades"]), CAPACIDADE_END.get((r["arquivo"], r["endereco"]), 0))
    for t in _tabelas(r):
        cap = max(cap, CAPACIDADE_TABELA.get((r["arquivo"], t), 0))
    return cap


def _tabelas(r):
    return {u.strip()[7:] for u in r["uso"].split(",") if u.strip().startswith("tabela ")}


# falas dos adversários (ETC, janela com retrato ao lado): 17 células por linha, não 21 (medido no japonês: nenhuma
# linha dessas tabelas passa de 17; com 21 o fim da linha saía da janela)
DIALOGO_ETC = {"D_800AD58C", "D_800AD8F8", "D_800ADBF4", "D_800ADED4", "D_800AE204", "D_800AE528", "D_800AE854",
               "D_800AEB7C", "D_800AEE7C"}


def _janela(r):
    arq = "chsrf" if r["arquivo"].startswith("chsrf") else r["arquivo"]
    if arq == "etc" and r["tipo"] in ("msg", "rotulo") and _tabelas(r) & DIALOGO_ETC:
        return (17, JANELAS[("etc", "msg")][1])
    if r["tipo"] == "rotulo" and _tabelas(r) & JANELA_TABELAS:
        return JANELAS.get((arq, "msg"))
    return JANELAS.get((arq, r["tipo"]))


def tokens(texto, pequena=False):
    """Texto traduzido -> lista de itens: int (código de controle/glifo mantido), str (letras latinas de uma linha)."""
    out = []
    for parte in re.split(r"(<[^<>]+>|\{\d+\})", texto):
        if not parte:
            continue
        m = re.fullmatch(r"<@(\d+)>", parte)
        if m:
            out.append(("pos", int(m.group(1))))    # completa com células vazias até a unidade n
            continue
        if _TAG.fullmatch(parte):
            codes = glifos.encode(parte)
            if parte.startswith("{") and codes[0] in MOVEIS:
                out.append(("m", codes[0]))
                continue
            if parte.startswith("{"):
                for c in codes:
                    if c not in MANTIDOS and c not in FIXOS:
                        raise Erro(f"{parte}: glifo {c} pode ter sido trocado na fonte traduzida")
                out += codes
            else:
                out.append(("c", codes))      # código de controle (com parâmetros): não ocupa célula
            continue
        buf = ""
        for ch in parte:
            if ch in LATINO:
                buf += ch
                continue
            if buf:
                out.append(buf)
                buf = ""
            c = glifos.encode(ch)[0] if ch in glifos.REVERSO else None
            if c is None or c not in MANTIDOS:
                raise Erro(f"caractere {ch!r} não existe na fonte latina")
            out.append(c)
        if buf:
            out.append(buf)
    return out


def quebrar(itens, largura, linhas, pagina=True):
    """Quebra automática: cada linha cabe em `largura` células (2 letras por célula). Respeita <N>/<P> já
    escritos; quando passa de `linhas` linhas na janela, a quebra vira <P> (página nova)."""
    out, na, ln = [], 0, 1

    def nova_linha():
        nonlocal na, ln
        if ln >= linhas and not pagina:
            raise Erro(f"passa de {linhas} linhas de {largura} células (esta janela não tem página nova)")
        if ln >= linhas:
            out.append(("c", [0xFFEB]))
            ln = 1
        else:
            out.append(("c", [0xFFF0]))
            ln += 1
        na = 0

    for it in itens:
        orig = it
        if isinstance(it, tuple) and it[0] == "m":
            it = 0x10000                     # glifo copiado: ocupa uma célula
        if isinstance(it, tuple):
            if it[1] == [0xFFF0]:
                na, ln = 0, ln + 1
            elif it[1] == [0xFFEB]:
                na, ln = 0, 1
            out.append(it)
            continue
        if isinstance(it, int):
            if na + 1 > largura:
                nova_linha()
            out.append(it if it != 0x10000 else orig)
            na += 1
            continue
        cap = (largura - na) * 2
        atual = None
        for w in it.split(" "):
            tent = w if atual is None else atual + " " + w
            if len(tent) <= cap:
                atual = tent
                continue
            if atual:
                out.append(atual)
            if atual or na:
                nova_linha()
            cap = largura * 2
            while len(w) > cap:                 # palavra maior que a linha inteira: corta
                out.append(w[:cap])
                nova_linha()
                w = w[cap:]
            atual = w
        if atual:
            out.append(atual)
            na += (len(atual) + 1) // 2
    return out


MEIO_ESPACO = 0xFFEF   # janela de mensagens (func_8001E4A4): avança 7 px sem desenhar


# palavras só de maiúsculas, em texto todo em maiúsculas (ON, OFF, EXIT, "©1998 KONAMI"): letras largas (uma por célula, como o japonês fazia com
# "ＯＮ"/"ＥＸＩＴ"), sem gastar pares
_LARGA = re.compile(r"(?<![A-Za-z0-9'])(?!OK(?![A-Za-z0-9']))[A-Z]{2,}(?![A-Za-z0-9'])")   # "OK" fica em par


# Só vale quando o texto inteiro está em maiúsculas: no meio de uma frase ("visit the ZOO", "HP", "CPU") a letra
# larga ocupa uma célula de 14 px e destoa das letras em par (visto no emulador com o save do usuário).
_LARGA_OK = False
# siglas de empresa nos créditos: letras largas mesmo no meio do texto (lista de nomes, não frase)
LARGAS_SEMPRE = {"KCET", "KCE", "OPA", "ARY", "KONAMI"}


def so_maiusculas(texto):
    t = re.sub(r"<[^>]*>|\{[^}]*\}", "", texto)
    letras = [c for c in t if c.isalpha()]
    return bool(letras) and all(c.isupper() for c in letras)


def _largas(s, fn):
    """Divide s em trechos: os de letras largas viram células de glifo fixo; o resto passa por fn."""
    out, pos = [], 0
    for m in _LARGA.finditer(s):
        if not _LARGA_OK and m.group() not in LARGAS_SEMPRE:
            continue
        if m.start() > pos:
            out += fn(s[pos:m.start()])
        out += glifos.encode(m.group())
        pos = m.end()
    if pos < len(s):
        out += fn(s[pos:])
    return out


def _pares(s):
    if any(_LARGA_OK or m.group() in LARGAS_SEMPRE for m in _LARGA.finditer(s)):
        return _largas(s, _pares_simples)
    return _pares_simples(s)


def _pares_simples(s):
    s = s + " " * (len(s) % 2)
    return [("g", s[i:i + 2]) for i in range(0, len(s), 2)]


def celulas(itens, pequena=False, palavra=False):
    """Divide cada pedaço latino em células: pares de letras (grande) ou letras (pequena).
    palavra=True (só na janela de mensagens): cada palavra começa numa célula; o espaço depois de palavra par
    vira <FFEF> (meio espaço). O desenho fica igual e os pares se repetem muito mais."""
    out = []
    for it in itens:
        if isinstance(it, tuple) and it[0] == "pos":
            if len(out) > it[1]:
                raise Erro(f"texto passa da posição <@{it[1]}> ({len(out)} unidades)")
            out += [0] * (it[1] - len(out))
        elif isinstance(it, tuple) and it[0] == "m":
            out.append(("g", f"#{it[1]}"))            # glifo original copiado (MOVEIS)
        elif isinstance(it, tuple):
            out += it[1]
        elif isinstance(it, int):
            out.append(it)
        elif pequena:
            # mesmo par da fonte grande ("q" = precisa de índice < LIMITE_PEQUENA)
            out += [("q", c[1]) if isinstance(c, tuple) else c for c in _pares(it)]
        elif not palavra:
            out += _pares(it)
        else:
            out.append(("L", it))     # dividido depois, junto com todos os textos (resolver)
    return out


JANELA_CODIGOS = {0xFFE0, 0xFFE1, 0xFFED, 0xFFEB, 0xFFF1, 0xFFF3}


def na_janela(r):
    """Texto desenhado pela janela de mensagens (que entende <FFEF>): tem códigos que só ela trata."""
    return any(int(c, 16) in JANELA_CODIGOS for c in r["codigos"].split())


class Fonte:
    """Distribui os pares/letras pelos índices livres e gera as páginas da fonte."""

    def __init__(self):
        self.grande = {"  ": 0}
        self.grande.update({(par if par is not None else f"#vazio{i}"): i for i, par in FIXOS.items()})
        self.pequena = {" ": 0}
        self.usos = {}
        self.registrar([("g", par) for _, _, _, par in CODIGO_FIXO + DADO_FIXO if par], False)

    def registrar(self, cels, u8):
        for c in cels:
            if isinstance(c, tuple):
                k = self.usos.setdefault(c, [0, False])
                k[0] += 1
                k[1] |= u8

    def alocar(self):
        """Índices dos pares. Ordem: os dos textos u8 (só 1..255), os dos textos da fonte pequena (< 288, porque a
        fonte pequena espelha a grande nesses índices) e o resto (u16)."""
        livres_u8, livres = list(POOL_U8), list(POOL)
        nivel = {}
        for (tipo, s), (n, u8) in self.usos.items():
            if tipo == "p":
                raise Erro("célula de letra única na fonte pequena (use pares)")
            k = nivel.setdefault(s, [0, 0])
            k[0] += n
            k[1] = max(k[1], 2 if u8 else 1 if tipo == "q" else 0)
        for s, (n, nv) in sorted(nivel.items(), key=lambda kv: (-kv[1][1], -kv[1][0], kv[0])):
            if s in self.grande:
                if nv == 1 and not self._espelha(s, self.grande[s]):
                    raise Erro(f"par {s!r} da fonte pequena ficou no índice {self.grande[s]}")
                continue
            if nv == 2:
                fonte = livres_u8
            elif nv == 1:
                ok = [i for i in livres if i < LIMITE_PEQUENA and i not in PEQUENA_SIMBOLOS]
                fonte = [ok[0]] if ok else livres_u8
                if ok:
                    livres.remove(ok[0])
            else:
                fonte = livres or livres_u8
            if not fonte:
                raise Erro(f"faltam índices{' u8' if nv == 2 else ''} para o par {s!r} ({len(self.grande)} pares)")
            self.grande[s] = fonte.pop(0)
            if nv == 1 and not self._espelha(s, self.grande[s]):
                raise Erro(f"faltam índices da fonte pequena para o par {s!r}")
        self.pequena = {s: i for s, i in self.grande.items() if self._espelha(s, i)}
        return len(self.grande) - 1, len(self.pequena)

    @staticmethod
    def _espelha(s, i):
        """O índice i da fonte pequena recebe a miniatura do par s? (não: marcadores, glifos copiados, FIXOS)"""
        return 0 < i < LIMITE_PEQUENA and not s.startswith("#") and i not in FIXOS and i not in PEQUENA_SIMBOLOS

    def codigos(self, cels):
        return [c if isinstance(c, int) else self.grande[c[1]] for c in cels]

    def paginas(self, originais):
        """{(x, 384): pixels} das páginas com os glifos novos, a partir das páginas originais {x: pixels}."""
        pags = {x: bytearray(originais[x]) for x in PAGINAS_G + PAGINAS_P}

        def por(x, gx, gy, pix):
            buf = pags[x]
            for r, row in enumerate(pix):
                for c, v in enumerate(row):
                    q = (gy + r) * 64 + (gx + c) // 2
                    if (gx + c) & 1:
                        buf[q] = (buf[q] & 0x0F) | (v << 4)
                    else:
                        buf[q] = (buf[q] & 0xF0) | v

        def original(n):
            buf, k = originais[PAGINAS_G[n // 81]], n % 81
            gx, gy = (k % 9) * 14, (k // 9) * 14
            return [[(buf[(gy + r) * 64 + (gx + c) // 2] >> (4 * ((gx + c) & 1))) & 15 for c in range(14)]
                    for r in range(14)]

        for s, i in self.grande.items():
            if i == 0:
                continue
            k = i % 81
            if s.startswith("#vazio"):
                pix = [[0] * 14 for _ in range(14)]
            elif s.startswith("#"):
                pix = original(int(s[1:]))
            else:
                pix = fonte_latina.celula_grande(s)
            por(PAGINAS_G[i // 81], (k % 9) * 14, (k // 9) * 14, pix)
        for s, i in self.pequena.items():     # miniatura do mesmo par na fonte pequena (textos u8 e rótulos)
            k = i % 144
            por(PAGINAS_P[i // 144], (k % 12) * 10, (k // 12) * 10, fonte_latina.celula_pequena_par(s))
        return {(x, 384): bytes(v) for x, v in pags.items()}


# descrição das técnicas (YUUGI D_8006B2A4[i] + 0x18, u16[32]): func_800A7754 desenha as 32 células e pula de linha
# na célula D_800B2DF4[i] (tabela u8 no ETC.BIN, offset 0x1B5F4). No japonês a 1ª linha tem até 19 células.
DESC_TABELA = ("etc", 0x1B5F4)
DESC_BASE, DESC_PASSO, DESC_LARGURA = 0x8006B2BC, 0x58, 19


def preparar(r, texto):
    """Linha da planilha + texto traduzido -> (células antes de alocar os índices, extra).
    extra = {"quebra": (arquivo, offset, valor)} quando é preciso gravar outro byte junto (descrição de técnica)."""
    global _LARGA_OK
    _LARGA_OK = so_maiusculas(texto)
    pequena = ("fonte=pequena" in r.get("desenho", "") or (r["arquivo"], r["endereco"]) in PEQUENA_END) \
        and (r["arquivo"], r["endereco"]) not in GRANDE_END
    itens = tokens(texto, pequena)
    if r["tipo"] == "tecnica_desc":
        q = quebrar(itens, DESC_LARGURA, 9)
        partes = [[]]
        for it in q:
            if isinstance(it, tuple) and it[1] in ([0xFFF0], [0xFFEB]):
                partes.append([])
            else:
                partes[-1].append(it)
        if len(partes) > 2:
            raise Erro("descrição de técnica com mais de 2 linhas de 19 células")
        cels = [celulas(p) for p in partes]
        k = len(cels[0])
        tudo = cels[0] + (cels[1] if len(cels) > 1 else [])
        idx = (int(r["endereco"], 16) - DESC_BASE) // DESC_PASSO
        return tudo, {"quebra": (DESC_TABELA[0], DESC_TABELA[1] + idx, k)}
    jan = _janela(r)
    if jan and not pequena:
        itens = quebrar(itens, *jan, pagina=na_janela(r))
    # <FFEF> gasta uma unidade: só onde o texto pode crescer (realocado ou CHSRF regravado)
    import realocar
    livre = realocar.movel(r) or r["arquivo"].startswith("chsrf")
    return celulas(itens, pequena, palavra=not pequena and na_janela(r) and livre), None


def variantes_u8(texto, cap):
    """Formas de dividir um texto u8 (sem códigos) em células: em cada espaço entre palavras, o espaço vai dentro
    de um par ou a palavra seguinte começa numa célula nova (com uma célula de espaço se preciso)."""
    global _LARGA_OK
    _LARGA_OK = so_maiusculas(texto)
    itens = tokens(texto)
    if len(itens) != 1 or not isinstance(itens[0], str):
        return [celulas(itens)]
    out = []
    # com um espaço na frente (meia célula) os pares mudam de alinhamento: só se couber no campo. Texto que já
    # começa com espaço (tipos do monstro, afastados do ícone) fica como está.
    for frente in (("",) if itens[0].startswith(" ") else ("", " ")):
        _variantes_palavras(frente + itens[0], out)
    cabem = [c for c in out if len(c) <= cap]
    # célula vazia inteira entre palavras ("Bone  Turtle") = espaço de duas letras: só se não houver outra forma
    # (o recuo de meia célula no começo pesa menos)
    sem_buraco = [c for c in cabem if ("g", "  ") not in c]
    return sem_buraco or cabem or [min(out, key=len)]


def _variantes_palavras(texto, out):
    import itertools
    ws = texto.split(" ")
    if texto.startswith(" "):
        ws = [" " + ws[1]] + ws[2:]
    for mask in itertools.product([0, 1], repeat=min(len(ws) - 1, 6)):
        mask = list(mask) + [0] * (len(ws) - 1 - len(mask))
        cels, cur = [], ws[0]
        for m, w in zip(mask, ws[1:]):
            if m == 0:
                cur += " " + w
            else:
                cels += celulas([cur])
                if len(cur) % 2 == 0:
                    cels.append(("g", "  "))
                cur = w
        cels += celulas([cur])
        if cels not in out:
            out.append(cels)


def comuns_u16(listas):
    """Pares que os textos u16 (listas de células) provavelmente vão usar: os fixos e os das palavras dos pedaços
    ("L", texto) começando numa célula (como na janela de mensagens)."""
    out = set()
    for cel in listas:
        for c in cel:
            if isinstance(c, tuple) and c[0] in "gq":
                out.add(("g", c[1]))
            elif isinstance(c, tuple) and c[0] == "L":
                for w in c[1].split(" "):
                    out.update(_pares(w) if w else [])
    return out


def escolher_u8(cands, comuns=frozenset()):
    """cands: lista de listas de variantes. Escolhe uma variante de cada para usar o mínimo de pares diferentes.
    Um par novo que os textos u16 também usam (comuns) custa menos: ocupa um índice u8, mas não aumenta a fonte.
    Se com esse desconto os pares não couberem nos índices u8, escolhe de novo sem ele (só o número de pares conta)."""
    esc = _escolher_u8(cands, comuns)
    if comuns and len({c[1] for e in esc for c in e if isinstance(c, tuple)} - set(FIXOS.values())) > len(POOL_U8):
        esc = _escolher_u8(cands, frozenset())
    return esc


def _escolher_u8(cands, comuns):
    from collections import Counter
    esc = [min(v, key=len) for v in cands]
    cnt = Counter(p for c in esc for p in set(c))
    for _ in range(10):
        mud = 0
        for i, v in enumerate(cands):
            for p in set(esc[i]):
                cnt[p] -= 1
            melhor = min(v, key=lambda c: (sum(0.3 if p in comuns else 1 for p in set(c) if cnt[p] <= 0), len(c)))
            mud += melhor != esc[i]
            esc[i] = melhor
            for p in set(melhor):
                cnt[p] += 1
        if not mud:
            break
    return esc


def _segmentar(t, custo):
    """Divide o texto t (janela de mensagens) em pares e meios espaços com o menor custo.
    custo(par) = custo de usar o par; <FFEF> custa quase nada (só memória)."""
    n = len(t)
    INF = float("inf")
    dp = [INF] * (n + 1)
    ch = [None] * (n + 1)
    dp[n] = 0
    for i in range(n - 1, -1, -1):
        if t[i] == " " and dp[i + 1] + 0.01 < dp[i]:
            dp[i], ch[i] = dp[i + 1] + 0.01, ("e",)
        if i + 1 < n:
            c = dp[i + 2] + custo(t[i:i + 2])
            if c < dp[i]:
                dp[i], ch[i] = c, ("p", t[i:i + 2])
        else:
            c = custo(t[i] + " ")
            if c < dp[i]:
                dp[i], ch[i] = c, ("p", t[i] + " ")
    out, i = [], 0
    while i < n:
        if ch[i][0] == "e":
            out.append(MEIO_ESPACO)
            i += 1
        else:
            out.append(("g", ch[i][1]))
            i += 2 if i + 1 < n else 1
    return out


def resolver(listas, voltas=4):
    """Troca os pedaços ("L", texto) das listas de células pela divisão que usa menos pares diferentes no total
    (contando os pares já fixos das outras listas). Altera as listas no lugar."""
    from collections import Counter
    fixos = Counter(("g", c[1]) for cel in listas for c in cel if isinstance(c, tuple) and c[0] in "gq")
    pedacos = [(li, k, c[1]) for li, cel in enumerate(listas) for k, c in enumerate(cel)
               if isinstance(c, tuple) and c[0] == "L"]
    escolha = {}
    uso = Counter()
    for _ in range(voltas):
        mud = 0
        for li, k, t in pedacos:
            antes = escolha.get((li, k))
            if antes:
                for c in set(x for x in antes if isinstance(x, tuple)):
                    uso[c] -= 1

            def custo(par):
                g = ("g", par)
                if par == "  ":
                    return 0.02          # célula vazia inteira: prefere o meio espaço <FFEF> (0.01)
                if fixos[g] or uso[g] > 0:
                    return 0
                return 1
            seg = _largas(t, lambda x: _segmentar(x, custo))
            for c in set(x for x in seg if isinstance(x, tuple)):
                uso[c] += 1
            mud += seg != antes
            escolha[(li, k)] = seg
        if not mud:
            break
    for li in sorted({li for li, _, _ in pedacos}, reverse=True):
        cel = listas[li]
        novo = []
        for k, c in enumerate(cel):
            if isinstance(c, tuple) and c[0] == "L":
                novo += escolha[(li, k)]
            else:
                novo.append(c)
        listas[li][:] = novo


def patch_codigo(fnt, dados, problemas):
    """Troca o número das instruções de CODIGO_FIXO pelo índice do par, grava DADO_FIXO e CODIGO_TROCA."""
    import struct
    for arq, off, n, par in CODIGO_FIXO:
        w = struct.unpack_from("<I", dados[arq], off)[0]
        if w != 0x24020000 | n:
            problemas.append(f"{arq}:{off:X}: esperava addiu $v0, $zero, {n:#x}, achei {w:08X}")
            continue
        struct.pack_into("<I", dados[arq], off, 0x24020000 | (fnt.grande[par] if par else 0))
    for arq, off, n, par in DADO_FIXO:
        v = struct.unpack_from("<H", dados[arq], off)[0]
        if v != n:
            problemas.append(f"{arq}:{off:X}: esperava {n:#x}, achei {v:#x}")
            continue
        struct.pack_into("<H", dados[arq], off, fnt.grande[par] if par else 0)
    for arq, off, velha, nova, motivo in CODIGO_TROCA:
        w = struct.unpack_from("<I", dados[arq], off)[0]
        if w != velha:
            problemas.append(f"{arq}:{off:X} ({motivo}): esperava {velha:08X}, achei {w:08X}")
            continue
        struct.pack_into("<I", dados[arq], off, nova)


MEM = {"yuugi": 0x8000F800, "raise": 0x80097800, "chess": 0x80097800, "etc": 0x80097800}


def tamanhos(prontos, dados, base, problemas):
    """Grava as tabelas de TAMANHOS (células usadas em cada item) e reempacota os nomes de campo do ETC."""
    import struct
    por = {(r["arquivo"], r["endereco"]): c for r, c in prontos}
    for (arq, end), (tab, fmt, passo, n) in TAMANHOS.items():
        if (arq, end) not in por:
            continue
        c = por[(arq, end)]
        tam = []
        for k in range(n):
            item = c[k * passo:(k + 1) * passo]
            tam.append(max([i + 1 for i, v in enumerate(item) if v], default=0))
        struct.pack_into("<%d%s" % (n, fmt[1]), dados[arq], tab - base[arq], *tam)
    cfg, buf, b = CAMPOS_ETC, dados["etc"], base["etc"]
    ptr = list(struct.unpack_from("<%dI" % cfg["n"], buf, cfg["ptr"] - b))
    if not all(f"{p:08X}" in {e for a, e in por if a == "etc"} for p in ptr):
        return [], set()
    tam = struct.unpack_from("<%di" % cfg["n"], buf, cfg["tam"] - b)
    xs = struct.unpack_from("<%dh" % cfg["n"], buf, cfg["x"] - b)
    ini, fim = cfg["area"]
    pos, novos, nt, nx = ini, [], [], []
    for p, t, x in zip(ptr, tam, xs):
        c = [v for v in por[("etc", f"{p:08X}")] if v != 0xFFEE]
        while c and c[-1] == 0:
            c.pop()
        novos.append(pos)
        nt.append(len(c))
        nx.append(x + 5 * t - 7 * len(c))
        buf[pos - b:pos - b + 2 * len(c)] = struct.pack("<%dH" % len(c), *c)
        pos += 2 * len(c)
    if pos > fim:
        problemas.append(f"nomes de campo: {(pos - ini) // 2} unidades, cabem {(fim - ini) // 2}")
        return [], set()
    buf[pos - b:fim - b] = bytes(fim - pos)
    struct.pack_into("<%dI" % cfg["n"], buf, cfg["ptr"] - b, *novos)
    struct.pack_into("<%di" % cfg["n"], buf, cfg["tam"] - b, *nt)
    struct.pack_into("<%dh" % cfg["n"], buf, cfg["x"] - b, *nx)
    return [f"{p:08X}" for p in ptr], {f"{p:08X}" for p in ptr}


# título do save no cartão de memória (cabeçalho "SC" em YUUGI 0x8006985C, Shift-JIS, 64 bytes, copiado inteiro
# pelo código). O menu do console só mostra caracteres de largura cheia.
TITULO_SAVE = {"en": "ＹＵ－ＧＩ－ＯＨ！　ＭＯＮＳＴＥＲ　ＣＡＰＳＵＬＥ　Ｂ＆Ｂ",
               "pt": "ＹＵ－ＧＩ－ＯＨ！　ＭＯＮＳＴＥＲ　ＣＡＰＳＵＬＥ　Ｂ＆Ｂ"}
TITULO_SAVE_OFF = 0x5A060


def titulo_save(dados, idioma, problemas):
    t = TITULO_SAVE.get(idioma)
    if t is None:
        return
    buf = dados["yuugi"]
    if bytes(buf[TITULO_SAVE_OFF - 4:TITULO_SAVE_OFF - 2]) != b"SC":
        problemas.append("título do save: cabeçalho SC não achado")
        return
    b = t.encode("cp932")
    if len(b) > 64:
        problemas.append(f"título do save: {len(b)} bytes, cabem 64")
        return
    b += "　".encode("cp932") * ((64 - len(b)) // 2)
    buf[TITULO_SAVE_OFF:TITULO_SAVE_OFF + 64] = b.ljust(64, bytes(1))
