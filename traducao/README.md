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
| 2 | Ida e volta: reinserir o japonês sem mudanças e o jogo sair idêntico; opção de idioma no build | próxima |
| 3 | Fonte latina: minúsculas, acentos, largura variável, quebra de linha automática | |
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
| `revisao.tsv` | correções manuais da classificação texto / não texto |
| `contexto.py` | mostra cada glifo dentro das frases (para conferir kanji) |
| `fonte.py` | lê as páginas da fonte dos `.CVT` e gera folhas PNG numeradas (precisa de Pillow) |

Uso, na raiz do worktree:

```sh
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

## Planilha (`traducao/work/textos_jp.tsv`)

Colunas: `id` (arquivo:endereço), `arquivo`, `simbolo`, `endereco`, `tipo`
(`msg`/`rotulo`/`fala`/`nome_monstro`/...), `confianca`, `bits` (8/16), `unidades` (tamanho
original), `codigos` (hex), `jp` (texto decodificado), `en`, `pt`, `nota`.
