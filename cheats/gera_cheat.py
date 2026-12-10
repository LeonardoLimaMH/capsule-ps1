# gera_cheat.py: códigos GameShark do chess (HP/ATK/DEF das peças do 1P x2 ou x4, teto 255)
# Laço do ETC.BIN (base 0x80097800) que copia os 5 atributos da lista de peças para a ficha (0x800A28D8..0x800A28FC):
#   v1 = lista + i; lbu v0,9(v1); a0 = ficha + i; sb v0,0x21(a0) (máximo); lbu v0,9(v1); i++; sb v0,0x26(a0) (atual)
# Desvio em 0x800A28DC para uma rotina na área livre do kernel; i = 0 HP, 1 ATK, 2 DEF, 3 MOV, 4 LV.
# Fichas do 1P: 0x800859F8 + k*0x7C, k = 0..5 (a3 < 0x80085CE0).
def j(alvo): return 0x08000000 | ((alvo >> 2) & 0x03FFFFFF)
def rotina(shift, base):
    w = [0x90620009,                 # lbu   v0, 9(v1)
         0x2CA10003,                 # sltiu at, a1, 3        (só HP, ATK, DEF)
         0x1020000A,                 # beq   at, zero, grava
         0x3C018008,                 # lui   at, 0x8008
         0x34215CE0,                 # ori   at, at, 0x5CE0
         0x00E1082B,                 # sltu  at, a3, at       (ficha do 1P?)
         0x10200006,                 # beq   at, zero, grava
         0x00000000,                 # nop
         0x00021000 | (shift << 6),  # sll   v0, v0, shift
         0x2C410100,                 # sltiu at, v0, 256
         0x14200002,                 # bne   at, zero, grava
         0x00000000,                 # nop
         0x240200FF,                 # addiu v0, zero, 255    (teto)
         0xA0820021,                 # grava: sb v0, 0x21(a0)
         j(0x800A28EC),              # j     de volta (i++)
         0xA0820026]                 # sb    v0, 0x26(a0)
    return w
def codigo(shift, base):
    L = []
    for k, w in enumerate(rotina(shift, base)):
        a = base + 4 * k
        L.append(f"80{a & 0xFFFFFF:06X} {w & 0xFFFF:04X}")
        L.append(f"80{(a + 2) & 0xFFFFFF:06X} {w >> 16:04X}")
    jw = j(base)
    for a, h in ((0x800A28DC, jw & 0xFFFF), (0x800A28DE, jw >> 16)):
        L.append("D00A28D4 3821")          # só com o CHESS.BIN carregado (addu a3, t1, t2)
        L.append(f"80{a & 0xFFFFFF:06X} {h:04X}")
    return "\n".join(L)
if __name__ == "__main__":
    import json
    out = {"x2": codigo(1, 0x8000D000), "x4": codigo(2, 0x8000D080)}
    json.dump(out, open("codigos.json", "w"), indent=1)
    print(out["x2"])
