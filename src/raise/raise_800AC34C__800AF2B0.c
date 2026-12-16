#include "common.h"

/* entrada de 0x1A8 bytes da tabela D_80091618 */
typedef struct {
    u16 unk0;
    u8 pad2[0xE];
    u16 unk10;
    u8 pad12[0x78];
    u16 unk8A;
    u8 pad8C[0x11C];
} S_80091618;
extern S_80091618 D_80091618[];

typedef struct {
    u8 _p00[0xC];
    s32 unkC;
    u8 _p10[0x14];
    s32 unk24;
    u8 _p28[0xA8];
    s32 unkD0;
} S_800EEB9C_local;

extern S_800EEB9C_local D_800EEB9C;
extern u16 func_800B065C(s32, s32);
extern s32 func_800E0FB8(s32, s32);
extern s32 func_800E0DF8(void);
extern u16 func_800B0440(s32, s32);

void func_800AF2B0(void) {
    func_800AF380();
    func_800AF760();
    func_800AF98C();
    if (func_800AFEB8() == 0) {
        func_800B026C();
    }
}

s32 func_800AF2F8(void) {
    return 0;
}

void func_800AF300(void) {

}

#include "ghidra.h"
void func_800AF308(undefined4 param_1)

{
    extern s32 D_8006AF84[];
  func_800B0A8C(param_1,((*D_8006AF84) % 0x7080) / 0x4b0);
  return;
}

/* entrada de 0x1A8 bytes da tabela D_80091618 */

void func_800AF380(void) {
    typedef struct {
        u8 _p00[0x10];
        u16 unk10;
        u8 _p12[0x78];
        u16 unk8A;
        u8 _p8C[0x11C];
    } S_91618;
    extern u16 D_8006AF80[];
    extern void func_800AFAC0(void);
    extern void func_800D533C(void);
    extern void func_800B1088(s32, s32, s32);
    s32 i;
    S_91618 *p;

    func_800AFAC0();
    func_800D533C();
    p = ((S_91618 *)D_80091618);
    for (i = 0; i < 6; i++) {
        u16 a0 = i;
        s32 val;

        if (p[a0].unk10 == 0xFFFF) {
            val = -1;
        } else if (a0 == *D_8006AF80) {
            val = 1;
        } else {
            val = (a0 != p[*D_8006AF80].unk8A) * 2;
        }
        func_800B1088(val, i, 0);
    }
}

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

INCLUDE_ASM("asm/raise/nonmatchings/raise_800AC34C__800AF2B0", func_800AF468);

/* entrada de 0x1A8 bytes da tabela D_80091618 */

void func_800AF760(void) {
    typedef struct {
        u8 _p00[0x10];
        u16 unk10;
        u8 _p12[0x78];
        u16 unk8A;
        u8 _p8C[0x11C];
    } S_91618;
    extern u16 D_8006AF80[];
    extern void func_800E68D8(u16);
    extern void func_800AF468(s32, u16);
    s32 *g;
    s32 timer;
    s32 i;
    u16 a0;
    s32 val;

    g = (s32 *)D_8006AF80;
    timer = g[1];
    if (timer != 0 && (timer % 28800) == 0) {
        i = 0;
        for (; i < 6; i++) {
            a0 = i;
            if (((S_91618 *)D_80091618)[a0].unk10 == 0xFFFF) {
                val = -1;
            } else if (a0 == *D_8006AF80) {
                val = 1;
            } else {
                val = (a0 != ((S_91618 *)D_80091618)[*D_8006AF80].unk8A) * 2;
            }

            if (val != -1) {
                func_800E68D8(i);
            }
        }
    }

    if (timer != 0) {
        i = 0;
        if ((timer % 200) == 0) {
            for (; i < 6; i++) {
                a0 = i;
                if (((S_91618 *)D_80091618)[a0].unk10 == 0xFFFF) {
                    val = -1;
                } else if (a0 == *D_8006AF80) {
                    val = 1;
                } else {
                    val = (a0 != ((S_91618 *)D_80091618)[*D_8006AF80].unk8A) * 2;
                }

                if (val != -1) {
                    func_800AF468(val, i);
                }
            }
        }
    }
}

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

/* entrada de 0x1A8 bytes da tabela D_80091618 */

void func_800AF98C(void) {
    typedef struct {
        u8 _p00[0x10];
        u16 unk10;
        u8 _p12[0x78];
        u16 unk8A;
        u8 _p8C[0x11C];
    } S_91618;
    extern u16 D_8006AF80[];
    extern void func_800E6948(u16);
    s32 *g;
    s32 timer;
    s32 i;
    u16 a0;
    s32 val;
    S_91618 *p;

    g = (s32 *)D_8006AF80;
    timer = g[1];
    if (timer != 0) {
        i = 0;
        if ((timer % 86400) == 0) {
            p = ((S_91618 *)D_80091618);
            for (; i < 6; i++) {
                a0 = i;
                if (p[a0].unk10 == 0xFFFF) {
                    val = -1;
                } else if (a0 == *D_8006AF80) {
                    val = 1;
                } else {
                    val = (a0 != p[*D_8006AF80].unk8A) * 2;
                }

                if (val != -1) {
                    func_800E6948(i);
                }
            }
        }
    }
}

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

void func_800AFAC0(void) {
    extern u16 D_8006AF80[];
    extern u32 D_8008EDF0[];
    extern s16 D_800EEAE4[];
    extern u16 D_800EEB14[];
    extern u8 D_80069AD4[];
    extern u32 D_80063940[][15];
    extern s32 func_800D1548();
    extern s32 func_800B1198(void);
    extern void func_800CC46C(s32, s32, s32, s32);
    extern void func_800B0DE4(s32, s32), func_800B0B0C(s32, s32);
    extern void func_800B1088(s32, s32, s32);
    s32 *relogio = (s32 *)D_8006AF80;
    s32 tempo = relogio[1];
    s32 resto = tempo % 1200;
    s32 faixa = (tempo % 28800) / 1200;
    u8 *estado = D_80069AD4;
    s32 valor = D_800EEB14[faixa] + (resto * D_800EEAE4[faixa]) / 1200;
    s32 i;
    s32 relacao;

    *(s16 *)(estado + 0x7C) = valor;
    *(s16 *)(estado + 0x76) = valor;
    *(s16 *)(estado + 0x70) = valor;
    if (resto % 20 == 0) {
        s32 passo = resto / 20;

        for (i = 0; i < 6; i++) {
            u16 slot = i;

            if (D_80091618[slot].unk10 == 0xFFFF) {
                relacao = -1;
            } else if (slot == *D_8006AF80) {
                relacao = 1;
            } else {
                relacao = (slot != D_80091618[*D_8006AF80].unk8A) * 2;
            }
            if (relacao != -1) {
                func_800CC46C(relacao, i, faixa, passo);
            }
        }
    }

    i = 0;
    if (*D_8008EDF0 & 0xC) {
        return;
    }
    for (; i < 6; i++) {
        u16 slot = i;

        if (D_80091618[slot].unk10 == 0xFFFF) {
            relacao = -1;
        } else if (slot == *D_8006AF80) {
            relacao = 1;
        } else {
            relacao = (slot != D_80091618[*D_8006AF80].unk8A) * 2;
        }
        if (relacao == -1) {
            continue;
        }
        if (func_800D1548() == 0) {
            u16 id = D_80091618[i].unk0;

            if (((D_80063940[id][2] >> 14) & 7) == 4) {
                continue;
            }
            if (relacao != 2) {
                if (func_800B1198() != 0) continue;
                if (func_800E0FB8((u16)i, 0xFFFF) != 0) continue;
                if (func_800E1140((u16)i) == 0) continue;
                if (func_800E1388((u16)i) == 0) continue;
                if (func_800E1624((u16)i) == 1) continue;
                if (func_800E1594((u16)i) == 1) continue;
                if (func_800E1140((u16)i) == 0) continue;
            }
            if (func_800E14C4((u16)i) == 1) {
                func_800B0DE4(relacao, i);
            } else {
                func_800B0B0C(relacao, i);
            }
        }
        if (resto == 0) {
            func_800B1088(relacao, i, 0);
        }
    }
}

/* entrada de 0x1A8 bytes da tabela D_80091618 */
typedef struct {
    u16 unk0;
    u16 unk2;
    u8 pad4[2];
    s16 unk6;
    u8 pad8[8];
    u16 unk10;
    u8 pad12[0x78];
    u16 unk8A;
    u8 pad8C[6];
    u16 unk92;
    u8 pad94[0x38];
    s32 unkCC;
    s16 unkD0;
    u8 padD2[0xA6];
    void *unk178;
    u8 pad17C[0x2C];
} S_80091618_AFEB8;

s32 func_800AFEB8(void) {
    extern u16 D_8006AF80[];
    extern s16 D_80078C28[];
    extern u32 D_8008EDF0[];
    extern s16 D_800ED1C4[][5];
    extern s16 D_800EEAA4[];
    extern s32 D_800EEBA8[];
    extern s16 D_800EFA4A[], D_800EFA4C[];
    extern s16 D_800F0710[];
    extern s32 D_800F1924[];
    extern u8 D_80100F38[];
    extern s32 func_800E16EC(void);
    extern s16 func_800E6DCC(u16);
    extern void func_800DEBA0();
    S_800EEB9C_local *state;
    u32 flags = *D_8008EDF0;
    s32 result = 0;
    s32 i;

    if (flags & 0xC) {
        return result;
    }
    if (flags & 3) {
        return 0;
    }
    if ((flags & 0x20) != 0) {
        return 0;
    }
    state = &D_800EEB9C;
    if (state->unkC == 3 && state->unk24 == 6 && state->unkD0 == 1) {
        return 0;
    }
    if ((u32)(*D_800EEBA8 - 0x24) < 4 && *D_800F1924 == 0x1C) {
        return 0;
    }
    if (func_800E16EC() == 1) {
        return 0;
    }
    if (*D_800EFA4C != *D_800EFA4A) {
        return 0;
    }
    if (*D_80078C28 != 0) {
        return 0;
    }
    if (*D_800F0710 == 1) {
        return 0;
    }

    i = 0;
    do {
        u16 slot = i;
        S_80091618_AFEB8 *entry = &D_80091618[i];
        s32 relation;
        s32 active;
        u16 arg;
        s32 level;
        s32 kind;
        s32 id;
        register s32 skip asm("v0");
        register s16 next asm("a1");
        register s32 nextArg asm("s0");
        u8 *work;

        if (D_80091618[slot].unk10 == 0xFFFF) {
            relation = -1;
        } else if (slot == *D_8006AF80) {
            relation = 1;
        } else {
            relation = (slot != D_80091618[*D_8006AF80].unk8A) * 2;
        }
        if (relation == -1 || relation == 2) {
            continue;
        }
        active = M2C_FIELD(entry->unk178, s32 *, 0x38) & 1;
        if (active == 1) {
            continue;
        }
        arg = i;
        if (func_800E1820(arg) != 0 || func_800E17F8(arg) == 0 ||
            func_800E16AC(arg) == 1 || func_800E1674(arg) == 1 ||
            func_800E1624(arg) == 1 || func_800E1140(arg) == 0 ||
            func_800E1388(arg) == 0 || func_800E1594(arg) == 1) {
            continue;
        }
        if (*D_800EEAA4 == 1) {
            *D_800EEAA4 = 0;
        } else {
            level = entry->unkD0;
            kind = entry->unk92;
            if (level >= 5) {
                continue;
            }
            if (entry->unkCC / 28800 < D_800ED1C4[kind][level]) {
                continue;
            }
        }
        arg = i;
        do {
            work = &D_80100F38[arg * 0x79C];
        } while (0);
        id = *M2C_FIELD(work, u8 **, 0x2BC);
        skip = func_800E14C4(arg);
        if (skip != 0) {
            skip = 0;
        } else {
            skip = (u32)(id - 0x52) < 2;
            if (skip) {
                skip = 1;
            } else {
                register s32 special asm("v0");

                do {
                    special = 0x69;
                } while (0);
                if (id != special) {
                    skip = 0;
                } else {
                    skip = 1;
                }
            }
        }
        nextArg = (u16)i;
        if (skip == 1) {
            continue;
        }
        next = func_800E6DCC(nextArg);
        if (next == -1) {
            continue;
        }
        result = 0x10;
        slot = entry->unk0;
        entry->unk6 = next;
        entry->unk2 = slot;
        func_800DEBA0(relation, nextArg);
    } while (++i < 6);

    return result;
}

/* entrada de 0x1A8 bytes da tabela D_80091618 */

s32 func_800B026C(void) {
    extern u16 D_8006AF80[];
    extern u32 D_8008EDF0[];
    extern s32 D_800EEBA8[];
    extern s32 D_800F1924[];
    S_800EEB9C_local *p;
    u16 a2;
    u16 a0;
    s32 c;
    s32 s1;
    s32 s0;
    u32 edf0;
    s32 ret;

    a2 = *D_8006AF80;
    a0 = a2;
    if (a0 == 0xFFFF) {
        return 0;
    }

    if (D_80091618[a0].unk10 == 0xFFFF) {
        c = 1;
    } else {
        c = D_80091618[a0].unk0 == 0xFFFF;
    }
    if (c == 1) {
        return 0;
    }

    p = &D_800EEB9C;
    if ((u32)(p->unkC - 0x29) < 4) {
        return 0;
    }

    edf0 = *D_8008EDF0;
    if (edf0 & 0xC) {
        return 0;
    }
    if (edf0 & 3) {
        return 0;
    }
    if (edf0 & 0x20) {
        return 0;
    }

    if (p->unkC == 3 && p->unk24 == 6 && p->unkD0 == 1) {
        return 0;
    }

    if ((u32)(*D_800EEBA8 - 0x24) < 4) {
        if (*D_800F1924 == 0x1C) {
            return 0;
        }
    }

    s1 = D_80091618[*D_8006AF80].unk8A;
    if (s1 == 0xFFFF) {
        return (u16)func_800B065C(a2, 0xFFFF);
    }

    s0 = a2;
    if (func_800E0FB8(s0, s1) == 0) {
        ret = (u16)func_800B065C(s0, s1);
        if (ret != 0) {
            return ret;
        }
        if (func_800E0DF8() != 0) {
            return 0;
        }
    }
    return (u16)func_800B0440(s0, s1);
}

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

/* entrada de 0x1A8 bytes da tabela D_80091618 */

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);
u16 func_800B0440(s32 a0, s32 a1) {
    s32 a = a0;
    u16 b = a1;
    s32 lo, hi, i, j;
    u16 r;
    s32 c;
    u16 k;

    if (func_800D1548(a0, a1) == 1) {
        return 0;
    }
    if (func_800202A4(2)) {
        lo = 0;
        hi = 1;
    } else {
        lo = 2;
        hi = 3;
    }
    for (i = 1; i >= 0; i--) {
        j = (u16)func_800B1260(i);
        if (j == 0xFFFF) {
            continue;
        }
        k = j;
        if (D_80091618[k].unk10 == 0xFFFF) {
            c = 1;
        } else {
            c = D_80091618[k].unk0 == 0xFFFF;
        }
        if (c == 1) {
            continue;
        }
        if (func_800E1820((u16)j) != 0) return 0;
        if (func_800E17F8((u16)j) == 0) return 0;
        if (func_800E16AC((u16)j) == 1) return 0;
        if (func_800E1674((u16)j) == 1) return 0;
        if (func_800E14C4((u16)j) != 0) return 0;
        if (func_800E1140((u16)j) == 0) return 0;
        if (func_800E1388((u16)j) != 1) return 0;
        if (func_800E1594((u16)j) == 1) return 0;
        if (func_800E1624((u16)j) == 1) return 0;
    }
    for (j = lo; j <= hi; j++) {
        r = D_800EEAA8[j](a, b);
        if (r != 0) {
            func_800B0740(a, b, j, r);
            return j + 1;
        }
    }
    return 0;
}

/* entrada de 0x1A8 bytes da tabela D_80091618 */

extern u16 (*D_800EEAA8[])(u16, u16);
extern s32 func_800D1548(s32, s32);
extern s32 func_800202A4(s32);
extern s32 func_800B1260(s32);
extern s32 func_800E1820(u16), func_800E17F8(u16), func_800E16AC(u16), func_800E1674(u16), func_800E14C4(u16);
extern s32 func_800E1140(u16), func_800E1388(u16), func_800E1594(u16), func_800E1624(u16);
extern void func_800B0740(u16, u16, u16, u16);

u16 func_800B065C(s32 a0, s32 a1) {
    s32 j;
    u16 s;

    s = a0;
    if (func_800E1820(s) != 0) {
        return 0;
    }
    if (func_800E17F8(s) == 0) {
        return 0;
    }
    s = a1;
    if (s != 0xFFFF) {
        if (func_800E1820(s) != 0) {
            return 0;
        }
        if (func_800E17F8(s) == 0) {
            return 0;
        }
    }
    for (j = 4; j < 15; j++) {
        if (D_800EEAA8[j](a0, a1) != 0) {
            return j + 1;
        }
    }
    return 0;
}

INCLUDE_ASM("asm/raise/nonmatchings/raise_800AC34C__800AF2B0", func_800B0740);

void func_800B0A8C(void) {

}
