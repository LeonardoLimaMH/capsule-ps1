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

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B40F0);

void func_800B4284(void) {
    extern u16 D_8008EE4C[];
    switch ((*D_8008EE4C)) {                           /* irregular */
    case 0:
        func_800B3D24();
        return;
    case 1:
        func_800B3EC4();
        return;
    case 2:
        func_800B40F0();
        return;
    }
}

void func_800B4304(u8 *arg0) {
    extern u16 D_8008EE4C[];
    extern u8 D_80085428[];
    u8 *p = D_80085428;
    s32 v;
    if (D_8008EE4C[0] >= 2) {
        func_800185F8();
    }
    v = *(u32 *)(arg0 + 0x34) & 0x7F;
    if (v != 10) {
        if (v != (s8)p[0xBF5]) {
            *(u16 *)(arg0 + 0x66) = 0;
        } else {
            *(u16 *)(arg0 + 0x66) = 2;
        }
    }
}

void func_800B4384(u8 *arg0) {
    extern u8 D_80085428[];
    extern u8 D_8008ED68[];
    u8 *p = D_80085428;
    u8 *ed;
    if (p[0xD77] != 0) {
        func_800185F8(arg0);
        return;
    }
    ed = D_8008ED68;
    *(s32 *)(arg0 + 0x54) += ed[0x103] < 2 ? 1 : ed[0x103];
    func_800A360C(p, p[0xBCA], arg0, 0);
}

void func_800B4400(void *arg0) {
    extern u8 D_8006388C[];
    extern u8 D_80063890[];
    extern u8 D_80100F94[];
    M2C_UNK var_a2;
    M2C_UNK var_a2_2;

    func_80020844(-0x48, -0x28, 0x90, 0x30, 0, 0, 0, 0, 4);
    func_8001F1A8(-0x30, -0x20, 0, 1, 0, D_80100F94, 1, 7, 3);
    var_a2 = 0;
    if (M2C_FIELD(arg0, u8 *, 0xD77) == 0) {
        var_a2 = 3;
    }
    func_8001F1A8(-0x28, -0xC, var_a2, 1, 0, D_8006388C, 0, 2, 3);
    var_a2_2 = 0;
    if (M2C_FIELD(arg0, u8 *, 0xD77) != 0) {
        var_a2_2 = 3;
    }
    func_8001F1A8(0, -0xC, var_a2_2, 1, 0, D_80063890, 0, 3, 3);
}

void func_800B4518(u8 *arg0) {
    extern u16 D_8008EE50[];
    extern u8 D_8008ED68[];
    extern void func_8001A998(void *, s32);
    extern s32 func_800D4EEC(s32);
    extern s32 func_800A8E34(s32, s32, s32);
    extern void func_800A3FC0(u8 *, s32, s32, void *);
    extern void func_800A0290(s32, s32);
    extern void func_800A02BC(s32, s32);
    extern void func_800AECC4(s32, s32);
    extern void func_800125AC(s32);
    extern void func_800125D8(void);
    extern void func_80012628(void);
    extern void func_80034AB0(s32);
    extern void func_8001264C(s16);
    u8 *base = arg0 + 0x5D0;
    s32 piece;
    s32 team = base[0x5FA];
    u8 *input;
    u8 *speedInput;
    u32 speed;
    register s32 frame asm("v1");
    register s32 pieceOffset asm("a0");
    u16 next;

    piece = (base + team)[0x5FB];
    switch (*D_8008EE50) {
    case 0: {
        s32 count;
        s32 teamOffset;
        u8 *unit;

        func_8001A998(arg0 + 0xCB0, 0x2B);
        count = func_800D4EEC((s32)(arg0 + 0xC00));
        pieceOffset = piece * 0x7C;
        teamOffset = team * 0x2E8;
        pieceOffset += teamOffset;
        unit = base + pieceOffset;
        base[0x7A7] = 0;
        if (unit[0x18] == 0x17 && unit[0x41] != 0) {
            s32 i = 0;
            s32 offset = teamOffset;
            do {
                if (func_800A8E34((s32)base, team, i) == 0) {
                    u8 *slot = base + offset;
                    s32 row = slot[0x2D];
                    register u8 *cell asm("v0") = (u8 *)(row * 13 + (u32)base);
                    s32 column = slot[0x2E];
                    register u8 *dest asm("v1");
                    cell += 0x630;
                    dest = cell + column;
                    if (*dest != 0) {
                        count--;
                        *dest = 0;
                    }
                }
                i++;
                offset += 0x7C;
            } while (i < 6);
        }
        func_800A3FC0(arg0, team, piece, func_800B4384);
        base[0x619] = 1;
        if (count > 0) {
            func_800125D8();
            *(u16 *)(arg0 + 0xC) = 0;
            return;
        }
        func_80012628();
        *(u16 *)(arg0 + 0xC) = 0;
        return;
    }
    case 1:
        pieceOffset = piece * 0x7C;
        pieceOffset += team * 0x2E8;
        if ((base + pieceOffset)[0x29] != 0) {
            func_800A0290((s32)arg0, *(u16 *)(arg0 + 0xC));
        } else {
            func_800A02BC((s32)arg0, *(u16 *)(arg0 + 0xC));
        }
        if (*(volatile u16 *)(arg0 + 0xC) < 6) {
            u16 f;
            speedInput = D_8008ED68;
            f = *(u16 *)(arg0 + 0xC);
            if (speedInput[0x103] >= 2) {
                next = f + speedInput[0x103];
            } else {
                next = f + 1;
            }
            goto set_frame;
        }
        if ((base + team)[0x10] != 0) {
            u16 f;
            speedInput = D_8008ED68;
            f = *(u16 *)(arg0 + 0xC);
            if (speedInput[0x103] >= 2) {
                next = f + speedInput[0x103];
            } else {
                next = f + 1;
            }
            *(u16 *)(arg0 + 0xC) = next;
            if (next >= 0x1B) {
                func_800AECC4((s32)base, team);
            }
        }
        input = D_8008ED68;
        if ((*(u32 *)(input + team * 0x10 + 0x88) & 0x40) != 0) {
            register s32 clear asm("a0");
            s32 active;
            register s32 action asm("v0");
            func_80034AB0(0x5D);
            do {
                clear = 0;
            } while (0);
            active = base[0x60E];
            base[0x619] = 0;
            base[0x7A7] = 1;
            if (active != 0) {
                action = base[0x61E];
                clear = action == 7;
            }
            if (clear) {
                base[0x60E] = 0;
            }
            func_8001264C(2);
        }
        return;

    case 2:
    case 3:
        pieceOffset = piece * 0x7C;
        pieceOffset += team * 0x2E8;
        if ((base + pieceOffset)[0x29] != 0) {
            func_800A0290((s32)arg0, *(u16 *)(arg0 + 0xC));
        } else {
            func_800A02BC((s32)arg0, *(u16 *)(arg0 + 0xC));
        }
        if (*(volatile u16 *)(arg0 + 0xC) != 0) {
            speedInput = D_8008ED68;
            speed = speedInput[0x103];
            frame = *(u16 *)(arg0 + 0xC);
            if (speed >= 2) {
                next = frame - *(volatile u8 *)&speedInput[0x103];
                goto set_frame;
            }
            next = frame - 1;
        set_frame:
            *(u16 *)(arg0 + 0xC) = next;
            return;
        }
        if (*D_8008EE50 == 2) {
            func_800125AC(3);
        } else {
            func_800125D8();
        }
        return;

    default:
        return;
    }
}

void func_800B48F0(u8 *arg0) {
    struct D8ED68 {
        u8 pad0[0x88];
        struct {
            s32 btn;
            u8 pad[0xC];
        } pad_btn[2];
        u8 padA8[0x40];
        u16 mode;
    };
    extern struct D8ED68 D_8008ED68[];
    extern void func_800AE728(u8 *, s32);
    extern void func_800C8EF0(u8 *, s32, u8 *);
    extern void func_80034AB0(s32);
    extern void func_80012628(void);
    extern void func_800125AC(s32);
    extern s32 func_800C9414(void);
    extern u8 func_800AED5C(s32, u8 *, u8, u8);
    extern u8 func_800D8D48(u8, u8);
    extern void func_80012604(s32);
    u8 *base = arg0 + 0x5D0;
    u8 *out = arg0 + 0xCB0;
    s32 team = base[0x5FA];
    u8 *selected = base + team;
    s32 pair = team * 2;
    s32 triple = pair + team;
    s32 offset = triple * 0xF8;
    u8 *units = base + (offset + 0x18);
    s32 piece = selected[0x5FB];
    u8 *unit = units + piece * 0x7C;

    switch (D_8008ED68->mode) {
    case 0: {
        s32 state = base[0x61A];
        s32 keys;
        if (state != 0 && state != 5) {
            return;
        }
        if (selected[0x10] != 0) {
            func_800AE728(base, team);
        }
        func_800C8EF0(arg0, team, base + (pair + 0x601));
        if (base[0x61A] == 5) {
            return;
        }
        keys = D_8008ED68->pad_btn[team].btn;
        if (keys & 0x20) {
            u8 *row = base + pair;
            u8 target = (base + row[0x601] * 13 + row[0x602])[0x630];
            out[0x27] = target;
            if (target != 0) {
                register s32 i asm("a1");
                s32 active;
                register u8 *pos asm("a2");
                register u8 *loopSelected asm("t0");
                register s32 loopOffset asm("a0");
                u8 *history;

                func_80034AB0(0x48);
                i = 0;
                loopSelected = selected;
                loopOffset = offset;
                pos = row + 0x601;
                history = base + triple * 2;
                do {
                    register u8 *coord asm("a3") = pos + i;
                    u8 *dest = out + i;

                    dest[0] = (base + (loopSelected[0x5FB] * 0x7C + loopOffset) + i)[0x2D];
                    dest[2] = *coord;
                    if (loopSelected[0x10] == 0) {
                        (history + i)[0x5EE] = *coord;
                    }
                    i++;
                } while (i < 2);
                active = 0;
                base[0x619] = 0;
                base[0x7A7] = 1;
                if (base[0x60E] != 0) {
                    active = base[0x61E] == 7;
                }
                if (active != 0) {
                    base[0x614] = 0;
                }
                func_80012628();
                return;
            }
            func_80034AB0(0x4C);
            return;
        }
        if (keys & 0x40) {
            s32 active;
            register s32 i asm("a1");
            u8 *pos;

            func_80034AB0(0x5D);
            active = 0;
            base[0x619] = 0;
            base[0x7A7] = 1;
            if (base[0x60E] != 0) {
                active = base[0x61E] == 7;
            }
            i = 0;
            if (active != 0) {
                base[0x60E] = 0;
            }
            pos = (u8 *)(pair + (s32)base + 0x601);
            for (; i < 2; i++) {
                pos[i] = (unit + i)[0x15];
            }
            unit[0x17] = 0x81;
            unit[0x23] = 0;
            func_800125AC(3);
        }
        break;
    }
    case 1:
        if (func_800C9414() == 0) {
            register u8 *row asm("v0") = base + pair;
            u8 x = row[0x601];
            u8 y = row[0x602];
            register s32 action asm("a0");

            if (unit[0] == 0x17) {
                action = 7;
                if (unit[0x29] == 0) {
                    goto tryMove;
                }
                base[0x615] = 0;
            } else {
tryMove:
                if (func_800AED5C((s32)arg0, base, x, y) != 0) {
                    action = 4;
                    goto finish;
                }
                {
                s32 active = 0;

                base[0x615] = 0;
                if (base[0x60E] != 0) {
                    active = base[0x61E] == 7;
                }
                action = 3;
                if (active == 0) {
                    action = 7;
                    if (unit[0] == 0x52 && piece != 5) {
                        if (func_800D8D48((team << 7) | ((base + team)[0x5FB] + 1), 0) != 0) {
                            action = 6;
                            base[0x614] = 1;
                            unit[0x29] = 1;
                        } else {
                            action = 7;
                        }
                    }
                }
                }
            }
finish:
            func_80012604(action);
        }
        break;
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B4CA4);

void func_800B5020(u8 *arg0) {
    extern u16 D_8008EE50[];
    extern void func_800B077C(u8 *, s32);
    extern void func_80012628(void);
    extern s32 func_800C9414(void);
    extern void func_8009C4B0(u8 *, s32, s32);
    extern void func_800125D8(void);

    u8 *s1 = arg0 + 0x5D0;
    s32 a1 = s1[0x5FA];
    s32 a2 = (s1 + a1)[0x5FB];
    u8 *s0 = s1 + (a1 * 0x2E8 + 0x18) + a2 * 0x7C;

    switch (*D_8008EE50) {
    case 0:
        s1[0x615] = 2;
        {
            u8 *p = s1;
            p += a1 * 2;
            p[0x601] = s0[0x15];
            p[0x602] = s0[0x16];
        }
        func_800B077C(arg0, 10);
        func_80012628();
        break;
    case 1:
        if (func_800C9414() == 0) {
            func_80012628();
        }
        break;
    case 2:
        if (a2 != 5) {
            if (s0[0] == 0x17 && s0[0x29] != 0) {
                s0[0x26] = 2;
            } else {
                s32 b = 0;
                if (s1[0x60E] != 0) {
                    b = s1[0x61E] == 7;
                }
                if (b == 0) {
                    s0[0x26] = 0;
                } else {
                    s0[0x26] = 2;
                }
            }
            func_8009C4B0(arg0, a1, a2);
        }
        func_800125D8();
        break;
    }
}

void func_800B5184(u8 *arg0) {
    extern struct { u8 pad[8]; u32 f8; u8 pad2[0x30]; } D_80063940[];
    extern void (*D_80100C20[])(u8 *, u8 *, s32, s32);
    extern u8 *func_800A8E84(u8 *);
    extern void func_800B5C4C(u8 *, u8 *, s32, s32);
    extern void func_800125D8(void);

    u8 *s0 = arg0 + 0x5D0;
    s32 s2 = s0[0x5FA];
    s32 s3 = (s0 + s2)[0x5FB];
    u8 *s1 = s0 + (s2 * 0x2E8 + 0x18) + s3 * 0x7C;
    u8 *s4 = func_800A8E84(s0);
    s32 a = 0;
    s32 b;

    if (s0[0x60E] != 0) {
        a = s0[0x61E] == 7;
    }
    if (a != 0) {
        s1[0x11] += s4[0x14];
    }

    if (s3 != 5) {
        D_80100C20[(D_80063940[s1[0]].f8 >> 8) & 0xF](s0, s1, s2, s3);
    } else {
        func_800B5C4C(s0, s1, s2, 5);
    }

    s0[0x706] = 0;
    b = 0;
    if (s0[0x60E] != 0) {
        b = s0[0x61E] == 7;
    }
    if (b != 0) {
        s1[0x11] -= s4[0x14];
    }
    func_800125D8();
}

void func_800B52FC(u8 *p) {
    extern s8 func_800A8378(u8 *);
    extern void func_800125D8(void);

    u8 *s1 = p + 0x5D0;
    u8 *a2 = p + 0xCB0;
    s32 v1 = s1[0x5FA];
    s32 s2 = (s1 + v1)[0x5FB];
    u8 *s0;
    s32 a1;

    s1[0x610] = 0;
    s0 = s1 + (v1 * 0x2E8 + 0x18) + s2 * 0x7C;

    for (a1 = 0; a1 < 2; a1++) {
        u8 *v1_p = a2 + a1;
        v1_p[4] = *(a2[0x26] * 2 + a2 + a1 + 8);
        v1_p[6] = (s0 + a1)[0x15];
    }

    a2[0x26]++;
    s0[0x25] = func_800A8378(p);

    if (s2 != 5 && s0[0] == 0x17 && s0[0x29] != 0) {
        s1[0x709] = 8;
        s1[0x708] = 8;
        s0[0x17] = 0x88;
        s0[0x23] = 0;
        *(s32 *)(s0 + 0x18) |= 0x80;
    } else {
        s1[0x709] = 0x1C;
        s1[0x708] = 0x1C;
        s0[0x17] = 0x82;
        s0[0x23] = 0;
    }
    func_800125D8();
}

void func_800B5438(u8 *arg0) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern u8 D_8008ED68[];
    extern void func_800B077C(u8 *, s32);
    extern u16 func_800203DC(u8);
    extern void func_80034AB0(s32);
    extern s32 func_800A835C(u8 *, s32);
    extern void func_80012604(s32);
    struct S0 {
        u8 pad[0x5ED];
        struct {
            u8 val;
            u8 pad[5];
        } unk[2];
    };

    u8 *s0 = arg0 + 0x5D0;
    s32 s2 = s0[0x5FA];
    s32 s4 = (s0 + s2)[0x5FB];
    u8 *s1 = s0 + (s2 * 0x2E8 + 0x18) + s4 * 0x7C;
    u32 (*s3)[13] = (u32 (*)[13])D_801010B0[s0[9]].f0;
    register s32 s5 = 0;
    s32 i;
    u8 *p;
    volatile u8 *ed;
    u8 v1;
    u8 v;
    short code;

    if (s0[0x60E] != 0) {
        s5 = s0[0x61E] == 7;
    }

    if (s5 == 0) {
        if (s1[0x22] == 1) {
            return;
        }
        if (s0[0x709] == s0[0x708]) {
            for (i = 0, p = (u8 *)(s2 * 2 + (s32)s0 + 0x601); i < 2; i++) {
                p[i] = (s0 + i)[0x6E4];
            }
            func_800B077C(arg0, s0[0x708] - 3);
        }
    } else {
        if ((*(s32 *)(s1 + 0x18) & 0xC0) == 0) {
            return;
        }
        if (s0[0x709] == s0[0x708]) {
            for (i = 0, p = (u8 *)(s2 * 2 + (s32)s0 + 0x601); i < 2; i++) {
                p[i] = (s0 + i)[0x6E2];
            }
            func_800B077C(arg0, s0[0x70A]);
        }
    }

    ed = D_8008ED68;
    v1 = s0[0x709];
    if (ed[0x103] >= 2) {
        v = v1 - ed[0x103];
    } else {
        v = v1 - 1;
    }
    s0[0x709] = v;

    if (v < 2) {
        func_80034AB0(func_800203DC(s1[0]));
        s1[0x25] = func_800A835C(arg0, s2);
        s1[0x17] = 1;
        *(s32 *)(s1 + 0x18) = 0;
        ((u8 *)&s3[s1[0x15]][s1[0x16]])[3] = 0;
        for (i = 0; i < 2; i++) {
            (s1 + i)[0x15] = (s0 + i)[0x6E4];
        }
        ((u8 *)&s3[s1[0x15]][s1[0x16]])[3] = (s4 + 1) & 0x7F;
        if (s2 != 0) {
            ((u8 *)&s3[s1[0x15]][s1[0x16]])[3] |= 0x80;
        }
        if (((*(u32 *)(s1 + 0x14) >> 8) & 0xFFFF) == *(u16 *)(s0 + 0x6E2)) {
            s0[0x610] = 2;
            if (s5 != 0) {
                func_80012604(8);
                return;
            }
            code = 0xB;
            if (((struct S0 *)s0)->unk[s2].val != 4) {
                code = 0xE;
            }
            func_80012604(code);
            s0[0x60C] = 1;
            return;
        }
        func_80012604(s5 != 0 ? 5 : 9);
    }
}

void func_800B5780(u8 *arg0) {
    extern s32 func_800C9414();
    extern void func_800CAE14(u8 *);
    extern void func_800125AC(s32);

    struct S0 {
        u8 pad[0x5ED];
        struct {
            u8 val;
            u8 pad[5];
        } unk[2];
    };

    u8 *s0 = arg0 + 0x5D0;
    s32 s1 = s0[0x5FA];
    u8 *temp_a0 = s0 + s1;
    s32 s3 = temp_a0[0x5FB];
    u8 *s2 = s0 + (s1 * 0x2E8 + 0x18) + s3 * 0x7C;

    if (func_800C9414(temp_a0) != 0) {
        return;
    }

    s0[0x615] = 1;
    s0[0x614] = 0;

    if (s2[0] == 0x17 && s2[0x29] == 1 && s0[0x60D] != 0) {
        if (s3 != 5) {
            func_800125AC(10);
            return;
        }
    }
    if (s2[0] == 0x52 && s2[0x29] == 1) {
        func_800125AC(10);
        return;
    }

    {
        s32 b = 0;

        if (s0[0x60E] != 0) {
            b = s0[0x61E] == 7;
        }

        if (b == 0) {
            if (((struct S0 *)s0)->unk[s1].val != 4) {
                func_800125AC(3);
                return;
            }
        } else {
            if (((struct S0 *)s0)->unk[s1].val != 4) {
                func_800CAE14(arg0);
            }
        }
    }

    func_800125AC(10);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B58EC);

void func_800B5BE0(void *arg0) {
    extern u8 D_80085428[];
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) & ~1);
    if (M2C_GFIELD(D_80085428, u8, 0xD77) == 0xFF) {
        func_800185F8();
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x34) & 0x7F) {
        func_800B4400(D_80085428);
    }
}

void func_800B5C4C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, s32, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 i;
    u32 s7 = arg1[0x15];
    u32 s6 = arg1[0x16];
    s32 q = D_801010B0[arg0[9]].f0;
    s32 x;
    s32 y;

    for (i = 0; i < 8; i++) {
        y = s7;
        x = s6;
        p->f26 = 0;
        switch (i) {
        case 1:
            x++;
            goto case_0;
        case 2:
            x++;
            break;
        case 3:
            x++;
        case 4:
        case_4:
            y++;
            break;
        case 5:
            x--;
            goto case_4;
        case 6:
            x--;
            break;
        case 7:
            x--;
        case 0:
        case_0:
            y--;
            break;
        }

        if (func_800B74BC(p, q, x, y, arg2 & 0xFF, 1) != 0) {
            if (func_800B75C4(p, x, y, p->f27, 0) != 0) {
                break;
            }
        }
    }
}

void func_800B5DA0(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 limit = arg1[0x11];
    u32 (*board)[13];
    s32 r0 = arg1[0x15];
    s32 c0 = arg1[0x16];
    s32 i = 0;

    board = (u32 (*)[13])D_801010B0[arg0[9]].f0;

    do {
        s32 r = r0;
        s32 c = c0;
        s32 height = board[r][c] >> 19;
        s32 j = 0;
        u32 (*row)[13];

        p->f26 = 0;
        height &= 7;
        if (limit != 0) {
            row = &board[r];
            do {
                register u32 shifted asm("v0");
                register s32 nextHeight asm("v1");
                s32 rise;

                switch (i) {
                case 0:
                    row--;
                    r--;
                    break;
                case 1:
                    c++;
                    break;
                case 2:
                    row++;
                    r++;
                    break;
                case 3:
                    c--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 1) == 0) {
                    break;
                }
                shifted = (*row)[c] >> 19;
                nextHeight = shifted & 7;
                rise = nextHeight - height;
                height = nextHeight;
                if (rise > 0) {
                    j += rise;
                    if (j >= limit) {
                        break;
                    }
                }
                if (func_800B75C4(p, c, r, j, 1) != 0) {
                    return;
                }
                j++;
            } while (j < limit);
        }
        i++;
    } while (i < 4);
}

void func_800B5F8C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern u8 func_800B7630(u8 *, u32, u32, s32);
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    register struct S *p asm("s3") = (struct S *)(arg0 + 0x6E0);
    s32 r0 = arg1[0x15];
    s32 c0 = arg1[0x16];
    register s32 limit asm("s7") = arg1[0x11];
    u32 (*board)[13] = (u32 (*)[13])D_801010B0[arg0[9]].f0;
    register s32 i asm("s4");

    if (func_800B7630(arg0, arg2, r0, c0) != 0) {
        return;
    }

    i = 0;
    do {
        s32 r = r0;
        register s32 c asm("s1") = c0;
        register s32 j asm("s5") = 0;

        p->f26 = 0;
        if (limit != 0) {
            do {
                switch (i) {
                case 0:
                    c++;
                    goto move_up;
                case 1:
                    c++;
                    goto move_down;
                case 2:
                    c--;
                move_down:
                    r++;
                    break;
                case 3:
                    c--;
                move_up:
                    r--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 1) == 0) {
                    break;
                }
                if (((board[r][c] >> 6) & 0x1FFF) != 2) {
                    s32 result = func_800B75C4(p, c, r, j, 1);
                    j++;
                    if (result != 0) {
                        return;
                    }
                    continue;
                }
                if (p->f2 == r && p->f3 == c) {
                    break;
                }
                p->e[p->f26].a = r;
                p->e[p->f26].b = c;
                do {
                    p->f26++;
                } while (0);
                j++;
            } while (j < limit);
        }
        i++;
    } while (i < 4);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B61C4);

void func_800B63CC(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    s32 limit = arg1[0x11];
    s32 r0 = arg1[0x15];
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 c0 = arg1[0x16];
    s32 i = 0;
    typedef u32 BoardRow[13];
    register BoardRow *board asm("s4") = (u32 (*)[13])D_801010B0[arg0[9]].f0;

    do {
        s32 c = c0;
        register s32 r asm("s0") = r0;
        s32 height = board[r][c] >> 19;
        s32 j = 0;

        p->f26 = 0;
        height &= 7;
        if (limit != 0) {
            do {
                register u32 shifted asm("v0");
                register s32 nextHeight asm("v1");
                s32 rise;
                s32 result;

                switch (i) {
                case 1:
                    c++;
                    goto move_up;
                case 2:
                    c++;
                    break;
                case 3:
                    c++;
                case 4:
                move_down:
                    r++;
                    break;
                case 5:
                    c--;
                    goto move_down;
                case 6:
                    c--;
                    break;
                case 7:
                    c--;
                case 0:
                move_up:
                    r--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 0) == 0) {
                    break;
                }
                shifted = board[r][c] >> 19;
                nextHeight = shifted & 7;
                rise = nextHeight - height;
                height = nextHeight;
                if (rise > 0) {
                    j += rise;
                    if (j >= limit) {
                        break;
                    }
                }
                result = func_800B75C4(p, c, r, j, 1);
                j++;
                if (result != 0) {
                    return;
                }
            } while (j < limit);
        }
        i++;
    } while (i < 8);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B65CC);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B678C);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B698C);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B6B70);

void func_800B6D2C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern u8 func_800B7630();
    extern s32 func_800B6E24();
    u8 buf[0xA9];
    struct { u8 *p; s32 q; s32 f8; s32 fc; s32 f10; s32 f14; } s;
    struct { u8 a; u8 b; u8 c; u8 d; } t;
    s32 i;
    s32 x;
    s32 y;
    func_8001A998(buf, 0xA9);
    s.p = buf;
    s.q = D_801010B0[arg0[9]].f0;
    s.f10 = arg1[0x11];
    x = arg1[0x15];
    s.f8 = x;
    y = arg1[0x16];
    s.fc = y;
    s.f14 = 0;
    if (func_800B7630(arg0, arg2, x, y) == 0) {
        i = 0;
        do {
            t.a = arg1[0x15];
            t.b = arg1[0x16];
            t.c = i;
            t.d = 0;
            arg0[0x706] = 0;
            if (func_800B6E24(arg0, &s, &t) != 0) {
                return;
            }
            i++;
        } while (i < 4);
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B6E24);

void func_800B711C(u8 *arg0, u8 *arg1) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B7200();
    u8 buf[0xA9];
    struct { u8 *p; s32 q; s32 f8; s32 fc; s32 f10; s32 f14; } s;
    struct { u8 a; u8 b; u8 c; u8 d; } t;
    s32 i;
    func_8001A998(buf, 0xA9);
    s.p = buf;
    s.q = D_801010B0[arg0[9]].f0;
    s.f10 = arg1[0x11];
    s.f8 = arg1[0x15];
    s.fc = arg1[0x16];
    s.f14 = 0;
    i = 0;
    do {
        t.a = arg1[0x15];
        t.b = arg1[0x16];
        t.c = i;
        t.d = 0;
        arg0[0x706] = 0;
        if (func_800B7200(arg0, &s, &t) != 0) {
            return;
        }
        i++;
    } while (i < 4);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B7200);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0", func_800B74BC);

s32 func_800B75C4(void *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *arg0 = a;
    arg0->e[arg0->f26].a = arg2;
    arg0->e[arg0->f26].b = arg1;
    arg0->f26++;
    if (arg0->f2 == arg2 && arg0->f3 == arg1 && arg0->f27 == arg3 + arg4) {
        return 1;
    }
    return 0;
}

u8 func_800B7630(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC();
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 q = D_801010B0[arg0[9]].f0;
    if (*(u8 *)((u32)arg0 + arg1 + 0xE) == 1) {
        arg3++;
    } else {
        arg3--;
    }
    if (func_800B74BC(p, q, arg3, arg2, arg1 & 0xFF, 0) != 0 &&
        p->f2 == arg2 && p->f3 == arg3) {
        p->e[p->f26].a = arg2;
        p->e[p->f26].b = arg3;
        p->f26++;
        return 1;
    }
    return 0;
}
