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

### No Android (DuckStation da Play Store)

Testado no celular (versão 0.1-8974), lendo a memória do jogo direto no aparelho. Os cheats só entraram com as
duas coisas abaixo juntas:

- **Arquivo com o nome `SLPM-86096.cht`** na pasta `Android/data/com.github.stenzek.duckstation/files/cheats/`.
  Ao importar pela tela, o DuckStation grava uma cópia com o "hash" da imagem no nome (`SLPM-86096_<hash>.cht`),
  que só vale para aquela imagem exata do jogo; no nosso teste, com esse arquivo os cheats não entraram.
- **Jogo começado do zero** depois de ligar ou mudar um cheat: saia do jogo e abra de novo escolhendo **Clean
  Boot** no aviso do salvamento automático. Ligar o cheat com o jogo rodando, mesmo seguido de "Reset Console",
  não aplicou nada (nem um cheat de teste de uma linha). No PC isso não acontece.

Os cheats ficam em **Propriedades do jogo → Patch Codes** ("Enable Codes" + o cheat + a opção). Não use `;` nas
descrições: o DuckStation trata o resto da linha como comentário.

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
| Breed - Jardim N: atributos no maximo (N = 1 a 6) | — | Power, Speed, Body, Brain, Belly e Mood do monstro do jardim N sempre no máximo (as 6 carinhas vermelhas do Stats) e LV 5 |
| Breed - Todos os jardins: atributos no maximo | — | o mesmo para os 6 jardins de uma vez |

Os quatro de atributo do chess são independentes: ligue só os que quiser, cada um com o seu multiplicador. Valem para a
Campaign, o Free Battle e o 2P Battle; as peças da CPU e do 2P não mudam. Ligue antes de entrar na partida: o
valor é aplicado quando o jogo monta o tabuleiro (a roleta da Gold Capsule, antes disso, ainda mostra os valores
originais). Ao desligar, deixa de valer na partida seguinte.

Os dois cheats de dano podem ser ligados e desligados com a partida rodando, juntos ou separados.

**Collection:** se você salvar o jogo com o cheat ligado, o registro dos 103 monstros vai para o cartão de memória
e fica mesmo depois de desligar o cheat.

**Atributos do jardim:** há um cheat por jardim; ligue os dos jardins que quiser (ou o de todos). Valem enquanto
estiverem ligados, em qualquer modo. O LV sobe para 5 quando o jogo recalcula o nível (ao carregar o jogo, entrar
na Collection ou numa evolução). Com tudo no máximo o monstro pode evoluir de outro jeito do que evoluiria sem o
cheat. Se salvar com o cheat ligado, os valores vão para o cartão. Num jardim vazio o cheat não aparece em nada.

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
- **Atributos do jardim** (boot limpo, Load Game do seu cartão): com "Jardim 2", o LESMA ficou com as 6 carinhas
  vermelhas no Stats; evoluiu como sem o cheat, para Mothkid, e foi a LV 5. Deu Meat a ele: "Belly UP" e os
  valores continuaram no máximo. O jardim 3, sem cheat, ficou igual. Com "Todos os jardins", a memória mostrou os 6
  jardins no máximo (barriga = capacidade de cada um, 150 ou 160), e o View Monsters mostrou LV 5 e as 6 carinhas
  vermelhas no LESMA e no NOP; o jardim 1, vazio, continuou vazio.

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

## Como criar um cheat novo

O caminho usado em todos os cheats daqui, do mais simples ao que precisa de rotina própria.

### 1. Achar o dado ou o código

- **Pelo decomp.** Os `src/<overlay>/*.c` e os `asm/` deste repositório mostram onde o jogo guarda cada coisa.
  Foi assim no ovo (`func_8009E74C` → `func_800A72E0` devolve a espécie) e na Collection (`func_800A6F10` lê o
  bit `owned` de `D_80063940`). Procure pelo texto do jogo em `traducao/textos/en.tsv` para chegar à função que o
  mostra.
- **Pelo emulador.** Com o fork do DuckStation com MCP, `read_memory`/`search_memory` acham o valor na RAM e um
  *watchpoint* de escrita (`breakpoint` com `type: write`) para o jogo na instrução que o grava. Foi assim no dano:
  o watchpoint no HP mostrou primeiro só a animação do painel (ficha+0x26) e depois o cálculo de verdade em
  0x800B9B28 (`subu v0, v0, v1`, gravando em ficha+0x83).
- **Tela que se redesenha.** Se a tela recalcula o que mostra a cada quadro, salve um estado com ela aberta, mude
  um campo com `write_memory` e tire um print. Foi assim nos atributos do jardim: com o Stats aberto, 250 em cada
  campo mostrou qual carinha ele mexe (o View Monsters da Collection não serve: copia os valores ao abrir).
- **Overlays.** O jogo troca de arquivo de código na mesma região (0x80097800): ETC.BIN (menus e montagem do
  tabuleiro), CHESS.BIN (partida), RAISE.BIN (Breed). O endereço de um overlay só vale enquanto ele está carregado.

### 2. Escolher o tipo de código

| Caso | Código | Exemplo daqui |
|---|---|---|
| Valor fixo na RAM | `80AAAAAA VVVV` (16 bits) ou `30AAAAAA 00VV` (8 bits) | — |
| Ligar bits sem apagar os outros | `31AAAAAA 00VV` (OU de 8 bits, extensão do DuckStation) | Collection |
| Trocar instrução de um overlay | `D0AAAAAA VVVV` (só faz a linha seguinte se o valor for igual) + `80` | Ovo |
| Valor que deve voltar ao original quando o cheat é desligado | `A7AAAAAA OOOONNNN` (grava NNNN se o atual for OOOO; desfaz ao desligar) | chaves e tabela do chess |
| Opção escolhida pelo usuário | `??` no valor + linhas `Option = nome:valor` no `.cht` | multiplicadores, monstro do ovo |
| Copiar um valor da RAM para outro lugar | `C2AAAAAA 00NN` + `80BBBBBB 0000` (copia NN bytes de A para B) | barriga = capacidade |

Cuidados:
- O `D0` só protege **a linha seguinte**. Repita o `D0` antes de cada escrita.
- Ao trocar uma instrução de 32 bits em duas metades, condicione as duas à metade que ainda não mudou: o dano
  grava primeiro a metade alta (condição: metade baixa original) e depois a baixa.
- A condição tem que ser **única do overlay certo**: confira que nenhum outro arquivo do disco tem aquele valor no
  mesmo endereço (`python3 confere_unico.py ~/capsule-ps1/disc/MASTER 0x800B9B2C E6CE` deve listar só
  `PSF/CHESS.BIN`). E confira na RAM, com o overlay carregado, que o valor
  não muda durante o jogo: 0x80097A00 parecia bom no CHESS.BIN, mas é uma variável e vira 0.
- `A7`, `31` e `??` só existem no DuckStation.

### 3. Quando precisa de lógica: rotina própria

Se o cheat precisa decidir algo (1P ou CPU, multiplicar com teto, ler uma chave), grave uma rotina MIPS na área
livre do kernel **0x8000D000–0x8000D0FF** (zerada em todos os estados testados) e troque uma instrução do jogo por
um `j` para ela. Mapa atual da área:

| Endereço | Uso |
|---|---|
| 0x8000D000–D04B | rotina dos atributos do chess |
| 0x8000D080–D0D3 | rotina do dano |
| 0x8000D0F0–D0F7 | tabela dos atributos (halfword por atributo) |
| 0x8000D0F8 / D0FA | chaves do dano (1P não perde HP / CPU com 1 golpe) |

Regras da rotina:
- Escolha um ponto de desvio cujo *delay slot* não atrapalhe e volte com `j` para a instrução seguinte. No dano, o
  `sb` do delay slot roda antes da rotina, e a rotina só corrige o valor gravado.
- Use só registradores que o jogo não precisa naquele ponto (`at` e os que o código recalcula logo depois), e
  confira isso no asm.
- As linhas que gravam a rotina rodam a cada quadro, então vários cheats podem gravar a mesma rotina sem conflito.
  Cada cheat liga só a sua chave com `A7`.
- Escreva as instruções no `gera_cheat.py`, com o asm comentado ao lado, como as que já estão lá.

### 4. Gerar e testar

1. Acrescente o cheat em `gera_cheat.py` (linhas em `codigos.json`) e em `monta_cht.py` (nome, descrição, opções)
   e rode `python3 gera_cheat.py && python3 monta_cht.py SLPM-86096.cht`.
2. Copie para `%LOCALAPPDATA%\DuckStation\cheats\SLPM-86096.cht`.
3. Teste no DuckStation do jeito que o usuário vai usar: liga pela tela de cheats (ou pelo
   `gamesettings\SLPM-86096.ini`, `[Cheats]` / `EnableCheats = true` / `Enable = <nome>` / `<nome> = <opção>`) e
   reinicia o jogo. Prefira boot limpo; save states antigos podem ter memória de versões anteriores na área livre.
4. Confirme na tela (painel, batalha, Zoo...), não só na memória, e compare com a mesma jogada sem o cheat.
5. Nos testes, use slots de save state só seus e apague-os no fim. Registre o resultado na seção "Testes".

**Atributos do jardim.** Cada jardim tem uma ficha de 0x1A8 bytes em 0x80091618 + jardim×0x1A8 (tabela global
do YUUGI.EXE, a mesma em todos os modos; espécie 0xFFFF = jardim vazio). As carinhas do Stats saem de
`func_800B5034` no RAISE.BIN, que lê os campos a cada quadro (achado lendo o código e conferido mudando os campos
com a tela aberta):

| Campo | Atributo | Melhor carinha |
|---|---|---|
| +0xDA, +0xDC, +0xDE, +0xD2 (u16) | Power, Speed, Body, Brain | ≥ 200 |
| +0xD8, +0xE0 (u16) | escondidos; somam no nível: LV = 1 + (D2+D8+DA+DC+DE+E0) / 367, teto 5 (ETC `func_800A4BCC`) | — |
| +0xE6 (u16) | Belly (barriga) | entre 100% e uns 115% da capacidade; acima disso a carinha fica "passou do ponto" |
| +0x9E | capacidade da barriga = byte +0x0B da espécie \| 0x80 (128..255), calculada ao entrar no Breed/Collection | — |
| +0xD4 | estresse (sobe com o tempo) | 0 = melhor carinha de Mood |

O cheat grava 255 nos seis atributos, 0 no estresse e copia a capacidade para a barriga com o código `C2` (cópia
de memória: `C2AAAAAA 0002` + `80BBBBBB 0000` copia 2 bytes de A para B). Nenhum valor fixo de barriga serviria
para todas as espécies, porque a capacidade vai de 128 a 255. É o mesmo que o jogo faz quando o ovo choca
(`func_800A7340`: barriga = capacidade, estresse 0). O treino soma nesses campos sem teto (`func_800A1FDC`); 255
basta para as carinhas e para o LV 5.

## Arquivos

- `SLPM-86096.cht`: os cheats prontos.
- `gera_cheat.py`: monta a rotina MIPS do chess e gera `codigos.json`.
- `monta_cht.py` + `nomes.txt`: montam o `.cht` com as opções e a lista de monstros.
- `confere_unico.py`: confere se a condição de um cheat só existe no overlay certo.

Para regerar: `python3 gera_cheat.py` e `python3 monta_cht.py SLPM-86096.cht`, rodando dentro desta pasta.

## Ideias que ficaram de fora (dá para fazer)

- Todos os 15 tipos de ovo disponíveis: a lista de ovos especiais fica em `D_8006AF90` (contador + tipos 5..14).
- Ovos de cruzamento (Merge) com o monstro escolhido: usam outro caminho de código.
