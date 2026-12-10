"""Palavras desenhadas como imagem, em inglês. Por arquivo: grupos de retângulos (u, v, w, h) de uma página (x, y),
na ordem em que aparecem na tela, e o texto que os ocupa (ver imagens.aplicar_grupo)."""
import imagens

# preenchimento mais claro, como nas palavras originais dos menus (índice 1 = branco na paleta da fonte)
CLARO = {2: 1, 3: 1, 5: 3, 7: 6}


# menus da batalha: contorno 0xC, preenchimento claro em degradê
MENU = {0xA: 0xC, 2: 1, 3: 2, 5: 3, 7: 6}
# atributos do criadouro (928,256): branco com contorno 7 e amarelo com contorno 0xF, ambos com sombra 8
BRANCO = {0xA: 7, 2: 1, 3: 2, 5: 3, 7: 4}
AMARELO = {0xA: 0xF, 2: 0xD, 3: 9, 5: 0xA, 7: 0xC}
# rótulo apagado (não selecionado) da gerência de monstros
APAGADO = {0xA: 0xC, 2: 9, 3: 5, 5: 5, 7: 9}
# brilho das letras do final (do traço para fora)
BRILHO = [0xF, 1, 5, 9, 0xA, 0xD]
TITULO = {0xA: 0xF, 2: 3, 3: 6, 5: 6, 7: 0xC}


def G(**k):
    k.setdefault("cores", CLARO)
    return k


# Título: os botões grandes (OPENING, página 544,256) juntam duas peças, e a segunda ("から") é a mesma nos dois.
# A primeira peça leva a palavra própria (alinhada à direita) e a segunda leva "Game"; as posições x das peças
# são recalculadas para centralizar a frase no botão (-56..56).
def _botao(ent, partes, a):
    w1, w2, gap = imagens.largura(a), imagens.largura("Game"), 5
    x = -(w1 + gap + w2) // 2
    pa, pc = partes
    return [G(sprite=(ent, pa), pos=(x + w1 - 48, -8)), G(sprite=(ent, pc), pos=(x + w1 + gap, -8))]


# frases do jardim (atlas 448,256): RAISE e RAISE_A têm as mesmas entradas de sprite (o RAISE3 é o pacote
# RAISE+RAISE2 e recebe as versões traduzidas deles; ver imagens.partes_pacote)
JARDIM = [
    # パ e ツ de "パーツをおこう！" (entrada 144, partes 2 e 4): 1 pixel transparente da própria página
    G(sprite=(144, 2), pos=(28, 8), tam=(1, 1)),
    G(sprite=(144, 4), pos=(60, 8), tam=(1, 1)),
    # pedaços repetidos são desenhados uma vez só
    G(relayout=dict(limpar=[((448, 256, 0), r) for r in
                            [(0, 0, 128, 48), (0, 112, 128, 16), (0, 80, 64, 16), (0, 48, 32, 16), (0, 64, 32, 16)]],
                    fundo=0, gap=1, altura=14, cores=MENU, palavras=[
        dict(ent=178, segmentos=["Choose", "an egg to raise!"]),
        dict(ent=130, segmentos=[("Garden", 21), ("[", 61), ("]: pick a base!", 84)]),
        dict(ent=230, segmentos=["Choose", "a garden to", "merge!"]),
        dict(ent=240, segmentos=["Choose", "a garden to", "swap!"]),
        dict(ent=234, segmentos=["Merge", "with", "this garden."]),
        dict(ent=237, segmentos=["Release", "this garden."]),
        dict(ent=241, segmentos=["Swap", "this garden."]),
        # "パーツをおこう！": パ e ツ vêm da página de letras vermelhas (544,256), escondidas abaixo; "Parts" vai na
        # parte do ー (paleta vermelha) e ": place!" na do を
        dict(ent=144, segmentos=[("Parts", 28), ": place!"], espaco=1),
        dict(ent=229, segmentos=["Garden", "Merge"], alinhar="esquerda"),
        dict(ent=239, segmentos=["Garden", "Swap"], alinhar="esquerda")])),
    G(pagina=(448, 256, 0), rets=[[(32, 48, 32, 16)]], texto="Yes", cores="auto"),
    G(pagina=(448, 256, 0), rets=[[(64, 48, 32, 16)]], texto="No", cores="auto"),
    G(pagina=(448, 256, 0), rets=[[(64, 80, 32, 16)]], texto="Left:", fonte="pequena", gap=1, fundo=0, cores=MENU),
    G(pagina=(448, 256, 0), rets=[[(96, 80, 16, 16)]], texto="", fundo=0, cores=MENU),
    # botões do teclado de apelido (página 512,256): só o miolo (fundo 6) muda, a moldura fica. As páginas かな e
    # カナ agora são iguais à ABC (ver idioma.TECLADO), então os dois botões ficam vazios
    G(pagina=(512, 256, 0), rets=[[(2, 114, 28, 12)]], texto="", fundo=6, cores="auto"),
    G(pagina=(512, 256, 0), rets=[[(34, 114, 28, 12)]], texto="", fundo=6, cores="auto"),
    G(pagina=(512, 256, 0), rets=[[(98, 114, 28, 12)]], texto="Done", fundo=6, gap=1, cores="auto"),
    G(pagina=(480, 256, 0), rets=[[(2, 82, 28, 12)]], texto="Space", fonte="pequena", fundo=6, gap=1, cores="auto"),
]

# tela de salvar/carregar (OPT_DT): os sprites montam as frases com letras das páginas residentes do FIRST
# (928,0, 960,0, 992,0). Os pedaços em inglês vão para áreas vazias dessas páginas (grupo `pecas` no FIRST) e
# as partes dos sprites passam a apontar para eles (grupo `frase` no OPT_DT); as letras japonesas ficam onde estão.
_PC = dict(cores=CLARO, gap=1)
P_ESCOLHA = dict(texto="Choose a file to", pagina=(992, 0), u=1, v=114, **_PC)
P_SALVAR = dict(texto="save!", pagina=(928, 0), u=43, v=116, **_PC)
P_CARREGAR = dict(texto="load!", pagina=(928, 0), u=70, v=116, **_PC)
P_MONSTROS = dict(texto="Monsters", pagina=(928, 0), u=43, v=104, **_PC)
P_SLOT = dict(texto="Slot", pagina=(928, 0), u=95, v=116, **_PC)
_TRANSP = {(960, 0): (0, 0), (992, 0): (0, 127), (928, 0): (0, 0)}
_SE, _RO, _TSU, _TO = (992, 0, 80, 16, 16), (960, 0, 32, 64), (992, 0, 48, 96), (992, 0, 96, 0)


def _fr(**k):
    return G(frase=dict(transparente=_TRANSP, **k))


def _monstros_e_slot(ent, dig_x0, dig_x1):
    """"1P モンスター | スロット1" -> "1P Monsters | Slot 1" (o dígito de cada lado é distinguido pela posição)."""
    return [_fr(ent=ent, usar=[(960, 0, 64, 64)], pecas=[P_MONSTROS], x=42,
                esconder=[(960, 0, 16, 64), (992, 0, 80, 16, 32), (960, 0, 32, 16)]),
            _fr(ent=ent, usar=[_SE], pecas=[P_SLOT], esconder=[_RO, _TSU, _TO],
                depois=[(992, 0, 112, dig_x0, 16, dig_x1)])]


# botão "コマ配置" (atlas 928,128) do tabuleiro: a frase vai para (66,112) da 896,128, vazio no CHESS, no CHESS_A e
# no CH_SEL. No tabuleiro as páginas 832..928,128 que ficam na VRAM são as do CH_SEL (os arquivos do xadrez não
# sobem as deles), por isso a palavra também é copiada para o CH_SEL (COPIAS). As outras partes apontam para o
# canto (0,48) da 928,128, que fica vazio (canto de uma área limpa) tanto no CHESS_A quanto no CH_SEL.
_POR_PECAS = G(relayout=dict(limpar=[((928, 128, 0), r) for r in [(0, 48, 16, 16), (48, 32, 32, 16), (112, 32, 16, 16)]],
                             extra=[((896, 128, 0), (66, 112, 62, 16))], outra_pagina=True,
                             fundo=0, gap=1, altura=14, cores=CLARO, palavras=[dict(ent=0, texto="Set Pieces")]))

IMAGENS = {
    "MODE.CVT": [
        G(pagina=(896, 128), rets=[[(72, 64, 48, 16), (72, 80, 48, 16)]], texto="Breed Mode"),
        G(pagina=(928, 128), rets=[[(80, 0, 48, 16), (80, 16, 48, 16)]], texto="Battle Mode"),
        G(pagina=(928, 128), rets=[[(80, 32, 48, 16), (80, 48, 32, 16)]], texto="Options"),
        G(pagina=(928, 128), rets=[[(80, 64, 48, 16), (80, 80, 48, 16)]], texto="Collection"),
        G(pagina=(928, 128), rets=[[(80, 96, 48, 16), (80, 112, 48, 16)]], texto="Campaign"),
        G(pagina=(960, 128), rets=[[(80, 0, 48, 16), (80, 16, 32, 16)]], texto="Free Battle"),
        G(pagina=(960, 128), rets=[[(80, 32, 48, 16), (80, 48, 16, 16)]], texto="2P Battle"),
    ],
    # página residente 992,0 (igual no CHESS_A): "ヒント" -> "Hint" em 0..32 (o ト em 32..40 fica, pode servir a
    # outro texto do código; o sprite do botão passa a recortar só 32 px); "注意" -> "Note"
    "FIRST.CVT": [
        G(pecas=[P_ESCOLHA, P_SALVAR, P_CARREGAR, P_MONSTROS, P_SLOT]),
        # "はい"/"いいえ" (960,0): botões inteiros, trocados no lugar
        G(pagina=(960, 0), rets=[[(19, 83, 26, 10)]], texto="Yes", fonte="pequena", gap=1, fundo=6,
          cores={0xA: 0xC, 2: 1, 3: 1, 5: 1, 7: 0xA}),
        G(pagina=(960, 0), rets=[[(51, 83, 26, 10)]], texto="No", fonte="pequena", gap=1, fundo=6,
          cores={0xA: 0xC, 2: 1, 3: 1, 5: 1, 7: 0xA}),
        G(pagina=(992, 0), rets=[[(0, 96, 32, 16)]], texto="Hint", fundo=0),
        G(pagina=(992, 0), rets=[[(80, 96, 48, 24)]], texto="Note", grosso=2, gap=1, fundo=0),
    ],
    # tela de escolher o personagem (páginas de 8 bpp sem compressão)
    "CHRSLCT.CVT": [
        # título sobre o fundo xadrez (azulejo de 16x16 refeito por baixo)
        G(faixa8=dict(paginas=[(512, 0), (576, 0), (640, 0)], rect=(0, 16, 320, 32),
                      padrao=((512, 0), (0, 0, 16, 16)), texto="Choose your character!", gap=1, grosso=2,
                      aneis=[9, 4, 4], cores={})),
        # "名前:" e "血液型:" (duas versões da ficha)
        *[G(faixa8=dict(paginas=[pg], rect=r, texto=t, fonte="pequena", gap=1, fundo=27, alinhar="esquerda",
                        margem=2, cores={2: 1, 3: 1, 5: 1, 7: 1, 0xA: s}))
          for pg, r, t, s in [((704, 0), (6, 6, 34, 19), "Name:", 20), ((704, 0), (6, 46, 44, 18), "Blood:", 20),
                              ((704, 128), (54, 1, 36, 22), "Name:", 24),
                              ((704, 128), (54, 66, 46, 20), "Blood:", 24)]],
        # botões do teclado: カナ, 英数 e もどる (o END já está em inglês)
        *[G(faixa8=dict(paginas=[(640, 128), (704, 128)], rect=r, texto=t, fonte="pequena", gap=1, fundo=17,
                        cores={2: 1, 3: 1, 5: 1, 7: 1, 0xA: 17}))
          for r, t in [((72, 92, 22, 12), "Kana"), ((98, 92, 22, 12), "ABC"), ((124, 76, 28, 12), "Back")]],
        G(faixa8=dict(paginas=[(768, 128)], rect=(4, 20, 28, 12), texto="Back", fonte="pequena", gap=1, fundo=4,
                      cores={2: 9, 3: 9, 5: 9, 7: 9, 0xA: 4})),
    ],
    # o botão "コマ配置" (entrada 0) também está no CHESS.CVT, que é a tabela de sprites do tabuleiro na Batalha
    # Livre. O CHESS.CVT não tem a página 928,128 (só um registro de referência), então as partes são reapontadas à
    # mão para onde o re-layout do CHESS_A pôs a palavra: (66,112) da 896,128 (os pixels vêm pelas COPIAS) e o
    # pixel vazio (0,48) da 928,128. Se o re-layout do CHESS_A mudar, conferir estes números na saída do inserir.
    "CHESS.CVT": [G(sprite=(5, 2), pos=(16, 8), tam=(32, 16)),
                  G(partes=[(0, 2, (896, 128), 67, 113, 51, 14, (15, 9)),
                            (0, 3, (928, 128), 0, 48, 1, 1, None),
                            (0, 4, (928, 128), 0, 48, 1, 1, None)])],
    "OPT_DT.CVT": [
        _fr(ent=11, usar=[(960, 0, 16, 16, 96), (960, 0, 16, 32, 96)], pecas=[P_ESCOLHA, P_SALVAR],
            esconder=[(960, 0, 16, 48, 32)]),
        _fr(ent=12, usar=[(960, 0, 32, 64), (960, 0, 32, 16)], pecas=[P_ESCOLHA, P_CARREGAR],
            esconder=[(960, 0, 48, 64), (960, 0, 64, 16), (960, 0, 16, 32), (960, 0, 16, 48)]),
        *_monstros_e_slot(34, 0, 208), *_monstros_e_slot(35, 16, 208),
        *[_fr(ent=k, usar=[_SE], pecas=[P_SLOT], esconder=[_RO, _TSU, _TO], depois=[(992, 0, 112)])
          for k in range(36, 46)],
    ],
    "CHESS_A.CVT": [
        G(sprite=(5, 2), pos=(16, 8), tam=(32, 16)),
        # "ターン" (736,384, desenhado pelo código): vermelho com contorno branco, em anéis
        G(pagina=(736, 384), rets=[[(0, 72, 40, 16)]], texto="Turn", gap=1, fundo=0, aneis=[1, 6, 0xA, 0xF], cores={}),
        # botão "コマ配置" (atlas 928,128): a frase vai para uma área vazia da 896,128
        _POR_PECAS,
        # "次のコマ" dentro da caixinha entre as setas
        G(pagina=(928, 128), rets=[[(81, 66, 37, 11)]], texto="Next", fonte="pequena", gap=1, fundo=8,
          cores={0xA: 0xC, 2: 1, 3: 2, 5: 3, 7: 7}),
        # menus da batalha (página 320,256: letras claras com contorno, fundo azul)
        G(pagina=(320, 256, 0), rets=[[(0, 0, 32, 16)]], texto="Undo", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(0, 16, 40, 16)]], texto="Resign", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(0, 32, 24, 16)]], texto="Pass", gap=1, fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(24, 32, 32, 16)]], texto="Move", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(0, 48, 48, 16)]], texto="Attack", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(0, 64, 32, 16)]], texto="Skill", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(0, 80, 80, 16)]], texto="CPU Monsters", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(80, 88, 32, 16)]], texto="Hint", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(320, 256, 0), rets=[[(80, 104, 32, 16)]], texto="End", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(384, 256, 0), rets=[[(0, 72, 72, 16)]], texto="1P Monsters", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(384, 256, 0), rets=[[(0, 88, 72, 16)]], texto="2P Monsters", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(384, 256, 0), rets=[[(0, 104, 48, 16)]], texto="Monster", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(384, 256, 0), rets=[[(48, 104, 56, 16)]], texto="Options", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(384, 256, 0), rets=[[(10, 10, 78, 13)]], texto="Gold Capsule", cores="auto"),
        G(pagina=(448, 256, 0), rets=[[(0, 96, 64, 16)]], texto="Tips", fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(448, 256, 0), rets=[[(0, 112, 88, 16)]], texto="All Monsters", fundo=0, alinhar="esquerda", cores=MENU),
        # painel do monstro (páginas 480,256 + 544,256 lado a lado) e caixas com nível
        G(pagina=(480, 256, 0), rets=[[(38, 29, 50, 14)]], texto="Tribe:", fonte="pequena", alinhar="esquerda",
          margem=1, cores="auto"),
        G(pagina=(480, 256, 0), rets=[[(38, 45, 50, 14)]], texto="Skill:", fonte="pequena", alinhar="esquerda",
          margem=1, cores="auto"),
        G(pagina=(480, 256, 0), rets=[[(11, 26, 15, 88)]], texto="MONSTER", vertical=True, passo=12, cores="auto"),
        G(pagina=(544, 256, 0), rets=[[(0, 31, 36, 12)]], texto="Type:", fonte="pequena", alinhar="esquerda",
          margem=1, cores="auto"),
        G(pagina=(352, 256, 0), rets=[[(4, 18, 40, 12)]], texto="Type", fonte="pequena", alinhar="esquerda",
          margem=1, cores="auto"),
        # "パス あと N 回" (o número é do código, entre "あと" e "回") -> "Pass left: N"
        G(pagina=(352, 256, 0), rets=[[(4, 107, 28, 14)]], texto="Pass", gap=1, cores={0xA: 0xC, 3: 2, 5: 2, 7: 8}),
        G(pagina=(352, 256, 0), rets=[[(34, 106, 21, 16)]], texto="left:", fonte="pequena", gap=1,
          cores={0xA: 0xC, 3: 2, 5: 2, 7: 8}),
        G(pagina=(352, 256, 0), rets=[[(67, 106, 12, 16)]], texto="", cores="auto"),
        # rótulo do nome da técnica: só a caixa clara original (x 82..106); depois dela vêm a borda e a faixa escura
        G(pagina=(416, 256, 0), rets=[[(82, 59, 25, 15)]], texto="Skill", fundo=0xE, cores=MENU),
        # avisos grandes do tabuleiro (página 864,128)
        G(pagina=(864, 128, 0), rets=[[(0, 64, 72, 16)]], texto="Damage!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(72, 64, 56, 16)]], texto="Act Again!", gap=1, fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 80, 96, 16)]], texto="Move Down!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 96, 88, 16)]], texto="Got an Egg!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 112, 120, 16), (88, 96, 40, 16)]], texto="Choose an egg to discard!",
          fundo=0, cores="auto"),
    ],
    "RAISE.CVT": JARDIM,
    "RAISE_A.CVT": [
    # placa "はこにわ" no alto do jardim (896,256): miolo escuro (fundo 0xD), moldura fica
    G(pagina=(896, 256, 0), rets=[[(7, 7, 38, 11)]], texto="Garden", fonte="pequena", gap=1, fundo=0xD, cores="auto"),
    # placa "アドバイス" da janela de conselho (entrada 126, página 832,256): miolo claro (fundo 0xE)
    G(pagina=(832, 256, 0), rets=[[(10, 68, 48, 10)]], texto="Advice", fonte="pequena", gap=1, fundo=0xE, cores="auto"),
        # menus do criadouro e listas de itens (letras claras, fundo azul)
        G(pagina=(672, 256, 0), rets=[[(0, 16, 40, 16)]], texto='Food', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(40, 16, 40, 16)]], texto='Items', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(0, 32, 40, 16)]], texto='Music', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(40, 32, 40, 16)]], texto='Hand', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(0, 48, 40, 16)]], texto='Garden', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(672, 256, 0), rets=[[(40, 48, 40, 16)]], texto='Stats', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(0, 64, 40, 16)]], texto='System', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(672, 256, 0), rets=[[(40, 64, 32, 16)]], texto='End', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(0, 96, 24, 16)]], texto='Meat', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(672, 256, 0), rets=[[(24, 96, 32, 16)]], texto='Salad', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(672, 256, 0), rets=[[(24, 112, 32, 16)]], texto='Fish', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(672, 256, 0), rets=[[(0, 112, 24, 16)]], texto='Drink', fundo=0, alinhar="esquerda", cores=MENU, fonte='pequena', gap=1),
        G(pagina=(704, 256, 0), rets=[[(8, 0, 40, 16)]], texto='Rice', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(48, 0, 32, 16)]], texto='Milk', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(8, 16, 32, 16)]], texto='Candy', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(704, 256, 0), rets=[[(40, 16, 32, 16)]], texto='Ice', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(88, 32, 32, 16)]], texto='Make', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(64, 64, 48, 16)]], texto='Swap', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(64, 80, 48, 16)]], texto='Merge', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(88, 48, 32, 16)]], texto='Free', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(80, 0, 32, 16)]], texto='Pet', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(80, 16, 32, 16)]], texto='Poke', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(704, 256, 0), rets=[[(0, 72, 48, 16)]], texto='Options', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(16, 16, 48, 16)]], texto='Dumbbell', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(768, 256, 0), rets=[[(80, 0, 24, 16)]], texto='Book', fundo=0, alinhar="esquerda", cores=MENU, gap=1),
        G(pagina=(768, 256, 0), rets=[[(64, 16, 32, 16)]], texto='Ball', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(16, 32, 48, 16)]], texto='Plush', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(64, 32, 32, 16)]], texto='TV', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(16, 48, 40, 16)]], texto='Rope', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(56, 48, 32, 16)]], texto='Puzzle', fundo=0, alinhar="esquerda", cores=MENU, fonte='pequena', gap=1),
        G(pagina=(768, 256, 0), rets=[[(88, 48, 40, 16)]], texto='Pops', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(96, 32, 32, 16)]], texto='Enka', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(0, 64, 40, 16)]], texto='Metal', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(0, 80, 48, 16)]], texto='Classic', fundo=0, alinhar="esquerda", cores=MENU),
        G(pagina=(768, 256, 0), rets=[[(0, 96, 48, 16)]], texto='Lullaby', fundo=0, alinhar="esquerda", cores=MENU),
        # atributos com UP / DOWN (página 928,256): a palavra encosta à direita, antes do UP/DOWN
        G(pagina=(928, 256, 0), rets=[[(0, 0, 40, 16)]], texto='Power', fundo=0, alinhar="direita", margem=5, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(0, 16, 56, 16)]], texto='Speed', fundo=0, alinhar="direita", margem=11, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(80, 0, 40, 16)]], texto='Body', fundo=0, alinhar="direita", margem=6, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(40, 32, 40, 16)]], texto='Brain', fundo=0, alinhar="direita", margem=5, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(0, 48, 40, 16)]], texto='Belly', fundo=0, alinhar="direita", margem=5, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(0, 64, 56, 16)]], texto='Mood', fundo=0, alinhar="direita", margem=11, cores=BRANCO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(40, 0, 40, 16)]], texto='Power', fundo=0, alinhar="direita", margem=3, cores=AMARELO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(56, 16, 56, 16)]], texto='Speed', fundo=0, alinhar="direita", margem=9, cores=AMARELO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(0, 32, 40, 16)]], texto='Body', fundo=0, alinhar="direita", margem=3, cores=AMARELO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(80, 32, 40, 16)]], texto='Brain', fundo=0, alinhar="direita", margem=3, cores=AMARELO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(40, 48, 40, 16)]], texto='Belly', fundo=0, alinhar="direita", margem=3, cores=AMARELO, sombra=8),
        G(pagina=(928, 256, 0), rets=[[(56, 64, 56, 16)]], texto='Mood', fundo=0, alinhar="direita", margem=9, cores=AMARELO, sombra=8),
        # painel do monstro (páginas 800,256 + 960,256)
        G(pagina=(800, 256, 0), rets=[[(6, 12, 38, 13)]], texto='Nickname', alinhar="esquerda", margem=0, cores=MENU, fonte='pequena', gap=1),
        G(pagina=(800, 256, 0), rets=[[(6, 27, 38, 14)]], texto='Species', alinhar="esquerda", margem=0, cores=MENU, gap=1),
        G(pagina=(800, 256, 0), rets=[[(8, 42, 36, 14)]], texto='Tribe', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(800, 256, 0), rets=[[(99, 43, 22, 12)]], texto='', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(800, 256, 0), rets=[[(8, 62, 39, 13)]], texto='Type', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(800, 256, 0), rets=[[(8, 83, 39, 13)]], texto='Age', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(800, 256, 0), rets=[[(71, 83, 30, 13)]], texto='days', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(800, 256, 0), rets=[[(8, 100, 39, 13)]], texto='State', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 11, 38, 14)]], texto='Power', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 29, 38, 14)]], texto='Speed', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 47, 38, 14)]], texto='Body', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 65, 38, 14)]], texto='Brain', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 83, 38, 14)]], texto='Belly', alinhar="esquerda", margem=1, cores=MENU),
        G(pagina=(960, 256, 0), rets=[[(39, 100, 38, 14)]], texto='Mood', alinhar="esquerda", margem=1, cores=MENU),
        *JARDIM,
        # pedido do apelido (576,256): duas tiras de 128 px lado a lado
        G(pagina=(576, 256, 0), rets=[[(0, 64, 128, 16), (0, 80, 128, 16)]], texto="Give your monster a nickname!", cores="auto"),
    ],
    "RAISE2.CVT": [
    # placa "はこにわ" no alto do jardim (896,256): miolo escuro (fundo 0xD), moldura fica
    G(pagina=(896, 256, 0), rets=[[(7, 7, 38, 11)]], texto="Garden", fonte="pequena", gap=1, fundo=0xD, cores="auto"),
    # placa "アドバイス" da janela de conselho (entrada 126, página 832,256): miolo claro (fundo 0xE)
    G(pagina=(832, 256, 0), rets=[[(10, 68, 48, 10)]], texto="Advice", fonte="pequena", gap=1, fundo=0xE, cores="auto"),
    ],
    "CONT.CVT": [
        # atlas da gerência (320,0): títulos e botões (os botões têm fundo cinza 8 na própria peça)
        G(relayout=dict(limpar=[((320, 0, 0), r) for r in
                                [(0, 0, 128, 32), (0, 48, 128, 32), (0, 32, 88, 16), (104, 32, 24, 16), (0, 80, 32, 16)]],
                        fundo=0, gap=1, altura=14, espaco=5, cores=MENU, palavras=[
            dict(ent=0, segmentos=["Collection"]),
            *[dict(ent=k, segmentos=["View", "Pieces"]) for k in (1, 5, 6, 7)],
            *[dict(ent=k, segmentos=["View", "Monsters"]) for k in (2, 8, 9)],
            *[dict(ent=k, segmentos=["My", "Eggs"]) for k in (3, 10, 11)],
            *[dict(ent=k, segmentos=["Monster", "Zoo"]) for k in (4, 12, 13, 14)],
            dict(ent=104, segmentos=["Monster", "No."]),
            dict(ent=15, segmentos=["Delete Piece"], fundo_peca=8),
            dict(ent=16, segmentos=["Other ", "Pieces"], fundo_peca=8, espaco=0),
            dict(ent=17, segmentos=["Quit"], fundo_peca=8),
            dict(ent=18, segmentos=["Make ", "Piece"], fundo_peca=8, espaco=0),
            dict(ent=19, segmentos=["View ", "Others"], fundo_peca=8, espaco=0)])),
        # painéis do monstro (576,0 + 608,0 e 640,0 + 672,0)
        G(pagina=(576, 0, 0), rets=[[(0, 4, 35, 13)]], texto='Name', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(0, 20, 35, 14)]], texto='Species', fonte='pequena', gap=1, alinhar='esquerda', margem=0, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(0, 35, 35, 14)]], texto='Tribe', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(91, 31, 29, 18)]], texto='Type', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(0, 4, 35, 13)]], texto='Name', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(0, 20, 35, 14)]], texto='Species', fonte='pequena', gap=1, alinhar='esquerda', margem=0, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(0, 35, 35, 14)]], texto='Tribe', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(91, 31, 29, 18)]], texto='Type', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(0, 49, 38, 14)]], texto='Age', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(63, 49, 10, 14)]], texto='d', cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(79, 49, 32, 14)]], texto='State', gap=1, alinhar='esquerda', margem=0, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(63, 68, 37, 14)]], texto='Power', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(61, 88, 39, 14)]], texto='Speed', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(576, 0, 0), rets=[[(63, 109, 37, 14)]], texto='Body', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(608, 0, 0), rets=[[(3, 13, 34, 14)]], texto='Brain', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(608, 0, 0), rets=[[(3, 34, 34, 14)]], texto='Belly', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(608, 0, 0), rets=[[(1, 55, 36, 14)]], texto='Mood', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(0, 48, 35, 14)]], texto='Skill', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(67, 64, 38, 14)]], texto='HP', alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(67, 79, 38, 14)]], texto='Attack', gap=1, alinhar='esquerda', margem=1, cores=MENU),
        G(pagina=(640, 0, 0), rets=[[(67, 95, 38, 14)]], texto='Defense', fonte='pequena', gap=1, alinhar='esquerda', margem=1, cores=MENU),
        # "いどう" fica entre o fim da 640,0 e o começo da 672,0: a palavra vai inteira na primeira parte
        G(pagina=(640, 0, 0), rets=[[(67, 112, 38, 16)]], texto='Move', alinhar='esquerda', margem=1, dy=-2, cores=MENU),
        G(pagina=(672, 0, 0), rets=[[(62, 0, 36, 8)]], texto='', cores=MENU),
        # rótulos brancos (768,0)
        G(pagina=(768, 0, 0), rets=[[(86, 0, 40, 16)]], texto='Tribe', fundo=0, alinhar='esquerda', cores='auto'),
        G(pagina=(768, 0, 0), rets=[[(86, 16, 40, 16)]], texto='Type', fundo=0, alinhar='esquerda', cores='auto'),
        # "はこにわN": a imagem inteira (N = 1) e, para 2..6, as primeiras 40 colunas + uma célula com o fim e o número
        G(pagina=(352, 0, 0), rets=[[(8, 2, 32, 10)]], texto='Garden', fonte='pequena', gap=1, alinhar='esquerda', margem=0, fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(40, 1, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(44, 1, 12, 12)]], texto='1', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(72, 2, 32, 10)]], texto='Garden', fonte='pequena', gap=1, alinhar='esquerda', margem=0, fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(104, 1, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(108, 1, 12, 12)]], texto='1', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(0, 17, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(4, 17, 12, 12)]], texto='2', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(24, 17, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(28, 17, 12, 12)]], texto='3', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(0, 33, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(4, 33, 12, 12)]], texto='4', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(24, 33, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(28, 33, 12, 12)]], texto='5', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(0, 49, 4, 12)]], texto='', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(4, 49, 12, 12)]], texto='6', fundo=8, cores=MENU),
        G(pagina=(352, 0, 0), rets=[[(48, 17, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(52, 17, 12, 12)]], texto='2', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(72, 17, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(76, 17, 12, 12)]], texto='3', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(48, 33, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(52, 33, 12, 12)]], texto='4', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(72, 33, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(76, 33, 12, 12)]], texto='5', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(48, 49, 4, 12)]], texto='', fundo=8, cores=APAGADO),
        G(pagina=(352, 0, 0), rets=[[(52, 49, 12, 12)]], texto='6', fundo=8, cores=APAGADO),
    ],
    "CH_SEL.CVT": [
        # nomes dos campos: tiras de kanji compartilhadas (832,0 e 832,128) -> cada nome numa tira própria
        G(relayout=dict(limpar=[((832, 0, 0), (0, 0, 128, 128)), ((832, 128, 0), (0, 0, 128, 128))], fundo=0,
                        altura=16, palavras=[
            dict(ent=64, texto="Crisis Hill"), dict(ent=65, texto="Sky Garden"), dict(ent=66, texto="Ruins of Doma"),
            dict(ent=67, texto="Border"), dict(ent=68, texto="Gorgona Valley"), dict(ent=69, texto="Cyrene Forest"),
            dict(ent=70, texto="Erebos River"), dict(ent=71, texto="Nemea Desert"),
            dict(ent=72, texto="Bridge of Valor"), dict(ent=73, texto="Last Fortress")], cores=CLARO)),
        G(pagina=(864, 128, 0), rets=[[(0, 96, 96, 24)]], texto="Zork Castle", fundo=0),
        # títulos e botões (atlas 928,128); as partes na página residente 960,0 do FIRST ficam transparentes
        G(relayout=dict(limpar=[((928, 128, 0), r) for r in
                                [(0, 0, 128, 48), (0, 48, 32, 16), (16, 64, 48, 16), (80, 64, 48, 16),
                                 (16, 80, 32, 16), (104, 96, 24, 16), (96, 112, 32, 16)]],
                        extra=[((896, 0, 0), (80, 64, 48, 64)), ((832, 128, 0), (0, 72, 64, 16)), ((608, 128, 0), (64, 64, 64, 64))],
                        esconder={(960, 0): (0, 0)}, outra_pagina=True,
                        fundo=0, gap=1, altura=14, cores=CLARO, palavras=[
            dict(ent=7, texto="Choose your opponent!"),
            dict(ent=10, texto="Field Select"),
            dict(ent=17, texto="Side/Turn Select"),
            dict(ent=29, texto="Side Select"),
            *[dict(ent=k, texto="Side Select") for k in range(82, 90)],
            dict(ent=23, texto="Side"),
            *[dict(ent=k, texto="First") for k in (22, 25, 26, 27, 28)],
            *[dict(ent=k, texto="Turn Order") for k in range(90, 95)],
            dict(ent=24, segmentos=["Turn Order", "Roulette"], espaco=3),
            dict(ent=62, segmentos=["Gold Capsule", "Roulette"], espaco=3),
            dict(ent=34, texto="Choose your pieces!"),
            dict(ent=43, texto="Basic Set"),
            dict(ent=44, texto="Collection")])),
        # "あと N コ" (faltam N peças): "Left:" antes do número
        G(pagina=(928, 128, 0), rets=[[(32, 112, 48, 16)]], texto="Left:", fonte="pequena", gap=1, fundo=0,
          alinhar="esquerda", margem=2, cores={0xA: 0xC, 2: 0xF, 3: 0xF, 5: 0xE, 7: 0xD}),
        # modos (864,0): "フリー対戦" e "2P対戦" dividem a peça "対戦"
        G(pagina=(864, 0, 0), rets=[[(0, 64, 96, 16)]], texto="Campaign", fundo=0),
        G(pagina=(864, 0, 0), rets=[[(0, 80, 48, 16)]], texto="Free", fundo=0, alinhar="direita", margem=2),
        G(pagina=(864, 0, 0), rets=[[(48, 80, 32, 16)]], texto="Battle", gap=1, fundo=0, alinhar="esquerda", margem=1),
        G(pagina=(864, 0, 0), rets=[[(80, 80, 32, 16)]], texto="2P", fundo=0, alinhar="direita", margem=2),
    ],
    "END.CVT": [
        # "おめでとう!" -> "BRAVO!": uma letra por posição (a animação levanta uma de cada vez); brilho em anéis
        *[G(pagina=(480, 256), rets=[r], texto=t, fundo=0, grosso=3, gap=0, aneis=BRILHO, cores={}, dy=dy)
          for r, t, dy in [([(0, 0, 48, 40)], "B", 0), ([(48, 0, 48, 40)], "R", 0),
                           ([(96, 0, 24, 40), (0, 40, 24, 40)], "A", 0), ([(24, 40, 40, 40)], "V", 0),
                           ([(64, 40, 48, 48)], "O", -4), ([(0, 80, 24, 48)], "!", -4)]],
    ],
    "OPENING.CVT": [
        # rótulos pequenos do menu do título (contorno 0xF, preenchimento 6)
        G(pagina=(416, 256), rets=[[(0, 56, 56, 16)]], texto="New Game", fundo=0, cores=TITULO),
        G(pagina=(416, 256), rets=[[(0, 72, 56, 16)]], texto="Continue", fundo=0, cores=TITULO),
        # botões grandes
        G(pagina=(544, 256), rets=[[(0, 24, 48, 16)]], texto="New", fundo=0, alinhar="direita"),
        G(pagina=(544, 256), rets=[[(48, 24, 48, 16)]], texto="Load", fundo=0, alinhar="direita"),
        G(pagina=(544, 256), rets=[[(0, 40, 32, 16)]], texto="Game", fundo=0, alinhar="esquerda"),
        *_botao(99, (1, 2), "New"),
        *_botao(100, (2, 1), "Load"),
    ],
}

# áreas copiadas depois da 2ª passada: (destino, página, origem, (u, v, w, h)). Arquivos com a mesma página na VRAM
# precisam do mesmo conteúdo nas áreas que um deles passou a usar, porque o jogo pode subir qualquer um deles por último.
COPIAS = [
    # "Set Pieces" do CHESS_A foi para (66,112) da 896,128, vazio no CHESS, no CHESS_A e no CH_SEL (a do CH_SEL é a
    # página que fica na VRAM no tabuleiro); o CH_SEL é copiado sem refazer, para não perder os sprites reapontados
    ("CHESS.CVT", (896, 128, 0), "CHESS_A.CVT", (66, 112, 62, 16)),
    ("CH_SEL.CVT", (896, 128, 0), "CHESS_A.CVT", (66, 112, 62, 16), {"refazer": False}),
]
