#include "common.h"

static inline s32 verifica_indice_8009B150(s32 i) {
    extern u16 D_8006AF80[];
    extern u8 D_80091618[];
    register s32 indice asm("v1") = i;
    register u32 deslocamento asm("v0") = (u32)indice << 1;
    u8 *p;

    deslocamento += indice;
    deslocamento = (deslocamento << 2) + indice;
    deslocamento = (deslocamento << 2) + indice;
    p = (deslocamento << 3) + D_80091618;

    if (*(u16 *)(p + 0x10) == 0xFFFF || i == *D_8006AF80) {
        return 0;
    }
    if (*(u16 *)(p + 0x8A) != 0xFFFF) {
        return 0;
    }
    return *(u16 *)(p + 0x84) < 3U;
}

s32 func_8009B150(void) {
    extern u8 D_8008ED68[];
    extern s32 D_8008F710[];
    extern s32 D_8008F704[];
    extern void func_80034AB0(s32);
    u8 *base = D_8008ED68;
    s32 s0 = *(s32 *)(base + 0x99C);
    s32 flags = *(s32 *)(base + 0x88);
    register s32 ret asm("a3") = 0;
    u32 temp_a0;
    s32 result;
    if (flags & 0x20) {
        func_80034AB0(0x48);
        ret = 1;
    } else if (flags & 0x40) {
        func_80034AB0(0x5D);
        ret = -1;
    } else if (flags & 0x2000) {
        u8 *b = base;
        do {
            temp_a0 = *(u32 *)(b + 0x99C);
            temp_a0 += 1;
            temp_a0 %= 6;
            *(s32 *)(b + 0x99C) = temp_a0;
        } while (!verifica_indice_8009B150(temp_a0));
        *D_8008F710 = 2;
    } else if (flags & 0x8000) {
        u8 *b = base;
        do {
            temp_a0 = *(u32 *)(b + 0x99C);
            temp_a0 += 5;
            temp_a0 %= 6;
            *(s32 *)(b + 0x99C) = temp_a0;
        } while (!verifica_indice_8009B150(temp_a0));
        *D_8008F710 = 1;
    }
    result = ret;
    if (s0 != *D_8008F704) {
        func_80034AB0(0x84);
        result = 2;
    }
    return result;
}

INCLUDE_ASM("asm/raise/nonmatchings/raise_8009B150", func_8009B350);

INCLUDE_ASM("asm/raise/nonmatchings/raise_8009B150", func_8009B4DC);
