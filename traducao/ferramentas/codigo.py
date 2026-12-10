"""Liga os textos ao código: quem referencia cada símbolo de dados e com que tamanho ele é desenhado.

- C (src/<overlay>/*.c): toda menção a D_XXXXXXXX fora de declarações extern; nas chamadas
  func_8001F1A8(x, y, cor, grande, semitransp, texto, u16, n, ot) guarda n, u16 e o tamanho da fonte.
- assembly ainda não convertido (asm/<overlay>/nonmatchings/**/func_*.s): %hi/%lo(D_...) -> nome da função.
- dados (asm/<overlay>/data/*.s): `.word D_...` -> tabela de ponteiros que aponta para o texto.
"""
import collections
import pathlib
import re

SYM = re.compile(r"\bD_([0-9A-F]{8})\b")
FUNC_C = re.compile(r"^[A-Za-z_][\w \*]*?\b(func_[0-9A-F]{8})\s*\([^;{]*\)\s*\{", re.M)


OVERLAY_BASE = 0x80097800  # ETC/RAISE/CHESS carregam aqui; abaixo disso é o YUUGI.EXE, visível de todos


def key(ovl, hexaddr):
    """Chave do símbolo: os do YUUGI.EXE (endereço abaixo dos overlays) são os mesmos para qualquer overlay."""
    if ovl != "slpm" and int(hexaddr, 16) < OVERLAY_BASE:
        ovl = "yuugi"
    return f"{ovl}:D_{hexaddr}"


def split_args(s):
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def draw_calls(text):
    """[(posição, [args])] das chamadas func_8001F1A8 no texto C."""
    out = []
    for m in re.finditer(r"func_8001F1A8\(", text):
        i, depth = m.end(), 1
        while i < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[i], 0)
            i += 1
        out.append((m.start(), split_args(text[m.end():i - 1])))
    return out


class Usos:
    def __init__(self, root):
        self.refs = collections.defaultdict(set)      # "ovl:D_X" -> {"func_..."/"tabela D_..."}
        self.draw = collections.defaultdict(list)     # "ovl:D_X" -> [(n, u16, fonte, função)]
        for ovl_dir in sorted((root / "src").iterdir()):
            if not ovl_dir.is_dir():
                continue
            ovl = ovl_dir.name
            for f in sorted(ovl_dir.glob("*.c")):
                text = f.read_text(errors="replace")
                funcs = [(m.start(), m.group(1)) for m in FUNC_C.finditer(text)]

                def owner(pos):
                    name = f.stem
                    for p, n in funcs:
                        if p <= pos:
                            name = n
                    return name

                for line_m in re.finditer(r"^.*$", text, re.M):
                    line = line_m.group(0)
                    if "extern" in line:
                        continue
                    for m in SYM.finditer(line):
                        self.refs[key(ovl, m.group(1))].add(owner(line_m.start()))
                for pos, args in draw_calls(text):
                    if len(args) != 9:
                        continue
                    for m in SYM.finditer(args[5]):
                        fonte = {"1": "grande", "0": "pequena"}.get(args[3], args[3])
                        self.draw[key(ovl, m.group(1))].append((args[7], args[6], fonte, owner(pos)))
            for f in sorted((root / "asm" / ovl / "nonmatchings").rglob("*.s")):
                for m in SYM.finditer(f.read_text(errors="replace")):
                    self.refs[key(ovl, m.group(1))].add(f.stem)
            for f in sorted((root / "asm" / ovl / "data").glob("*.s")):
                cur = None
                for line in f.read_text(errors="replace").splitlines():
                    s = line.strip()
                    if s.startswith("dlabel "):
                        cur = s.split()[1]
                    elif ".word D_" in s and cur:
                        for m in SYM.finditer(s.split(".word", 1)[1]):
                            self.refs[key(ovl, m.group(1))].add(f"tabela {cur}")

    def of(self, ovl, simbolo):
        base = simbolo.split("+")[0]
        if not base.startswith("D_"):
            return [], []
        k = key(ovl, base[2:])
        return sorted(self.refs.get(k, ())), self.draw.get(k, [])
