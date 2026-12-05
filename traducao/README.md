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
| 3 | Fonte latina: minúsculas, acentos, largura variável, quebra de linha automática | próxima |
| 4 | Tradução em inglês, por blocos (ETC, RAISE, CHSRF/CHESS, nomes) com glossário | |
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

Uso, na raiz do worktree:

```sh
./run.sh make -f traducao/Makefile                 # build + reinserção do japonês + verificação byte a byte
./run.sh make -f traducao/Makefile IDIOMA=en       # build + traducao/textos/en.tsv -> build/lang-en/
python3 traducao/ferramentas/extrair.py            # -> traducao/work/textos_jp.tsv
python3 traducao/ferramentas/contexto.py traducao/work/textos_jp.tsv 349 350
python3 traducao/ferramentas/fonte.py disc/MASTER/CDROM/FIRST.CVT --de 243 --ate 322 --saida traducao/work/f.png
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

## Planilha (`traducao/work/textos_jp.tsv`)

Colunas: `id` (arquivo:endereço), `arquivo`, `simbolo`, `endereco`, `offset` (no arquivo), `tipo`
(`msg`/`rotulo`/`fala`/`nome_monstro`/`tecnica_nome`/`tecnica_desc`/...), `confianca`, `bits` (8/16),
`unidades` (espaço original), `codigos` (hex), `jp` (texto decodificado), `uso`, `desenho`, `en`, `pt`, `nota`.
