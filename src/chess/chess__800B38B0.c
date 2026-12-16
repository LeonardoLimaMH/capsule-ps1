#include "ghidra.h"
#include "common.h"

void func_800B38B0(u8 *arg0) {
    extern u8 *func_800A8FFC(u8 *);
    extern u8 *func_800A8E84(u8 *);
    extern s32 func_800CAF74(u8 *);
    u8 *initial = arg0 + 0x5D0;
    u8 *base;
    s32 team = initial[0x5FA];
    s32 piece = (initial + team)[0x5FB];
    u8 *unit = initial + (team * 0x2E8 + 0x18) + piece * 0x7C;
    s32 i;
    s32 enabled;
    s32 selected;
    u8 *p;

    if (unit[0x28] == 0) {
        i = 0;
        base = initial;
        do {
            enabled = 1;
            selected = (arg0 + arg0[0xBCA])[0xBCB];
            p = func_800A8FFC(base);
            switch (i) {
            case 0:
                if (base[0x60C] != 0) enabled = 0;
                break;
            case 1:
                if (selected == 5 || base[0x60D] != 0) {
                    enabled = 0;
                } else if (func_800CAF74(arg0 + 0xC00) == 0) {
                    enabled = 0;
                }
                break;
            case 3:
                if (p[0] != 0x17 || p[0x29] == 0) {
                    if ((*(u32 *)(base + 0x60C) & 0xFF0000FF) == 0) {
                        enabled = 0;
                    }
                }
                break;
            case 2:
                if (selected == 5 || base[0x60E] != 0 ||
                    (*(u32 *)(func_800A8E84(base) + 0x10) & 3) == 2 ||
                    base[0x60C] != 0) {
                    enabled = 0;
                } else if (((s8 *)p)[0x13] == 0) {
                    enabled = 0;
                }
                break;
            }
            (arg0 + i)[0xBF0] = enabled;
            i++;
        } while (i < 4);
        i = 0;
        goto search;
    } else {
        u8 *out;
        i = 3;
        out = arg0 + 3;
        do {
            out[0xBF0] = 0;
            i--;
            out--;
        } while (i >= 0);
        i = 4;
found:
        arg0[0xBF5] = i;
        return;
    }
search:
    do {
        if ((arg0 + i)[0xBF0] != 0) goto found;
        i++;
    } while (i < 4);
}

void func_800B3AE4(u8 *arg0) {
    typedef struct {
        u8 pad0[0x15];
        u8 pos[2];
        u8 pad17[0x7C - 0x17];
    } ChessUnit_B3AE4;

    typedef struct {
        u8 pad0[9];
        u8 unk9;
        u8 padA[0x18 - 0xA];
        ChessUnit_B3AE4 units[2][6];
        u8 pad5E8[0x5FA - 0x5E8];
        u8 unk5FA;
        u8 unk5FB[2];
        u8 pad5FD[0x601 - 0x5FD];
        u8 unk601[2][2];
        u8 pad605[0x60C - 0x605];
        u8 unk60C;
        u8 pad60D[0x6E0 - 0x60D];
        u8 unk6E0[2];
    } ChessSub5D0_B3AE4;

    extern struct {
        s32 f0;
        u8 pad[0x30];
    } D_801010B0[];

    ChessSub5D0_B3AE4 *s0 = (ChessSub5D0_B3AE4 *)(arg0 + 0x5D0);
    u8 c = s0->unk5FA;
    u8 b = s0->unk5FB[c];
    u32 (*board)[13] = (u32 (*)[13])D_801010B0[s0->unk9].f0;
    ChessUnit_B3AE4 *x = &s0->units[c][b];
    s32 i;

    s0->unk60C = 0;
    ((u8 *)&board[x->pos[0]][x->pos[1]])[3] = 0;
    for (i = 0; i < 2; i++) {
        x->pos[i] = s0->unk6E0[i];
    }
    ((u8 *)&board[x->pos[0]][x->pos[1]])[3] = (b + 1) & 0x7F;
    if (c != 0) {
        ((u8 *)&board[x->pos[0]][x->pos[1]])[3] |= 0x80;
    }
    for (i = 0; i < 2; i++) {
        s0->unk601[c][i] = x->pos[i];
    }
}

s32 func_800B3C4C(u8 *arg0, s32 arg1) {
    u32 f;
    u32 g;
    s32 r;
    if (arg1 == 0x4E) {
        r = 11;
    } else {
        f = *(u32 *)(arg0 + 0x10);
        if ((f & 3) == 0) {
            if (((f >> 21) & 7) != 0) {
                if (((f >> 2) & 0x1F) == 0x12) {
                    r = 3;
                } else {
                    r = (((f >> 17) & 0xF) == 6) << 1;
                }
            } else {
                r = 1;
            }
        } else {
            g = (f >> 2) & 0x1F;
            if (g == 0xC) {
                r = 10;
            } else if ((f & 0x1807C) == 0x8024) {
                r = 6;
            } else if (g == 0x11) {
                r = 9;
            } else if (g == 0xE) {
                r = 6;
            } else if (g == 0x10) {
                r = 7;
            } else if (g == 0xD) {
                r = 8;
            } else if (((f >> 21) & 7) != 0) {
                r = 4;
            } else {
                r = 5;
            }
        }
    }
    return r;
}

void func_800B3D24(arg0)
u8 *arg0;
{
    extern void func_800B4304(u8 *);
    extern void func_800161C4(void *);
    extern u8 *func_80015B3C();
    extern s32 func_80019F30();
    u8 *p;
    u32 i;

    if (func_800C9414() == 0) {
        arg0[0xBE0] = 2;
        func_800B38B0(arg0);
        p = func_80015B3C(func_800B4304, func_800161C4, 5);
        func_80015EF8(p);
        *(s32 *)(p + 0x18) = func_80019F30(0x60012, 0x1B);
        *(s16 *)(p + 0x46) = -0x90;
        *(s16 *)(p + 0x4A) = -0x68;
        *(u16 *)(p + 0x4E) = 4;
        *(u32 *)(p + 0x34) = (*(u32 *)(p + 0x34) & ~0x7F) | 10;
        i = 0;
        if (arg0[0xBCA] != 0) {
            *(u16 *)(p + 0x46) += 0xE0;
        }
        do {
            p = func_80015B3C(func_800B4304, func_800161C4, 5);
            func_80015EF8(p);
            *(s32 *)(p + 0x18) = func_80019F30(0x60012, i + 0x20);
            *(s16 *)(p + 0x46) = -0x90;
            *(s16 *)(p + 0x4A) = -0x68;
            *(u16 *)(p + 0x4E) = 3;
            *(u32 *)(p + 0x34) = (*(u32 *)(p + 0x34) & ~0x7F) | (i & 0x7F);
            if (arg0[0xBCA] != 0) {
                *(u16 *)(p + 0x46) += 0xE0;
            }
            if ((arg0 + i)[0xBF0] == 0) {
                p[0x5A] = 0x40;
                p[0x59] = 0x40;
                p[0x58] = 0x40;
            }
            i++;
        } while ((s32)i < 4);
        arg0[0xBE9] = 1;
        func_800125D8();
    }
}

void func_800B3EC4(arg0)
u8 *arg0;
{
    extern u8 D_8008ED68[];
    extern void func_800AE504(u8 *, s32);
    u8 *base = arg0 + 0x5D0;
    s32 team = base[0x5FA];
    u8 previous;
    s32 keys;
    register u8 *input asm("v0");
    register u8 *entry asm("v1");
    register s32 next asm("v0");
    register s32 confirmKeys asm("v0");

    if (base[0x61A] == 0) {
        if ((base + team)[0x10] != 0) {
            func_800AE504(base, team);
        }
        input = D_8008ED68;
        entry = team * 0x10 + input;
        confirmKeys = *(s32 *)(entry + 0x88);
        previous = base[0x625];
        if ((confirmKeys & 0x20) && (s8)previous != 4) {
            func_80034AB0(0x48);
            func_800125D8();
        } else {
            input = D_8008ED68;
            entry = team * 0x10 + input;
            keys = *(s32 *)(entry + 0x88);
            if (keys & 0x40) {
                if (base[0x60F] == 0 || base[0x60C] != 0) {
                    func_80034AB0(0x5D);
                    next = base[0x60C];
                    if (next != 0) {
                        next = -2;
                    } else {
                        next = -1;
                    }
                    base[0x625] = next;
                    func_800125D8();
                } else {
                    func_80034AB0(0x4C);
                }
            } else if ((keys & 0x1000) && (s8)base[0x625] != 4) {
                do {
                    register s32 index asm("v1");

                    do {
                        next = *(s8 *)(base + 0x625);
                    } while (0);
                    index = *(volatile u8 *)(base + 0x625);
                    if (next == 0) {
                        next = 3;
                    } else {
                        next = index - 1;
                    }
                    base[0x625] = next;
                } while ((arg0 + (s8)next)[0xBF0] == 0);
            } else {
                input = D_8008ED68;
                entry = team * 0x10 + input;
                if ((*(s32 *)(entry + 0x88) & 0x4000) && (s8)base[0x625] != 4) {
                    do {
                        register s32 index asm("v1");

                        do {
                            next = *(s8 *)(base + 0x625);
                        } while (0);
                        index = *(volatile u8 *)(base + 0x625);
                        if (next >= 3) {
                            next = 0;
                        } else {
                            next = index + 1;
                        }
                        base[0x625] = next;
                    } while ((arg0 + (s8)next)[0xBF0] == 0);
                }
            }
        }
        if ((s8)base[0x625] == 2) {
            base[0x614] = 1;
        } else {
            base[0x614] = 0;
        }
        if ((s8)previous != (s8)base[0x625]) {
            func_80034AB0(0x84);
        }
    }
}
