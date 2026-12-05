"""Palavras desenhadas como imagem, em inglês. Por arquivo: grupos de retângulos (u, v, w, h) de uma página (x, y),
na ordem em que aparecem na tela, e o texto que os ocupa (ver imagens.aplicar_grupo)."""

# preenchimento mais claro, como nas palavras originais dos menus (índice 1 = branco na paleta da fonte)
CLARO = {2: 1, 3: 1, 5: 3, 7: 6}


def G(**k):
    k.setdefault("cores", CLARO)
    return k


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
}
