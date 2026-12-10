# Cheats GameShark — Yu-Gi-Oh! Monster Capsule Breed & Battle (SLPM-86096)

Códigos feitos do zero a partir deste decomp (não havia cheats publicados para o jogo). Só têm endereços e uma
rotina MIPS própria: nenhum código do jogo. Valem para o jogo japonês e para o BIN
traduzido (branch `traducao`), porque o código do jogo é o mesmo.

## Como instalar no DuckStation

1. Copie `SLPM-86096.cht` para `%LOCALAPPDATA%\DuckStation\cheats\`.
2. Abra o jogo, menu **Ferramentas/Tools → Cheats**: ligue "Enable Cheats" e marque o cheat.
3. No cheat do ovo, escolha o monstro na coluna de opção (lista com os 103 nomes).

Todos são do tipo GameShark com ativação a cada quadro (`EndFrame`).

## Os cheats

| Cheat | O que faz | Testado |
|---|---|---|
| Chess - Suas pecas HP-ATK-DEF x2 | HP, ataque e defesa das 6 peças do 1P dobram quando a partida monta o tabuleiro (teto 255). Peças da CPU/2P não mudam. Movimento e nível ficam iguais | Free Battle: IKUZO 94/46/35 → 188/92/70; HP 128 → 255 |
| Chess - Suas pecas HP-ATK-DEF x4 | O mesmo, ×4 (teto 255). Não ligar junto com o x2 | ATK 61 → 244, DEF 30 → 120, HP no teto |
| Breed - Ovo do jardim novo choca o monstro escolhido | O ovo que choca ao terminar de montar um jardim (Garden → Make) vira a espécie escolhida | Espécie 93 → nasceu Blue-Eyes Dragon |

O "All Max Status" que aparece na lista vem do banco do próprio DuckStation: só deixa o primeiro monstro do
jardim no nível 5.

## Como funcionam

**Chess (x2/x4).** O ETC.BIN (carregado em 0x80097800) tem um laço em 0x800A28D8 que copia 5 atributos
(HP, ATK, DEF, MOV, LV) da lista de peças para a ficha de cada peça: o máximo em +0x21 e o atual em +0x26.
As fichas ficam em 0x800859F8 + k×0x7C; k = 0..5 são do 1P. O cheat grava uma rotina de 16 instruções na
área livre do kernel (0x8000D000 no x2, 0x8000D080 no x4) e troca a instrução 0x800A28DC por um `j` para ela.
A rotina multiplica só i < 3 (HP, ATK, DEF) e só fichas abaixo de 0x80085CE0 (1P), com teto 255. A troca só
acontece se 0x800A28D4 tiver 0x3821 (`D0` = o ETC.BIN está carregado; nenhum outro arquivo tem esse valor ali).

**Ovo.** No RAISE.BIN, `func_8009E74C` (choque do ovo do jardim novo) calcula uma categoria pelo ambiente do
jardim e chama `func_800A72E0`, que devolve a espécie. Em 0x8009EB30 (`andi s1, v0, 0xFFFF`) o cheat põe
`addiu s1, zero, espécie`, e em 0x8009EB3C troca `sh v0, 0(s0)` por `sh s1, 0(s0)`: a espécie gravada no
jardim (0x80091618 + jardim×0x1A8) e a ficha copiada da tabela de monstros (`D_80063940`, 0x3C por espécie)
passam a ser a escolhida. Condição: 0x8009EB34 = 0x2821 (só o RAISE.BIN). O número da espécie é a posição na
lista de nomes do ETC (0 Luckicky ... 93 Blue-Eyes Dragon ... 102 Zorc), conferido no jogo.

## Arquivos

- `SLPM-86096.cht`: os cheats prontos (copie para `%LOCALAPPDATA%\DuckStation\cheats\`).
- `gera_cheat.py`: monta a rotina MIPS do chess e gera `codigos.json`.
- `monta_cht.py` + `nomes.txt`: montam o `.cht` com a lista de monstros.

## Ideias que ficaram de fora (dá para fazer)

- Todos os 15 tipos de ovo disponíveis: a lista de ovos especiais fica em `D_8006AF90` (contador + tipos 5..14);
  falta ver se o tipo do ovo muda alguma coisa no monstro.
- Movimento ×2 no chess: mesmo desvio, incluindo i = 3.
- Atributos do monstro do jardim (Power, Speed, Body...) em 0x80091620 + jardim×0x1A8.

Para regerar: `python3 gera_cheat.py` (escreve `codigos.json`) e `python3 monta_cht.py SLPM-86096.cht`, rodando
dentro desta pasta.
