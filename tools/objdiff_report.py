#!/usr/bin/env python3
"""Relatório de progresso no formato do objdiff, para o ByteMatch (bytematch.dev).

O ByteMatch não lê o README: ele importa o report.json do objdiff-cli. Este script
monta, para cada arquivo de src/ (uma unidade de tradução):

  alvo  build/objdiff/target/<alvo>/<arquivo>.o  o assembly original de TODAS as
        funções do arquivo (.cache/fullasm, gerado no make split), na ordem do arquivo
  base  build/objdiff/base/<alvo>/<arquivo>.o    o C do arquivo, compilado com o mesmo
        pipeline do build, mas com INCLUDE_ASM vazio (-DOBJDIFF_BASE): só as funções
        realmente em C entram, as que ainda são assembly ficam como não casadas

e gera objdiff.json, build/objdiff/report.json e build/objdiff/functional.json (o C
equivalente de equiv/ que ainda não é byte-exact: "Functional C" do ByteMatch, que
não conta como progresso). Diferenças só de relocação são ignoradas
(functionRelocDiffs=none): os endereços reais já são provados pelos 5 SHA-1 do build.

Uso:
  ./run.sh python3 tools/objdiff_report.py            gera tudo em build/objdiff/
  python tools/objdiff_report.py --upload             envia ao ByteMatch (no host; lê
                                                      SITE e BYTE_MATCH_TOKEN do .env)
  ./run.sh python3 tools/objdiff_report.py --objects  só os objetos e o objdiff.json, de forma
                                                      incremental: é o build que o objdiff e o
                                                      decomp.anything chamam (custom_make/custom_args)
O objdiff-cli fica em .cache/bin/objdiff-cli (release oficial do encounter/objdiff).
"""
import argparse
import io
import json
import pathlib
import re
import shutil
import subprocess
import sys
import urllib.parse
import urllib.request
import zipfile

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))

OUT = ROOT / "build" / "objdiff"
VERSION = "SLPM-86096"
TARGETS = {
    "yuugi": "YUUGI.EXE (jogo principal)",
    "slpm": "SLPM_860.96 (boot/loader)",
    "chess": "CHESS.BIN (batalha)",
    "raise": "RAISE.BIN (criação de monstros)",
    "etc": "ETC.BIN (menus)",
}
OBJDIFF = ROOT / ".cache" / "bin" / "objdiff-cli"
AS_FLAGS = "-EL -march=r3000 -mtune=r3000 -no-pad-sections -Iinclude"


def not_c(t):
    """Funções que nunca viram C: escritas em assembly no original (config/handwritten.<alvo>.txt: BIOS, syscall,
    break, GTE/COP0) e as do SDK PsyQ (config/symbols.<alvo>.psyq.txt). Ficam fora do objeto-alvo, e portanto
    do relatório (ByteMatch) e da fila do decomp.anything, que as marca pela seção not_c do .decomp.wtf.json."""
    import progress
    return progress.handwritten(t) | progress.psyq_names(t)


# definição no estilo K&R: `u16 f(a, b)` e os tipos dos parâmetros nas linhas seguintes, antes da `{`
KR_START = re.compile(r"^[A-Za-z_][\w \*]*?\b(\w+)\s*\([\w\s,]*\)[ \t]*\n(?:[^;{}()\n]+;[ \t]*\n)+\s*\{", re.M)


def tu_functions(text):
    """Funções do arquivo na ordem em que aparecem (INCLUDE_ASM, definições ANSI e K&R)."""
    import split_tu
    found = [(m.start(), m.group(2) or m.group(3)) for m in split_tu.FUNC_START.finditer(text)]
    found += [(m.start(), m.group(1)) for m in KR_START.finditer(text)]
    seen, out = set(), []
    for _, name in sorted(found):
        if name not in seen:
            seen.add(name)
            out.append(name)
    return out


INCREMENTAL = False


JTBL_REF = re.compile(r"%(?:hi|lo)\((jtbl_\w+)\)")
_JTBLS = {}


def jump_tables(t):
    """{jtbl_X: bloco "dlabel ... enddlabel"} das tabelas de salto que ainda estão no .rodata em assembly do alvo.
    Vão para o objeto-alvo junto com as funções que as usam: assim o conteúdo da tabela (para onde vai cada
    case) pode ser comparado com o do C, e não só as instruções."""
    if t not in _JTBLS:
        found = {}
        for f in sorted((ROOT / "asm" / t / "data").glob("*.rodata.s")):
            text = f.read_text(encoding="utf-8")
            for m in re.finditer(r"^dlabel (jtbl_\w+)\n.*?^enddlabel \1\n", text, re.M | re.S):
                found[m.group(1)] = m.group(0)
        _JTBLS[t] = found
    return _JTBLS[t]


def build_target(t, src, funcs):
    """Objeto com o assembly original das funções do arquivo, na ordem do arquivo."""
    folder = ROOT / ".cache" / "fullasm" / t / "nonmatchings" / src.stem
    done = OUT / "target" / t / f"{src.stem}.o"
    lines = ['.include "include/macro.inc"', ".set noat", ".set noreorder", ".text"]
    n = 0
    used, defined = [], set()
    for f in funcs:
        s = folder / f"{f}.s"
        if s.exists():
            lines.append(f'.include "{s.relative_to(ROOT).as_posix()}"')
            n += 1
            body = s.read_text(encoding="utf-8")
            for j in JTBL_REF.findall(body):  # %hi e %lo: o mesmo nome duas vezes
                if j not in used:
                    used.append(j)
            defined.update(re.findall(r"^\s*(?:dlabel|glabel|jlabel)\s+(jtbl_\w+)|^(jtbl_\w+):", body, re.M))
    if not n:
        return None
    defined = {d for pair in defined for d in pair if d}
    # só as que nenhum .s incluído já define (alguns trazem a própria tabela)
    tables = [jump_tables(t)[j] for j in used if j in jump_tables(t) and j not in defined]
    if tables:
        # numa seção própria, não alocável: o objdiff não a conta como dados (o relatório do ByteMatch fica como antes), e quem
        # confere as tabelas (o decomp.anything) lê o ELF direto
        lines += ['.section .jtbl, ""', ".align 2", *tables]
    asm = OUT / "target" / t / f"{src.stem}.s"
    # só reaproveita se a lista de funções do arquivo não mudou (um split de TU deixava o
    # objeto antigo com funções que foram para o arquivo novo, contadas duas vezes)
    if INCREMENTAL and done.exists() and asm.exists() and asm.read_text(encoding="utf-8") == "\n".join(lines) + "\n":
        return done
    asm.parent.mkdir(parents=True, exist_ok=True)
    asm.write_text("\n".join(lines) + "\n", encoding="utf-8")
    obj = asm.with_suffix(".o")
    subprocess.run(f"mips-linux-gnu-as {AS_FLAGS} -o {obj} {asm}", shell=True, check=True, cwd=ROOT)
    return obj


def sdk_flags(src):
    """As mesmas opções extras que o Makefile (sdkflags_for) dá ao arquivo: -O3 -funsigned-char
    (config/sdk_o3.txt) e -fno-rerun-cse-after-loop (config/nocse2.txt). Sem elas o objeto-base
    sai diferente do build e o relatório marca a função como não casada."""
    rel = src.relative_to(ROOT).as_posix()
    flags = ""
    for name, extra in (("sdk_o3.txt", " -O3 -funsigned-char"), ("nocse2.txt", " -fno-rerun-cse-after-loop")):
        f = ROOT / "config" / name
        if f.exists() and rel in f.read_text(encoding="utf-8").split():
            flags += extra
    return flags


def build_base(t, src, comp, g0, sp):
    """Objeto do C do arquivo, com INCLUDE_ASM vazio."""
    import match
    dst = OUT / "base" / t / f"{src.stem}.o"
    newest = max(src.stat().st_mtime, *(p.stat().st_mtime for p in (ROOT / "config").glob("*.txt")),
                 *(p.stat().st_mtime for p in (ROOT / "include").glob("*.h")))
    if INCREMENTAL and dst.exists() and dst.stat().st_mtime >= newest:
        return dst
    match.CPP_FLAGS = match.CPP_FLAGS.replace("-DOBJDIFF_BASE", "") + " -DOBJDIFF_BASE"
    obj = match.compile_c(src.relative_to(ROOT).as_posix(), comp, "-O2 -G8" + sdk_flags(src), g0, t, sp)
    dst = OUT / "base" / t / f"{src.stem}.o"
    dst.parent.mkdir(parents=True, exist_ok=True)
    shutil.copy(obj, dst)
    return dst


def functional(units_funcs):
    """C equivalente (equiv/) das funções ainda em assembly. Confiança 'medium' para as que
    divergiram no modo estrito do difftest (--abi --isolate) e não foram refeitas depois."""
    strict_div = set()
    for p in (ROOT / ".cache" / "tmp").glob("ba_dt*.tsv"):
        for l in p.read_text(encoding="utf-8", errors="replace").splitlines():
            c = l.split("\t")
            if len(c) >= 4 and c[-1].startswith("[DIVERGENTE]"):
                strict_div.add((c[0], c[1]))
    out = []
    for t, pending in units_funcs.items():
        for f in sorted(pending):
            if (ROOT / "equiv" / t / f"{f}.c").exists():
                out.append({"name": f, "confidence": "medium" if (t, f) in strict_div else "high"})
    return {"functions": out}


def generate(objects_only=False):
    import progress
    comp = {}
    for l in (ROOT / "config" / "compilers.txt").read_text(encoding="utf-8").splitlines():
        p = l.split("#")[0].split()
        if len(p) >= 2:
            comp[p[0]] = p[1]
    g0 = set((ROOT / "config" / "g0fill.txt").read_text(encoding="utf-8").split())
    sp = set((ROOT / "config" / "spfill.txt").read_text(encoding="utf-8").split())
    include = re.compile(r'^INCLUDE_ASM\("[^"]+",\s*(\w+)\);', re.M)

    if OUT.exists() and not objects_only:
        shutil.rmtree(OUT)
    units, pending_all = [], {}
    for t in TARGETS:
        lib = progress.psyq_names(t)
        skip = not_c(t)
        pending_all[t] = set()
        for src in sorted((ROOT / "src" / t).glob("*.c")):
            text = src.read_text(encoding="utf-8")
            funcs = tu_functions(text)
            pending = set(include.findall(text))
            pending_all[t] |= pending
            key = src.relative_to(ROOT).as_posix()
            # SDK PsyQ fora do escopo (decisão de 2026-11-04, como em ygofm-decomp/sotn-decomp):
            # biblioteca da Sony linkada como está, não entra no relatório nem no progresso
            if src.stem.startswith("sdk_") or sum(f in lib for f in funcs) * 2 > len(funcs):
                continue
            tobj = build_target(t, src, [f for f in funcs if f not in skip])
            if tobj is None:
                continue
            gcc = comp.get(key, "2.7.2-psx").split("+")[0]
            # todo arquivo tem objeto base, mesmo sem funções em C ainda: é onde o primeiro C de um
            # arquivo só em assembly vai ser compilado (o decomp.anything precisa dele para testar)
            bobj = build_base(t, src, gcc, key in g0, key in sp)
            unit = {
                "name": f"{t}/{src.stem}",
                "target_path": tobj.relative_to(ROOT).as_posix(),
                "metadata": {
                    "source_path": key,
                    "progress_categories": [t],
                    "complete": not pending,
                },
            }
            if bobj is not None:
                unit["base_path"] = bobj.relative_to(ROOT).as_posix()
            units.append(unit)
        print(f"{t}: {sum(u['name'].startswith(t + '/') for u in units)} unidades", flush=True)

    cats = [{"id": t, "name": label} for t, label in TARGETS.items()]
    cfg = {
        "$schema": "https://raw.githubusercontent.com/encounter/objdiff/main/config.schema.json",
        # o build que o objdiff (e o decomp.anything) chamam: só refaz os objetos que mudaram
        "custom_make": "./run.sh",
        "custom_args": ["python3", "tools/objdiff_report.py", "--objects"],
        "build_target": False,
        "build_base": False,
        "units": units,
        "progress_categories": cats,
    }
    (ROOT / "objdiff.json").write_text(json.dumps(cfg, indent=2, ensure_ascii=False) + "\n",
                                       encoding="utf-8", newline="\n")
    subprocess.run([str(OBJDIFF), "report", "generate", "-p", str(ROOT), "-o", str(OUT / "report.json"),
                    "-c", "functionRelocDiffs=none"], check=True, cwd=ROOT)
    (OUT / "functional.json").write_text(json.dumps(functional(pending_all), indent=1) + "\n",
                                         encoding="utf-8", newline="\n")
    rep = json.loads((OUT / "report.json").read_text(encoding="utf-8"))
    m = rep.get("measures", {})
    print(f"report.json: código casado {m.get('matched_code_percent', 0):.2f}% "
          f"({m.get('matched_functions', 0)} de {m.get('total_functions', 0)} funções)")


def env():
    vals = {}
    for l in (ROOT / ".env").read_text(encoding="utf-8").splitlines():
        if "=" in l and not l.lstrip().startswith("#"):
            k, v = l.split("=", 1)
            vals[k.strip()] = v.strip().strip('"').strip("'")
    return vals


def upload():
    e = env()
    site, token = e["SITE"], e["BYTE_MATCH_TOKEN"]
    owner, repo = re.search(r"github\.com[/:]([^/]+)/([^/.]+)", site).groups()
    commit = subprocess.run(["git", "rev-parse", "HEAD"], capture_output=True, text=True,
                            cwd=ROOT, check=True).stdout.strip()
    msg = subprocess.run(["git", "log", "-1", "--format=%s"], capture_output=True, text=True,
                         cwd=ROOT, check=True).stdout.strip()
    when = subprocess.run(["git", "log", "-1", "--format=%cI"], capture_output=True, text=True,
                          cwd=ROOT, check=True).stdout.strip()
    buf = io.BytesIO()
    with zipfile.ZipFile(buf, "w", zipfile.ZIP_DEFLATED) as z:
        z.write(OUT / "report.json", "report.json")
        z.write(OUT / "functional.json", "functional.json")
    q = urllib.parse.urlencode({"version": VERSION, "commit": commit, "commit_message": msg,
                                "commit_timestamp": when})
    req = urllib.request.Request(f"https://bytematch.dev/api/v1/projects/{owner}/{repo}/reports?{q}",
                                 data=buf.getvalue(), method="POST",
                                 headers={"Authorization": f"Bearer {token}",
                                          "Content-Type": "application/zip",
                                          # o Cloudflare do site recusa o User-Agent padrão do urllib
                                          "User-Agent": "ygo-mcbb-decomp-objdiff-report/1.0"})
    try:
        with urllib.request.urlopen(req, timeout=120) as r:
            print(r.status, r.read().decode("utf-8", "replace"))
    except urllib.error.HTTPError as err:
        sys.exit(f"ByteMatch respondeu {err.code}: {err.read().decode('utf-8', 'replace')[:500]}")


def build_requested(targets):
    """Refaz só os objetos pedidos (base: o C do arquivo; alvo: o assembly original). Sai com erro
    se o C não compila, para quem chamou ver a falha."""
    global INCREMENTAL
    comp = {}
    for l in (ROOT / "config" / "compilers.txt").read_text(encoding="utf-8").splitlines():
        p = l.split("#")[0].split()
        if len(p) >= 2:
            comp[p[0]] = p[1]
    g0 = set((ROOT / "config" / "g0fill.txt").read_text(encoding="utf-8").split())
    sp = set((ROOT / "config" / "spfill.txt").read_text(encoding="utf-8").split())
    bad = 0
    for t in targets:
        m = re.fullmatch(r"(?:\./)?build/objdiff/(base|target)/(\w+)/(.+)\.o", t)
        if not m:
            continue  # alvos que não são deste build (o make do projeto inteiro) não fazem nada aqui
        kind, target, stem = m.groups()
        src = ROOT / "src" / target / f"{stem}.c"
        if not src.exists():
            print(f"{t}: {src.relative_to(ROOT)} não existe", file=sys.stderr)
            bad += 1
            continue
        key = src.relative_to(ROOT).as_posix()
        try:
            if kind == "target":
                INCREMENTAL = False
                skip = not_c(target)
                build_target(target, src, [f for f in tu_functions(src.read_text(encoding="utf-8")) if f not in skip])
            else:
                INCREMENTAL = False  # pedido explícito: sempre recompila
                build_base(target, src, comp.get(key, "2.7.2-psx").split("+")[0], key in g0, key in sp)
            print(f"ok {t}")
        except (SystemExit, subprocess.CalledProcessError) as e:
            print(f"{t}: {e}", file=sys.stderr)
            bad += 1
    sys.exit(1 if bad else 0)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--upload", action="store_true", help="só envia o relatório já gerado")
    ap.add_argument("--objects", action="store_true", help="só os objetos e o objdiff.json (incremental)")
    ap.add_argument("-k", action="store_true", help=argparse.SUPPRESS)  # o decomp.anything acrescenta -k
    # o decomp.anything pede objetos específicos (build/objdiff/base/<alvo>/<arquivo>.o), como faria com make
    ap.add_argument("targets", nargs="*", help=argparse.SUPPRESS)
    a = ap.parse_args()
    global INCREMENTAL
    if a.upload:
        upload()
    elif a.targets:
        build_requested(a.targets)
    elif a.objects:
        INCREMENTAL = True
        generate(objects_only=True)
    else:
        generate()


if __name__ == "__main__":
    main()
