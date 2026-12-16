#include "ghidra.h"
#include "common.h"

void func_800B97B4(u8 *p) {
    extern u8 *func_800A8EE8();
    extern void func_8009C4B0();
    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    s32 o = base[0x70c];
    s32 i = (base + c)[0x5fb];
    u32 *ret = (u32 *)func_800A8EE8(base, 1 - c, o);
    u32 flags;
    u32 type;

    (base + (c * 0x2e8 + i * 0x7c))[0x3e] = 1;
    func_8009C4B0(p, c, i);

    flags = ret[4];
    if ((flags & 3) == 2) {
        type = (flags >> 2) & 0x1f;
        if (type == 1 || type == 8 || type == 3) {
            s32 off = o * 0x7c;
            off += (1 - c) * 0x2e8;
            (base + off)[0x3e] = 2;
            if (o != 5) {
                func_8009C4B0(p, 1 - c, o);
            }
        }
    }
    base[0x619] = 0;
}

void func_800B98E8(u8 *p) {
    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    u8 *bc = base + c;
    u8 *x = base + (c * 0x2e8 + 0x18) + bc[0x5fb] * 0x7c;
    s32 n = 1 - c;
    u8 *y_base = base + (n * 0x2e8 + 0x18);
    s32 o = base[0x70c];
    u8 *y = y_base + o * 0x7c;
    if (func_800B2ABC(p, 0, x, y)) {
        func_800125D8();
    }
}

void func_800B9990(u8 *arg0) {
    typedef struct {
        u8 pad0[0xe];
        u8 unkE;
        u8 padF[0x28 - 0xf];
        u8 unk28;
        u8 pad29[0x6b - 0x29];
        u8 unk6B;
        u8 pad6C[0x7C - 0x6c];
    } ChessUnit_B9990;

    typedef struct {
        u8 pad0[0x18];
        ChessUnit_B9990 units[2][6];
        u8 pad5E8[0x5FA - (0x18 + 2 * 6 * 0x7C)];
        u8 unk5FA;
        u8 unk5FB[2];
        u8 pad5FD[0x70C - 0x5FD];
        u8 unk70C;
        u8 pad70D[0x710 - 0x70D];
        s16 unk710;
    } ChessSub5D0_B9990;

    extern s32 func_800D24B4(u8, u8);
    extern u8 *func_800A8EE8(ChessSub5D0_B9990 *, s32, s32);
    extern u8 func_800D8B6C(u8, u8);
    extern u8 func_800D8D48(u8, u8);
    extern void func_800CAA44(u8 *, ChessUnit_B9990 *);
    extern void func_800CB9F4(ChessSub5D0_B9990 *, s32, s32);
    extern void func_800125D8(void);

    ChessSub5D0_B9990 *s0 = (ChessSub5D0_B9990 *)(arg0 + 0x5D0);
    s32 c = s0->unk5FA;
    s32 o = s0->unk70C;
    u8 a = (c << 7) | (s0->unk5FB[c] + 1);
    s32 n = 1 - c;
    u8 b = (n << 7) | (o + 1);
    ChessUnit_B9990 *y = &s0->units[n][o];
    u32 flags;
    u32 type;

    arg0[0xD77] = 0;
    if (o != 5) {
        s0->unk710 = func_800D24B4(a, b);
        flags = *(u32 *)(func_800A8EE8(s0, n, o) + 0x10);
        if ((flags & 3) == 2) {
            type = (flags >> 2) & 0x1f;
            if (type == 1) {
                if (y->unk28 == 0 && func_800D8B6C(b, a) != 0) {
                    s0->unk710 = (s16)s0->unk710 / 2;
                    arg0[0xD77] = 1;
                }
            } else if (type == 8) {
                if (y->unk28 == 0 && func_800D8D48(b, a) != 0) {
                    s0->unk710 = 0;
                    arg0[0xD77] = 1;
                }
            }
        }
        if (y->unkE < s0->unk710) {
            s0->unk710 = y->unkE;
        }
        func_800CAA44(arg0, y);
        y->unk6B = y->unkE - s0->unk710;
    } else {
        s0->unk710 = 1;
    }
    func_800CB9F4(s0, 1 - c, o);
    func_800125D8();
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B9248__800B97B4", func_800B9B88);

void func_800B9E8C(u8 *p) {
    extern s32 func_800BAF44();
    extern s32 func_800BB344();
    extern s32 func_800BB670();
    extern void func_80012604(s32);

    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    u8 *bc = base + c;
    u8 *x = base + (c * 0x2e8 + 0x18) + bc[0x5fb] * 0x7c;
    s32 n = 1 - c;
    u8 *y_base = base + (n * 0x2e8 + 0x18);
    s32 o = base[0x70c];
    u8 v = *x;
    u8 *y = y_base + o * 0x7c;
    s32 res;

    switch (v) {
    case 0x52:
        res = func_800BAF44(p, base, x, y, o);
        break;
    case 0x56:
        res = func_800BB344(p, base, x, y);
        break;
    case 0x62:
        res = func_800BB670(p, base, x, y);
        break;
    default:
        return;
    }

    if (res != 0) {
        func_80012604(8);
    }
}

void func_800B9F9C(u8 *p) {
    extern void func_800CAC50(u8 *, u8 *, s32);
    extern void func_800A8EE8(u8 *, s32, s32);
    extern void func_800CABDC(u8 *, u8 *, s32);
    extern void func_80012604(s32);
    extern void func_80034AB0(s32);

    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    s32 o = base[0x70c];
    u8 *bc = base + c;
    u8 *x = base + (c * 0x2e8 + 0x18) + bc[0x5fb] * 0x7c;
    s32 n = 1 - c;
    u8 *y = base + (n * 0x2e8 + 0x18) + o * 0x7c;
    u32 flags;
    s32 code;

    if (base[0x60d] != 2) {
        return;
    }
    x[0x17] = 1;
    y[0x17] = 1;
    if (o == 5) {
        func_800CAC50(p, y, 0x1000);
        code = 0xb;
        goto block_call;
    }
    func_800A8EE8(base, n, o);
    func_800CABDC(p, y, 0x10000);
    func_80012604(10);
    flags = *(u32 *)(y + 0x1c);
    if (flags & 0x10000) {
        *(u32 *)(y + 0x1c) = flags ^ 0x10000;
        return;
    }
    if (flags & 0x20000) {
        s32 v = *y;
        *(u32 *)(y + 0x1c) = flags ^ 0x20000;
        if (v == 3 || v == 0x59) {
            func_80034AB0((v == 3) ? 0x3a : 0x4b);
            code = 9;
            y[0x17] = 0x8a;
            y[0x24] = 0x45;
block_call:
            func_80012604(code);
        }
    }
}

void func_800BA108(u8 *p) {
    extern u8 *func_800A8EE8();
    extern s32 func_800D8894();
    extern void func_800125AC();
    extern void func_800A903C();
    extern void func_80012604();

    u8 *base = p + 0x5d0;
    register s32 o asm("a3") = base[0x70c];
    register s32 c asm("v1") = base[0x5fa];
    s32 one = 1;
    register s32 n asm("a2") = one - c;
    s32 s3 = (n << 7) | (o + 1);
    s32 i = (base + c)[0x5fb];
    s32 s2 = (c << 7) | (i + 1);
    u8 *y_base = base + (n * 0x2e8 + 0x18);
    u8 *s1 = y_base + o * 0x7c;
    s32 code;

    if (base[0x720] != 0) {
        base[0x70d] = one;
        if (s1[0xe] != 0) {
            u8 *ret = func_800A8EE8(base, n, o);
            if ((*(u32 *)(ret + 0x10) & 0x7f) == 0x2a && s1[0x28] == 0) {
                s32 res = func_800D8894(s3 & 0xff, s2 & 0xff) & 0xff;
                *(s16 *)(base + 0x710) = res;
                if (res == 0) {
                    code = 0xe;
                } else {
                    base[0x614] = 2;
                    func_800125AC(8);
                    return;
                }
            } else if ((*(u32 *)(ret + 0x10) & 0x7f) == 0xe && s1[0x28] == 0) {
                base[0x614] = 2;
                code = 0xd;
            } else {
                code = 0xe;
            }
        } else {
            func_800A903C(p, base);
            code = 0xc;
        }
        func_80012604(code);
    }
}

void func_800BA274(u8 *p) {
    extern u8 D_8008ED68[];
    extern void func_80012628();
    extern s32 __udivdi3();
    extern s32 func_800A9100();
    extern void func_80012604(s32);

    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    s32 o = base[0x70c];
    u8 *y;
    u8 *ed;
    u16 temp_a2;
    u16 var_v0;
    s32 n;
    s32 v;
    s32 v1;

    y = base + (((1 - c) * 0x2e8) + 0x18) + o * 0x7c;
    ed = D_8008ED68;

    switch (*(u16 *)(ed + 0xe8)) {
    case 0:
        *(u16 *)(p + 0xc) = 0;
        func_80012628();
        break;
    case 1:
        temp_a2 = *(u16 *)(p + 0xc);
        if (ed[0x103] >= 2) {
            var_v0 = temp_a2 + ed[0x103];
        } else {
            var_v0 = temp_a2 + 1;
        }
        *(u16 *)(p + 0xc) = var_v0;
        if (var_v0 >= 0xa0) {
            n = 1 - c;
            if (__udivdi3(base, y, n, o) == 0) {
                v = func_800A9100(p, base, n, o);
                v1 = v - 1;
                if (v != 0) {
                    base[0x611] = (v1 * 8) | (c * 2) | 1;
                }
                base[0x611] |= 0x80;
                func_80012604(0xe);
            } else {
                func_80012604(0xe);
            }
        }
        break;
    }
}

void func_800BA3C4(u8 *p) {
    extern u8 D_8008ED68[];
    extern void func_80012628();
    extern s32 func_800B2ABC();
    extern void func_800125D8();

    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    u8 *bc = base + c;
    u8 *x;
    u8 *y;
    u8 *ed;
    u16 temp_a1;
    u16 var_v0;

    x = base + ((c * 0x2e8) + 0x18) + bc[0x5fb] * 0x7c;
    y = base + (((1 - c) * 0x2e8) + 0x18) + base[0x70c] * 0x7c;
    ed = D_8008ED68;

    switch (*(u16 *)(ed + 0xe8)) {
    case 0:
        *(u16 *)(p + 0xc) = 0;
        func_80012628();
        break;
    case 1:
        temp_a1 = *(u16 *)(p + 0xc);
        if (ed[0x103] >= 2) {
            var_v0 = temp_a1 + ed[0x103];
        } else {
            var_v0 = temp_a1 + 1;
        }
        *(u16 *)(p + 0xc) = var_v0;
        if (var_v0 >= 30) {
            if (func_800B2ABC(p, 1, x, y) != 0) {
                base[0x610] = 0;
                func_800125D8();
            }
        }
        break;
    }
}

void func_800BA4E0(u8 *arg0, s32 arg1) {
    extern u16 D_8008EE50[];
    extern void func_80012628(void);
    extern void func_8001264C(s32);
    extern s32 func_800A0D40(u8 *, s32);
    extern s32 func_800A0930(u8 *, s32, s32);
    extern void func_800220B8(u8 *);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern void func_800125D8(void);
    u8 flags;
    s32 next;

    switch (*D_8008EE50) {
    case 0:
        flags = arg0[0xBE1];
        next = 9;
        if (!(flags & 1) && (next = 5, flags >> 7)) {
            func_80012628();
        } else {
            func_8001264C(next);
        }
        arg0[0xBE1] &= 0x7F;
        return;
    case 1:
        if (func_800A0D40(arg0, arg1) == 0) {
            func_8001264C(3);
            return;
        }
        goto success;
    case 2:
        if (func_800220D4(arg0, 1, arg1, 0) != 0) {
            func_8001264C(9);
        }
        return;
    case 3:
        if (func_800A0D40(arg0, 1 - arg1) == 0) {
            func_8001264C(5);
            return;
        }
        goto success;
    case 5:
        if (func_800A0930(arg0, arg1, 1) == 0) {
            func_8001264C(7);
            return;
        }
        goto success;
    case 6:
        if (func_800220D4(arg0, 1, arg1, 0) != 0) {
            func_8001264C(9);
        }
        return;
    case 7:
        if (func_800A0930(arg0, 1 - arg1, 1) != 0) {
success:
            func_800220B8(arg0);
            func_80012628();
            return;
        }
        func_8001264C(9);
        return;
    case 4:
    case 8:
        if (func_800220D4(arg0, 1, 1 - arg1, 0) != 0) {
            func_8001264C(9);
        }
        return;
    case 9:
        func_800125D8();
        return;
    }
}

void func_800BA684(u8 *p) {
    extern u16 D_8008EE50[];
    extern s32 func_800C7F74(u8 *);
    extern s32 func_800C7FDC(u8 *, u8 *, s32, s32);
    extern void func_80012628(void);
    extern void func_800125D8(void);
    u8 *base = p + 0x5d0;
    s32 s = *D_8008EE50;

    switch (s) {
    case 0:
        if (func_800C7F74(base) != 0) {
            func_80012628();
        } else {
            func_800125D8();
        }
        break;
    case 1 ... 10:
        if (func_800C7FDC(p, base, (s - 1) / 5, (s - 1) % 5) != 0) {
            func_80012628();
        }
        break;
    case 11:
        func_800125D8();
        break;
    }
}

s32 func_800BA744(u8 *p) {
    extern u8 D_8008EE6A[];
    extern s32 func_800A835C();
    extern s32 func_800125AC();
    u8 *base = p + 0x5d0;
    s32 c = base[0x5fa];
    s32 o = base[0x70c];
    s32 i = (base + c)[0x5fb];
    s32 n;
    u8 *x;
    u8 *y;
    *D_8008EE6A = 0;
    x = base + (c * 0x2e8 + 0x18) + i * 0x7c;
    n = 1 - c;
    base[0x614] = 0;
    y = base + (n * 0x2e8 + 0x18) + o * 0x7c;
    x[0x25] = func_800A835C(p, c);
    y[0x25] = func_800A835C(p, n);
    return func_800125AC(10);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B9248__800B97B4", func_800BA820);

s32 func_800BAD3C(u8 *p, u8 *base, u8 *x, u8 *y) {
    extern u16 D_8008EE54[];
    extern void func_80012668(void);
    extern void func_800B91F0(u8 *, u8 *);
    u8 *info = *(u8 **)(x + 0x70);
    u8 *model = *(u8 **)(x + 0x78);
    s32 result = 0;
    u16 distance;
    s32 state;

    switch (*D_8008EE54) {
    case 0:
        if (x[0x22] == x[0x17]) {
            func_80012668();
        }
        break;
    case 1:
        *(u32 *)(x + 0x18) |= 0x10000;
        x[0x24] = info[0x8C] + 0x49;
        func_80012668();
        break;
    case 2:
        *(s32 *)(model + 0x84) = 1;
        *(s32 *)(model + 0x88) = 3;
        *(u16 *)(model + 0x6A) = *(u16 *)(info + 0x46);
        *(u16 *)(model + 0x6E) = *(u16 *)(info + 0x4A);
        if (*(s32 *)(info + 0x8C) != 4) {
            distance = *(u16 *)(info + 0x4E) - 2;
        } else {
            distance = *(u16 *)(info + 0x4E) + 2;
        }
        *(u16 *)(model + 0x72) = distance;
        *(u16 *)(model + 0x74) = *(u16 *)(info + 0x50);
        *(u16 *)(model + 0x76) = *(u16 *)(info + 0x52);
        func_80012668();
        break;
    case 3:
        if (*(s32 *)(model + 0x20) == 0) {
            if (*(s16 *)(model + 0x24) != 0) {
                break;
            }
            if (*(s16 *)(base + 0x710) != 0) {
                *(u32 *)(y + 0x18) |= 2;
            } else if (*(u32 *)(y + 0x1C) & 0x20000) {
                func_800B91F0(base, y);
            }
            if (*(u16 *)(info + 0x26) == 1) {
                *(u32 *)(y + 0x1C) |= 8;
            }
        }
        if (*(s16 *)(model + 0x24) == 0) {
            state = *(s32 *)(model + 0x20);
            if (state == 2 && *(u16 *)(model + 0x26) == 1) {
                *(s32 *)(model + 0x84) = state;
                result = 1;
            }
        }
        break;
    }
    return result;
}
