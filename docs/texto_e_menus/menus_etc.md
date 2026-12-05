# Menus do `ETC.BIN`

`MASTER/PSF/ETC.BIN` é um overlay de código (116.060 bytes, carregado em `0x80097800`, o mesmo
endereço de `CHESS.BIN` e `RAISE.BIN`). Fica na memória quando o jogo não está nem na batalha
nem no modo de criação: telas de entrada, cartão de memória, coleção de peças, troca e
encerramento. Está **100% em C byte a byte** (189 funções em 45 arquivos em `src/etc/`).

As telas abaixo foram identificadas lendo o C e decodificando os textos que cada arquivo desenha
(com `ferramentas/glyphs.py`). Onde está escrito "provável", a função ainda não foi confirmada
rodando o jogo.

| Arquivos (`src/etc/`) | Tela / papel | Evidência |
|---|---|---|
| `etc.c` | base do overlay: entrada, laço de estados, peças dos dois lados (matriz `[2][6]` de 0x7C bytes), objetos de tela | `func_800979FC`, `func_80097B24`/`func_80097C6C` (lado, casa) |
| `etc__80099AE4`, `etc__80099B18*` | provável menu de seleção/pulo de fase (rótulo "...ジャンプ" e "より") e listas de itens | textos em `0x800AEFB4..0x800AEFD8` |
| `etc__8009B738*` | auxiliares de item/lista | sem texto próprio |
| `etc__8009BD30` | **tela título**: "começar do início" / "continuar"; desenho de molduras (`func_8009BDD8`, `func_8009C324`) | はじめから / つづきから |
| `etc__8009BD30__8009EBD8` | **batalha 2P**: escolha de campo ("FIELD NO"), "aperte o botão para começar/parar"; aviso de que a coleção precisa ser carregada do cartão de memória; carregar coleção | 24 chamadas de texto |
| `etc__8009BD30__8009E854` | pergunta "continuar?" com sim/não | コンティニューする |
| `etc__8009BD30__800A0824*` | **salvar no cartão de memória**: "salvar os dados até aqui?", avisos de sobrescrita, lista de saves com nome (`u8 name[8]`) | ここまでのデータを / セーブしますか |
| `etc__8009BD30__800A0824__800A2A80*` | cartão de memória: estados de leitura/gravação, lista de blocos (sem texto próprio na maior parte) | 20 + 16 funções |
| `etc__800A4AC8` | **coleção de peças**: transformar monstro em peça ("このモンスターをコマにします"), confirmação, "coleção cheia", "descartar uma peça?"; tela de nome (`func_800A7754`, 32 glifos) e janela de texto simples (`func_800A7680`) | 33 chamadas de texto; único arquivo com divisão especial (`config/rawdiv.etc.txt`) |
| `etc__800A822C` | **encerramento/créditos**: "©1998 KONAMI", mensagem de campeão da batalha de monstros | 27 funções |
| `etc__800AA238*` | **troca de peças** (com o 2º jogador ou com a CPU): "trocar com a peça do P?", "cancelar a troca?", avisos de quando não dá para trocar; telas de status/seleção usadas na troca | トレードしますか / キャンセルしますか |

## Como os menus funcionam

- Cada tela é um objeto criado por `func_80015B3C(atualiza, desenha, prioridade)` (YUUGI.EXE) com
  posição em `+0x46/+0x4A`; o laço principal chama o "atualiza" e o "desenha" de cada objeto por
  quadro.
- Texto: sempre `func_8001F1A8` (rótulos com tamanho fixo) e `func_8001F35C` (números). A opção
  selecionada usa a cor 3 da paleta da fonte (ex.: `D_800B3C24[0] ? 3 : 0` no sim/não).
- Coordenadas são relativas ao centro da tela (`D_8008ED68 + 0x108/0x10C` / 2), por isso muitos
  `x` negativos.
- Os textos ficam nos dados do próprio `ETC.BIN`, entre `0x800AEFB4` e `0x800B3A84`, como `u16`
  colados um no outro, sem terminador.
