# confere_unico.py <pasta do disco> <endereço> <valor16>
# Lista os arquivos do disco que têm o halfword <valor16> no <endereço>, supondo que eles sejam carregados na base
# dos overlays (0x80097800). Uma condição D0/A7 de cheat é segura quando só o overlay certo aparece.
# Exemplo: python3 confere_unico.py ~/capsule-ps1/disc/MASTER 0x800B9B2C E6CE   -> só PSF/CHESS.BIN
import os, struct, sys

BASE = 0x80097800
pasta, endereco, valor = sys.argv[1], int(sys.argv[2], 16), int(sys.argv[3], 16)
off = endereco - BASE
achados = []
for raiz, _, arquivos in os.walk(os.path.expanduser(pasta)):
    for nome in arquivos:
        caminho = os.path.join(raiz, nome)
        with open(caminho, "rb") as f:
            f.seek(off)
            d = f.read(2)
        if len(d) == 2 and struct.unpack("<H", d)[0] == valor:
            achados.append(os.path.relpath(caminho, os.path.expanduser(pasta)))
print("\n".join(achados) if achados else "nenhum arquivo")
