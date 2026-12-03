#include "common.h"

INCLUDE_ASM("asm/raise/nonmatchings/raise_800E6E68", func_800E6E68);

s32 func_800E733C(u16 arg0, s32 arg1) {
    extern u8 D_800916E8[], D_800F21C0[];
    register s32 ret asm("t0") = 0;
    register s16 *p asm("a3") = (s16 *)(D_800916E8 + 2 + arg0 * 0x1A8);
    register s32 i asm("a2") = ret;
    register u32 base asm("a0");
    register s32 coluna asm("a1") = arg1;

    register u32 id asm("a0") = *(u16 *)(D_800916E8 + 2 + arg0 * 0x1A8 - 0x40);
    register u8 *tabela asm("v1") = D_800F21C0;

    {
        register u32 deslocamento asm("v0") = id << 2;

        deslocamento += id;
        deslocamento <<= 5;
        base = deslocamento + (u32)tabela;
    }

    for (; i < 8; i++, p++) {
        s16 *linha = (s16 *)((coluna * 16) + base);

        if (*p < linha[i]) {
            ret = 1;
            break;
        }
    }
    return ret;
}

INCLUDE_ASM("asm/raise/nonmatchings/raise_800E6E68", func_800E73D8);
