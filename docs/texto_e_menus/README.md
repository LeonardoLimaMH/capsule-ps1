# Texto e menus

Pasta de estudo do subsistema de texto e das telas de menu, e do que falta para traduzir
o jogo para português e inglês. Nada aqui muda o código casado nem o progresso: são só
notas e duas ferramentas de leitura que rodam sobre o disco do próprio usuário.

| Arquivo | Conteúdo |
|---|---|
| [motor_de_texto.md](motor_de_texto.md) | fonte, índices de glifo, funções de desenho, formatos de texto, janela de mensagens e códigos de controle |
| [menus_etc.md](menus_etc.md) | as telas do overlay `ETC.BIN`, arquivo por arquivo |
| [traducao.md](traducao.md) | o que é preciso para traduzir (PT e EN), o que já temos e o que falta |
| [funcoes.tsv](funcoes.tsv) | as funções do foco "Texto e menus" com unidade, estado no banco do app em 2026-12-05 (antes da correção do relatório) e tamanho |
| [ferramentas/](ferramentas/) | `font_dump.py` (extrai as páginas da fonte em PNG) e `glyphs.py` (tabela de glifos e decodificador) |

## Progresso (2026-12-05)

- Foco "Texto e menus": **todas as funções que podem virar C estão em C e casando byte a byte**
  (o build confere os 5 SHA-1). O app mostrava 295/298 por duas falhas do `tools/objdiff_report.py`,
  corrigidas em 2026-12-05:
  - o objeto-base não recebia `-fno-rerun-cse-after-loop` (`config/nocse2.txt`), e
    `func_8004749C`, `func_8004784C` e `func_800478D0` apareciam com 80–92%;
  - funções escritas no estilo K&R (`u16 f(a, b)` com os tipos na linha seguinte) não entravam no
    relatório, e o app as marcava como `nosource` (5 do foco, 10 no projeto).
  Ficam fora da conta 2 rotinas do SDK e 2 que o projeto trata como assembly
  (`func_8002CEC0`, `func_800CD950`, com C equivalente em `equiv/`).
- Últimas fechadas nesta rodada: `func_800F5AF4`, `func_80035894`, `func_80034714`, `func_800D4100`.
- Jogo inteiro (relatório do objdiff, que alimenta o app e o ByteMatch): 2098/2663 funções
  casadas, 48,86% do código; 99,48% funcional (byte a byte + equivalentes testados); os 5 binários
  reconstruídos idênticos (SHA-1).
- `ETC.BIN` (menus) está 100% em C byte a byte (189/189).

## Como o foco foi montado

O foco foi definido por heurística em 2026-12-04: todo o `ETC.BIN`, mais as funções que comparam
bytes com limites típicos de Shift-JIS (0x81, 0x9F, 0xE0...) e o que elas chamam até 2 níveis.
A parte heurística pegou alguns falsos positivos (por exemplo `func_8003B7B4` é MIDI e
`func_800F5AF4` desenha uma esfera 3D), porque o texto do jogo **não** usa Shift-JIS: usa índices
de glifo próprios (ver [motor_de_texto.md](motor_de_texto.md)). As rotinas reais de texto (desenho
de glifos, números, janela de mensagens) estão no `YUUGI.EXE` e já estão em C.
