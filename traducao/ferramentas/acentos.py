"""Tira de um <idioma>.tsv os acentos que o idioma não vai usar (para economizar pares da fonte).

Uso: python3 traducao/ferramentas/acentos.py entrada.tsv saida.tsv "ãçéêõÃÇÉÊ" [palavras,que,ficam,inteiras]

Cada letra acentuada fora da lista vira a letra sem acento (á -> a, Ó -> O). Palavras da 4ª coluna ficam como estão
(no português: está, Está, já, Já). Códigos <...> e {n} não são tocados. Escrever a tradução com todos os acentos e
passar por aqui deixa a escolha de acentos reversível: se a fonte tiver vaga, basta pôr o acento na lista.
"""
import re
import sys
import unicodedata

src, dst = sys.argv[1], sys.argv[2]
manter = sys.argv[3] if len(sys.argv) > 3 else ""
inteiras = set(sys.argv[4].split(",")) if len(sys.argv) > 4 and sys.argv[4] else set()


def letra(ch):
    if ord(ch) > 127 and ch not in manter and unicodedata.category(ch) in ("Ll", "Lu"):
        base = unicodedata.normalize("NFD", ch)[0]
        return base if base.isascii() else ch
    return ch


def texto(s):
    out = []
    for p in re.split(r"(<[^>]*>|\{[^}]*\})", s):
        if p.startswith("<") or p.startswith("{"):
            out.append(p)
            continue
        out.append(re.sub(r"[^\W\d_]+", lambda m: m.group() if m.group() in inteiras else
                          "".join(letra(c) for c in m.group()), p))
    return "".join(out)


linhas = open(src, encoding="utf-8").read().split("\n")
saida = [linhas[0]]
for ln in linhas[1:]:
    if ln:
        c = ln.split("\t")
        c[1] = texto(c[1])
        saida.append("\t".join(c))
open(dst, "w", encoding="utf-8", newline="\n").write("\n".join(saida) + "\n")
