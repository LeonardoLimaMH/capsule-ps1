# Tradução (inglês e português do Brasil)

**Para traduzir para outro idioma, comece pelo [GUIA.md](GUIA.md):** limites de cada caixa de texto, lugares que
não são óbvios, como escrever as imagens e como testar.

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

## Situação atual (2026-12-10)

- **Idiomas:** japonês (original, build idêntico), inglês (`IDIOMA=en`) e português do Brasil (`IDIOMA=pt`). Os dois
  traduzidos saem do mesmo código, cada um com o seu `textos/<idioma>.tsv` e `textos/imagens_<idioma>.py`.
- **Feito:** fases 0 a 7. Todo o texto e as imagens com texto estão nos dois idiomas; o português foi testado no
  DuckStation com o save do usuário (ver "Fase 7").
- **Fonte:** inglês com 763 pares, português com 762, de cerca de 765 vagas. Texto novo precisa economizar em outro
  lugar ("Fonte de pares").
- **Falta:** o que está em "Pendente" (fase 6) e em "Fase 7 → Pendente".
- **Garantia:** o build japonês continua idêntico ao original (5 SHA-1 e ida e volta byte a byte), conferido a cada
  commit.

## Como a tradução funciona (visão geral)

Resumo do caminho, para quem chega agora. Os detalhes estão nas fases.

1. **Achar o texto.** O jogo não usa ASCII nem Shift-JIS: cada caractere é um **índice de glifo** de uma fonte em
   imagem (`FIRST.CVT`). Montamos a tabela índice → caractere (`glifos.py`, kanji transcritos à mão) e, com o C
   decompilado, achamos onde cada texto mora e quem o desenha (`extrair.py`, `codigo.py`). Tudo vai para a planilha
   `traducao/work/textos_jp.tsv` (fora do git).
2. **Provar a ida e volta.** Reinserir o japonês da planilha tem que gerar os arquivos idênticos ao disco. Só depois
   disso o texto traduzido entra (`inserir.py --idioma jp --verificar`).
3. **Caber sem mudar código.** O jogo avança sempre uma célula fixa por glifo. Em vez de mexer no código, cada glifo
   novo traz **duas letras** ("pares"). Os índices de kana e kanji, que não servem em inglês, viram pares.
   As palavras só em maiúsculas usam as letras largas originais (uma por célula). Ver "Fonte de pares".
4. **Mover o que não cabe.** Mensagens com ponteiro são redistribuídas no espaço somado (`realocar.py`). Rótulos e
   campos fixos têm de caber no tamanho original.
5. **Imagens.** Títulos e botões são imagens nos `.CVT`. `imagens.py` apaga e redesenha o texto, reaponta sprites e
   regrava o arquivo comprimido (`textos/imagens_en.py` diz o que muda).
6. **Disco.** `disco.py` monta o BIN/CUE com os arquivos novos, corrigindo o ISO9660 e a tabela de carga do YUUGI.
7. **Testar no emulador** tela por tela. O que aparece errado volta para os passos 1–5 (ver as rodadas da fase 6).

Arquivos de tradução: `textos/en.tsv` (texto, um id por linha: `arquivo:endereço`), `textos/imagens_en.py`
(imagens), `ferramentas/revisao.tsv` (o que é ou não é texto). Nada do jogo vai para o git.

## Fases

| # | Fase | Situação |
|---|---|---|
| 0 | Preparação: branch e pasta separados, estrutura `traducao/` | feita |
| 1 | Inventário: tabela de glifos completa e extração de todo o texto para planilha | feita (ver abaixo) |
| 2 | Ida e volta: reinserir o japonês sem mudanças e o jogo sair idêntico; opção de idioma no build | feita (ver abaixo) |
| 3 | Fonte latina: minúsculas, acentos, letras estreitas, quebra de linha automática | feita (ver abaixo) |
| 4 | Tradução em inglês, por blocos (ETC, RAISE, CHSRF/CHESS, nomes) com glossário | feita (ver abaixo) |
| 5 | Imagens com texto (CVT) e nome do save no cartão de memória | feita (falta o que precisa de código, ver abaixo) |
| 6 | Disco, patch (xdelta/PPF) e testes no emulador | BIN/CUE de teste e testes feitos; falta o patch para distribuir |
| 7 | Português do Brasil (reaproveita tudo) | feita: `textos/pt.tsv`, `textos/imagens_pt.py` (ver abaixo) |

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
| `realocar.py` | redistribui mensagens no espaço somado das originais e corrige os ponteiros (fase 4) |
| `imagens.py` | lê páginas e sprites dos `.CVT`, desenha texto em imagem e reaponta sprites (fase 5) |
| `disco.py` | monta o BIN/CUE traduzido a partir do BIN original (fase 6) |
| `../textos/imagens_en.py`, `imagens_pt.py` | o que muda em cada imagem em cada idioma (só o texto traduzido e coordenadas) |
| `medir.py` | mede a largura de uma palavra desenhada como imagem (fonte grande e pequena, gap 0..2) |
| `acentos.py` | tira de um `<idioma>.tsv` os acentos que o idioma não vai usar (economiza pares; reversível) |

Uso, na raiz do worktree:

```sh
./run.sh make -f traducao/Makefile                 # build + reinserção do japonês + verificação byte a byte
./run.sh make -f traducao/Makefile IDIOMA=en       # build + traducao/textos/en.tsv -> build/lang-en/
./run.sh make -f traducao/Makefile IDIOMA=pt       # build + traducao/textos/pt.tsv -> build/lang-pt/
python3 traducao/ferramentas/medir.py "Pôr Peças"   # largura de uma palavra nas imagens
python3 traducao/ferramentas/extrair.py            # -> traducao/work/textos_jp.tsv
python3 traducao/ferramentas/contexto.py traducao/work/textos_jp.tsv 349 350
python3 traducao/ferramentas/fonte.py disc/MASTER/CDROM/FIRST.CVT --de 243 --ate 322 --saida traducao/work/f.png
python3 traducao/ferramentas/inserir.py --idioma en --traducao traducao/work/en_teste.tsv --saida build/lang-teste
python3 traducao/ferramentas/previa.py --dir build/lang-teste --ids etc:800B294C chsrf1:8011A05C --saida traducao/work/p.png
```

## Fase 1: o que descobrimos

### A fonte

- A fonte usada no jogo todo é a do **`FIRST.CVT`** (entrada 0 da tabela de carga, lida no boot). Com ela,
  nenhum texto do jogo cai num glifo vazio.
- **Correção (2º teste em emulador):** o `V_ASC.CVT` também é carregado, nas telas de batalha, e sobe uma segunda
  cópia da fonte nas mesmas páginas da VRAM (kanji um pouco diferentes). Por isso o `inserir.py` grava os pares
  **nos dois** (`FONTES`). Achado com um dump da VRAM durante o chess.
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
  de largura cheia (o jogo desenha números com 194..203; A–Z = 168..193, ver "Letras largas"), os símbolos
  ☆ ♡ → ← ↓ etc. e as mãos. Esses podem ser usados no texto traduzido.
- **Capacidade.** Medida num texto em inglês de 60 mil letras: cerca de 600 pares diferentes, para 729 índices
  livres. No teste deste branch, 18 textos usaram 139 pares.
- **Fonte.** O desenho é próprio, não foi copiado de outra fonte: minúsculas, maiúsculas, dígitos, pontuação e
  acentos do português (á à â ã é ê í ó ô õ ú ç e as maiúsculas). Contorno escuro (índice 0xA) e preenchimento com
  degradê por linha, claro em cima (índices 1..4, `fonte_latina.FAIXAS_G/P`). O primeiro desenho sombreava cada pixel
  pelos vizinhos, como os traços de 2 px do japonês, e com traço de 1 px ficava manchado e escuro nos menus.
  **Fonte pequena (células de 10 px).** Desde o teste da tela de dados do monstro (fase 6), cada par da fonte grande
  com índice abaixo de 288 é repetido no mesmo índice da fonte pequena, em miniatura (duas letras de até 4 px, colunas
  0..3 e 5..8; `fonte_latina.celula_pequena_par`, com m/w/M/W/V estreitos em `PEQUENA_ESTREITA`). Motivo: um mesmo
  texto u8 (espécie, tipo, estado) é desenhado ora com a fonte grande, ora com a pequena, e o byte é o mesmo nas
  duas. Os rótulos escritos só para a fonte pequena (`fonte=pequena`) também usam esses pares.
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

Fonte: ver "Fonte de pares" (fase 6) para o limite atual e como economizar.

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

## Fase 5: imagens com texto e título do save

### Título do save

`idioma.TITULO_SAVE` troca o título do bloco no cartão de memória. Fica no cabeçalho SC do YUUGI, em Shift-JIS de
largura cheia, que é o que o menu do console mostra.

### Como as imagens funcionam

- **Arquivo `.CVT`.** Na seção 1 ficam as imagens: páginas de 128×128 em 4 bpp, comprimidas com LZ, cada uma com um
  lugar na VRAM. A seção 3 tem as paletas e a seção 5 os sprites.
- **Sprite.** Uma lista de partes de 36 bytes. Cada parte tem a posição na tela, um ponteiro para a página, o
  recorte (u, v, w, h), o lugar da página na VRAM e a paleta.
- **Páginas residentes.** Uma página com a flag `0x400` não é carregada pelo arquivo: usa a que já está na VRAM.
  O `FIRST.CVT` deixa as páginas 928,0, 960,0 e 992,0 residentes, e vários arquivos montam frases com elas.
- **Mesmo lugar na VRAM.** Várias páginas podem ocupar o mesmo lugar e são trocadas em momentos diferentes. Por isso
  as ferramentas identificam a página por `(x, y, n)`.
- **Arquivos fora da tabela de carga** (`dados` em `config/disc_files.txt`), como CH_SEL1, CH_SEL2, CONT1 e
  CHESS1, ficaram de fora porque o jogo não os carrega.
- **Pacotes.** CHESS3, RAISE3 e END1 são vários CVT colados, e o jogo usa cada parte num endereço fixo. Eles são
  montados a partir das partes traduzidas, sem mudar offset nem tamanho (ver fase 6).

### Ferramenta (`imagens.py`) e o que se escreve em `imagens_en.py`

O `inserir.py` aplica os grupos de cada `.CVT` e grava só os arquivos que mudaram. As páginas mexidas são
comprimidas de novo e os ponteiros do arquivo são corrigidos. Até agora todos os `.CVT` ficaram menores que os
originais.

Tipos de grupo:

| Grupo | Para quê |
|---|---|
| `pagina` + `rets` + `texto` | apaga uma área e escreve o texto no lugar (alinhamento, margem, fonte grande ou pequena, cores, sombra, texto vertical, traço grosso, brilho em anéis) |
| `relayout` | frases montadas com pedaços de kanji compartilhados: apaga as áreas, desenha cada frase (ou pedaço repetido) uma vez e reaponta as partes do sprite. `extra` usa áreas vazias de outras páginas do mesmo arquivo; `esconder` apaga partes que estão numa página residente |
| `sprite` + `pos` / `tam` | muda a posição e o recorte de uma parte |
| `pecas` + `frase` | os pedaços são desenhados nas áreas vazias da página residente do FIRST, e os sprites de outro arquivo (OPT_DT) passam a apontar para eles |

**Propagação.** Uma página editada vale para toda página com os mesmos pixels originais, em qualquer `.CVT`
(CHESS/CHESS2, RAISE/RAISE2/RAISE3, END1/END2/ENDING). As páginas com `relayout` não se propagam, porque dependem
dos sprites do próprio arquivo.

**A fonte das imagens** é a `fonte_latina.py` com contorno e degradê, e as cores são mapeadas para cada paleta.
Os colchetes `[` `]` existem só nas imagens, porque a fonte do jogo não tem espaço para eles.

### O que já está em inglês

| Arquivo | Telas |
|---|---|
| MODE | menu de modos (Breed Mode, Battle Mode, Options, Collection, Campaign, Free Battle, 2P Battle) |
| OPENING | título: New Game, Continue e os botões New/Load Game |
| CHESS_A (e CHESS, CHESS2) | menus da batalha, painel do monstro (Tribe, Skill, Type), contador de passes, mensagens do tabuleiro (Damage!, Act Again!, Got an Egg!...), Gold Capsule, Set Pieces, Next, Hint, Turn |
| RAISE_A (e RAISE, RAISE2, RAISE3) | menus e itens do criadouro, status (Power, Speed, Body, Brain, Belly, Mood), painel, pedido de apelido, frases do jardim (escolher base, ovo, juntar, soltar e trocar jardins), Yes/No |
| CONT | painéis do monstro, Garden 1–6, gerência de monstros (Collection, View Pieces/Monsters, My Eggs, Monster Zoo e botões) |
| CH_SEL | nomes dos 11 campos, Campaign/Free/2P Battle, escolha de adversário, campo, lado e turno, roletas, Basic Set, Collection |
| END (e END1, END2, ENDING) | "BRAVO!" (uma letra por posição, com brilho) |
| FIRST (residente) | Hint, Note, Yes, No, e os pedaços da tela de salvar/carregar |
| OPT_DT | Choose a file to save!/load!, 1P/2P Monsters, Slot 1/2 |
| CHRSLCT (8 bpp) | Choose your character! (fundo xadrez refeito), Name:, Blood:, botões Kana/ABC/Back |

### Pendente

Coisas que precisam de código, ou de saber o que o código desenha:
- ~~Teclado de apelido em kana~~: resolvido no teste do teclado (2026-12-10), ver a fase 6.
- **Células do FIRST desenhadas pelo código**, que nenhum sprite usa: オプション, ロード, モード, 選択 (960,0) e
  ト1/スタ2, ッ, P (992,0). Ficaram como estão até se descobrir onde aparecem (fase 6). O ト ao lado de "Hint" foi
  mantido por isso.

Conferir no emulador (fase 6):
- as áreas "vazias e sem uso" que receberam texto não podem ser desenhadas pelo código:
  - CH_SEL 896,0, 896,128 e 608,128;
  - CHESS_A 896,128;
  - FIRST 928,0 e 992,0;
- "Left:" antes do número no CH_SEL (posição do dígito estimada);
- o tamanho dos `.CVT` mudou (todos ficaram menores) e o disco precisa ser remontado.

## Fase 6: disco e testes no emulador

BIN/CUE de teste (o BIN original é do usuário; o resultado fica fora do git):

```sh
./run.sh make -f traducao/Makefile IDIOMA=en
python3 traducao/ferramentas/disco.py --original "<jogo original>.bin" --build build/lang-en --saida "<saida>.bin"
```

O `disco.py` regrava cada arquivo mudado no mesmo LBA quando ele cabe nos setores originais; quando não cabe,
o arquivo vai para o fim do disco. Ele corrige o diretório ISO9660, o tamanho do volume e a **tabela de carga do
YUUGI.EXE** ({destino, tamanho, LBA, modo}), por onde o jogo carrega quase tudo, e recalcula EDC/ECC (ECMA-130).
O cálculo foi conferido contra setores originais. No primeiro build, os 31 arquivos couberam no mesmo lugar e a
imagem lida de volta confere com o build.

### 1º teste no emulador (2026-12-08) e correções

O que apareceu e a causa de cada coisa:

| Sintoma | Causa | Correção |
|---|---|---|
| Tela "escolha as peças" do chess toda em japonês | O chess não usa o `CH_SEL.CVT` avulso: carrega o **pacote** `CHESS3.CVT` (CHESS0 + CHESS + CHESS2 + CH_SEL + FIELD_00..11 colados, recurso `0x12000E`) e usa cada parte num endereço fixo (0x8011C400, 0x8011EDF4, 0x8013B9B4, 0x8014E298...). As cópias de dentro do pacote eram as originais. | `imagens.partes_pacote` acha os CVT de um arquivo; o `inserir.py` monta os pacotes no fim, cada parte trocada pela versão traduzida do avulso, **no mesmo offset** (completada com zeros). |
| Defeitos gráficos no jardim (RAISE) e risco no final | `RAISE3.CVT` (= RAISE + RAISE2) e `END1.CVT` (= END + C_FI11_1 + C_FI11_2) também são pacotes. A ferramenta tratava cada um como um CVT só: encolhia a 1ª parte, **deslocava as outras** e ainda corrigia "ponteiros" dentro delas. | Mesma correção: os pacotes não são mais editados direto e mantêm o tamanho original. |
| Lista do jardim com letras embaralhadas ("inng", "huetpe") | Tabela de objetos do jardim no RAISE (campos de 5 unidades: いえ, 木, 岩, 花だん...) que a extração não viu. Texto japonês com a fonte nova vira pares de letras. | `extrair.TABELAS_U16` ganhou as tabelas do jardim, as opções do YUUGI (サウンド, ボイス... e モノラル/ステレオ) e o `revisao.tsv` marcou 2 nomes de monstro do ETC, あり e モンスターZOO. |

Também: `COPIAS` em `imagens_en.py` copia áreas entre arquivos que dividem a mesma página da VRAM (o "Set Pieces" do
CHESS_A está na 896,128, que o CHESS.CVT também sobe). A fonte ficou com 791 de 793 pares; para caber, duas
descrições de monstro perderam um "(?)".

Para achar texto perdido: procurar, nos binários, sequências u16 de kana/kanji fora das linhas `alta` da planilha
(a varredura desta rodada só achou as tabelas acima; o resto era ruído de dados).

### 2º teste no emulador (2026-12-09) e correções

O usuário testou no Android (Breed travado em "Now Loading", nomes do chess em japonês ou embaralhados, opções do
2P sem sentido). Daqui em diante o teste também foi feito pelo Claude no DuckStation (ver abaixo).

| Sintoma | Causa | Correção |
|---|---|---|
| Breed Mode preso em "Now Loading" | Ao traduzir, o `.CVT` era **compactado**: a imagem que encolhia puxava as seguintes para trás e os ponteiros eram corrigidos. Só que o RAISE2 (dentro do pacote RAISE3) é lido pelo código em **endereços fixos**. Achado por bissecção: BINs com só RAISE2 original / só RAISE3 original no emulador. | `CVT.regravar` e `Arquivo.regravar`: se toda imagem nova cabe no lugar da antiga, cada uma fica **no mesmo offset**, completada com zeros, e nada anda. Só compacta quando algo não cabe. As cópias entre arquivos (`COPIAS`) refazem o arquivo a partir do original numa passada só, para não crescer. |
| Nomes das peças no HUD do chess em japonês ("ナとオと") | O apelido de cada peça (bytes u8 na struct da unidade, `0x80085CF9`) é desenhado com a **fonte pequena** (`func_8001F1A8` com fonte=0, achado com breakpoint), e o mesmo byte é copiado para mensagens da fonte grande. No japonês o kana tem o mesmo índice nas duas fontes; os nossos pares só existem na grande. | **Letras largas**: A–Z de largura cheia (168..193) ficam com o desenho original nas duas fontes. Os apelidos (`apelido_padrao`, `apelido_chess`, `apelido_cpu`) são escritos em maiúsculas, até 8 letras (IKUZO, ELFIE, RYUNOSKE...). Isso também conserta os nomes digitados no teclado ABC. |
| Apelidos padrão e dos adversários sem tradução | Três tabelas u8 que a extração não via: `yuugi:D_8006B1FD` (12, passo 14), `chess:D_80100C68` (12, passo 8), `yuugi:D_8006DB35` (49 adversários da CPU, passo 14). Achadas procurando na RAM o texto que o HUD mostrava. | Entraram em `extrair.TABELAS_U8`. |
| Opções do 2P "YaSk / YaDiDi" | ON/OFF eram ＯＮ/ＯＦＦ de largura cheia em `yuugi:D_8006D780/784` e `etc:D_800B2964/68`, que a revisão marcava como "não texto". | `revisao.tsv` + tradução. |
| Pergunta antes do chess embaralhada | "これでいい？" u8 em `chess:D_800979F8`. | `pergunta_u8` ("Is this OK?"). |
| Estados do monstro (げんき, はらぺこ...) | Tabela u8 `raise:D_800F14DC`. | `estado_u8` (Fine, Hungry...). |
| "não pôde reviver" | Mensagem montada pelo código em `chess:D_80101B5A/66`. | Traduzida em dois pedaços (" couldn't be" / " revived."). |
| Letras trocadas também no V_ASC | Ver fase 1. | `FONTES`. |

**Moldes.** Alguns "textos" são buffers que o código preenche (atributo + número + UP/DOWN no chess `D_80101A76/90`,
a cor do ovo em `D_801018F8+24`, `yuugi:D_80065264/98`). Estão em `revisao.tsv` como não texto: traduzir o molde
não adianta, o que vale é o texto que o código copia para dentro.

### Fonte de pares (o orçamento)

- Índices: os abaixo de 256 são os únicos que textos u8 alcançam; os de 256 a 809 só servem a textos u16. Ficam de
  fora (`idioma.MANTIDOS`, desenho original nas duas fontes): espaço, ☆ (221), ↓ (238), A–Z largas (168..193),
  dígitos (194..203), mãos (802..804) e, desde o teste do teclado, ♡ (0xDE) e ＆ (0xF0). Em `idioma.FIXOS` ficam
  o marcador 0x219 e os 4 pares presos ao índice do símbolo do teclado (`TECLADO_PARES`: "! " em ！, "? " em ？,
  ". " em 。, "- " em ー).
- Situação em 2026-12-10, depois da tela de dados do monstro: **761 de 761 vagas**; os u8 usam 210 de 210 (o 0xE5
  saiu do conjunto, ver abaixo). Qualquer texto novo precisa economizar em outro lugar.
- **Fonte pequena:** só os índices abaixo de 288 (`idioma.LIMITE_PEQUENA`) existem nela. Ficam de fora do espelho
  (`idioma.PEQUENA_SIMBOLOS`) o × (0xE5, usado pelo chess na fonte pequena) e 276..287, onde ficam os ícones
  (espada, escudo, bota, coração, os ícones de tipo do painel da Gold Capsule). O `Fonte.alocar` dá os índices em
  três níveis: primeiro os pares de textos u8 (índices 1..255), depois os pares de rótulos da fonte pequena (< 288,
  fora dos símbolos) e por último o resto.
- `variantes_u8` descarta, quando pode, as divisões com uma célula de dois espaços no meio (dava "Bone  Turtle").
- `idioma.escolher_u8` escolhe, para cada texto u8, a divisão em pares que menos cria pares novos (pares que os textos
  u16 já usam custam menos). `variantes_u8` tenta também começar com espaço, para deslocar os pares.
- **Letras largas:** palavras só de maiúsculas com 2+ letras usam uma célula por letra, como o japonês fazia, sem
  gastar par, mas **só quando o texto inteiro está em maiúsculas** (ON, OFF, EXIT, "©1998 KONAMI"). No meio de uma
  frase ("visit the ZOO", "HP", "CPU") a letra larga destoa (visto no emulador com o save do usuário), então lá vai em
  par; "Zoo", "Draw" e "Game Over" foram escritos com minúsculas para caber. Exceção: as siglas de empresa dos
  créditos (`idioma.LARGAS_SEMPRE`). "OK" fica em par. Os apelidos usam só letras largas.
- Quando falta índice, o `inserir.py` para com "faltam índices para o par 'xy'". Como resolver, nesta ordem:
  reescrever a frase com palavras que só usem pares já existentes (o par usado uma vez só é o melhor alvo),
  ajustar grafia de nome, ou passar uma palavra para maiúsculas.

### Nomes dos monstros (Yugipedia)

Os 103 nomes seguem a Yugipedia (`textos/README.md`, tabela completa): 99 iguais. Os 4 que passam de 16 letras
(o campo do YUUGI tem 8 células) ficaram curtos: Fiddler King, Calico Meowball, Blackland Dragon, Blue-Eyes Dragon.
A troca foi feita no `en.tsv` inteiro (perfis, itens "… Food", créditos). Os apelidos das peças (Ikuzo, Elfie...)
não são nomes de espécie e seguem a leitura do japonês.

### Como testar no emulador

- **DuckStation com servidor MCP** (fork `sadnescity/duckstation`, instalado pelo usuário; liga em
  `127.0.0.1:2346/mcp`). Um cliente Python simples (fora do git) chama `boot_game`, `press_button` (com `slot` 1 para
  o controle 2), `take_screenshot`, `save_state`/`load_state`, `read_memory` (em pedaços de 0x1000), `breakpoint`,
  `dump_vram`. Com isso o Claude navega até a tela, tira print e investiga a causa sem o usuário.
- Técnicas que resolveram os bugs desta rodada:
  - **bissecção de arquivos**: BIN com só um arquivo traduzido, para achar quem trava (Breed → RAISE2);
  - **breakpoint na função de desenho** (`func_8001F1A8`) para ver o texto, a fonte e quem chama;
  - **dump da RAM** e busca dos bytes que aparecem na tela (tabelas de apelidos);
  - **dump da VRAM** para ver qual fonte está carregada (V_ASC).
- O BIN de teste vai para `RECOMP\Yu-Gi-Oh Monster Capsule (EN teste)\` (fora do git; não publicar).

### Comparação com o patch inglês da romhacking.net (v1.1, 2026-12-10)

O usuário trouxe o patch `Capsule-Breed-Battle-English-v11.bps` (romhacking.net, translations/8087; fora do git, em
`RECOMP/ALT_TRANSLATION`). Não lemos a página (o site recusa leitura automática), então não sabemos a licença: **nenhum
texto ou pixel deles entra no projeto**. O patch serviu de referência para achar falhas nossas.

Como comparamos:
- aplicamos o BPS no BIN original (aplicador próprio, CRC de origem e destino conferidos) e comparamos os arquivos do
  ISO: 25 arquivos mudam, nenhum muda de tamanho ou de LBA;
- a fonte deles também usa **duas letras por glifo**, só nos índices de kanji (os kana ficam como no original); separando
  cada glifo trocado em duas metades de 7 px saem 73 letras diferentes, que rotulamos à mão. Com isso o texto deles
  é decodificado e comparado linha a linha com o nosso (seguindo os ponteiros, porque eles também reempacotaram as
  mensagens);
- jogamos as mesmas telas dos dois no DuckStation.

O que eles têm e nós não tínhamos (já corrigido no nosso, com texto próprio):
- `chess:80101948` "Landed on a Damage square." (a planilha marcava como `baixa`);
- `yuugi:8006DB04` "In slot N:" do cartão de memória (o código desenha o número na unidade 4, `func_8003177C`);
- letras mais claras nos menus: adotamos a ideia do degradê por linha (ver fase 3), com desenho nosso.

O que o nosso tem a mais: cerca de 20 textos que lá ficaram em japonês ou embaralhados (cartão de memória "を/に/が",
"はこにわ", "合体しますか", "タマゴ入手マス", "このコマを消します", "番のモンスター", créditos, "ミス", "こうどうできません"...),
nomes de monstro da Yugipedia (lá ficam em romaji, 8 maiúsculas no YUUGI), nomes com 16 letras, apelidos no HUD,
imagens de END/OPT_DT/CHRSLCT. Erros de escrita vistos lá e que não podemos repetir: "PASS Lft 3x", "S ilent",
"Tai horn", "IS IT OK？", "O kay!".

O `OVDT0.BIN` (que eles traduziram) tem textos em Shift-JIS (nomes de campo, personagens, "Player%s uses controller")
carregados em 0x80300000: parece um menu de depuração, que a fonte do jogo nem desenha. Ficou de fora.

Ainda a avaliar: letras mais baixas (as maiúsculas deles têm 7 px, as nossas 9), que exigem redesenhar a fonte.

### Testes com o save do usuário (2026-12-10)

O usuário deixou um cartão de memória com algumas horas de jogo e 4 save states (cópia em
`RECOMP/backup-extras/duckstation-2026-12-10`). Os scripts de teste usam o slot 9, para não sobrescrever os dele.
Um save state guarda a RAM e a VRAM: texto e imagens já carregados continuam os da versão em que ele foi feito; o
que o jogo lê do disco depois disso vem do BIN novo.

- Rótulo "Skill" do nome da técnica no chess ("SkillTackle"): o retângulo do texto era 10 px mais largo que a caixa
  original e apagava a borda e a faixa escura que separam o rótulo do nome. Agora usa só a caixa clara (x 82..106).
- Letras largas no meio de frases: ver "Fonte de pares".
- Menu de modos e Collection conferidos com o save.

### Teste do teclado de apelido (2026-12-10)

Jogo do zero no DuckStation até o nascimento do primeiro monstro (Breed → jardim → ovo → apelido), comparando com o
original japonês no mesmo ponto.

| O que se via | Causa | Correção |
|---|---|---|
| Páginas かな e カナ cheias de pares sem sentido ("t inerngn") | As teclas são índices de kana, que viraram pares de letras. O apelido é u8 e também aparece na fonte pequena do chess, que só tem as letras largas: kana e minúsculas não têm como funcionar | `idioma.teclado` reescreve a tabela (`RAISE.BIN` 0x58BA0, 3 páginas de 7×17 bytes): as 3 páginas ficam iguais, com A–Z, `! ? . - & ♥ ☆` e 0–9 |
| Fileira de símbolos do modo ABC quebrada ("ibbrslEg★RuSig…") | Os símbolos também viraram pares | ！？。ー guardam na fonte grande o par "símbolo + espaço" (que os textos já usavam: custo zero); na fonte pequena os índices ≥ 166 nunca mudam. ♡ e ＆ voltaram a ser mantidos (custaram 2 vagas) |
| Posições vazias do nome com "0" | `func_800BD4D0` preenche com ー (0xA6), que tinha virado par | ー agora guarda o par "- ": as vagas aparecem como traços baixos, como no japonês |
| Botões かな, カナ, スペース, おわり em japonês | Imagens (RAISE/RAISE_A/RAISE3.CVT, página 512,256 e 480,256) | かな e カナ ficaram vazios (as páginas são iguais à ABC); スペース → "Space" (fonte pequena), おわり → "Done". Só o miolo do botão (fundo 6) é redesenhado |

Para liberar as 3 vagas (2 de u8): "Asleep" → "Napping" (estado do monstro), "sweetheart!!" → "sweetheart!" num
perfil e a pergunta da arrumação das peças no chess "Is this OK?" → "Start?" (tirava o par "K?" da faixa u8).

Conferido no emulador: teclado nas 3 páginas, nome "DDDT.♥!" digitado e mostrado no HUD do jardim, e "Start?" para
1P e 2P. Não conferido: o apelido com símbolo no HUD do chess (fonte pequena; pelo raciocínio acima deve sair o
símbolo original de largura cheia).

O "t" que aparecia antes do nome no teste anterior não é defeito: um ○ a mais na fala anterior digitou a primeira
tecla.

### Lista de peças do jardim (2026-12-10)

O usuário viu algo errado no fim da lista de peças do Breed (Garden → Make). No BIN anterior ao teste do teclado,
as peças ainda bloqueadas (Moai, Pillar, Palm Tree), que o jogo desenha como ？？？？, apareciam como "brbrbrbr": o
？ (0xDA) tinha virado um par. Com os pares do teclado (`TECLADO_PARES`) o ？ guarda "? " e a linha sai "? ? ? ?",
como no japonês. Conferido no DuckStation com os dois BINs, rolando a lista até "Done".

Também: " Pitfall" e " Igloo" tinham um espaço no começo (para alinhar os pares) e apareciam recuados na lista.
Viraram "Pit Trap" (おとしあな) e "Snow Hut" (かまくら), que usam só pares que já existiam.

### Sprites do Breed e tela de Load do título (2026-12-10)

| O que se via | Causa | Correção |
|---|---|---|
| Placa "はこにわ" no alto do jardim | Imagem em RAISE_A.CVT e RAISE2.CVT (página 896,256); o RAISE2 não tinha grupos | "Garden" (fonte pequena) no miolo escuro da placa (fundo 0xD); o RAISE3 recebe a versão do RAISE2 |
| "パ - ツ: place!" | A frase (entrada 144) usa パ e ツ da página de letras vermelhas (544,256), que outras frases também usam | As partes de パ e ツ passam a recortar 1 pixel transparente (grupo `sprite` com `tam=(1, 1)`); "Parts" vai na parte do ー e ": place!" na do を |
| Título "ロードするファイルを選ぼう！" no Load Game do título | Essa tela usa a **cópia do OPT_DT.CVT dentro do YUUGI.EXE** (offset 0x55B90, D_80065390, idêntica ao arquivo), não o arquivo do disco | `imagens.EMBUTIDOS`: o `inserir.py` grava o OPT_DT traduzido também dentro do YUUGI.EXE. Varredura: é a única cópia de CVT dentro de um executável |
| "Monster Zoo 6 po" | O código desenha "匹" (D_8006D7CC, glifo 0x158) depois do número; o índice virou par | `DADO_FIXO`: célula vazia |
| "Load ." / "Save ." e "Save  failed." | "セーブ"/"ロード" têm 3 unidades e o resto da frase vem a x -0x34; "Save"/"Load" ocupam só 2 | `CODIGO_TROCA`: x -0x42 nas 4 chamadas; textos " data." e " failed." ("Load data. / Is that OK?") |

Conferido no DuckStation: Load Game do título com o cartão do usuário, placa e frase do jardim.

### Varredura de imagens e de glifos soltos (2026-12-10)

Para achar japonês que sobrou sem jogar tela por tela:

1. **Imagens.** Todas as páginas 4 bpp dos CVT de tela (sem as texturas de monstro e de campo), já na versão EN, sem
   repetidas: 348 páginas em folhas de contato, marcando as que a tradução mudou. Para cada página com japonês, a
   pergunta é se algum sprite a usa: uma busca nas partes de sprite (seção 5) diz quais entradas recortam aquela
   região.
2. **Glifos soltos no código.** Todo símbolo `D_` citado no asm/C dos executáveis que seja um rótulo de 1 glifo
   terminado em 0 e ainda fora da planilha (o extrator só pega textos de 2 glifos ou mais). Sobraram 3 de verdade,
   todos desenhados por `func_8001F1A8` (argumento 4: 1 = fonte grande, 0 = pequena).

| Achado | Situação |
|---|---|
| Placa "アドバイス" (RAISE_A/RAISE2, página 832,256; entrada 126) | **Corrigido**: "Advice" (fonte pequena, fundo 0xE). Conferido na imagem gerada; a tela do jogo que usa a entrada 126 ainda não foi vista |
| CHESS D_80100F08 "／" entre dois números da ficha da peça (`func_800AA15C`, fonte grande) | **Corrigido** com `DADO_FIXO` (par "/ "). Não aparece nas fichas vistas até agora (é um caso condicional) |
| CHESS D_80100D04 e D_80100D10 "×" | Fonte pequena: o índice ≥ 166 não muda, sai certo |
| "パーツかえ" (RAISE_A/RAISE2 704,256) | Nenhum sprite usa: sobra do desenvolvimento |
| MAIN_CHR (páginas de revista: メモリアルスポット, 美術館完成...), PARO_CHR (moais, "遊戯王あいう 14/13/12"), SELECT ("キャラクターセレクト(仮)") | Parecem restos de outros jogos da Konami e telas provisórias; estão na tabela de carga, mas nenhuma tela vista usa |
| Kanji de nomes da equipe (END 768,384, ENDING) | Nenhum sprite usa; os créditos são texto e já estão em inglês |
| Páginas de letras japonesas (FIRST/CHESS_A residentes, V_ASC, D_ASCI) | Atlas das frases montadas (já tratadas com `frase`) ou arquivos que o jogo não carrega |
| Linha de copyright do título (OPENING) | Continua pendente |

Os scripts da varredura ficaram fora do repositório (geram imagens do jogo).

### Tela de dados do monstro (2026-12-10)

Com os save states novos do usuário: View Monsters (Collection), Stats do Breed e Monster Zoo.

| Sintoma | Causa | Correção |
|---|---|---|
| Espécie, tipo e estado em kana ou embaralhados ("ビスアち#", ":qa", "テゾ") no View Monsters | Esses campos são textos u8 desenhados com a **fonte pequena** (ETC `func_800A6198`, RAISE `func_800B55B8`). A fonte pequena ainda tinha kana nos índices onde a grande tem os pares | A fonte pequena repete os pares em miniatura (ver "Fase 3" e "Fonte de pares"). Conferido nas três telas: "Beeton / Insect / Cool / Fine", "Mothkid / Insect / Cool / Hungry", "Luckicky / Aqua / Smart" |
| Tribo abreviada ("Rept.", "Bug", "Demi", "Ghost", "Dragn") | Rótulos da fonte pequena com uma letra por célula, sem espaço | Agora em pares: Aqua, Bird, Reptile, Plant, Beast, Insect, Demihuman, Zombie (ふし, como na Yugipedia), Dragon, None |
| Tipo colado ao ícone em "Guts" e "Smart" | A divisão em pares de cada palavra dava larguras diferentes | " Guts", " Smart", " Cool": todos com o mesmo meio espaço depois do ícone |
| "Bone  Turtle", "Blue  Scissors" (espaço duplo) | A escolha de pares usava uma célula de dois espaços | `variantes_u8` evita essa célula; não sobrou nenhum caso |
| Ícones do painel da Gold Capsule trocados por letras (visto num teste intermediário) | Os índices 276..287 tinham sido espelhados | Ficam fora do espelho (`PEQUENA_SIMBOLOS`) |
| "Field ·····1" no Free Battle (número longe do rótulo) | O número é desenhado num x fixo, logo depois das 8 células de "フィールドNO．" | `CODIGO_FIXO` no ETC (0x7C54): x −0x48 → −0x76, logo depois de "Field". Conferido: "Field 1/2/3" |

Textos mudados para caber (a fonte estava cheia): "Field #" → "Field" e "charm point(?)" → "charm point".

**Limitação que fica:** cerca de 21 nomes de espécie u8 (Luckicky, Crab King, Ninja Squid, Bone Turtle, Slime...) e
os textos "No" e "Start?" começam com meio espaço, porque a divisão em pares que não começa com espaço criaria
cerca de 30 pares novos, e os índices u8 acabaram.

### Pendente (fase 6)

- Conferir numa batalha nova o rótulo "Skill" corrigido. ("View Pieces" abriu normalmente nos testes seguintes.)
- Decidir se vale redesenhar a fonte com letras mais baixas (maiúsculas de 7 px, como no patch da romhacking.net).
- Linha de copyright do título ("©高橋和希／集英社 週刊少年ジャンプ", imagem no OPENING).
- Marquinha à direita do "Note!" e do "Select" no tabuleiro; espaço sobrando em "Choose  an egg".
- Conferir as telas ainda não vistas no emulador: tutorial, final, cartão de memória, os 8 adversários.
- O tabuleiro cinza no começo do Breed é do jogo (igual no original, antes de escolher o ovo).
- Gerar o patch para distribuir (xdelta/PPF), sem o jogo.

## Fase 7: português do Brasil (2026-12-10)

Feito a partir do inglês: `textos/pt.tsv` (1617 textos, mesmo sentido das frases em inglês, sem tradução literal) e
`textos/imagens_pt.py` (gerado do `imagens_en.py` e ajustado palavra por palavra). Os nomes de monstro ficaram os do
inglês (Yugipedia); adaptar nomes fica para depois. O passo a passo para outro idioma está no [GUIA.md](GUIA.md).

**Acentos.** Cada letra acentuada aumenta o número de pares. Com todos os acentos o português passava das vagas; a
prioridade do usuário foi ç, ã e õ. Ficaram **ã ç é ê õ Ã Ç É Ê** e as palavras **está/Está/já/Já**; os outros
(á à â í ó ô ú) viraram a letra sem acento ("Relogio", "Agua", "Arvore", "Piramide"). A tradução foi escrita com todos
os acentos e passada no `ferramentas/acentos.py`. Nas imagens todos os acentos funcionam (Não, Peças, Opções, Coleção).

**Código por idioma** (`idioma.py`; `usar_idioma()` aplica antes de montar a fonte):
- `FIXO_IDIOMA`: os pares dos glifos que o código escreve: "Ah, não!" (monstro fugiu), " SOBE "/"DESCE " e
  "por N turnos" (o dígito fica centrado na célula, então "tu" vem logo depois dele);
- `TROCA_FORA`: tira as trocas de posição que só servem ao inglês ("Salvar" tem 3 células como o japonês, então o resto
  da frase fica na posição original);
- `TROCA_EXTRA`: onde o rótulo é sempre "Abrir" (5 letras, escrito " Abrir" para ocupar 3 células), rótulo e frase
  voltam meia célula: "Abrir dados." alinhado com "Tudo bem?" e "Agora: Abrir" com um espaço só;
- `TITULO_SAVE["pt"]`.

**Correções que também mudaram o inglês** (achadas testando o português):

| Sintoma | Causa | Correção |
|---|---|---|
| Fim da linha das falas dos adversários fora da janela ("Você também cria monstros, é? Vamos") | As tabelas de diálogo do ETC (janela com retrato) têm 17 células por linha, não 21: no japonês nenhuma linha passa de 17 | `idioma.DIALOGO_ETC`: quebra em 17 células |
| Botão "Pôr Peças" do tabuleiro com pedaços de outras palavras ("Campodem Orc", "io Car"); no inglês, "Set Pieces" na Batalha Livre também saía errado | No tabuleiro as páginas 896,128 e 928,128 na VRAM são as do **CH_SEL** (a tela de escolha das peças), não as do CHESS_A; e a Batalha Livre usa a tabela de sprites do **CHESS.CVT** (achado com `dump_vram` comparando a VRAM com cada CVT). A palavra estava numa área que só existia no CHESS_A | A palavra vai para (66,112) da 896,128, vazia no CHESS, no CHESS_A e no CH_SEL, e é copiada para os três (`COPIAS`). O CHESS.CVT não tem a página 928,128 (registro `0x400`), então as partes do botão são reapontadas pelo grupo novo `partes`. As partes escondidas apontam para o canto (0,48), vazio nos dois idiomas. No inglês, a área extra do CH_SEL saiu de 896,128 para 832,128 (0,72) |
| Posição do sprite "ターン" do CHESS.CVT voltava à original | A `COPIAS` refaz o arquivo a partir do disco e perdia as mudanças de sprite | `imagens.aplicar_sprites` repõe os grupos `sprite`/`frase`/`faixa8`/`partes` depois da cópia; com `{"refazer": False}` a cópia é feita sobre o arquivo traduzido (usado no CH_SEL, que tem `relayout`) |

**Outras correções do teste em português:**
- "Faltam:" cortado e "Passe s:" estranho: os números do lado são desenhados num x fixo. Ficaram "Falta" (fonte
  pequena, gap 1, encostado à esquerda) e "Passe:".
- "Rapidez", "Barriga", "Salada", "Espaço", "Cápsula de Ouro" com gap 0 para caber; "Escolha onde salvar!/abrir!".
- Nomes dos 11 campos traduzidos (Colina da Crise, Jardim Aéreo, Ruínas de Doma, ...).
- "Dicas: Sim/Nada" nas opções → "Sim/Não".

**Conferido no DuckStation** (boot limpo, cartão do usuário): título, Novo/Abrir Jogo, cartão de memória, "Abrir
concluido", menu de modos, Modo Batalha (Campanha, Livre: ajustes, campo, lado e ordem, escolha das peças, "Está
certo?", roleta, tabuleiro com "Pôr Peças", "Lutar?", menu Mover/Atacar/Golpe/Fim, "Passe: 3", falas do Yugi), Modo
Criação (menus, Criar/Trocar/Unir/Solta, ovos, base, "Jardim [1]: escolha a base!", peças com "Falta 3", Conselho,
comida, Dados, Sistema → Opções), Coleção (Ver Peças, Ver Monstros, Zoo de Monstros) e Opções. O inglês foi
conferido de novo na Batalha Livre ("Set Pieces", Field/Side/Turn Select).

### Pendente (fase 7)

- Ver no emulador: tutorial, final, Batalha 2P, teclado do apelido ("Espaço"/"Fim"), tela de salvar ("Escolha onde
  salvar!", "Agora: Salvar"), a mensagem do monstro que fugiu ("Ah, não!") e "SOBE/DESCE por N turnos".
- Os save states antigos do usuário guardam a VRAM da versão em que foram feitos: mostram a fonte do inglês.
- Adaptar os nomes dos monstros para o português (se o usuário quiser).

## Planilha (`traducao/work/textos_jp.tsv`)

Colunas: `id` (arquivo:endereço), `arquivo`, `simbolo`, `endereco`, `offset` (no arquivo), `tipo`
(`msg`/`rotulo`/`fala`/`nome_monstro`/`tecnica_nome`/`tecnica_desc`/...), `confianca`, `bits` (8/16),
`unidades` (espaço original), `codigos` (hex), `jp` (texto decodificado), `uso`, `desenho`, `en`, `pt`, `nota`.
