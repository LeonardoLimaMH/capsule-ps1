# Tradução (inglês, depois português)

Trabalho separado da decompilação: fica no branch `traducao` (pasta de trabalho
`~/capsule-ps1-traducao`, um `git worktree` do repositório). O `main`, os 5 SHA-1 e a cópia dos
agentes não mudam. De tempos em tempos este branch puxa o `main` (merge), nunca o contrário.

Regras:

- **Nada do jogo no git.** O texto japonês extraído, as folhas da fonte e qualquer arquivo gerado a partir
  do disco ficam em `traducao/work/` (ignorado). Versionamos só ferramentas, tabelas de índices
  e, mais tarde, o texto **traduzido** e o patch.
- A tradução é **adaptada**: mantém o sentido e o tom de cada personagem, cabe no espaço da
  janela/memória e não quebra o jogo. Não precisa ser literal. Trechos com dúvida de sentido ficam
  marcados na coluna `nota` para revisão.
- O build normal deste branch continua gerando os 5 executáveis idênticos ao original (`make`).

## Fases

| # | Fase | Situação |
|---|---|---|
| 0 | Preparação: branch e pasta separados, estrutura `traducao/` | feita |
| 1 | Inventário: tabela de glifos completa e extração de todo o texto para planilha | feita (ver abaixo) |
| 2 | Ida e volta: reinserir o japonês sem mudanças e o jogo sair idêntico; opção de idioma no build | feita (ver abaixo) |
| 3 | Fonte latina: minúsculas, acentos, letras estreitas, quebra de linha automática | feita (ver abaixo) |
| 4 | Tradução em inglês, por blocos (ETC, RAISE, CHSRF/CHESS, nomes) com glossário | feita (ver abaixo) |
| 5 | Imagens com texto (CVT) e nome do save no cartão de memória | |
| 6 | Disco, patch (xdelta/PPF) e testes no emulador | |
| 7 | Português (reaproveita tudo) | |

## Ferramentas (`traducao/ferramentas/`)

| Arquivo | O que faz |
|---|---|
| `glifos.py` | tabela índice de glifo → caractere e códigos de controle; `decode()` |
| `kanji_first.tsv` | transcrição dos kanji (glifos 243..895); coluna 3 = `?` quando há dúvida |
| `extrair.py` | extrai todo o texto para `traducao/work/textos_jp.tsv` |
| `codigo.py` | liga cada texto ao código: funções que o usam, tabelas de ponteiros, `n` das chamadas de desenho |
| `inserir.py` | reinsere o texto (japonês ou tradução) nos arquivos do build -> `build/lang-<idioma>/` |
| `../Makefile` | build com idioma: `./run.sh make -f traducao/Makefile [IDIOMA=en]` |
| `revisao.tsv` | correções manuais da classificação texto / não texto |
| `contexto.py` | mostra cada glifo dentro das frases (para conferir kanji) |
| `fonte.py` | lê as páginas da fonte dos `.CVT` e gera folhas PNG numeradas (precisa de Pillow) |
| `fonte_latina.py` | desenho da fonte latina (próprio do projeto): letras, acentos do PT, pontuação; gera as células |
| `idioma.py` | texto traduzido -> células de duas letras, quebra de linha, escolha dos índices, páginas da fonte |
| `cvt.py` | lê e regrava arquivos `.CVT`; compressor LZ compatível com o do jogo (`func_8001A8C0`) |
| `previa.py` | desenha textos como o jogo, a partir dos arquivos gerados (confere sem emulador; precisa de Pillow) |

Uso, na raiz do worktree:

```sh
./run.sh make -f traducao/Makefile                 # build + reinserção do japonês + verificação byte a byte
./run.sh make -f traducao/Makefile IDIOMA=en       # build + traducao/textos/en.tsv -> build/lang-en/
python3 traducao/ferramentas/extrair.py            # -> traducao/work/textos_jp.tsv
python3 traducao/ferramentas/contexto.py traducao/work/textos_jp.tsv 349 350
python3 traducao/ferramentas/fonte.py disc/MASTER/CDROM/FIRST.CVT --de 243 --ate 322 --saida traducao/work/f.png
python3 traducao/ferramentas/inserir.py --idioma en --traducao traducao/work/en_teste.tsv --saida build/lang-teste
python3 traducao/ferramentas/previa.py --dir build/lang-teste --ids etc:800B294C chsrf1:8011A05C --saida traducao/work/p.png
```

## Fase 1: o que descobrimos

### A fonte

- A fonte usada no jogo todo é a do **`FIRST.CVT`** (entrada 0 da tabela de carga, lida no boot), e
  não a do `V_ASC.CVT`. O `V_ASC.CVT` é uma versão antiga, igual no começo, que nem está na tabela
  de carga. Com o `FIRST.CVT`, nenhum texto do jogo cai num glifo vazio.
- Glifos 0..809 (páginas 0..9, VRAM x=320..608): kana, A–Z, 0–9, símbolos e **567 kanji** (243..809).
- Glifos 810..895 (páginas 10..11, x=768/800): só os **créditos** usam, com a página carregada pelos
  `END*.CVT` (☆ de 遊☆戯☆王 e nomes da equipe).
- Os kanji **não** estão em ordem JIS: seguem a ordem em que aparecem no roteiro. Por isso foram
  transcritos olhando cada glifo e confirmados pelo contexto (勝負, 先攻/陣地, 相手, 箱庭...).
- Restam 38 glifos com dúvida; quase todos não aparecem em nenhum texto (só na tabela de teste da
  fonte do YUUGI.EXE) ou são nomes próprios dos créditos.
- Há espaço livre: as páginas 10..11 ficam vazias fora dos créditos, e a fonte tem índices sem uso.
  Isso vai ajudar na fase 3, a da fonte latina.

### Onde está o texto e quanto é

Contagem só dos textos com confiança alta (glifos sem contar códigos de controle):

| Origem | Tipo | Textos | Glifos | Kanji |
|---|---|---|---|---|
| CHSRF1..8 | falas dos adversários (com voz) | 376 | 5.469 | 861 |
| ETC.BIN | mensagens (falas fora da batalha, descrições dos monstros) | 196 | 6.982 | 1.058 |
| ETC.BIN | rótulos (menus, cartão de memória, troca, nomes, créditos) | 164 | 1.846 | 387 |
| RAISE.BIN | mensagens do modo de criação | 303 | 3.954 | 763 |
| RAISE.BIN | rótulos | 7 | 76 | 16 |
| CHESS.BIN | mensagens e rótulos da batalha, tutorial | 60 | 1.206 | 147 |
| YUUGI.EXE | rótulos (cartão de memória, ovos, descrições de técnicas) | 287 | 3.951 | 728 |
| YUUGI.EXE | nomes dos monstros (u8, 8 letras) | 103 | 536 | 0 |
| YUUGI/ETC/CHESS | tipos, estados, sim/não, rótulos u8 | 12 | 52 | 0 |
| **Total** | | **1.508** | **~24.000** | **~3.960** |

Formatos encontrados:

- **u16 com códigos**: `0xFFEE` fim, `0xFFF0` linha, `0xFFEB` página, `0xFFE0 n` voz,
  `0xFFF1 n`, `0xFFE1`, `0xFFED` (cabeçalho das falas).
- **Rótulos u16 de tamanho fixo**, sem terminador: o tamanho está no código (argumento `n`).
- **u8** (só kana, A–Z, dígitos e símbolos, sem kanji): nomes dos monstros (tabela em
  `0x80063940`, 103 registros de 60 bytes), tipos (ガッツ/インテリ/クール), estados (げんき, はらぺこ...).
- **Técnicas** (YUUGI.EXE, `D_8006B1FC`): registros com nome e descrição de tamanho fixo, um colado no
  outro. Na fase 2 é preciso separar pelo tamanho do registro.

### Limites conhecidos do inventário

- A classificação texto / não texto é automática (heurística + `revisao.tsv`). As linhas `baixa`
  continuam na planilha. Na fase 2 o inventário fecha de vez: cada texto é ligado à função que
  o desenha e ao tamanho usado no código.
- Alguns rótulos do RAISE ficam dentro de símbolos grandes e saem como `baixa`.
- Texto desenhado como imagem (títulos, botões) não entra aqui; é a fase 5.

## Fase 2: ida e volta

- `glifos.encode()` é o inverso exato de `decode()`. Caracteres que existem em dois glifos (発, 変, 間...)
  usam o mais comum, e o outro aparece como `{n}`. Pular (`0xFFFF`) aparece como `<FFFF>`.
- `inserir.py --idioma jp --verificar` converte o texto da planilha (não os códigos) de volta para bytes
  e grava nos arquivos do build. Resultado: **6.914/6.914 linhas voltam exatas e os 13 arquivos**
  (YUUGI.EXE, SLPM, ETC, RAISE, CHESS e CHSRF1..8) **saem idênticos ao disco**.
- As traduções ficam em `traducao/textos/<idioma>.tsv` (`id`, `texto`, `nota`), versionadas e só com o
  texto traduzido. Id ausente ou texto vazio = mantém o japonês.
- O inserir avisa e não grava: caractere que não existe na fonte (por enquanto, minúsculas), texto
  maior que o espaço original, ou kanji num campo u8.
- Teste com uma tradução de exemplo: はじめから virou START no ETC.BIN; CONTINUE (8 em 5) e
  uma frase com minúsculas foram recusados com aviso.

Ligação de cada texto ao código (colunas `uso` e `desenho` da planilha), nos 1.627 textos confiáveis:

| Como o jogo chega ao texto | Textos |
|---|---|
| tabela de ponteiros (mensagens) | 731 |
| arquivos de falas CHSRF (tabela própria) | 376 |
| tabela de campos fixos (nomes, técnicas, tipos, estados) | 321 |
| referenciado por função | 124 |
| desenhado direto por `func_8001F1A8` (com `n` conhecido) | 75 |

Tabelas novas: técnicas (`Mon88`, `0x8006B2A4`, 103 registros de 88 bytes: nome u16[8] + 8 bytes de
parâmetros + descrição u16[32]).

O que isso permite nas próximas fases:

- **Mensagens** (via ponteiros): podem crescer, porque basta mover o texto para um espaço livre e
  trocar o ponteiro na tabela.
- **Rótulos desenhados com `n` fixo**: o tamanho vem do código. Para crescer, é preciso mudar o
  `n` no C deste branch.
- **Campos fixos** (nome do monstro com 8 letras, técnica com 8, descrição com 32): ou a tradução cabe,
  ou é preciso uma tabela maior em outro lugar.

## Fase 3: fonte latina

O jogo desenha cada glifo numa célula fixa e avança sempre o mesmo tanto (14 px na fonte grande, 10 px na
pequena), em várias funções (`func_8001E4A4` das janelas de mensagem, `func_8001F1A8` dos rótulos e outras em
ETC/RAISE/CHESS). Mudar esse avanço exigiria mexer no código do YUUGI.EXE, e os overlays usam endereços fixos dele.

Solução, **sem mudar nenhum código do jogo**:

- **Duas letras por glifo.** Cada glifo novo da fonte grande traz duas letras de meia largura (7 px: traço de até
  5 px e contorno). O texto latino ocupa metade das células, e todo campo de tamanho fixo comporta o dobro de letras
  (nome de monstro com 8 unidades: 16 letras; descrição de técnica com 32: 64 letras).
- **Índices de kana e kanji.** Os pares usados na tradução ocupam os índices de kana (1..165) e de kanji (243..809, menos as
  mãos 802..804), que não servem na versão traduzida. Os textos u8 (nomes de monstros, tipos, estados) só alcançam
  1..255, e por isso os pares deles vão primeiro para os índices de kana. Ficam como no original o espaço, ー 〜, A–Z e 0–9
  de largura cheia (o jogo desenha números com 194..203), os símbolos ☆ ♡ → ← ↓ etc. e as mãos. Esses podem ser
  usados no texto traduzido.
- **Capacidade.** Medida num texto em inglês de 60 mil letras: cerca de 600 pares diferentes, para 729 índices
  livres. No teste deste branch, 18 textos usaram 139 pares.
- **Fonte.** O desenho é próprio, não foi copiado de outra fonte: minúsculas, maiúsculas, dígitos, pontuação e
  acentos do português (á à â ã é ê í ó ô õ ú ç e as maiúsculas). O contorno e o degradê imitam a fonte original.
  Na fonte pequena (rara: só dois rótulos conhecidos) vai uma letra por célula.
- **FIRST.CVT novo.** As páginas mudadas são comprimidas de novo, e todos os ponteiros internos do arquivo são
  corrigidos. O nosso compressor gera arquivos menores que o original (93.340 -> 84.884 bytes no teste), então a
  fonte não ocupa mais memória.
- **Quebra de linha automática.** Usa a largura de cada tipo de janela, medida no texto japonês (falas CHSRF: 17
  células, 3 linhas; mensagens do ETC: 21×3; RAISE: 16×3; CHESS: 21×3). Um `<N>` escrito à mão é respeitado. Quando
  o texto passa das linhas da janela, a quebra vira `<P>` (página nova).

No arquivo de tradução se escreve texto normal, com os códigos entre `<>` iguais aos da planilha, por exemplo
`<VOZ:802F><E1><F1:0><ED>Alright! My turn!<FIM>`.

Resultado do teste (18 textos de tipos diferentes; `previa.py` desenha a partir dos arquivos gerados):
- nomes de monstros, técnicas, menus e falas curtas foram gravados;
- quatro falas e mensagens longas não couberam no espaço original. Para isso, a fase 4 vai mover essas mensagens
  para espaço livre e trocar o ponteiro, como previsto na fase 2;
- o build japonês continua idêntico: 5 SHA-1 e os 13 arquivos.

Limites conhecidos:
- **Glifos trocados.** Um texto que ficar em japonês na versão traduzida pode mostrar letras no lugar de kana ou kanji, porque os glifos foram
  trocados. O `inserir.py` avisa quantos são. Na tradução completa, isso deve chegar a zero.
- **Código do jogo.** Se o código desenhar algum kana ou kanji por número fixo, fora dos textos, isso só aparece
  no teste em emulador (fase 6).
- **Tamanho no disco.** O tamanho do FIRST.CVT no disco muda. Montar o disco é a fase 6.

## Fase 4: tradução em inglês

Texto em `traducao/textos/en.tsv` (1494 textos). A tradução é adaptada: mesmo sentido, cabendo no espaço do jogo.
Personagens com os nomes da versão ocidental (Yugi, Joey, Téa, Mokuba, Bakura, Grandpa, Kaiba, Yami).

Como o texto foi encaixado:
- **Mover e trocar ponteiro.** Mensagens alcançadas só por tabela de ponteiros são redistribuídas no espaço somado
  das originais (`realocar.py`). As falas CHSRF regravam o arquivo inteiro. O YUUGI guarda o endereço da tabela de
  cada CHSRF (`D_80065310[0..7]`), e o `inserir.py` corrige esse endereço.
- **Meio espaço.** Na janela de mensagem, `<FFEF>` avança 7 px. `idioma.resolver` escolhe onde usar para repetir
  mais pares.
- **Posições fixas.** `<@n>` começa o texto na unidade `n`. Serve para listas com itens de tamanho fixo e para
  lugares onde o código escreve um número.
- **Glifos escritos pelo código.** Alguns textos são montados pelo código com glifos de número fixo. No build traduzido
  são trocados (só no `build/lang-en`; o build japonês não muda):
  - `idioma.CODIGO_FIXO`: o número da instrução vira o índice do par. RAISE "Oh, no!" (monstro fugiu) e CHESS
    "UP/DOWN for N turns";
  - `idioma.DADO_FIXO`: "第" do campeão vira " #";
  - `idioma.CODIGO_TROCA`: nome do campo (ETC) e "Miss" (CHESS) passam para a fonte grande; "Monster No.N"
    (RAISE, monstro sem apelido) põe o dígito no fim;
  - `idioma.TAMANHOS` / `CAMPOS_ETC`: tabelas de tamanho (terrenos do canteiro) e nomes de campo reempacotados com
    ponteiro, tamanho e x recalculados;
  - dígito do canteiro nos conselhos do RAISE: posição em `D_80078BF0` do YUUGI.
- **Cor do ovo.** O código emenda "cor + egg ...". As cores têm número ímpar de letras, para a última célula já trazer
  o espaço.

Fonte: 794 pares, o limite (os índices de kana e kanji livres). Os textos u8 (nomes de monstros, tipos, estados) usam
quase todos os 243 índices abaixo de 256. Uma mudança no inglês que crie pares novos precisa economizar em outro
lugar. Para isso, trocar recuos ou palavras, como foi feito nos créditos.

Ficaram em japonês:
- dados que não são texto;
- buffers que o código reescreve inteiros (o estado de atributo do CHESS, as mensagens de ovo e de "não reviveu").

O `inserir.py` avisa que eles usam glifos trocados, mas eles não são desenhados como estão.

Para conferir na fase 6 (emulador):
- largura das caixas de dica do CHESS (14 células, estimada);
- espaço entre o número e o texto (dígitos de largura cheia);
- o tamanho final dos CHSRF no buffer de carga.

Leituras de nomes nos créditos que são palpites (kanji com mais de uma leitura). Conferir antes de publicar:
- 眞 建平 (Kenpei Shin);
- 平田 英弘 (Hidehiro Hirata);
- 里吉 洋樹 (Hiroki Satoyoshi);
- 古澤 利久 (Toshihisa Furusawa);
- 宮本 寿一 (Juichi Miyamoto);
- 継岩 直充 (Naomitsu Tsuguiwa);
- 八木 良子 (Ryoko Yagi);
- 武田 冬門 (Fuyuto Takeda);
- 吉倉 英雄 (Hideo Yoshikura);
- 近藤 裕 (Yutaka Kondo);
- 町田 宗治 (Muneharu Machida);
- 草洲 智子 (Tomoko Kusasu);
- 角田 勇気 (Yuki Tsunoda);
- 堀上 敦 (Atsushi Horigami).

## Planilha (`traducao/work/textos_jp.tsv`)

Colunas: `id` (arquivo:endereço), `arquivo`, `simbolo`, `endereco`, `offset` (no arquivo), `tipo`
(`msg`/`rotulo`/`fala`/`nome_monstro`/`tecnica_nome`/`tecnica_desc`/...), `confianca`, `bits` (8/16),
`unidades` (espaço original), `codigos` (hex), `jp` (texto decodificado), `uso`, `desenho`, `en`, `pt`, `nota`.
