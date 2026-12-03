#include "common.h"

s32 func_800C662C(s32 a0, s32 a1) {
    extern u8 D_80100F38[];
    extern u8 D_80091618[];
    extern s32 func_800B1260(s32);

    typedef struct {
        u8 _p00[0x2BC];
        u8 *unk2BC;
        u8 _p2C0[0xB6];
        s16 unk376;
        u8 _p378[0x424];
    } S_100F38;
    typedef struct {
        u8 _p00[0xE4];
        s16 unkE4;
        u8 _pE6[0xC2];
    } S_91618;
    S_100F38 *p;
    s16 v;
    s32 n;

    p = &((S_100F38 *)D_80100F38)[func_800B1260(a1) & 0xFFFF];
    p->unk2BC++;
    switch (p->unk376 = *p->unk2BC) {
    case 0xFF:
        v = ((S_91618 *)D_80091618)[func_800B1260(a1) & 0xFFFF].unkE4;
        if (v < 0x1A) {
            n = 2;
        } else if (v < 0x34) {
            n = 3;
        } else if (v < 0x67) {
            n = 4;
        } else if (v < 0x9A) {
            n = 5;
        } else if (v < 0xCD) {
            n = 6;
        } else {
            n = 7;
        }
        p->unk376 = n;
        break;
    case 0xFE:
        p->unk376 = 100;
        break;
    }
    return (s32)++p->unk2BC;
}

s32 func_800C675C(s32 a0, s32 a1) {
    extern u8 D_80100F38[];
    extern s32 func_800B1260(s32);
    u8 *p = D_80100F38 + (func_800B1260(a1) & 0xFFFF) * 0x79C;
    s16 count = *(s16 *)(p + 0x376) - 1;
    *(s16 *)(p + 0x376) = count;
    if (count == 0) {
        u8 *q = p;
        q += *(s16 *)(p + 0x2CC) * 4;
        *(s32 *)(p + 0x2BC) = *(s32 *)(q + 0x2F0);
    } else {
        *(s32 *)(p + 0x2BC) = *(s32 *)(p + 0x2DC + *(s16 *)(p + 0x2CC) * 4);
    }
    return *(s32 *)(p + 0x2BC);
}

s32 func_800C6800(s32 a0, s32 a1) {
    extern u8 D_80100F38[], D_80091618[];
    extern s32 D_8006AF84[];
    extern s32 func_800B1260(s32);
    extern s32 func_800B46EC(s32);
    register s32 t asm("s2") = *D_8006AF84;
    u16 k = func_800B1260(a1);
    u8 *p = D_80100F38 + k * 0x79C;
    u8 *base;
    u8 *e;
    register s32 d asm("s0");
    base = D_80091618;
    e = k * 0x1A8 + base;
    if (*(u16 *)(e + 0x62) == 1) {
        d = *(s32 *)(e + 0x6C);
        d = t - d;
        d = d < func_800B46EC(*(s16 *)(p + 0x36A));
        if (d == 0) {
            while (**(u8 **)(p + 0x2BC) != 0x21) {
                (*(u8 **)(p + 0x2BC))++;
            }
            return *(s32 *)(p + 0x2BC);
        }
    } else if (*(u16 *)(e + 0x66) == 1) {
        d = *(s32 *)(e + 0x74);
        d = t - d;
        d = d < func_800B46EC(*(s16 *)(p + 0x36A));
        if (d == 0) {
            while (**(u8 **)(p + 0x2BC) != 0x21) {
                (*(u8 **)(p + 0x2BC))++;
            }
            return *(s32 *)(p + 0x2BC);
        }
    }
    while (**(u8 **)(p + 0x2BC) != 0x20) {
        (*(u8 **)(p + 0x2BC))--;
    }
    *(s32 *)(p + 0x2BC) += 1;
    return *(s32 *)(p + 0x2BC);
}

s32 func_800C69B0(s32 unused, s32 arg1) {
    extern u8 D_80100F38[];
    extern s32 D_8006AF84[];
    extern u8 D_8006AFCC[];
    extern s32 func_800B1260(s32);
    extern s32 func_800B46EC(s32);
    s32 t = D_8006AF84[0];
    u8 *p = D_80100F38 + (func_800B1260(arg1) & 0xFFFF) * 0x79C;
    register u8 *pc asm("a0");
    register u8 *table asm("v1") = D_8006AFCC;
    struct { u8 pad[0x38]; s32 value; } *entry;

    entry = (void *)&table[*(s16 *)(p + 0x2BA) * 4];
    t -= entry->value;
    if (t >= func_800B46EC(*(s16 *)(p + 0x36A))) {
        pc = *(u8 **)(p + 0x2BC);
        if (*pc != 0x21) {
            register u8 *n asm("v0");
            register u8 *old asm("v1");
            do {
                n = pc + 1;
                old = pc;
                *(u8 **)(p + 0x2BC) = n;
                pc = n;
            } while (old[1] != 0x21);
        }
        return (s32)*(u8 **)(p + 0x2BC);
    }
    pc = *(u8 **)(p + 0x2BC);
    if (*pc != 0x20) {
        register u8 *n asm("v0");
        register u8 *old asm("v1");
        do {
            n = pc - 1;
            old = pc;
            *(u8 **)(p + 0x2BC) = n;
            pc = n;
        } while (old[-1] != 0x20);
    }
    return (s32)(++*(u8 **)(p + 0x2BC));
}
