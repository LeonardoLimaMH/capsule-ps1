#include "ghidra.h"
#include "common.h"

void func_800B3D24();

void func_800B7790(s32 arg0, s32 arg1, u8 *arg2, u8 *arg3, u8 *arg4) {
    s32 i;
    s32 d;
    for (i = 0; i < 2; i++) {
        arg4[i] = *(arg2 + i + 0x15);
    }
    for (i = 0; i < 2; i++) {
        d = arg4[i] - *(arg3 + i + 0x15);
        if (d >= 2) {
            arg4[i] = arg4[i] - 1;
        } else if (d < -1) {
            arg4[i] = arg4[i] + 1;
        }
    }
}

void func_800B780C(void *arg0) {
    extern u8 D_80085428[];
    extern s32 D_8008ED68[];
    extern void func_800161C4(void *);
    u8 *base = D_80085428;
    s8 temp_v1;
    void *temp_a2;
    s32 *ed;

    temp_a2 = M2C_FIELD(arg0, void **, 0x40);
    M2C_FIELD(arg0, u16 *, 0x46) = (u16) M2C_FIELD(temp_a2, u16 *, 0x5C);
    if (!(M2C_FIELD(arg0, s32 *, 0x34) & 0x7F)) {
        M2C_FIELD(arg0, u16 *, 0x4A) = (u16) M2C_FIELD(temp_a2, u16 *, 0x60);
    } else {
        M2C_FIELD(arg0, u16 *, 0x4A) = (u16) M2C_FIELD(temp_a2, u16 *, 0x74);
    }
    M2C_FIELD(arg0, s16 *, 0x4E) = (s16) (M2C_FIELD(temp_a2, u16 *, 0x64) - 1);
    M2C_FIELD(arg0, u16 *, 0x54) = (u16) M2C_FIELD(temp_a2, u16 *, 0x68);
    M2C_FIELD(arg0, s16 *, 0x50) = (s16) ((M2C_FIELD(temp_a2, s32 *, 0x6C) << 0xC) / 97);
    M2C_FIELD(arg0, s16 *, 0x52) = (s16) ((M2C_FIELD(temp_a2, s32 *, 0x70) << 0xC) / 79);
    ed = D_8008ED68;
    M2C_FIELD(arg0, u16 *, 0x46) -= ed[0x108 / 4] / 2;
    M2C_FIELD(arg0, u16 *, 0x4A) -= ed[0x10C / 4] / 2;
    if (base[0xCE7] >= 2) {
        temp_v1 = ((10 - M2C_FIELD(temp_a2, s32 *, 0x54)) * 128) / 10;
        M2C_FIELD(arg0, s8 *, 0x5A) = temp_v1;
        M2C_FIELD(arg0, s8 *, 0x59) = temp_v1;
        M2C_FIELD(arg0, s8 *, 0x58) = temp_v1;
        if ((u8)temp_v1 < 0x50) {
            M2C_FIELD(arg0, s32 *, 0x38) |= 0x40;
        }
    }
    func_800161C4(arg0);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B7988);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B7D64);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B7F34);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B80E4);

void func_800B81E0(u8 *p) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern void func_80012604(s32);
    extern void func_800125D8(void);

    u8 *base = p + 0x5D0;
    s32 c = base[0x5FA];
    u8 *bc = base + c;
    u8 *x = base + (c * 0x2E8 + 0x18) + bc[0x5FB] * 0x7C;
    s32 board = D_801010B0[base[9]].f0;
    s32 code;
    u32 *puVar;

    switch (base[0x716]) {
    case 3:
        code = 9;
        goto handle;
    case 4:
        code = 8;
handle:
        puVar = (u32 *)((x[0x16] * 4) + (x[0x15] * 0x34 + board));
        *puVar = (*puVar & ~0x3F) | 2;
        func_80012604(code);
        return;
    case 5:
        goto label_6;
    case 6:
label_6:
        *(s16 *)(p + 0xC) = 0;
        func_80012604(6);
        return;
    default:
        func_800125D8();
        return;
    }
}

void func_800B8310(u8 *p) {
    typedef struct {
        u8 pad[0x18];
        u8 f18;
        u8 pad2[0x23];
    } S_D63940;
    extern S_D63940 D_80063940[];
    extern u16 D_8008EE50[];
    extern void func_8009C4B0(u8 *, s32, s32);
    extern void func_80012628(void);
    extern void func_800A87C8(u8 *, s32, s32, s32);
    extern s32 func_800C94DC(u8 *, s32);
    extern void func_800125D8(void);

    u8 *base = p + 0x5D0;
    s32 team = base[0x5FA];
    s32 piece = (base + team)[0x5FB];
    u8 *s0 = base + (team * 0x2E8 + 0x18) + piece * 0x7C;
    void *a1 = *(void **)(s0 + 0x70);

    switch (*D_8008EE50) {
    case 0:
        s0[0x26] = 3;
        func_8009C4B0(p, team, piece);
        func_80012628();
        break;
    case 1:
        s0[0x17] = 0x85;
        s0[0x23] = 0;
        func_800A87C8(p, team, piece, 0);
        s0[0x25] = func_800C94DC(p, D_80063940[s0[0]].f18 >> 5);
        *(u16 *)(p + 0xC) = 0;
        func_80012628();
        break;
    case 2:
        *(u16 *)(p + 0xC) += 1;
        if (*(u16 *)(p + 0xC) > 0x50 && *(u16 *)(a1 + 0x26) >= 2) {
            func_800125D8();
        }
        break;
    }
}

void func_800B8478(u8 *arg0) {
    extern u16 D_8008EE50[];
    extern s32 func_800A1278(u8 *, u32, s32);
    extern s32 func_800A835C(u8 *, s32);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern void func_800220B8(void *);
    extern void func_80012604(s32);
    extern void func_80012628(void);
    extern void func_8001264C(s32);
    extern void func_800125D8(void);
    u8 *base = arg0 + 0x5D0;
    s32 team = base[0x5FA];
    s32 mode = base[0x716];
    s32 piece = (base + team)[0x5FB];
    u8 *unit = base + (team * 0x2E8 + 0x18) + piece * 0x7C;

    switch (*D_8008EE50) {
    case 0:
        base[0x610] = 0;
        if (func_800A1278(arg0, base[0x5FA], mode) != 0) {
            goto update;
        }
        func_8001264C(2);
        return;

    case 1:
        if (func_800220D4(arg0, 1, base[0x5FA], 0) != 0) {
            goto advance;
        }
        return;

    case 2:
        if (func_800A1278(arg0, 1 - base[0x5FA], mode) == 0) {
            goto advance;
        }
update:
        func_800220B8(arg0);
        func_80012628();
        return;

advance:
        func_8001264C(4);
        return;

    case 3:
        if (func_800220D4(arg0, 1, 1 - base[0x5FA], 0) != 0) {
            func_80012628();
        }
        return;

    case 4:
        unit[0x17] = 1;
        unit[0x25] = func_800A835C(arg0, team);
        func_80012628();
        return;

    case 5:
        if (unit[0x22] == unit[0x17]) {
            if (mode != 3) {
                func_80012604(0xD);
                return;
            }
            func_800125D8();
        }
        return;
    }
}

extern void func_800A84A0(void *, s32, s32, s32);
extern void func_800125AC(s32);
void func_800B862C(void *arg0) {
    s32 temp_s1;
    s32 temp_s2;
    s32 temp_s3;
    void *temp_a1;
    void *temp_s0;
    void *temp_v1;

    temp_s0 = arg0 + 0x5D0;
    temp_s2 = M2C_FIELD(arg0, u8 *, 0xBCA);
    temp_s3 = M2C_FIELD(temp_s0, u8 *, 0x716);
    temp_s1 = M2C_FIELD((temp_s0 + temp_s2), u8 *, 0x5FB);
    if ((temp_s3 != 3) && (temp_s3 != 0xFF)) {
        if (temp_s1 != 5) {
            func_800A84A0(temp_s0 + ((temp_s2 * 0x2E8) + 0x18) + (temp_s1 * 0x7C), temp_s2, temp_s1, 0);
        }
        func_800125AC(0xB);
        return;
    }
    func_800125AC(3);
    temp_a1 = temp_s0 + (temp_s2 * 2);
    temp_v1 = temp_s0 + ((temp_s1 * 0x7C) + (temp_s2 * 0x2E8));
    M2C_FIELD(temp_s0, s8 *, 0x60F) = 1;
    M2C_FIELD(temp_a1, u8 *, 0x601) = (u8) M2C_FIELD(temp_v1, u8 *, 0x2D);
    M2C_FIELD(temp_a1, u8 *, 0x602) = (u8) M2C_FIELD(temp_v1, u8 *, 0x2E);
    M2C_FIELD(temp_s0, s8 *, 0x615) = 1;
    if (temp_s3 == 0xFF) {
        M2C_FIELD(temp_s0, s8 *, 0x60D) = 1;
        M2C_FIELD(temp_s0, s8 *, 0x60E) = 1;
    }
}

void func_800B8740(u8 *arg0, u32 arg1) {
    s32 i = 0;
    s32 a;
    s32 b;
    u32 *q;
    u32 v;
    s32 n;
    s32 old;
    do {
        old = i;
        i++;
        if (old > 0x96) {
            return;
        }
        a = func_800202A4(0xD);
        b = func_800202A4(0xD);
        q = (u32 *)(b * 4 + (a * 0x34 + (u32)arg0));
        v = *q;
    } while ((v & 0x3F) != 2 || (n = (v >> 6) & 0x1FFF, n > 2) || n == 0 || ((v >> 22) & 3) != 0);
    *q = (v & ~0x3F) | (arg1 & 0x3F);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B881C);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B8A0C);

void func_800B8DA0(void *arg0) {
    extern u8 D_8008610F[];
    u16 temp_v1;
    u8 temp_v0;

    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x40), s32 *, 0x10) == 0) {
        func_800185F8();
    }
    if (M2C_FIELD(arg0, s32 *, 0x34) & 0x7F) {
        temp_v1 = M2C_FIELD(arg0, u16 *, 0x7A);
        switch (temp_v1) {                          /* irregular */
        case 0:
            if ((*D_8008610F) != 0) {
                M2C_FIELD(arg0, u16 *, 0x7A) = 1U;
                return;
            }
            break;
        case 1:
            M2C_FIELD(arg0, s16 *, 0x4A) = 0x1C;
            M2C_FIELD(arg0, s16 *, 0x4E) = 4;
            M2C_FIELD(arg0, u8 *, 0x5A) = 0U;
            M2C_FIELD(arg0, u8 *, 0x59) = 0U;
            M2C_FIELD(arg0, u8 *, 0x58) = 0U;
            M2C_FIELD(arg0, s16 *, 0x46) = 0;
            M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) & ~1);
            M2C_FIELD(arg0, u16 *, 0x7A) = (u16) (M2C_FIELD(arg0, u16 *, 0x7A) + 1);
            return;
        case 2:
            temp_v0 = M2C_FIELD(arg0, u8 *, 0x5A) + 2;
            M2C_FIELD(arg0, u8 *, 0x5A) = temp_v0;
            M2C_FIELD(arg0, u8 *, 0x59) = temp_v0;
            M2C_FIELD(arg0, u8 *, 0x58) = temp_v0;
            if ((temp_v0 & 0xFF) == 0x80) {
                M2C_FIELD(arg0, u16 *, 0x7A) = (u16) (M2C_FIELD(arg0, u16 *, 0x7A) + 1);
            }
            break;
        }
    }
}

void func_800B8EC0(void *arg0) {
    extern u32 D_8008ED84[];
    extern u8 D_80086012[];
    if ((D_8008ED84[0] / 20) & 1) {
        M2C_FIELD(arg0, s32 *, 0x38) = M2C_FIELD(arg0, s32 *, 0x38) & ~1;
    } else {
        M2C_FIELD(arg0, s32 *, 0x38) = M2C_FIELD(arg0, s32 *, 0x38) | 1;
    }
    if (D_80086012[0] != 5) {
        func_800185F8(arg0);
    }
}

s32 func_800B8F38(void *arg0, u8 *arg1, u8 *arg2, u32 arg3) {
    extern s8 D_80100FA8[];
    extern u8 *D_801010B0[];
    s32 res = 0;
    s32 i = 0;
    register s32 five asm("t4") = 5;
    s8 *d = D_80100FA8;
    for (; i < 4; i++, d += 2) {
        u8 x = arg2[0x15];
        u8 y = arg2[0x16];
        u8 *base = *(u8 **)((u8 *)D_801010B0 + arg1[9] * 0x34);
        u32 a = x + d[0];
        s32 b = y + d[1];
        u8 *e;
        register u32 raw asm("v0");
        register u32 t asm("v1");
        if (a < 0xD && b >= 0 && b < 0xD) {
            e = (u8 *)(b * 4 + (a * 0x34 + (u32)base));
            if ((s32)(*(u32 *)e & 0x3F) >= 2) {
                raw = e[3];
                if (raw == 0) continue;
                t = raw;
                if ((t >> 7) == arg3) continue;
                raw = t & 0x7F;
                raw -= 1;
                if (raw != five) {
                    res = 1;
                    break;
                }
            }
        }
    }
    return res;
}

s32 func_800B9020(s32 arg0, u8 *arg1, s32 arg2) {
    extern s8 D_80100FA8[];
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    s32 i = 0;
    register s32 two asm("t6") = 2;
    register s32 offset asm("a2") = arg2 * 2;
    register u8 *p asm("a2") = arg1 + offset;
    s8 *d = D_80100FA8;
    u32 x0 = p[0x601];
    u32 y0 = p[0x602];
    s32 board = D_801010B0[arg1[9]].f0;
    u32 x;
    s32 y;
    do {
        x = x0 + d[0];
        y = y0 + d[1];
        if (x < 13 && y >= 0 && y < 13) {
            if (((*(s32 *)(y * 4 + (x * 0x34 + board)) & 0x3F) >= 2) &&
                (arg1 + x * 13 + y)[0x630] == two) {
                p[0x601] = x;
                p[0x602] = y;
                goto done;
            }
        }
        i++;
        d += 2;
    } while (i < 4);
done:
    return i;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B7790", func_800B90FC);

