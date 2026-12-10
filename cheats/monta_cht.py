# monta_cht.py <saida.cht>: arquivo de cheats do DuckStation para SLPM-86096 (vale para o japonês e o EN)
import sys, json
c = json.load(open("codigos.json"))
nomes = open("nomes.txt", encoding="utf-8").read().strip().split("|")
assert len(nomes) == 103
ovo = "\n".join(["D009EB34 2821", "8009EB30 00??",      # addiu s1, zero, espécie
                 "D009EB34 2821", "8009EB32 2411",
                 "D009EB34 2821", "8009EB3C 0000",      # sh s1, 0(s0)
                 "D009EB34 2821", "8009EB3E A611"])
blocos = [
    ("Chess - Suas pecas HP-ATK-DEF x2",
     "Free Battle, Campanha e 2P: HP, ataque e defesa das pecas do 1P dobram quando a partida monta o tabuleiro (teto 255). CPU/2P nao mudam.",
     None, c["x2"]),
    ("Chess - Suas pecas HP-ATK-DEF x4",
     "Igual ao x2, mas multiplica por 4 (teto 255). Nao ligue junto com o x2.",
     None, c["x4"]),
    ("Breed - Ovo do jardim novo choca o monstro escolhido",
     "Escolha o monstro na opcao do cheat. Vale para o ovo que choca ao terminar de montar um jardim (Garden > Make).",
     [f"Option = {n}:{k}" for k, n in enumerate(nomes)], ovo),
]
out = []
for nome, desc, opts, corpo in blocos:
    out += [f"[{nome}]", "Type = Gameshark", "Activation = EndFrame", "Author = Claude (RECOMP)", f"Description = {desc}"]
    out += opts or []
    out += [corpo, ""]
open(sys.argv[1], "w", encoding="utf-8", newline="\n").write("\n".join(out))
print("ok", len(out))
