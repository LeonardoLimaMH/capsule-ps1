# Guia para traduzir o jogo para outro idioma

Este guia junta o que foi preciso descobrir para fazer o inglês (`en`) e o português do Brasil (`pt`). Quem for
fazer outro idioma deve começar por aqui; os detalhes de cada descoberta estão no [README](README.md) (fases 1 a 7).

Regra de ouro: **nada do jogo vai para o git.** Só o texto traduzido, as coordenadas das imagens e as ferramentas.
O jogo, o BIN traduzido e a planilha japonesa (`traducao/work/`) ficam na máquina de quem traduz.

## 1. O que existe para cada idioma

| Arquivo | O que é |
|---|---|
| `textos/<xx>.tsv` | todo o texto: `id` (`arquivo:endereço`), `texto`, `nota`. Uma linha por texto do jogo |
| `textos/imagens_<xx>.py` | palavras que são imagem (títulos, botões, menus desenhados): onde apagar, o que escrever, como reapontar os sprites |
| `ferramentas/idioma.py` | ajustes de código por idioma: `FIXO_IDIOMA`, `TROCA_FORA`, `TROCA_EXTRA`, `TITULO_SAVE` |
| `Makefile` | `./run.sh make -f traducao/Makefile IDIOMA=<xx>` gera `build/lang-<xx>/` |

Para começar um idioma novo:

1. Copie `textos/en.tsv` para `textos/<xx>.tsv` e traduza só a 2ª coluna. Os códigos entre `<>` e `{n}` ficam
   como estão (ver a seção 3). Partir do inglês é mais fácil que do japonês, e o inglês já resolveu os casos difíceis
   (textos montados pelo código, espaços para números, nomes).
2. Copie `textos/imagens_en.py` para `textos/imagens_<xx>.py` e troque as palavras. É aqui que mais aparece
   "não cabe": meça antes com `ferramentas/medir.py` (seção 5).
3. Em `idioma.py`, acrescente o idioma em `TITULO_SAVE` (nome do save no cartão, em Shift-JIS de largura cheia) e, se
   preciso, em `FIXO_IDIOMA` / `TROCA_FORA` / `TROCA_EXTRA` (seção 4).
4. Gere com `python3 traducao/ferramentas/inserir.py --idioma <xx>` e leia os avisos. O build tem de terminar sem
   nenhuma linha `PROBLEMA`.
5. Monte o disco (`disco.py`) e teste no emulador tela por tela (seção 7).

## 2. A fonte: o limite que manda em tudo

O jogo desenha cada glifo numa célula fixa (14 px na fonte grande, 10 px na pequena) e não sabe o que é uma letra
latina. A tradução põe **duas letras em cada glifo** ("par") e usa os índices de kana e kanji, que deixam de servir.

- **Orçamento:** cerca de **765 pares diferentes** no total (inglês: 763; português: 762). Cada combinação de duas
  letras que aparece no texto custa um par: "ca", "a ", " c" são três pares. O `inserir.py` para com
  "faltam índices para o par 'xy'" quando acaba.
- **Pares u8:** textos de 1 byte por glifo (nomes de monstro, espécie, tipo, estado, apelidos) só alcançam os índices
  abaixo de 256, e lá cabem **210 pares**. É o primeiro limite a estourar.
- **Fonte pequena:** só os índices abaixo de 288 existem nela. Os pares desses índices são repetidos em miniatura.
- **Acentos custam pares.** Cada letra acentuada multiplica as combinações. No português ficaram só **ã ç é ê õ Ã Ç
  É Ê** e as palavras inteiras **está, Está, já, Já**; os outros acentos (á, à, â, í, ó, ô, ú) saíram. Escreva a
  tradução com todos os acentos e use `ferramentas/acentos.py` para tirar os que não couberem: a escolha fica
  reversível.
- **Letras largas:** palavras escritas **inteiras em maiúsculas** (ON, OFF, EXIT, "©1998 KONAMI") usam as letras
  A–Z originais, uma por célula, sem gastar par. No meio de uma frase elas destoam, então só valem quando o texto todo
  é maiúsculo. Os apelidos das peças usam só letras largas (veja a seção 3).
- **Quando faltar par:** reescreva a frase com palavras que só usem pares existentes (o par usado uma vez só é o
  melhor alvo), mude a grafia de um nome ou passe uma palavra curta para maiúsculas. Um script que conte em quantos
  textos cada par aparece ajuda a achar os alvos.

## 3. Limites do texto (`<xx>.tsv`)

Uma célula = 2 letras. Os números abaixo são células.

| Onde | Limite | Observação |
|---|---|---|
| Falas dos adversários na batalha (CHSRF) | 17 por linha, 3 linhas | quebra automática; passou de 3 linhas, vira página nova (`<P>`) |
| Mensagens do ETC (fora da batalha) | 21 × 3 | |
| Falas dos adversários no ETC (janela com retrato) | **17** × 3 | `idioma.DIALOGO_ETC`: com 21 a linha saía da janela |
| Mensagens do criadouro (RAISE) | 16 × 3 | |
| Mensagens do chess (CHESS) | 21 × 3 | |
| Mensagens do YUUGI (cartão de memória) | 15 × 2 | |
| Mensagens com ponteiro | podem crescer | `realocar.py` reparte o espaço somado das originais |
| Rótulos de tamanho fixo (menus, botões de texto) | o tamanho do japonês | o `inserir.py` avisa quando passa |
| Nome do monstro (YUUGI) | 8 células = 16 letras | a lista do ETC tem 9. Nomes longos da Yugipedia foram encurtados |
| Nome da técnica / descrição | 8 / 32 células | |
| Objetos do jardim | 5 células | "Pit Trap", "Snow Hut" |
| Cores do ovo | número **ímpar** de letras | o código emenda "cor + ovo": a última célula precisa trazer o espaço |
| Apelidos das peças | até 8 letras, **só maiúsculas** | aparecem na fonte pequena do chess, que só tem as letras largas |
| Tribos (YUUGI `8006D60C`) | 5 células cada, fonte pequena | |

Códigos que aparecem no texto:

- `<FIM>` fim, `<N>` linha nova, `<P>` página nova, `<VOZ:xxxx>` voz, `<E1>`, `<ED>`, `<F1:n>`: copie como estão.
- `<@n>` começa o resto do texto na unidade `n`. Serve para listas com itens de tamanho fixo e para deixar espaço onde
  o código escreve um número ("Field 1", "In slot N:").
- `{n}` é um glifo pelo número (símbolos como ○ □ △ ×).
- Um espaço no começo do texto desloca a divisão em pares meia célula. Às vezes é o que evita um par novo; às vezes
  dá recuo visível (foi o caso de " Pitfall" na lista do jardim).

Linhas que não podem ficar vazias: `yuugi:8006D7F0` é um espaço de propósito (fim de frase japonesa). Um script que
"limpe" linhas vazias quebra a frase do cartão de memória.

O aviso "**128 textos ainda em japonês usam glifos trocados**" é esperado: são moldes e dados que o código reescreve
antes de desenhar. Se o número subir, algum texto ficou sem tradução.

## 4. Lugares que não são óbvios

Tudo isto foi achado testando no emulador. Um idioma novo já herda as correções, mas precisa traduzir as palavras
envolvidas e conferir que cabem.

**Texto que o código monta com glifos fixos** (não está em nenhum texto da planilha; fica em `idioma.py`):

| O que aparece | Onde está | Como o idioma muda |
|---|---|---|
| "Oh, no!" antes do nome do monstro que fugiu | RAISE, 4 instruções | `FIXO_IDIOMA`: um par por instrução ("Ah", ", ", "nã", "o!") |
| " UP "/"DOWN" e "for N turns" no estado do atributo | CHESS, 11 instruções | `FIXO_IDIOMA` (" SOBE "/"DESCE ", "por N turnos") |
| "第" antes do número do campeão, "匹" depois do número do Zoo, "／" na ficha da peça | `DADO_FIXO` | pares " #", vazio, "/ " |
| Nome do campo e "Miss" | `CODIGO_TROCA` | passam da fonte pequena para a grande |
| "Monster No.N" (monstro sem apelido) | `CODIGO_TROCA` | o dígito vai para o fim |
| "Save"/"Load" + resto da frase no cartão de memória | `CODIGO_TROCA`, `TROCA_FORA`, `TROCA_EXTRA` | a posição do resto da frase depende do tamanho do rótulo em cada idioma. No inglês ("Save"/"Load", 2 células) a frase vem uma célula antes. No português ("Salvar"/" Abrir", 3 células) fica na posição original, e onde só aparece "Abrir" tudo volta meia célula |

**Tabelas que a extração automática não via** (já estão no `extrair.py`, mas mostram o tipo de coisa que escapa):
objetos do jardim, opções do YUUGI (Som, Voz, Mono/Estéreo), apelidos padrão e das 49 peças da CPU, ON/OFF de largura
cheia, a pergunta "Está certo?" (u8), os estados do monstro, "não pôde reviver", "Caiu numa casa de dano", "No slot N:".
Sintoma típico: texto japonês aparecendo como **pares de letras aleatórios** ("inng", "huetpe"). Para achar a tabela,
procure na RAM os bytes do que aparece na tela.

**Moldes:** alguns "textos" são buffers que o código preenche (atributo + número + SOBE/DESCE, cor do ovo). Estão no
`revisao.tsv` como não texto; traduzir o molde não adianta.

**Teclado do apelido:** a tabela das teclas fica no `RAISE.BIN` (0x58BA0, 3 páginas de 7 × 17). Kana e minúsculas
não funcionam (o apelido é u8 e aparece na fonte pequena), então as 3 páginas são A–Z, `! ? . - & ♥ ☆` e 0–9
(`idioma.teclado`). ！？。ー guardam os pares "! ", "? ", ". ", "- ": por isso as peças bloqueadas do jardim
(？？？？) saem "? ? ? ?" e as vagas do nome saem como traços.

**Fontes:** a fonte vem do `FIRST.CVT`, mas o `V_ASC.CVT` sobe outra cópia nas mesmas páginas durante a batalha.
O `inserir.py` grava os pares nos dois.

**Imagens:**

- **Pacotes:** `CHESS3.CVT`, `RAISE3.CVT` e `END1.CVT` são vários CVT colados, e o jogo usa cada parte num endereço
  fixo. São montados a partir das partes traduzidas, sem mudar offset nem tamanho. O `RAISE2` também é lido em
  endereços fixos: se um CVT for compactado, o Breed trava em "Now Loading".
- **CVT dentro do executável:** a tela de Load Game do título usa uma cópia do `OPT_DT.CVT` dentro do `YUUGI.EXE`
  (`imagens.EMBUTIDOS`).
- **Páginas que ficam na VRAM de uma tela para outra:** no tabuleiro do chess, as páginas 832..928,128 que estão na
  VRAM são as do `CH_SEL.CVT` (a tela de escolha de campo e peças), não as dos arquivos do chess. O botão "Pôr Peças"
  / "Set Pieces" precisou ficar numa área vazia nos três arquivos (CHESS, CHESS_A e CH_SEL) e ser copiado para os
  três (`COPIAS`). Na Batalha Livre a tabela de sprites é a do `CHESS.CVT`, que não tem a página 928,128 (só um
  registro de referência, flag `0x400`): as partes do botão são reapontadas à mão (grupo `partes`).
- **Páginas residentes do FIRST:** 928,0, 960,0 e 992,0 ficam carregadas o jogo todo. Frases de vários arquivos são
  montadas com pedaços delas (Dica, Aviso, Sim/Não, telas de salvar).
- **Pedaços compartilhados:** "パーツ" e outras frases usam letras de uma página que outras frases também usam. Em vez
  de apagar, a parte do sprite passa a recortar um pixel transparente (grupo `sprite` com `tam=(1, 1)`).
- **Número desenhado pelo código ao lado de um rótulo:** "Left: 6"/"Falta 6" e "Passe: 3" têm o número num x fixo.
  O rótulo tem uns 21 px antes do número; mais que isso, a última letra fica coberta.
- **Páginas com japonês que não aparecem:** "パーツかえ", páginas de revista, moais, "キャラクターセレクト(仮)", kanji
  dos créditos. Nenhum sprite usa; não perca tempo com elas.
- **Pendente nos dois idiomas:** a linha de copyright do título (imagem do OPENING).

## 5. Como escrever as imagens (`imagens_<xx>.py`)

- **Meça primeiro:** `python3 traducao/ferramentas/medir.py "Pôr Peças" "Falta"` dá a largura em cada fonte e gap.
  `g1:49x13` = fonte grande, gap 1, 49 × 13 px. A palavra tem de caber no retângulo (`rets`) e no recorte do sprite.
- **Gap 0 na fonte pequena** junta as letras ("Falta" vira "Fota"). Prefira uma palavra mais curta com gap 1.
- **Tipos de grupo:** `pagina`+`rets`+`texto` (apaga e escreve), `relayout` (frases montadas com pedaços: apaga,
  desenha e reaponta as partes), `sprite`+`pos`/`tam` (move ou recorta uma parte), `partes` (reaponta partes para
  um lugar dado), `pecas`/`frase` (pedaços na página residente do FIRST).
- **`relayout` com `extra`:** a área extra precisa estar vazia **em todos os arquivos que sobem aquela página da
  VRAM**, e nenhuma parte de sprite pode recortá-la. Confira com `Arquivo.partes()`. No português, a área extra do
  CH_SEL em 896,128 colidia com o "Pôr Peças" do CHESS_A e o botão mostrava "Campodem Orc".
- **Pixel transparente:** o canto (u, v) de cada área limpa pelo `relayout` fica sempre vazio. É para lá que apontam
  as partes escondidas.
- **`COPIAS`:** copia uma área de um CVT para outro que sobe a mesma página. Por padrão o destino é refeito a partir do
  disco (para não crescer) e depois as mudanças de sprite são aplicadas de novo. Com `{"refazer": False}` a cópia é
  feita sobre o arquivo já traduzido (necessário quando o destino teve `relayout`).
- Acentos nas imagens funcionam (Não, Peças, Opções, Coleção).
- Duas palavras na mesma página: se uma não couber, tente outra página livre do mesmo arquivo antes de encurtar.

## 6. Escolhas de tradução que ajudam

- Mesmo sentido do inglês, sem tradução literal. Nos menus, a palavra curta ganha (Dados, Mão, Volta, Pula).
- Termos curtos e já usados no texto saem de graça na fonte. Antes de inventar sinônimo, veja se a palavra já existe.
- Nomes de monstro: no português ficaram os do inglês (Yugipedia). Adaptar nomes é outra etapa.
- Alguns termos ficaram em inglês de propósito, por espaço ou por serem comuns nos jogos: Slot, HP, Enka, Metal, TV,
  ON/OFF.
- Conjunto de títulos de campo, tribos e tipos: mantenha consistência entre o texto e as imagens (Tribo/Tipo/Golpe
  aparecem nos dois).

## 7. Testar

- **Disco:** `python3 traducao/ferramentas/disco.py --original "<jogo>.bin" --build build/lang-<xx> --saida "<saída>.bin"`
  e um `.cue` com `FILE "<saída>.bin" BINARY / TRACK 01 MODE2/2352 / INDEX 01 00:00:00`. Feche o emulador antes:
  o Windows não deixa regravar o BIN aberto.
- **DuckStation com MCP** (fork `sadnescity/duckstation`, `127.0.0.1:2346/mcp`): `press_button`, `take_screenshot`,
  `save_state`/`load_state`, `read_memory`, `dump_vram`, `breakpoint`. Deixe minimizado e mudo
  (`OutputMuted = true` no `settings.ini`).
- **Save states guardam a RAM e a VRAM** da versão em que foram feitos. Depois de trocar o BIN, faça um boot limpo;
  um save state antigo mostra a fonte antiga, e o jogo pode ler arquivos no lugar errado se os tamanhos mudaram.
- **Navegação:** a abertura varia de duração (às vezes entra a demonstração). Tire um print antes de cada sequência
  longa de botões, senão o roteiro acaba em outra tela.
- **Telas para conferir:** título, Novo/Abrir Jogo, cartão de memória (salvar, abrir, sem dados), menu de modos com as
  descrições, Criação (menus, comida, itens, música, dados, jardim, escolha de ovo, base, peças, conselhos, opções do
  sistema), Batalha (Campanha, Livre, 2P, ajustes, campo, lado e ordem, escolha das peças, roleta, tabuleiro com
  "Pôr Peças", menu Mover/Atacar/Golpe/Fim, painel da peça, contador de passes), Coleção (Ver Peças, Ver Monstros,
  Meus Ovos, Zoo de Monstros), Opções, teclado do apelido, final.
- **Investigar um defeito:** bissecção (BIN com só um arquivo traduzido), breakpoint em `func_8001F1A8` (desenho de
  rótulos), dump da RAM e busca dos bytes da tela, dump da VRAM para ver qual arquivo deixou a página carregada.

## 8. Antes de cada commit

```sh
python3 traducao/ferramentas/inserir.py --idioma en      # sem PROBLEMA
python3 traducao/ferramentas/inserir.py --idioma pt      # sem PROBLEMA
python3 traducao/ferramentas/inserir.py --idioma <xx>    # sem PROBLEMA
./run.sh make -f traducao/Makefile IDIOMA=jp             # "verificação OK": o japonês volta byte a byte
./run.sh make                                            # os 5 SHA-1 [OK]
```

Mudou uma ferramenta? Gere os outros idiomas de novo e confira que eles não mudaram sem querer. Se mudaram de
propósito (correção que vale para todos), teste no emulador também.
