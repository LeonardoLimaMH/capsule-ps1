"""Tabela índice de glifo <-> caractere da fonte do jogo (FIRST.CVT, carregada no boot) e códigos de controle.

0 espaço; 1..81 hiragana (sem ゐゑ); 82..165 katakana (sem ヰヱ); 166 ー; 167 〜; 168..193 A-Z; 194..203 0-9;
204..242 símbolos; 243.. kanji (ver kanji_first.tsv).

Notação do texto (decode/encode são inversos exatos):
  <FIM> 0xFFEE   <N> 0xFFF0 (nova linha)   <P> 0xFFEB (página)   <VOZ:hex> 0xFFE0 n   <F1:hex> 0xFFF1 n
  <E1> 0xFFE1    <ED> 0xFFED    <FFFF> 0xFFFF (pular)    <XXXX> outro código 0xFFxx
  {n}  glifo n escrito pelo número (sem transcrição, ou cópia não preferida de um caractere repetido)
"""
import pathlib
import re

HIRA = [chr(c) for c in range(ord("ぁ"), ord("ん") + 1) if chr(c) not in "ゐゑ"]
KATA = [chr(c) for c in range(ord("ァ"), ord("ヶ") + 1) if chr(c) not in "ヰヱ"]
SYM = list("()[]「」、。，．・‥：；？！‼☆♡♠♧♣○△□×●▲■♪％→←↑↓◎＆＋－")
TABLE = [" "] + HIRA + KATA + ["ー", "〜"] + [chr(c) for c in range(65, 91)] + [str(d) for d in range(10)] + SYM
assert TABLE[81] == "ん" and TABLE[194] == "0" and len(TABLE) == 243, len(TABLE)
MAX_GLYPH = 971  # 12 páginas de 81 glifos (fonte grande)
CREDITOS = range(810, 972)  # páginas 10-11: só existem na VRAM durante os créditos (END*.CVT)

# código -> (marca, quantidade de parâmetros u16 que vêm em seguida)
# Os códigos com parâmetro seguem a tabela de saltos da janela de mensagens (func_8001E4A4, jtbl_800102BC):
# E2 = x da linha, E3 = y, E4 = cor, F1/F3 = expressão do rosto, F2 = desloca y; <FFEF> = meio espaço (+7 px).
CTRL = {0xFFEE: ("<FIM>", 0), 0xFFF0: ("<N>", 0), 0xFFEB: ("<P>", 0), 0xFFFF: ("<FFFF>", 0),
        0xFFE0: ("<VOZ:{}>", 1), 0xFFE1: ("<E1>", 0), 0xFFF1: ("<F1:{}>", 1), 0xFFED: ("<ED>", 0),
        0xFFE2: ("<E2:{}>", 1), 0xFFE3: ("<E3:{}>", 1), 0xFFE4: ("<E4:{}>", 1),
        0xFFF2: ("<F2:{}>", 1), 0xFFF3: ("<F3:{}>", 1)}

KANJI = {}
_k = pathlib.Path(__file__).with_name("kanji_first.tsv")
if _k.exists():
    for line in _k.read_text(encoding="utf-8").splitlines():
        if line and not line.startswith("#"):
            idx, ch = line.split("\t")[:2]
            if ch:
                KANJI[int(idx)] = ch

# caractere -> glifo usado ao codificar. Quando o mesmo caractere existe em dois glifos, vale o mais usado
# no jogo (e nunca um glifo dos créditos); o outro aparece no texto como {n}.
PREFERIDO = {"変": 620, "間": 612, "手": 541, "良": 608, "☆": 221, "針": 809}


def char_raw(c):
    if c < len(TABLE):
        return TABLE[c]
    return KANJI.get(c)


REVERSO = {}
for _i in range(MAX_GLYPH + 1):
    _c = char_raw(_i)
    if _c and _c not in REVERSO and _i not in CREDITOS:
        REVERSO[_c] = _i
for _i in CREDITOS:
    _c = char_raw(_i)
    if _c and _c not in REVERSO:
        REVERSO[_c] = _i
REVERSO.update(PREFERIDO)


def char(c):
    ch = char_raw(c)
    return ch if ch is not None and REVERSO.get(ch) == c else "{%d}" % c


def decode(codes):
    out = []
    i = 0
    while i < len(codes):
        c = codes[i]
        if c in CTRL:
            mark, npar = CTRL[c]
            pars = codes[i + 1:i + 1 + npar]
            if len(pars) < npar:  # parâmetro cortado no fim do trecho
                out.append("<%04X>" % c)
                i += 1
                continue
            out.append(mark.format(*["%X" % p for p in pars]) if npar else mark)
            i += 1 + npar
            continue
        out.append("<%04X>" % c if c >= 0xFF00 else char(c))
        i += 1
    return "".join(out)


_TAG = re.compile(r"<(FIM|N|P|E1|ED|FFFF|VOZ:[0-9A-F]+|[EF][0-9A-F]:[0-9A-F]+|FF[0-9A-F]{2})>|\{(\d+)\}")
_NAMES = {"FIM": 0xFFEE, "N": 0xFFF0, "P": 0xFFEB, "E1": 0xFFE1, "ED": 0xFFED, "FFFF": 0xFFFF}


class ErroTexto(ValueError):
    pass


def encode(text):
    """Texto na notação acima -> lista de códigos u16. Erro se algum caractere não existe na fonte."""
    out, i = [], 0
    while i < len(text):
        m = _TAG.match(text, i)
        if m:
            if m.group(2):
                out.append(int(m.group(2)))
            else:
                t = m.group(1)
                if t in _NAMES:
                    out.append(_NAMES[t])
                elif t.startswith("VOZ:"):
                    out += [0xFFE0, int(t[4:], 16)]
                elif t[2:3] == ":":
                    out += [0xFF00 | int(t[:2], 16), int(t[3:], 16)]
                else:
                    out.append(int(t, 16))
            i = m.end()
            continue
        ch = text[i]
        if ch not in REVERSO:
            raise ErroTexto(f"caractere sem glifo na fonte: {ch!r} (posição {i})")
        out.append(REVERSO[ch])
        i += 1
    return out
