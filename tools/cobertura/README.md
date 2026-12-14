# Cobertura de execução (quais funções o jogo roda)

Mede quais funções o jogo executa em cada tela, rodando o jogo no DuckStation, e importa no app do decomp
(`import_trace`; depois `list_hot` mostra as mais executadas). Serve para escolher a ordem do trabalho e para saber
em que tela uma função roda (para testar ou pôr breakpoint). Não muda nada no build nem no byte a byte.

## Como funciona

1. O DuckStation do fork `sadnescity/duckstation` tem servidor MCP (`127.0.0.1:2346/mcp`). A ferramenta `trace`
   grava em `%LOCALAPPDATA%\DuckStation\cpu_log.txt` uma linha por instrução executada (`80042984: ...`).
2. O log é enorme (~100 MB por segundo de gravação) e o jogo fica ~30x mais lento enquanto grava. Por isso
   `rajadas.py` grava rajadas curtas (2-3 s) em pontos do jogo, processa cada log e apaga. Cada `trace start`
   sobrescreve o anterior, então o disco não enche.
3. `cobertura.py` conta as instruções por endereço e atribui cada uma à função que a contém, pelos `build/*.map`.
   CHESS, RAISE e ETC ficam no mesmo endereço (0x80097800) e sobrescrevem o SLPM: para saber qual estava carregado,
   compara os 16 primeiros bytes da função com um dump da RAM tirado logo depois do log.
4. A saída é `{função: instruções}` (JSON), acumulada entre execuções.

## Uso

No Windows, com o DuckStation aberto (minimizado e mudo: `OutputMuted = true` no `settings.ini`) e o jogo rodando:

```
py tools\cobertura\rajadas.py --repo \\wsl.localhost\Ubuntu\home\<usuário>\capsule-ps1 --saida cobertura.json --boot
py tools\cobertura\rajadas.py --repo ... --saida cobertura.json --slots 0,1,2,3
```

`--boot` reinicia e passa por BIOS, abertura, título, cartão de memória e menu de modos. `--slots` carrega save states
e grava cada um parado, com ○ e com ↓○. O script não grava save states; feche o jogo sem salvar o resume (no fim,
encerre o processo em vez de fechar pela janela, ou confira o resume).

Depois, no app: `import_trace("<caminho visto da distro do app>/cobertura.json")` e `list_hot`. O import soma às
contagens já existentes (não tem como desfazer).

## Resultado da primeira passada (2026-12-14)

51 rajadas (boot e 9 save states do usuário: Criação, chess, Coleção, menu de modos): **488 funções executadas**
(17% de 2846), das quais **122 ainda sem casar** naquela data. As últimas rajadas quase não acrescentavam funções:
o que roda uma vez só (carregamentos, transições, eventos raros) só entra se a rajada pegar o momento. O arquivo
dessa passada está em `cobertura.json`. Importada no app em 2026-12-14: 475 funções receberam contagem; os outros 13 nomes não
existem no app (funções fora do relatório, como as da biblioteca PsyQ).

Cuidados:
- 8 nomes de função existem em dois módulos (mesmo endereço em overlays diferentes); o app soma a contagem num só.
- Save states feitos com um BIN traduzido funcionam: o código é o mesmo, só as poucas funções com instruções
  trocadas pela tradução logo no começo deixam de ser atribuídas.
- O app precisa do fork com o `import_trace` por nome (decomp.anything_New `main`, 2026-12-14): projetos fork não
  guardam endereço das funções.
