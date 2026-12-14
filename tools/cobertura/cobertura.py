"""Cobertura de execução: log de instruções do DuckStation (ferramenta MCP `trace`) -> instruções por função.

O DuckStation (fork com servidor MCP) grava em cpu_log.txt uma linha por instrução executada ("80042984: ...").
Este script conta as instruções e atribui cada uma à função que a contém, pelos endereços dos .map do build.
CHESS, RAISE e ETC ocupam o mesmo endereço (0x80097800), e o SLPM é sobrescrito por eles: para saber qual estava
carregado, compara os 16 primeiros bytes da função com um dump da RAM tirado logo depois do log.

Saída: JSON {nome_da_função: instruções}, acumulado entre execuções; é o formato que o `import_trace` do app aceita.

uso: python3 tools/cobertura/cobertura.py <cpu_log.txt> <ram.bin> <saida.json> [--repo .]
"""
import argparse
import bisect
import collections
import json
import os
import re

MODULOS = {"yuugi": (0x80010000, 0x800), "slpm": (0x80110000, 0x800),
           "chess": (0x80097800, 0), "raise": (0x80097800, 0), "etc": (0x80097800, 0)}
_SIM = re.compile(r"^\s+0x([0-9a-f]{8})\s+(func_\w+)\s*$")


def carregar_modulos(repo):
    mods = {}
    for m, (base, cab) in MODULOS.items():
        img = open(os.path.join(repo, "build", m + ".exe"), "rb").read()[cab:]
        fs = set()
        with open(os.path.join(repo, "build", m + ".map"), encoding="utf-8", errors="replace") as f:
            for ln in f:
                g = _SIM.match(ln)
                if g:
                    fs.add((int(g.group(1), 16), g.group(2)))
        fs = sorted(fs)
        mods[m] = dict(base=base, img=img, fim=base + len(img), inicios=[a for a, _ in fs], nomes=[n for _, n in fs])
    return mods


def contar_pcs(log):
    pcs = collections.Counter()
    with open(log, encoding="ascii", errors="replace") as f:
        for ln in f:
            if len(ln) > 9 and ln[8] == ":":
                pcs[ln[:8]] += 1
    return pcs


def processar(mods, log, ram, acumulado):
    """Soma em `acumulado` as instruções do log por função. Devolve (total, em_funções, funções_nesta_rajada)."""
    pcs = contar_pcs(log)
    por_func = collections.Counter()
    for pc, n in pcs.items():
        a = int(pc, 16)
        if not 0x80010000 <= a < 0x80200000:
            continue
        for d in mods.values():
            if d["base"] <= a < d["fim"]:
                i = bisect.bisect_right(d["inicios"], a) - 1
                if i < 0:
                    continue
                ini = d["inicios"][i]
                o, r = ini - d["base"], ini & 0x1FFFFF
                if d["img"][o:o + 16] == ram[r:r + 16]:
                    por_func[d["nomes"][i]] += n
                    break
    for k, v in por_func.items():
        acumulado[k] = acumulado.get(k, 0) + v
    return sum(pcs.values()), sum(por_func.values()), len(por_func)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("log")
    ap.add_argument("ram")
    ap.add_argument("saida")
    ap.add_argument("--repo", default=".")
    a = ap.parse_args()
    acc = json.load(open(a.saida)) if os.path.exists(a.saida) else {}
    tot, em, n = processar(carregar_modulos(a.repo), a.log, open(a.ram, "rb").read(), acc)
    json.dump(acc, open(a.saida, "w"), indent=0, sort_keys=True)
    print(f"instruções: {tot}, em funções: {em}, funções nesta rajada: {n}, total acumulado: {len(acc)}")


if __name__ == "__main__":
    main()
