# Cheats GameShark — Yu-Gi-Oh! Monster Capsule Breed & Battle (SLPM-86096)

Códigos feitos do zero a partir deste decomp (não havia cheats publicados para o jogo). Só têm endereços e uma
rotina MIPS própria: nenhum código do jogo. Valem para o jogo japonês e para o BIN traduzido (branch `traducao`),
porque o código do jogo é o mesmo.

## Como instalar no DuckStation

1. Copie `SLPM-86096.cht` para a pasta `cheats` do DuckStation (`%LOCALAPPDATA%\DuckStation\cheats\` no
   Windows). O nome tem que ser exatamente `SLPM-86096.cht`: assim ele vale para qualquer imagem do jogo
   (japonesa ou traduzida). Não precisa usar "Importar".
2. Abra as **Propriedades do jogo → Cheats** (clique direito no jogo na lista). Ligue **Enable Cheats** e marque
   os cheats que quiser.
3. Nos cheats com opção, escolha o valor da opção: o multiplicador (x2, x4, x8, máximo) ou o monstro.
   A opção fica gravada em `gamesettings\SLPM-86096.ini`.

São do tipo GameShark, aplicados a cada quadro (`EndFrame`). A tabela de opções do chess usa o código `A7`, uma
extensão do DuckStation ao formato GameShark ("grava se o valor atual for X; ao desligar, devolve X"): por isso
estes códigos são para o DuckStation, não para um GameShark de verdade.

## Os cheats

| Cheat | Opções | O que faz |
|---|---|---|
| Chess - HP (vida) das suas pecas | x2, x4, x8, 255 | HP das 6 peças do 1P (teto 255) |
| Chess - ATK (ataque) das suas pecas | x2, x4, x8, 255 | ataque das peças do 1P (teto 255) |
| Chess - DEF (defesa) das suas pecas | x2, x4, x8, 255 | defesa das peças do 1P (teto 255) |
| Chess - MOV (movimento) das suas pecas | x2, x4, 9 | movimento das peças do 1P (teto 9: o painel do tabuleiro mostra só 1 dígito) |
| Chess - Suas pecas nao perdem HP | — | golpes contra as peças do 1P não tiram HP (o número do dano aparece, o HP fica igual) |
| Chess - Pecas da CPU caem com 1 golpe | — | qualquer golpe que acerte uma peça da CPU/2P deixa o HP dela em 0 (errar não conta) |
| Collection - Todos os 103 monstros registrados | — | marca os 103 como obtidos: o Monster Zoo mostra todas as fichas |
| Breed - Ovo do jardim novo choca o monstro escolhido | os 103 monstros | o ovo que choca ao terminar de montar um jardim novo (Garden → Make) vira o monstro escolhido |

Os quatro de atributo do chess são independentes: ligue só os que quiser, cada um com o seu multiplicador. Valem para a
Campaign, o Free Battle e o 2P Battle; as peças da CPU e do 2P não mudam. Ligue antes de entrar na partida: o
valor é aplicado quando o jogo monta o tabuleiro (a roleta da Gold Capsule, antes disso, ainda mostra os valores
originais). Ao desligar, deixa de valer na partida seguinte.

Os dois cheats de dano podem ser ligados e desligados com a partida rodando, juntos ou separados.

**Collection:** se você salvar o jogo com o cheat ligado, o registro dos 103 monstros vai para o cartão de memória
e fica mesmo depois de desligar o cheat.

O "All Max Status" que aparece na lista vem do banco do próprio DuckStation: só deixa o primeiro monstro do
jardim no nível 5.

## Testes (DuckStation)

Todos ligados pela configuração do jogo, como a tela de cheats grava. Os de atributo e a Collection foram testados
num boot limpo, do título até o fim do caso; os de dano e o ovo, a partir de save states meus no meio da partida e do Breed (o do
Breed feito num boot limpo, sem cheats):

- **Campaign** (contra o Joey): HP x2 + ATK x4 + MOV x2 → IKUZO 94/46/35/2 → 188/184/35/4; as peças da CPU iguais.
  Com HP 255 + ATK x2 + MOV 9 e o DEF **desligado com o jogo rodando**: HP 255, ATK 92, DEF 35 (normal), MOV 9.
- **Combate**: o painel da cena de batalha mostra os valores novos (IKUZO ATK 92, HP 255, MOV 9) e o dano sai
  deles: com ATK 92 o golpe tirou 57 de HP do GANIRA; com o ATK normal (46), 28.
- **Free Battle** (contra o Yugi): ATK x8 → TORTOISE 27 → 216, BEEKICHI 24 → 192, os outros no teto 255.
- **2P Battle**: HP x2 + DEF x2 → só as peças do 1P mudam (IKUZO 94/35 → 188/70); as mesmas peças no 2P ficam iguais.
- **Dano** (Campaign, mesma jogada repetida): com "1 golpe", o IKUZO acerta o GANIRA, o HP vai a 0 e a peça sai
  do tabuleiro (sem o cheat: 123 → 66). Na volta da CPU, sem o cheat o IKUZO cai de 94 para 67; com "nao perdem HP"
  a cena de batalha mostra o IMOMU atacando e o IKUZO continua com 94.
- **Collection** (boot limpo, Load Game do seu cartão, sem salvar): sem o cheat, o Monster Zoo pula do nº 69 para o
  52 (só os obtidos); com o cheat, mostra todas as fichas em sequência (1, 2, 3... 101, 102) e a memória tem os 103
  marcados.
- **Ovo**: a opção do cheat escolhida e chocada um a um, do nº 0 (Luckicky) ao nº 15 (Toppo), mais o Blue-Eyes
  Dragon (93): todos nasceram como o escolhido, com a animação do ovo e o monstro certo no jardim (espécie gravada
  conferida na memória). O resto da lista foi acompanhado no jogo, sem erro.

## Como funcionam

**Chess.** O ETC.BIN (carregado em 0x80097800) tem um laço em 0x800A28D8 que copia 5 atributos (HP, ATK, DEF,
MOV, LV) da lista de peças para a ficha de cada peça: o máximo em +0x21 e o atual em +0x26. As fichas ficam em
0x800859F8 + k×0x7C; k = 0..5 são do 1P. Todos os cheats do chess gravam a mesma rotina de 19 instruções na área
livre do kernel (0x8000D000) e trocam a instrução 0x800A28DC por um `j` para ela, só se 0x800A28D4 tiver 0x3821
(`D0` = o ETC.BIN está carregado; nenhum outro arquivo tem esse valor ali). A rotina lê, para o atributo i, um
halfword em 0x8000D0F0 + 2i: byte baixo = deslocamento (1 = x2, 2 = x4, 3 = x8, 8 = teto), byte alto = teto.
Cada cheat grava só o seu halfword com o código `A7`, que o DuckStation desfaz ao desligar; com o halfword zerado
a rotina copia o valor original. Fichas da CPU/2P (a partir de 0x80085CE0) passam direto.

**Dano.** No CHESS.BIN, em 0x800B9B1C o jogo lê o HP atual da peça atingida (`lbu v0, 0xE(s1)`, s1 = ficha +
0x18), o dano (`lbu v1, 0x710(s0)`), faz `subu v0, v0, v1` e grava o HP novo em `0x6B(s1)`; o painel desce até
ele. Os dois cheats trocam o `j 0x800B9B38` de 0x800B9B2C por um desvio para uma rotina em 0x8000D080 (só se ali
estiver o original 0x0802E6CE, que só o CHESS.BIN tem). A rotina olha duas chaves gravadas com `A7`: em 0x8000D0F8
(peça do 1P, s1 < 0x80085CF8: devolve o HP de antes) e em 0x8000D0FA (peça da CPU/2P com dano > 0: HP 0).

**Collection.** Cada monstro tem uma ficha de 0x3C bytes em `D_80063940`; o bit 0x20 do byte +0x14 marca "obtido"
(é o que o Monster Zoo e a lista do ETC conferem). O cheat liga esse bit nas 103 fichas com o código `31` do
DuckStation (OU de 8 bits), sem mexer nos outros bits do byte.

**Ovo.** No RAISE.BIN, `func_8009E74C` (choco do ovo do jardim novo) calcula uma categoria pelo ambiente do
jardim e chama `func_800A72E0`, que devolve a espécie. Em 0x8009EB30 (`andi s1, v0, 0xFFFF`) o cheat põe
`addiu s1, zero, espécie`, e em 0x8009EB3C troca `sh v0, 0(s0)` por `sh s1, 0(s0)`: a espécie gravada no
jardim (0x80091618 + jardim×0x1A8) e a ficha copiada da tabela de monstros (`D_80063940`, 0x3C por espécie)
passam a ser a escolhida. Condição: 0x8009EB34 = 0x2821 (só o RAISE.BIN). O número da espécie é o índice da
lista de nomes: a Collection (`func_800A6F10` no ETC) mostra `D_800B241C[n]` como nome e lê `D_80063940[n]`
com o mesmo `n` (0 Luckicky ... 93 Blue-Eyes Dragon ... 102 Zorc).

## Arquivos

- `SLPM-86096.cht`: os cheats prontos.
- `gera_cheat.py`: monta a rotina MIPS do chess e gera `codigos.json`.
- `monta_cht.py` + `nomes.txt`: montam o `.cht` com as opções e a lista de monstros.

Para regerar: `python3 gera_cheat.py` e `python3 monta_cht.py SLPM-86096.cht`, rodando dentro desta pasta.

## Ideias que ficaram de fora (dá para fazer)

- Todos os 15 tipos de ovo disponíveis: a lista de ovos especiais fica em `D_8006AF90` (contador + tipos 5..14).
- Atributos do monstro do jardim (Power, Brain, Speed, Belly, Body, Mood), que aparecem em Collection → View
  Monsters: falta achar os campos na ficha do jardim (0x80091618 + jardim×0x1A8).
- Ovos de cruzamento (Merge) com o monstro escolhido: usam outro caminho de código.
