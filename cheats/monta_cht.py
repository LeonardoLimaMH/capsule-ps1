# monta_cht.py <saida.cht>: arquivo de cheats do DuckStation para SLPM-86096 (vale para o japonês e o EN)
# Rode gera_cheat.py antes (escreve codigos.json).
import sys, json

c = json.load(open("codigos.json"))
nomes = open("nomes.txt", encoding="utf-8").read().strip().split("|")
assert len(nomes) == 103

NOMES_ATR = {"HP": "HP (vida)", "ATK": "ATK (ataque)", "DEF": "DEF (defesa)", "MOV": "MOV (movimento)"}
blocos = []
for atr, a in c["atributos"].items():
    blocos.append((
        f"Chess - {NOMES_ATR[atr]} das suas pecas",
        f"Multiplica o {atr} das 6 pecas do 1P quando a partida monta o tabuleiro "
        + ("(teto 9: o painel mostra 1 digito). " if atr == "MOV" else "(teto 255). ")
        + "Escolha o multiplicador na opcao. Os outros atributos e as pecas da CPU/2P nao mudam. "
        "Ligue antes de entrar na partida. "
        "Ao desligar, deixa de valer na partida seguinte.",
        [f"Option = {n}:{v}" for n, v in a["opcoes"]],
        "\n".join(c["comum"] + a["linhas"])))

blocos.append((
    "Chess - Suas pecas nao perdem HP",
    "Golpes contra as pecas do 1P nao tiram HP (o numero do dano aparece, mas o HP fica igual). "
    "Pecas da CPU/2P nao mudam. Pode ligar e desligar durante a partida.",
    [], "\n".join(c["dano"] + c["invencivel"])))
blocos.append((
    "Chess - Pecas da CPU caem com 1 golpe",
    "Qualquer golpe que acerte uma peca da CPU (ou do 2P) deixa o HP dela em 0. Errar o golpe nao conta. "
    "Pode ligar e desligar durante a partida.",
    [], "\n".join(c["dano"] + c["um_golpe"])))
blocos.append((
    "Collection - Todos os 103 monstros registrados",
    "Marca os 103 monstros como obtidos na Collection. Se salvar o jogo com o cheat ligado, "
    "o registro fica no cartao de memoria mesmo depois de desligar.",
    [], "\n".join(c["colecao"])))

ovo = "\n".join(["D009EB34 2821", "8009EB30 00??",      # addiu s1, zero, espécie
                 "D009EB34 2821", "8009EB32 2411",
                 "D009EB34 2821", "8009EB3C 0000",      # sh s1, 0(s0)
                 "D009EB34 2821", "8009EB3E A611"])
blocos.append((
    "Breed - Ovo do jardim novo choca o monstro escolhido",
    "Escolha o monstro na opcao. Vale para o ovo que choca ao terminar de montar um jardim novo (Garden > Make).",
    [f"Option = {n}:{k}" for k, n in enumerate(nomes)], ovo))

out = []
for nome, desc, opts, corpo in blocos:
    out += [f"[{nome}]", "Type = Gameshark", "Activation = EndFrame", "Author = Claude (RECOMP)",
            f"Description = {desc}"]
    out += opts
    out += [corpo, ""]
open(sys.argv[1], "w", encoding="utf-8", newline="\n").write("\n".join(out))
print("ok", len(blocos), "cheats")
