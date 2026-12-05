# Motor de texto

Resumo: o jogo não desenha texto em Shift-JIS. Todo texto visível é uma sequência de
**índices de glifo** (números de 0 a 809; 810..971 só nos créditos) que apontam para uma fonte desenhada à mão,
guardada como textura de 4 bits na VRAM. Cada glifo é um sprite de tamanho fixo.

## 1. A fonte

| Item | Valor |
|---|---|
| Arquivo | `MASTER/CDROM/FIRST.CVT` (entrada 0 da tabela de carga, lido no boot em `0x80110000`; contêiner "KONAMI KCE-SJ PSXCVT Ver4.0") |
| Conteúdo | 12 imagens de 128×128 px, 4 bits por pixel, comprimidas (LZ próprio) |
| Destino na VRAM | x = 320, 352, ..., 672 (passo 32 halfwords), y = 384 |
| Paleta (CLUT) | `GetClut(0x3E0, 0x178 + cor)`: x = 992, y = 376 + cor (a cor muda por destaque/seleção) |
| Fonte grande | glifo 14×14, 9×9 glifos por página (`D_80078BD8` = 9), tabela de páginas `D_80063770` |
| Fonte pequena | glifo 10×10, 12×12 glifos por página (`D_80078BDC` = 12), tabela de páginas `D_800637A0` |

Páginas: a fonte grande usa as 10 primeiras imagens (x=320..608) e a tabela ainda lista duas
páginas extras em x=768 e x=800 que o `FIRST.CVT` não preenche: elas são carregadas pelos `END*.CVT` só nos
créditos (glifos 810..971: ☆ de 遊☆戯☆王 e nomes da equipe). A fonte pequena usa as imagens de
x=640 e x=672.

O `V_ASC.CVT` do disco é uma versão antiga da mesma fonte (o começo é igual), mas não está na tabela de
carga: com ele, vários kanji ficam vazios. A fonte que o jogo usa é a do `FIRST.CVT`.

### Formato das imagens no CVT (`func_80012C7C`, YUUGI.EXE)

Cada imagem é um registro `{u32 flags; u16 x; u16 y; s16 largura_em_pixels; u16 altura; dados}`:

- `flags & 0x100`: dados comprimidos, descomprimidos por `func_8001A8C0` em `0x801CC000` e então `LoadImage`;
- `flags & 0x200`: 8 bits por pixel (senão 4 bits);
- `flags & 0x400`: não carregar.

O descompressor (`func_8001A8C0`) é um LZ com byte de flags (1 bit por item): bit 0 = byte
literal; bit 1 = comando: `0LLLLLDD DDDDDDDD` cópia de 3–34 bytes a até 1023 de distância,
`10LLDDDD` cópia de 2–5 bytes a 1–16 de distância, `11nnnnnn` bloco de 8–70 literais, `0xFF` fim. `ferramentas/font_dump.py`
reimplementa e extrai as páginas para PNG.

## 2. Índices de glifo

A ordem segue a do Shift-JIS, sem os kana arcaicos (ゐゑヰヱ):

| Índices | Glifos |
|---|---|
| 0 | espaço |
| 1–81 | hiragana ぁ..ん |
| 82–165 | katakana ァ..ヶ |
| 166, 167 | ー 〜 |
| 168–193 | **A–Z (só maiúsculas)** |
| 194–203 | 0–9 |
| 204–242 | pontuação e símbolos: ( ) [ ] 「 」 、 。 ・ : ; ? ! ‼ ☆ ♡ ♠ ♣ ○ △ □ × ● ▲ ■ ♪ % → ← ↑ ↓ ◎ & + − |
| 243–809 | kanji (fonte grande, 567; fora de ordem JIS, na ordem em que aparecem no roteiro; 802–804 são ícones de mão) |
| 810–971 | só nos créditos (páginas carregadas pelos `END*.CVT`) |

As duas fontes usam o mesmo índice até 242. Depois disso a pequena tem outras coisas (por
exemplo nomes de tipo de monstro desenhados como palavras de 2 glifos), não os kanji da grande.
Exemplos de uso fixo no código: dígito `n` = glifo `0xC2 + n` (`func_8001F35C`), seta piscante da
janela de mensagem = glifo `0xEE` (↓).

**Não existem minúsculas nem letras acentuadas.**

`ferramentas/glyphs.py` tem a tabela até o índice 207; os kanji ainda não estão transcritos.

## 3. Funções de desenho (todas em C e casando)

| Função | Arquivo | O que faz |
|---|---|---|
| `func_8001EA24(x, y, cor, glifo, semitransp, ot)` | `src/yuugi/main_8001A1DC__8001DF7C__8001E180__8001EA24.c` | 1 glifo da fonte grande (SPRT 14×14) |
| `func_8001EC74(...)` | `..._8001EC74.c` | 1 glifo da fonte pequena (SPRT 10×10) |
| `func_8001F1A8(x, y, cor, grande, semitransp, texto, u16, n, ot)` | `..._8001EC74__8001EEC4.c` | desenha `n` glifos; `u16`=1 lê `u16[]`, 0 lê `u8[]`; pula 0 e 0xFFFF; **avanço fixo de 14 px (grande) ou 10 px (pequena)** |
| `func_8001F35C(x, y, cor, grande, semitransp, valor, digitos, ot)` | mesmo arquivo | número decimal sem zeros à esquerda |
| `func_800A7680(texto)` | `src/etc/etc__800A4AC8.c` | texto com quebra: 0xFFF0 nova linha (+16 px), 0xFFEE fim |
| `func_800A7754(texto, quebra)` | mesmo arquivo | 32 glifos com quebra de linha numa posição (tela de nome) |

Uso: `func_8001F1A8` é chamada ~176 vezes (136 no `ETC.BIN`, 16 no `YUUGI.EXE`, 12 no `CHESS.BIN`,
12 no `RAISE.BIN`). O comprimento do texto vai **no código**, como argumento `n` de cada chamada.

## 4. Formatos de texto

1. **Rótulos de tamanho fixo** (menus, perguntas, sim/não): `u16[n]` sem terminador, nos dados
   do overlay, um colado no outro. O tamanho é o `n` da chamada. Ex.: no `ETC.BIN` ficam entre
   `0x800AEFB4` e `0x800B3A84` (endereço de carga `0x80097800`).
2. **Nomes de monstro**: `u8 name[8]`, desenhados com `u16`=0: no máximo 8 glifos e só índices
   até 255, ou seja, kana, A–Z, dígitos e símbolos, sem kanji. Ficam em estruturas que também vão
   para o save.
3. **Mensagens com códigos de controle** (`u16`, terminadas em 0xFFEE):

| Código | Significado (lido no código) |
|---|---|
| `0xFFEE` | fim da mensagem |
| `0xFFF0` | nova linha |
| `0xFFEB` | fim de página (espera botão) |
| `0xFFE0 n` | toca a voz/efeito `n` (`func_800374E8`) |
| `0xFFE1`, `0xFFF1`, `0xFFED` | aparecem no início de cada fala dos arquivos `CHSRF*.BIN` (provavelmente quem fala/expressão); a confirmar |

## 5. Janela de mensagens (YUUGI.EXE)

Arquivo `src/yuugi/main_8001A1DC__8001F918__80021870.c`:

- `func_80021BB4`: abre a janela, carrega o retrato do personagem (recurso tipo 6 de um CVT pela
  `func_80019F30`) e procura 0xFFE0 na fala para tocar a voz;
- `func_80021EA8`: avança a mensagem com o botão, desenha a seta piscante (glifo 0xEE), pula até
  0xFFEB;
- `func_80021A9C`: leitura de botões e tempo mínimo por página;
- `func_80021870`/`func_80021618`: efeito de máquina de escrever (velocidade em `D_8008ED68[0x103]`).

## 6. Onde está o texto

| Origem | O que tem | Estimativa |
|---|---|---|
| `ETC.BIN` (dados) | menus, perguntas, avisos de cartão de memória, troca, créditos | ~200 mensagens + rótulos fixos |
| `RAISE.BIN` (dados) | mensagens do modo de criação | ~300 mensagens |
| `CHESS.BIN` (dados) | rótulos e mensagens da batalha | ~20 mensagens + rótulos |
| `CHSRF1..8.BIN` | falas dos 8 adversários na batalha (com voz) | 47 falas cada (~5.000 glifos no total) |
| `YUUGI.EXE` (dados) | rótulos comuns (sim/não, números, telas gerais) | poucos |
| Imagens nos `*.CVT` | títulos, botões e logotipos desenhados como imagem | a levantar |
| `OVDT0.BIN` | textos de depuração (ASCII/katakana meia-largura) | não precisa traduzir |

As estimativas vêm de contar sequências de glifos terminadas em 0xFFEE e chamadas com tamanho
fixo; não incluem texto desenhado como imagem.
