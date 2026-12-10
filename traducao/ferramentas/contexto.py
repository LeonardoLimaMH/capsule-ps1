#!/usr/bin/env python3
"""Mostra trechos de texto em volta de glifos, para conferir a transcrição de kanji.
Uso: python3 contexto.py traducao/work/textos_jp.tsv [índices...]   (sem índices: os marcados com dúvida)"""
import csv
import collections
import pathlib
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import glifos  # noqa: E402

rows = list(csv.DictReader(open(sys.argv[1], encoding="utf-8"), delimiter="\t"))
tab = pathlib.Path(__file__).with_name("kanji_first.tsv").read_text(encoding="utf-8").splitlines()
doubt = [int(l.split("\t")[0]) for l in tab if l[:1].isdigit() and l.endswith("?")]
want = [int(x) for x in sys.argv[2:]] or doubt
ctx = collections.defaultdict(list)
for r in rows:
    if r["confianca"] != "alta":
        continue
    codes = [int(x, 16) for x in r["codigos"].split()]
    for j, c in enumerate(codes):
        if c in want:
            a = glifos.decode([x for x in codes[max(0, j - 8):j] if x < 0xFF00])
            b = glifos.decode([x for x in codes[j + 1:j + 9] if x < 0xFF00])
            ctx[c].append(f"{a}【{glifos.char(c)}】{b}  ({r['arquivo']})")
for c in want:
    print(c, glifos.char(c), len(ctx[c]), "usos")
    for s in list(dict.fromkeys(ctx[c]))[:5]:
        print("    ", s)
