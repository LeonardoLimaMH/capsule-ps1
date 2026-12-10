# gera_cheat.py: códigos GameShark do chess, um por atributo (HP, ATK, DEF, MOV), com multiplicador por opção.
# Laço do ETC.BIN (base 0x80097800) que copia os 5 atributos da lista de peças para a ficha (0x800A28D8..0x800A28FC):
#   v1 = lista + i; lbu v0,9(v1); a0 = ficha + i; sb v0,0x21(a0) (máximo); lbu v0,9(v1); i++; sb v0,0x26(a0) (atual)
# Desvio em 0x800A28DC para uma rotina na área livre do kernel; i (a1) = 0 HP, 1 ATK, 2 DEF, 3 MOV, 4 LV.
# Fichas do 1P: 0x800859F8 + k*0x7C, k = 0..5 (a3 < 0x80085CE0).
# Tabela: um halfword por atributo em TABELA + 2i (byte baixo = deslocamento: 0 sem cheat, 1 x2, 2 x4, 3 x8,
# 8 teto; byte alto = teto: 255, ou 9 no MOV, que o painel mostra com 1 dígito). Cada cheat grava o seu halfword com
# o código A7 do DuckStation, que devolve 0000 quando o cheat é desligado: desligar vale já na partida seguinte.
# O desvio e a rotina ficam na memória, mas com a tabela zerada a rotina só copia o valor original.
import json

ROTINA = 0x8000D000
TABELA = 0x8000D0F0
LACO, VOLTA = 0x800A28DC, 0x800A28EC


def j(alvo):
    return 0x08000000 | ((alvo >> 2) & 0x03FFFFFF)


def rotina():
    # v1 (lista + i) é recalculado pelo próprio laço no delay slot do bne, então fica livre aqui
    w = [0x90620009,                         # 0  lbu   v0, 9(v1)
         0x3C018008,                         # 1  lui   at, 0x8008
         0x34215CE0,                         # 2  ori   at, at, 0x5CE0
         0x00E1082B,                         # 3  sltu  at, a3, at        (ficha do 1P?)
         0x1020000B,                         # 4  beq   at, zero, grava
         0x00051840,                         # 5  sll   v1, a1, 1
         0x3C018001,                         # 6  lui   at, 0x8001
         0x00611821,                         # 7  addu  v1, v1, at
         0x9061D0F0,                         # 8  lbu   at, -0x2F10(v1)   (deslocamento: TABELA + 2i)
         0x9063D0F1,                         # 9  lbu   v1, -0x2F0F(v1)   (teto: TABELA + 2i + 1)
         0x10200005,                         # 10 beq   at, zero, grava   (atributo sem cheat)
         0x00221004,                         # 11 sllv  v0, v0, at
         0x0062082B,                         # 12 sltu  at, v1, v0        (passou do teto?)
         0x10200002,                         # 13 beq   at, zero, grava
         0x00000000,                         # 14 nop
         0x00601021,                         # 15 addu  v0, v1, zero      (teto)
         0xA0820021,                         # 16 grava: sb v0, 0x21(a0)
         j(VOLTA),                           # 17 j     0x800A28EC
         0xA0820026]                         # 18 sb    v0, 0x26(a0)
    assert TABELA == 0x8000D0F0
    return w


def linhas_comuns():
    out = []
    for k, w in enumerate(rotina()):
        a = ROTINA + 4 * k
        out += ["%08X %04X" % (0x80000000 | (a & 0xFFFFFF), w & 0xFFFF),
                "%08X %04X" % (0x80000000 | ((a + 2) & 0xFFFFFF), w >> 16)]
    # com o ETC.BIN carregado (0x800A28D4 = 0x3821, só ele tem isso), instala o desvio
    jj = j(ROTINA)
    out += ["D00A28D4 3821", "80%06X %04X" % (LACO & 0xFFFFFF, jj & 0xFFFF),
            "D00A28D4 3821", "80%06X %04X" % ((LACO + 2) & 0xFFFFFF, jj >> 16)]
    return out


# (nome, índice, teto, opções): o painel do tabuleiro mostra só 1 dígito do MOV, por isso o teto 9
ATRIBUTOS = [("HP", 0, 255, [("x2", 1), ("x4", 2), ("x8", 3), ("255 (maximo)", 8)]),
             ("ATK", 1, 255, [("x2", 1), ("x4", 2), ("x8", 3), ("255 (maximo)", 8)]),
             ("DEF", 2, 255, [("x2", 1), ("x4", 2), ("x8", 3), ("255 (maximo)", 8)]),
             ("MOV", 3, 9, [("x2", 1), ("x4", 2), ("9 (maximo)", 8)])]

# ---------- Dano no chess (CHESS.BIN, base 0x80097800) ----------
# Em 0x800B9B1C o jogo lê o HP atual (lbu v0, 0xE(s1); s1 = ficha + 0x18), o dano (lbu v1, 0x710(s0)), faz
# subu v0, v0, v1 e grava o novo HP em 0x6B(s1) (o painel desce até ele). O "j 0x800B9B38" em 0x800B9B2C vira um
# desvio para ROTINA_DANO; o sb do delay slot já gravou o HP novo, e a rotina corrige conforme as chaves:
#   FLAG_INVENCIVEL (halfword): peça do 1P (s1 < 0x80085CF8) volta a ter o HP de antes do golpe;
#   FLAG_UM_GOLPE  (halfword): peça da CPU/2P que levou dano > 0 fica com HP 0.
ROTINA_DANO = 0x8000D080
FLAG_INVENCIVEL, FLAG_UM_GOLPE = 0x8000D0F8, 0x8000D0FA
DANO_DESVIO, DANO_VOLTA = 0x800B9B2C, 0x800B9B38
DANO_ORIGINAL = 0x0802E6CE            # j 0x800B9B38


def rotina_dano():
    def beq(rs, rt, de, para): return 0x10000000 | (rs << 21) | (rt << 16) | ((para - de - 1) & 0xFFFF)
    AT, V0, V1, S1, Z = 1, 2, 3, 17, 0
    CPU, FIM = 12, 19
    w = [0x3C018008,                         # 0  lui   at, 0x8008
         0x34215CF8,                         # 1  ori   at, at, 0x5CF8
         0x0221082B,                         # 2  sltu  at, s1, at        (peça do 1P?)
         beq(AT, Z, 3, CPU),                 # 3  beq   at, zero, cpu
         0x3C018001,                         # 4  lui   at, 0x8001
         0x9021D0F8,                         # 5  lbu   at, -0x2F08(at)  (FLAG_INVENCIVEL)
         0x00000000,                         # 6  nop
         beq(AT, Z, 7, FIM),                 # 7  beq   at, zero, fim
         0x00000000,                         # 8  nop
         0x9222000E,                         # 9  lbu   v0, 0xE(s1)       (HP de antes)
         beq(Z, Z, 10, FIM),                 # 10 b     fim
         0xA222006B,                         # 11 sb    v0, 0x6B(s1)
         0x9021D0FA,                         # 12 cpu: lbu at, -0x2F06(at) (FLAG_UM_GOLPE)
         0x00000000,                         # 13 nop
         beq(AT, Z, 14, FIM),                # 14 beq   at, zero, fim
         0x00000000,                         # 15 nop
         beq(V1, Z, 16, FIM),                # 16 beq   v1, zero, fim     (errou: dano 0)
         0x00000000,                         # 17 nop
         0xA220006B,                         # 18 sb    zero, 0x6B(s1)
         j(DANO_VOLTA),                      # 19 fim: j 0x800B9B38
         0x00000000]                         # 20 nop
    assert ROTINA_DANO + 4 * len(w) <= TABELA
    return w


def linhas_dano():
    out = []
    for k, w in enumerate(rotina_dano()):
        a = ROTINA_DANO + 4 * k
        out += ["%08X %04X" % (0x80000000 | (a & 0xFFFFFF), w & 0xFFFF),
                "%08X %04X" % (0x80000000 | ((a + 2) & 0xFFFFFF), w >> 16)]
    jj = j(ROTINA_DANO)
    lo = DANO_ORIGINAL & 0xFFFF
    # com o CHESS.BIN carregado (o desvio ainda original), troca a metade alta e depois a baixa
    out += ["D0%06X %04X" % (DANO_DESVIO & 0xFFFFFF, lo), "80%06X %04X" % ((DANO_DESVIO + 2) & 0xFFFFFF, jj >> 16),
            "D0%06X %04X" % (DANO_DESVIO & 0xFFFFFF, lo), "80%06X %04X" % (DANO_DESVIO & 0xFFFFFF, jj & 0xFFFF)]
    return out


# ---------- Collection: bit "owned" (0x20 no byte +0x14) das 103 fichas de D_80063940 (0x3C cada) ----------
def linhas_colecao():
    return ["31%06X 0020" % ((0x80063940 + n * 0x3C + 0x14) & 0xFFFFFF) for n in range(103)]


if __name__ == "__main__":
    out = {"comum": linhas_comuns(),
           # A7 (extensão do DuckStation ao GameShark): grava se o valor atual for 0000 e devolve 0000 ao desligar
           "atributos": {n: {"linhas": ["A7%06X 0000%02X??" % ((TABELA + 2 * i) & 0xFFFFFF, teto)],
                             "opcoes": op} for n, i, teto, op in ATRIBUTOS},
           "dano": linhas_dano(),
           "invencivel": ["A7%06X 00000001" % (FLAG_INVENCIVEL & 0xFFFFFF)],
           "um_golpe": ["A7%06X 00000001" % (FLAG_UM_GOLPE & 0xFFFFFF)],
           "colecao": linhas_colecao()}
    json.dump(out, open("codigos.json", "w"), indent=1)
    print(len(out["comum"]), "linhas comuns")
