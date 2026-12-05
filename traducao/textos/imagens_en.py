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
    "CHESS_A.CVT": [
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
        G(pagina=(416, 256, 0), rets=[[(82, 58, 34, 16)]], texto="Skill", cores=MENU),
        # avisos grandes do tabuleiro (página 864,128)
        G(pagina=(864, 128, 0), rets=[[(0, 64, 72, 16)]], texto="Damage!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(72, 64, 56, 16)]], texto="Act Again!", gap=1, fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 80, 96, 16)]], texto="Move Down!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 96, 88, 16)]], texto="Got an Egg!", fundo=0, cores="auto"),
        G(pagina=(864, 128, 0), rets=[[(0, 112, 120, 16), (88, 96, 40, 16)]], texto="Choose an egg to discard!",
          fundo=0, cores="auto"),
    ],
    "RAISE_A.CVT": [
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
        # pedido do apelido (576,256): duas tiras de 128 px lado a lado
        G(pagina=(576, 256, 0), rets=[[(0, 64, 128, 16), (0, 80, 128, 16)]], texto="Give your monster a nickname!", cores="auto"),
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
