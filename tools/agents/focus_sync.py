#!/usr/bin/env python3
"""Depois do POST /api/fork/check: confere o banco do decomp.anything contra o report.json da cópia
dos agentes e atualiza os nomes do foco (cfg "focus") que mudaram com a divisão de arquivos.

Só lê o banco. Imprime um aviso por divergência e, se a lista do foco precisa mudar, grava o corpo
do POST /api/focus em --out (o app_check.sh envia com o cookie do app).
Uso: focus_sync.py [--db DB] [--slug capsule-ps1] [--out /tmp/focus_post.json]
"""
import argparse
import json
import sqlite3
import sys

ap = argparse.ArgumentParser()
ap.add_argument("--db", default="/home/decomp/Decomp/.decomp/decomp.db")
ap.add_argument("--slug", default="capsule-ps1")
ap.add_argument("--out", default="/tmp/focus_post.json")
a = ap.parse_args()

db = sqlite3.connect(f"file:{a.db}?mode=ro", uri=True)
db.row_factory = sqlite3.Row
proj = db.execute("SELECT * FROM projects WHERE slug=?", (a.slug,)).fetchone()
if proj is None:
    sys.exit(f"projeto {a.slug} não está no banco")
pid, cfg = proj["id"], json.loads(proj["config"] or "{}")
rows = list(db.execute("SELECT name, unit, status, meta FROM functions WHERE project_id=?", (pid,)))


def sym(r):
    return json.loads(r["meta"] or "{}").get("symbol") or r["name"].split("@")[0]


# 1. banco x report: toda função do report com 100% tem de estar matched, e nenhuma abaixo disso
try:
    rep = json.load(open(proj["root"] + "/build/objdiff/report.json"))
except OSError as e:
    sys.exit(f"sem report.json: {e}")
fz = {(u["name"], f["name"]): f.get("fuzzy_match_percent") or 0
      for u in rep["units"] for f in (u.get("functions") or [])}
bad = []
for r in rows:
    k = (r["unit"], sym(r))
    if k not in fz:
        continue
    if fz[k] >= 100 and r["status"] != "matched":
        bad.append(f"{r['name']}: report 100%, banco {r['status']}")
    elif fz[k] < 100 and r["status"] == "matched":
        bad.append(f"{r['name']}: banco matched, report {fz[k]:.1f}%")
print(f"banco x report: {len(bad)} divergências")
for b in bad[:30]:
    print("  AVISO", b)

# 2. foco: nomes que sumiram do banco (função mudou de arquivo/nome) viram o nome atual
focus = cfg.get("focus") or {}
names = focus.get("functions") or []
if names:
    by_name = {r["name"]: r for r in rows}
    by_sym = {}
    for r in rows:
        by_sym.setdefault(sym(r), []).append(r)
    new, changed = [], []
    for n in names:
        if n in by_name:
            new.append(n)
            continue
        s, _, unit = n.partition("@")
        unit = unit.split("#")[0]
        cands = by_sym.get(s, [])
        tgt = unit.split("/")[0] if unit else None
        pick = ([r for r in cands if r["unit"] == unit] or [r for r in cands if tgt and r["unit"].startswith(tgt + "/")]
                or (cands if len(cands) == 1 else []))
        if pick:
            new.append(pick[0]["name"])
            changed.append(f"{n} -> {pick[0]['name']}")
        else:
            changed.append(f"{n} -> (removido: não existe mais)")
    new = list(dict.fromkeys(new))
    ok = [by_name[n] for n in new if by_name[n]["status"] not in ("asm", "library", "nosource", "unmatchable")]
    print(f"foco '{focus.get('name')}': {sum(r['status'] == 'matched' for r in ok)}/{len(ok)} casadas")
    if changed:
        for c in changed:
            print("  foco:", c)
        json.dump({"slug": a.slug, "name": focus.get("name") or "Focus", "functions": new}, open(a.out, "w"))
        print(f"POST /api/focus pendente em {a.out}")
