"""Tabela índice de glifo -> caractere da fonte do jogo (FIRST.CVT, carregada no boot) e códigos de controle.

0 espaço; 1..81 hiragana (sem ゐゑ); 82..165 katakana (sem ヰヱ); 166 ー; 167 〜; 168..193 A-Z; 194..203 0-9;
204..242 símbolos; 243.. kanji (ver kanji_first.tsv). Glifo sem transcrição sai como {índice}.
"""
import pathlib

HIRA = [chr(c) for c in range(ord("ぁ"), ord("ん") + 1) if chr(c) not in "ゐゑ"]
KATA = [chr(c) for c in range(ord("ァ"), ord("ヶ") + 1) if chr(c) not in "ヰヱ"]
SYM = list("()[]「」、。，．・‥：；？！‼☆♡♠♣♣○△□×●▲■♪％→←↑↓◎＆＋－")
TABLE = [" "] + HIRA + KATA + ["ー", "〜"] + [chr(c) for c in range(65, 91)] + [str(d) for d in range(10)] + SYM
assert TABLE[81] == "ん" and TABLE[194] == "0" and len(TABLE) == 243, len(TABLE)
MAX_GLYPH = 971  # 12 páginas de 81 glifos (fonte grande)

# código -> (marca, quantidade de parâmetros u16 que vêm em seguida)
CTRL = {0xFFEE: ("<FIM>", 0), 0xFFF0: ("<N>", 0), 0xFFEB: ("<P>", 0), 0xFFFF: ("", 0),
        0xFFE0: ("<VOZ:{}>", 1), 0xFFE1: ("<E1>", 0), 0xFFF1: ("<F1:{}>", 1), 0xFFED: ("<ED>", 0)}

KANJI = {}
_k = pathlib.Path(__file__).with_name("kanji_first.tsv")
if _k.exists():
    for line in _k.read_text(encoding="utf-8").splitlines():
        if line and not line.startswith("#"):
            idx, ch = line.split("\t")[:2]
            if ch:
                KANJI[int(idx)] = ch


def char(c):
    if c < len(TABLE):
        return TABLE[c]
    return KANJI.get(c, "{%d}" % c)


def decode(codes):
    out = []
    i = 0
    while i < len(codes):
        c = codes[i]
        if c in CTRL:
            mark, npar = CTRL[c]
            pars = codes[i + 1:i + 1 + npar]
            out.append(mark.format(*["%X" % p for p in pars]) if npar else mark)
            i += 1 + npar
            continue
        out.append("<%04X>" % c if c >= 0xFF00 else char(c))
        i += 1
    return "".join(out)
