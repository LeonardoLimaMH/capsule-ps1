"""Rajadas de trace no DuckStation (fork com servidor MCP em 127.0.0.1:2346) -> cobertura por função.

Gravar o jogo inteiro não dá: o log tem ~100 MB por segundo de gravação e o jogo fica ~30x mais lento enquanto
grava. Então o script grava rajadas curtas (2-3 s) em pontos do jogo, processa cada log com cobertura.py e apaga.
Cada `trace start` sobrescreve o log anterior: o disco não enche.

Pontos do jogo: `--boot` (reinicia e passa por BIOS, abertura, título, cartão de memória e menu de modos) e
`--slots 0,1,...` (save states do DuckStation; em cada um: parado, ○, ↓○ e um tempo depois de cada ação).
Feche o jogo sem salvar o resume depois (o script não grava save states nem o resume).

uso (Windows, com o DuckStation aberto, minimizado e mudo):
  py tools/cobertura/rajadas.py --repo \\\\wsl.localhost\\Ubuntu\\home\\<usuario>\\capsule-ps1 --saida cobertura.json --boot
  py tools/cobertura/rajadas.py --repo ... --saida cobertura.json --slots 0,1,2
Depois: import_trace(<caminho do cobertura.json>) no app do decomp e list_hot para ver as mais executadas.
"""
import argparse
import base64
import json
import os
import sys
import tempfile
import time
import urllib.request

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cobertura  # noqa: E402

URL = "http://127.0.0.1:2346/mcp"
_sessao = None


def _post(corpo):
    h = {"Content-Type": "application/json", "Accept": "application/json, text/event-stream",
         "MCP-Protocol-Version": "2025-06-18"}
    if _sessao:
        h["MCP-Session-Id"] = _sessao
    if corpo.get("method"):
        h["Mcp-Method"] = corpo["method"]
        if corpo["method"] == "tools/call":
            h["Mcp-Name"] = base64.b64encode(corpo["params"]["name"].encode()).decode()
    req = urllib.request.Request(URL, data=json.dumps(corpo).encode(), headers=h, method="POST")
    with urllib.request.urlopen(req, timeout=120) as r:
        sid = r.headers.get("MCP-Session-Id")
        txt = r.read().decode("utf-8", "replace")
    if txt.startswith(("event:", "data:")):
        dados = [ln[5:].strip() for ln in txt.splitlines() if ln.startswith("data:")]
        txt = dados[-1] if dados else ""
    return sid, (json.loads(txt) if txt.strip() else None)


def chamar(nome, args=None):
    global _sessao
    if _sessao is None:
        _sessao, _ = _post({"jsonrpc": "2.0", "id": 1, "method": "initialize",
                            "params": {"protocolVersion": "2025-06-18", "capabilities": {},
                                       "clientInfo": {"name": "cobertura", "version": "1"}}})
        _post({"jsonrpc": "2.0", "method": "notifications/initialized"})
    _, r = _post({"jsonrpc": "2.0", "id": 2, "method": "tools/call", "params": {"name": nome, "arguments": args or {}}})
    r = (r or {}).get("result", r)
    try:
        return json.loads(r["content"][0]["text"])
    except Exception:
        return r


def esperar(quadros, botao=None):
    if botao:
        chamar("press_button", {"button": botao, "slot": 0, "duration_frames": 6})
        time.sleep(0.4)
    alvo = chamar("get_status")["frame_number"] + quadros
    chamar("set_speed", {"fast_forward": True})
    while chamar("get_status")["frame_number"] < alvo:
        time.sleep(0.15)
    chamar("set_speed", {"fast_forward": False})


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", required=True)
    ap.add_argument("--saida", required=True)
    ap.add_argument("--boot", action="store_true")
    ap.add_argument("--slots", default="")
    ap.add_argument("--log", default=os.path.expandvars(r"%LOCALAPPDATA%\DuckStation\cpu_log.txt"))
    a = ap.parse_args()
    mods = cobertura.carregar_modulos(a.repo)
    acc = json.load(open(a.saida)) if os.path.exists(a.saida) else {}
    ram = os.path.join(tempfile.gettempdir(), "cobertura_ram.bin")

    def rajada(rotulo, botoes=(), seg=2):
        chamar("trace", {"action": "start"})
        for b in botoes:
            chamar("press_button", {"button": b, "slot": 0, "duration_frames": 4})
        time.sleep(seg)
        chamar("trace", {"action": "stop"})
        chamar("dump_ram", {"path": ram})
        tot, em, n = cobertura.processar(mods, a.log, open(ram, "rb").read(), acc)
        json.dump(acc, open(a.saida, "w"), indent=0, sort_keys=True)
        print(f"{rotulo}: {tot} instruções, {em} em funções, {n} funções, {len(acc)} no total", flush=True)
        for f in (a.log, ram):
            try:
                os.remove(f)
            except OSError:
                pass

    if a.boot:
        chamar("reset")
        time.sleep(0.5)
        for k in range(6):
            rajada(f"boot{k}")
            esperar(120)
        for b in ("Start", None, "Start"):
            esperar(200, b)
        rajada("título")
        rajada("título-menu", ["Right"], 3)
        esperar(200, "Circle")
        esperar(200, "Circle")
        rajada("cartão", ["Circle"], 3)
        for b in ("Left", "Circle", "Circle"):
            esperar(250, b)
        rajada("menu de modos")
    for s in [int(x) for x in a.slots.split(",") if x.strip()]:
        chamar("load_state", {"slot": s})
        chamar("continue")
        time.sleep(1)
        rajada(f"slot {s} parado")
        rajada(f"slot {s} ○", ["Circle"], 3)
        esperar(60)
        rajada(f"slot {s} depois")
        rajada(f"slot {s} ↓○", ["Down", "Circle"], 3)
        esperar(90)
        rajada(f"slot {s} depois 2")


if __name__ == "__main__":
    main()
