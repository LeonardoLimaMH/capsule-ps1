#include "ghidra.h"
#include "matching.h"
#include "common.h"

s32 func_800A7CBC(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    extern u32 D_80063940[][15];
    s32 result = 0;
    register u8 *p asm("t1") = arg1 + 0x14;
    s32 value;

    if (arg4 == 6) {
        value = D_80063940[(arg0 + (arg2 * 0x2E8 + arg3 * 0x7C))[0x5E8]][8] >> 7;
    } else {
        value = D_80063940[(arg0 + (arg2 * 0x2E8 + arg3 * 0x7C))[0x5E8]][8] >> 11;
    }
    value &= 0xF;
    if (*(s16 *)(p + 0x10) < 0 || value < 2) {
        result = 3;
    } else if (*(s16 *)(p + 0x10) == 0 && *(s32 *)(p + 0xC) == value - 2) {
        result = 1;
        if (*(u16 *)(p + 0x12) != 0) {
            result = 2;
        }
    }
    return result;
}

static inline s32 classificar_800A7DCC(u8 *arg0, u8 *arg1, s32 offset, s32 shift) {
    extern u32 D_80063940[][15];
    register s32 resultado asm("a2") = 0;
    register u32 dados asm("v0") = D_80063940[(arg0 + offset)[0x5E8]][8];
    register s32 valor asm("a0") = dados >> shift;
    u8 *p = arg1 + 0x14;
    s16 estado = *(s16 *)(p + 0x10);

    valor &= 0xF;
    if (estado < 0 || valor < 2) {
        resultado = 3;
    } else if (estado == 0) {
        dados = valor - 2;
        if (*(s32 *)(p + 0xC) == (s32)dados) {
            resultado = 1;
            if (*(u16 *)(p + 0x12) != 0) {
                resultado = 2;
            }
        }
    }
    return resultado;
}

void func_800A7DCC(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    extern void func_800B91F0(u8 *, u8 *);
    register u8 *tabuleiro asm("t0") = arg0;
    u8 *base = tabuleiro + 0x5D0;
    register s32 offset asm("a0") = arg3 * 0x7C + arg2 * 0x2E8;
    s32 tipo = (base + offset)[0x3A] & 0x7F;
    register s32 resultado asm("a1");
    register s32 marcar asm("s2");
    s32 slot;
    register u8 *p asm("a0");
    register u8 *selecionados asm("v0");

    switch (tipo) {
    case 6:
        resultado = classificar_800A7DCC(tabuleiro, arg1, offset, 7);
        if (resultado == 3) {
            goto indicar_bloqueio;
        }
        if (resultado <= 0) {
            return;
        }
        marcar = 0;
        if (resultado == 2) {
            marcar = 1;
            base[0x60D] = marcar;
        }
        if (arg2 != base[0x5FA] || arg3 != (base + arg2)[0x5FB]) {
            goto aplicar_efeito;
        }
        slot = base[0x70C];
        if (*(s16 *)(base + 0x710) != 0) {
            p = base + (slot * 0x7C + (1 - arg2) * 0x2E8);
            *(u32 *)(p + 0x30) |= 1;
        } else {
            s32 coluna = slot * 0x7C;
            s32 lado = (1 - arg2) * 0x2E8;
            register u8 *alvo asm("v0") = base + (coluna + lado);
            if (*(u32 *)(alvo + 0x34) & 0x20000) {
                func_800B91F0(base, base + (lado + 0x18) + coluna);
            }
        }
        if (marcar == 0) {
            return;
        }
        goto marcar_alvo;

    case 7:
        resultado = classificar_800A7DCC(tabuleiro, arg1, offset, 11);
        if (resultado == 3) {
            goto indicar_bloqueio;
        }
        if (resultado > 0) {
            base[0x60D] = 1;
        }
        return;

    case 8:
        return;

    case 9:
        resultado = classificar_800A7DCC(tabuleiro, arg1, offset, 11);
        if (resultado == 3) {
indicar_bloqueio:
            base[0x60D] = 2;
            return;
        }
        if (resultado <= 0) {
            return;
        }
        if (resultado == 2) {
            marcar = 1;
            base[0x60D] = marcar;
        }
aplicar_efeito:
        selecionados = base + 0x5FC;
        selecionados -= arg2;
        slot = *selecionados;
        if (*(s16 *)(base + 0x710) != 0) {
            p = base + (slot * 0x7C + (1 - arg2) * 0x2E8);
            *(u32 *)(p + 0x30) |= 1;
        }
        if (resultado != 2) {
            return;
        }
marcar_alvo:
        p = base + (slot * 0x7C + (1 - arg2) * 0x2E8);
        *(u32 *)(p + 0x34) |= 8;
        return;
    }
}

void func_800A81D8(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    typedef struct {
        u8 pad[0x26];
        u8 unk26;
        u8 pad2[0x7C - 0x27];
    } Unk7C;
    extern u16 D_80100BC4[];

    register u8 *p asm("a0");
    register s32 offset asm("v0");

    offset = 0x280 - D_80100BC4[0];
    *(s16 *)(arg1 + 0x28) = offset;
    offset = (arg2 << 7) - D_80100BC4[1];
    *(s16 *)(arg1 + 0x2A) = offset;

    offset = arg2 * 0x2E8 + 0x5E8;
    p = arg0 + offset;
    offset = arg3 * sizeof(Unk7C);
    p += offset;
    switch (((Unk7C *)p)->unk26) {
    case 0:
        *(s16 *)(arg1 + 0x28) -= 0x40;
        break;
    case 1:
        *(s16 *)(arg1 + 0x28) -= 0x80;
        break;
    case 2:
        *(s16 *)(arg1 + 0x28) -= 0xC0;
        break;
    case 3:
        *(s16 *)(arg1 + 0x28) -= 0xC0;
        *(s16 *)(arg1 + 0x28) += arg3 << 5;
        break;
    case 4:
        break;
    }
}
