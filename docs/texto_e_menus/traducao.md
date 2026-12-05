# Tradução para português e inglês

## O que já temos e por que ajuda

1. **Rebuild completo a partir do fonte.** Os 5 binários saem idênticos ao original. Como o build
   relinka tudo, um texto maior pode empurrar o resto dos dados e o linker corrige os endereços
   sozinho. Numa tradução por hack em cima do binário seria preciso achar e mover ponteiro por
   ponteiro.
2. **As rotinas de texto estão em C e casando**: desenho de glifo, de texto e de número, janela de
   mensagens, telas do `ETC.BIN`. Dá para mudar o comportamento delas (largura variável, quebra
   de linha, nomes maiores) editando C.
3. **CHESS e RAISE estão 100% funcionais em C** (byte a byte + equivalentes testados) e o YUUGI.EXE
   está em 98,66%. As funções ainda em assembly continuam ligando por símbolo, então mover dados
   não as quebra.
4. **O formato do texto é conhecido**: índices de glifo, rótulos de tamanho fixo e mensagens com
   códigos de controle (ver [motor_de_texto.md](motor_de_texto.md)).
5. **A fonte e o formato de imagem dos CVT são conhecidos**, incluindo o descompressor. O
   carregador aceita imagem sem compressão (flag 0x100 desligada), então reinserir não exige
   recomprimir.
6. **A tabela de carga do disco já está decodificada** (`tools/disc_catalog.py`): registros
   `{destino, tamanho, LBA, modo}` dentro do YUUGI.EXE. Como o YUUGI.EXE é gerado pelo build, a
   tabela pode ser regenerada quando um arquivo mudar de tamanho.

## O que precisa ser feito

### 1. Separar a tradução do matching

O `main` precisa continuar gerando os binários originais (é a prova de que a decompilação está
certa). A tradução deve ser uma variante do build: por exemplo um alvo `make LANG=pt` / `LANG=en`
que troca só os dados de texto, a fonte e as poucas funções alteradas. Também serve uma branch
própria rebaseada sobre o `main`. Nessa variante, o `tools/ldpad.py`, que hoje fixa no linker
script o tamanho original de cada arquivo-fonte, precisa deixar os arquivos de texto crescerem.
Também é preciso conferir se algum ponteiro de dado ficou como número fixo em vez de símbolo. Para distribuir, publica-se só um **patch** (xdelta/PPF) aplicado
sobre o disco do usuário, nunca o jogo.

### 2. Inventário de textos (extrair → arquivo editável → reinserir)

- Terminar a tabela de glifos: os índices 0–207 já estão mapeados; faltam ~35 símbolos (208–242)
  e 567 kanji (243–809). Os kanji são poucos e estão em ordem de uso, então a transcrição manual
  olhando os PNG da fonte resolve em algumas horas.
- Escrever um extrator que gere um arquivo por origem (por exemplo `.po` ou CSV), com:
  identificador (endereço/símbolo), contexto (arquivo C e função que desenha), limite atual (o
  `n` da chamada ou o tamanho da janela) e o texto original decodificado.
- Origens: dados do `ETC.BIN`, `RAISE.BIN`, `CHESS.BIN` e `YUUGI.EXE` (rótulos e mensagens), os 8
  `CHSRF*.BIN` (falas dos adversários) e os nomes de monstro.
- Volume estimado: ~600 mensagens com terminador, mais algumas centenas de rótulos curtos. Ao todo
  algo como 15 a 20 mil glifos: um jogo com pouco texto.
- Para os rótulos de tamanho fixo, o ideal é migrar os dados do `.s` de dados do splat para C
  (`u16 texto[] = {...}`) com o tamanho vindo de `sizeof`, e não mais de um número fixo em cada
  chamada.

### 3. Fonte latina

A fonte só tem A–Z maiúsculo, dígitos e símbolos. Falta:

- **Inglês**: a–z minúsculo e alguma pontuação (`' , . -`): ~30 glifos.
- **Português**: além disso, Á À Â Ã É Ê Í Ó Ô Õ Ú Ç e minúsculas (á à â ã é ê í ó ô õ ú ç): ~24
  glifos a mais.

Onde colocar:

1. A fonte grande não tem índices livres: o `FIRST.CVT` ocupa 0..809 com kana, A–Z, símbolos e kanji
   (as páginas 10..11, 810..971, só existem durante os créditos).
2. **Recomendado**: numa versão traduzida, kana e kanji não aparecem mais. Basta redesenhar as
   páginas da fonte reaproveitando os índices de kana (1–165) para minúsculas e acentuadas. Tudo
   fica abaixo de 256 e funciona também nos nomes `u8`. A–Z e 0–9 continuam onde estão.
3. Redesenhar as duas fontes (14×14 e 10×10) e gravar de volta no `FIRST.CVT` (sem compressão, ou
   com um compressor novo para esse LZ). O arquivo tem ponteiros absolutos para os próprios registros
   (base `0x80110000`): se o tamanho de uma imagem mudar, eles precisam ser corrigidos.

### 4. Largura variável (muito recomendado)

Hoje cada glifo avança 14 px (fonte grande) ou 10 px (pequena). Com 320 px de tela cabem ~22
letras grandes por linha, e um "i" ocupa o mesmo que um "M". Texto em português e inglês é ~30–60%
mais longo que o japonês em glifos. Mudança necessária:

- tabela de larguras por glifo;
- `func_8001F1A8`, `func_800A7680`, `func_800A7754` e o desenho da janela de mensagens somarem a
  largura do glifo em vez de 14/10 fixos;
- centralização dos rótulos que hoje usam `n * 14` implícito nas coordenadas.

Como essas funções estão em C, a mudança é pequena e localizada. Mas `func_8001E4A4` (janela de mensagens)
ainda está em asm, e o YUUGI.EXE não pode crescer sem mudar os endereços que os overlays usam.

Alternativa sem mexer no código: cada glifo de 14 px leva **duas letras de 7 px** (os pares de letras
usados no texto ocupam os índices de kana/kanji). As letras ficam com largura fixa de 7 px, mas cabem
o dobro de letras em cada linha e em cada campo de tamanho fixo.

### 5. Tamanhos e espaço na memória

- **Rótulos**: aumentar o `n` de cada chamada (ou usar `sizeof`) e reposicionar quando não couber
  na moldura.
- **Mensagens**: as janelas quebram linha por 0xFFF0 e página por 0xFFEB; é preciso quebrar o
  texto traduzido para a largura da janela (o extrator/reinsersor pode fazer isso com a tabela de
  larguras).
- **Nomes de monstro**: são `u8 name[8]` dentro de estruturas que vão para o save. Opções:
  (a) abreviar em 8 letras, ou (b) mostrar o nome a partir de uma tabela maior por ID de
  monstro, sem mexer na estrutura salva (recomendado, mantém o formato do save).
- **Memória**: os três overlays são carregados no mesmo endereço (`0x80097800`). O `CHESS.BIN`
  termina em `0x80119780` e as falas (`CHSRF*.BIN`) são carregadas em `0x8011A000`: sobram só
  ~2 KB. Crescimento de texto no CHESS precisa ser compensado (mover textos para os `CHSRF`,
  comprimir ou mudar o endereço de carga das falas). O `ETC.BIN` termina em `0x800B3D5C` e o
  `RAISE.BIN` em `0x801062D4`: há folga, mas é preciso confirmar no emulador quais buffers o jogo
  usa nessa região em cada modo. O `YUUGI.EXE` tem pouco texto e o BSS dele encosta no overlay,
  então não deve crescer.

### 6. Texto desenhado como imagem

Títulos, botões e logotipos que estão em imagens dos `*.CVT` precisam de um conversor CVT ↔ PNG
(extrair com o descompressor já conhecido, editar, reinserir sem compressão) e de um levantamento
tela a tela de quais imagens têm texto.

### 7. Disco

- Gerar os arquivos novos (`YUUGI.EXE`, overlays, `CHSRF*`, `FIRST.CVT`, CVT editados).
- Remontar a imagem (BIN/CUE, Mode 2/2352, com EDC/ECC) usando uma ferramenta externa, por exemplo
  mkpsxiso. Não copiar código de terceiros com licença incompatível para o repositório.
- Se algum arquivo mudar de tamanho ou de LBA, regenerar a tabela de carga no YUUGI.EXE a partir
  do novo catálogo.
- O título do save no cartão de memória (cabeçalho do bloco, em Shift-JIS) pode ser traduzido
  também.

### 8. Voz e vídeo

As falas com 0xFFE0 tocam voz em japonês (XA). A tradução vira legenda: o texto já aparece na
janela junto com a voz. Os vídeos `*.STR` são logotipos.

### 9. Testes

- Emulador (por exemplo DuckStation) passando por todas as telas: título, criação, batalha contra
  cada adversário, cartão de memória (salvar/carregar), troca e créditos.
- Conferir estouro de molduras, quebra de linha e nomes longos.
- Manter `make check` do `main` com os 5 SHA-1 originais em todo commit.

## Ordem sugerida

1. Tabela de glifos completa + extrator → planilha com todo o texto em japonês.
2. Variante de build (`LANG`) que reinsere o texto sem mudar nada e reproduz o original (teste de ida e volta).
3. Fonte latina com minúsculas e acentos nos índices de kana + largura variável.
4. Tradução do `ETC.BIN` (menus) primeiro: é pequeno, todo em C e exercita tudo.
5. Depois `RAISE.BIN`, `CHSRF*` e `CHESS.BIN` (com a questão de memória), e por fim as imagens.
6. Remontagem do disco + patch.

## O que ainda falta na decompilação

Para traduzir, nada bloqueia: todas as rotinas que tocam texto estão em C. Os 8 trechos que
restam em assembly (6 no YUUGI.EXE, 2 no SLPM) e as funções que ainda não casam byte a byte (mas
têm equivalente testado) não impedem relinkar. Só seria preciso convertê-los se a tradução
tivesse de alterá-los.
