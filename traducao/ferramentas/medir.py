"""Mede a largura das palavras desenhadas como imagem (imagens_<idioma>.py), nas duas fontes e com gap 0, 1 e 2.

Uso: python3 traducao/ferramentas/medir.py "Pôr Peças" "Set Pieces" ...
Saída: g1:49x13 = fonte grande, gap 1, 49 px de largura e 13 de altura (p = fonte pequena). Compare com o retângulo
(rets) que a palavra vai ocupar e com a parte do sprite que a mostra: o que passar do recorte não aparece, e o
número que o código desenha ao lado ("Left: 6", "Passe: 3") pode cobrir a última letra.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import imagens  # noqa: E402

for t in sys.argv[1:]:
    medidas = []
    for fonte in ("grande", "pequena"):
        for gap in (0, 1, 2):
            m = imagens.texto(t, gap=gap, fonte=fonte)
            medidas.append(f"{fonte[0]}{gap}:{len(m[0])}x{len(m)}")
    print(f"{t!r:24}", " ".join(medidas))
