#include "ghidra.h"
#include "common.h"

void func_800BF9B0(void *arg0) {
    extern u16 D_8008EE50[];
    switch ((*D_8008EE50)) {                           /* irregular */
    case 0:
        if (func_800A1330(arg0, M2C_FIELD(arg0, u8 *, 0xBCA)) != 0) {
            func_800220B8(arg0);
            func_80012628();
            return;
        }
        func_8001264C(2);
        return;
    case 1:
        if (func_800220D4(arg0, 1, M2C_FIELD(arg0, u8 *, 0xBCA), 0) != 0) {
            func_80012628();
            return;
        }
        return;
    case 2:
        func_800125D8();
        break;
    }
}

void func_800BFA84(u8 *arg0, s32 arg1) {
    typedef struct {
        u8 unk0;
        u8 pad1[0x24];
        u8 unk25;
        u8 unk26;
        u8 pad27[0x7C - 0x27];
    } ChessUnit5D0_BFA84;

    typedef struct {
        u8 unk0;
        u8 unk1;
    } ChessPos5D0;

    typedef struct {
        u8 pad0[0x18];
        ChessUnit5D0_BFA84 units[2][6];
        u8 pad5E8[0x5FA - (0x18 + 2 * 6 * 0x7C)];
        u8 unk5FA;
        u8 unk5FB[2];
        u8 pad5FD[0x601 - 0x5FD];
        ChessPos5D0 unk601[2];
        u8 pad605[0x60E - 0x605];
        u8 unk60E;
        u8 pad60F;
        u8 unk610;
        u8 pad611[0x712 - 0x611];
        u8 unk712;
        u8 unk713;
    } ChessSub5D0_BFA84;

    typedef struct {
        u8 pad0[0x10];
        u32 unk10;
    } ChessMonInfo;

    extern u16 D_8008EE50[];
    extern u8 func_800A8444(u8 *, ChessUnit5D0_BFA84 *, u8, u8);
    extern ChessMonInfo *func_800A8E84();
    extern s32 func_800C7864(u8 *, ChessSub5D0_BFA84 *, ChessUnit5D0_BFA84 *, ChessUnit5D0_BFA84 *);
    extern s32 func_800B2ABC(u8 *, s32, ChessUnit5D0_BFA84 *, ChessUnit5D0_BFA84 *);
    extern s32 func_800B3714(u8 *, ChessSub5D0_BFA84 *, ChessUnit5D0_BFA84 *);
    extern void func_8009C4B0(u8 *, s32, s32);
    extern void func_800A87C8(u8 *, s32, s32, s32);

    ChessSub5D0_BFA84 *s0 = (ChessSub5D0_BFA84 *)(arg0 + 0x5D0);
    s32 s3 = s0->unk5FA;
    s32 s4 = s0->unk5FB[s3];
    ChessUnit5D0_BFA84 *s2 = &s0->units[s3][s4];
    ChessUnit5D0_BFA84 *s6 = &s0->units[s0->unk712][s0->unk713];
    s32 s1 = *D_8008EE50;
    s32 res;

    switch (s1) {
    case 0:
        s0->unk60E = 1;
        s0->unk610 = 0;
        if (arg1 < 2) {
            s2->unk25 = func_800A8444(arg0, s2, s0->unk601[s3].unk0, s0->unk601[s3].unk1);
        }
        func_80012628();
        break;
    case 1:
        if (arg1 == 0) {
            ChessMonInfo *mon = func_800A8E84(s0);
            if (s2->unk0 == 0x34) {
                res = func_800C7864(arg0, s0, s2, s6);
            } else if (((mon->unk10 >> 11) & 0xF) == s1) {
                res = func_800B2ABC(arg0, 0, s2, s6);
            } else {
                res = func_800B3714(arg0, s0, s2);
            }
        } else {
            res = func_800B3714(arg0, s0, s2);
        }
        if (res != 0) {
            func_80012628();
        }
        break;
    case 2:
        s2->unk26 = s1;
        func_8009C4B0(arg0, s3, s4);
        func_800A87C8(arg0, s3, s4, 1);
        func_800125D8();
        break;
    }
}

typedef struct {
    u8 pad[0xE];
    u8 unkE;
    u8 pad2[0x7C - 0xF];
} ChessUnit5D0;
typedef struct {
    u8 pad0[0x18];
    ChessUnit5D0 units[2][6];
    u8 pad5E8[0x5FA - (0x18 + 2 * 6 * 0x7C)];
    u8 unk5FA;
    u8 unk5FB[2];
    u8 pad5FD[0x710 - 0x5FD];
    s16 unk710;
    u8 unk712;
    u8 unk713;
} ChessSub5D0;
extern u8 func_800C202C(void *, u8, u8);
extern void func_800125D8(void);
void func_800BFC70(u8 *arg0) {
    ChessSub5D0 *s0 = (ChessSub5D0 *)(arg0 + 0x5D0);
    s32 v1 = s0->unk712;
    s32 a0 = s0->unk713;
    s32 a1 = s0->unk5FA;
    u8 p2 = (v1 << 7) | (a0 + 1);
    u8 p1 = (a1 << 7) | (s0->unk5FB[a1] + 1);
    ChessUnit5D0 *s1 = &s0->units[v1][a0];
    s16 val = func_800C202C(s0, p1, p2);

    s0->unk710 = val;
    if (s1->unkE < val) {
        s0->unk710 = s1->unkE;
    }
    func_800125D8();
}

void func_800BFD34(u8 *arg0) {
    extern void func_800CB9F4(u8 *, s32, s32);
    extern s32 func_800C20E8(u8 *, u8 *, s32, s32, s32, s32);
    extern void func_800125D8(void);
    u8 *base = arg0 + 0x5D0;
    s32 c2 = base[0x712];
    s32 o = base[0x713];
    s32 c = base[0x5FA];
    s32 index = (base + c)[0x5FB];
    u8 *y = base + (c2 * 0x2E8 + 0x18) + o * 0x7C;
    s32 res;

    func_800CB9F4(base, c2, o);
    res = func_800C20E8(arg0, base, c, index, c2, o);
    base[0x715] = res;
    *(s16 *)(base + 0x710) = (y + res)[0x6B] - (y + res)[0xE];
    func_800125D8();
}

void func_800BFE18(u8 *arg0, s32 arg1) {
    typedef struct {
        u8 unk0;
        u8 pad1[0x7C - 1];
    } ChessUnit5D0_BFE18;

    typedef struct {
        u8 pad0[0x18];
        ChessUnit5D0_BFE18 units[2][6];
        u8 pad5E8[0x5FA - (0x18 + 2 * 6 * 0x7C)];
        u8 unk5FA;
        u8 unk5FB[2];
        u8 pad5FD[0x712 - 0x5FD];
        u8 unk712;
        u8 unk713;
    } ChessSub5D0_BFE18;

    extern u16 D_8008EE50[];
    extern s32 (*D_80102018[])();
    extern s32 func_800DCF3C(ChessUnit5D0_BFE18 *);
    extern void func_800DCE48(void);
    extern void func_800DCE78(void);
    extern void func_80012628(void);
    extern void func_800125D8(void);

    ChessSub5D0_BFE18 *s1 = (ChessSub5D0_BFE18 *)(arg0 + 0x5D0);
    s32 c = s1->unk5FA;
    s32 u = s1->unk5FB[c];
    ChessUnit5D0_BFE18 *s2 = &s1->units[c][u];
    ChessUnit5D0_BFE18 *s3 = &s1->units[s1->unk712][s1->unk713];
    s32 state = *D_8008EE50;
    s32 res;

    switch (state) {
    case 0:
        if (func_800DCF3C(s2) != 0) {
            func_800DCE48();
            if (arg1 != 2) {
                func_80012628();
            } else {
                func_800125D8();
            }
        }
        break;
    case 1:
        func_800DCE78();
        if (arg1 == state) {
            res = D_80102018[s2->unk0](arg0, s1, s2, s3);
        } else {
            res = D_80102018[s2->unk0](arg0, s1, s2);
        }
        if (res != 0) {
            func_800125D8();
        }
        break;
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BF9B0", func_800BFFAC);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BF9B0", func_800C01F4);

void func_800C0440(u8 *arg0) {
    extern u16 D_8008EE50[];
    extern s32 func_800C9338(u8 *, u8 *);
    extern void func_800B3488(u8 *, u8 *);
    extern s32 func_800B3338(u8 *, s32);
    extern void func_80012604(s32);

    u8 *base = arg0 + 0x5D0;
    u32 player = base[0x5FA];
    u8 current = (base + player)[0x5FB];
    u8 *selection = arg0 + 0xCE2;
    s32 state = *D_8008EE50;
    register s32 i asm("a2");
    s32 next;
    u8 *dest;
    u8 *p;

    switch (state) {
    case 0: {
        register u8 *context asm("a0") = base;
        s32 valid;

        do {
            selection[1]++;
            valid = func_800C9338(context, selection);
            context = base;
        } while (valid == 0);
        i = 0;
        if (selection[1] < 5U) {
            register u8 *row asm("v1");
            register u8 *in asm("a0");

            row = base + (selection[0] * 0x2E8 + 0x18);
            func_800B3488(context, row + selection[1] * 0x7C);
            i = 0;
            dest = (u8 *)(player * 2 + (s32)base + 0x601);
            do {
                p = dest + i;
                in = base + (selection[1] * 0x7C + selection[0] * 0x2E8) + i;
                ++i;
                *p = in[0x2D];
            } while (i < 2);
            next = 1;
            base[0x70D] = 0;
        } else {
            u8 *inBase;

            p = (u8 *)(player * 2 + (s32)base + 0x601);
            inBase = base + (current * 0x7C + player * 0x2E8);
            do {
                u8 *out2 = p + i;
                u8 *in2 = inBase + i;
                ++i;
                *out2 = in2[0x2D];
            } while (i < 2);
            next = 2;
        }
        func_8001264C(next);
        base[0x615] = 0;
        break;
    }
    case 1:
        if (func_800B3338(arg0, 0)) {
            func_800125D8();
        }
        break;
    case 2:
        if (func_800B3338(arg0, 1)) {
            next = 0xB;
            if (base[0x61E] == 5) {
                next = 0xA;
            }
            func_80012604(next);
        }
        break;
    }
}

void func_800C0658(s32 arg0) {
    struct UnkED68 { u8 unk0[0xE8]; u16 state; u8 unkEA[0x8B6]; u32 index; };
    extern struct UnkED68 D_8008ED68;
    extern u8 D_80119710[];
    register u8 *p asm("s2");
    u32 player;
    u8 current;
    u8 *selection;
    register s32 state asm("s0");
    u8 *table;
    register s32 side asm("v1");
    s32 index;
    register s32 i asm("a2");
    register s32 j asm("a2");
    s32 next;
    u8 value;
    u8 *dest;
    u8 *w;
    register u8 *in asm("a0");

    p = (u8 *)(arg0 + 0x5D0);
    player = p[0x5FA];
    current = *(u8 *)((s32)p + player + 0x5FB);
    selection = (u8 *)(arg0 + 0xCE2);
    state = D_8008ED68.state;

    switch (state) {
    case 0:
        table = D_80119710;
        if (D_8008ED68.index < table[0x3E]) {
            value = table[0x3F + D_8008ED68.index];
            ++D_8008ED68.index;
            side = value >> 7;
            index = (value & 0x7F) - 1;
        } else {
            side = -1;
            index = -1;
        }
        if (index != -1) {
            selection[0] = side;
            selection[1] = index;
            {
                register u8 *q asm("v1");
                q = p + (selection[0] * 0x2E8 + 0x18);
                func_800B3488(p, q + selection[1] * 0x7C);
            }
            i = 0;
            dest = (u8 *)(player * 2 + (s32)p + 0x601);
            do {
                w = dest + i;
                in = p + (selection[1] * 0x7C + selection[0] * 0x2E8) + i;
                ++i;
                *w = in[0x2D];
            } while (i < 2);
            next = 1;
            p[0x70D] = 0;
        } else {
            u8 *base2;

            j = 0;
            w = (u8 *)(player * 2 + (s32)p + 0x601);
            base2 = p + (current * 0x7C + player * 0x2E8);
            do {
                u8 *out2 = w + j;
                u8 *in2 = base2 + j;
                ++j;
                *out2 = in2[0x2D];
            } while (j < 2);
            next = 2;
        }
        func_8001264C(next);
        p[0x615] = 0;
        break;
    case 1:
        if (func_800B3338(arg0, 0)) {
            func_800125D8();
        }
        break;
    case 2:
        if (func_800B3338(arg0, 1)) {
            func_80012604(10);
        }
        break;
    }
}

void func_800C087C(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = func_800B3338(param_1,1);
  if (iVar1 != 0) {
    func_800125D8();
  }
  return;
}

void func_800C08AC(u8 *p) {
    typedef struct {
        u8 x;
        u8 y;
    } ChessPair;

    typedef struct {
        u8 unk0;
        u8 unk1;
        u8 unk2;
        u8 unk3;
        u8 unk4[2];
        u8 unk6[2];
        ChessPair unk8[15];
        u8 unk26;
    } ChessCB0;

    extern s8 func_800A8378(u8 *);
    extern void func_80012604(s32);

    u8 *s1 = p + 0x5D0;
    ChessCB0 *s0 = (ChessCB0 *)(p + 0xCB0);
    s32 v1 = s1[0x5FA];
    s32 u = (s1 + v1)[0x5FB];
    u8 *s2;
    s32 a1;
    s32 res;

    s1[0x610] = 0;
    s2 = s1 + (v1 * 0x2E8 + 0x18) + u * 0x7C;

    for (a1 = 0; a1 < 2; a1++) {
        u8 *v1_p = (u8 *)s0 + a1;
        v1_p[4] = *(((u8 *)s0) + s0->unk26 * 2 + a1 + 8);
        v1_p[6] = (s2 + a1)[0x15];
    }

    s0->unk26++;
    s2[0x25] = func_800A8378(p);
    s1[0x709] = 8;
    s1[0x708] = 8;

    if (s2[0] == 0x21 || s2[0] == 0x25 || s2[0] == 0x3D) {
        if (s0->unk0 == s0->unk6[0] && s0->unk1 == s0->unk6[1]) {
            a1 = 0;
            if (s0->unk8[0].x == s1[0x6E2] && s0->unk8[0].y == s1[0x6E3]) {
                s1[0x70A] = 8;
            } else {
                a1++;
                while (s0->unk8[a1].x != s1[0x6E2] || s0->unk8[a1].y != s1[0x6E3]) {
                    a1++;
                }
                s1[0x70A] = (a1 + 1) * 8;
            }
            res = 6;
            goto end;
        }
        if (s2[0] != 0x3D) {
fail:
            s2[0x17] = 0x88;
            s2[0x23] = 0;
        } else {
            s2[0x17] = 1;
        }
    } else {
        goto fail;
    }
    *(u32 *)(s2 + 0x18) |= 0x40040;
    res = 7;
end:
    func_80012604(res);
}

void func_800C0A94(s32 arg0)
{
    extern u16 D_8008EE50[];
    u8 *temp_s1;
    u8 temp_v1;
    u8 temp_v1_2;
    void *temp_a1;
    u8 new_var;
    void *temp_a2;
    temp_a2 = arg0 + 0x5D0;
    temp_v1 = M2C_FIELD(temp_a2, u8 *, 0x5FA);
    new_var = M2C_FIELD(temp_a2 + temp_v1, u8 *, 0x5FB);
    temp_s1 = temp_a2 + (temp_v1 * 0x2E8 + 0x18) + new_var * 0x7C;
    temp_a1 = temp_a2 + (M2C_FIELD(temp_a2, u8 *, 0x712) * 0x2E8 + 0x18) + M2C_FIELD(temp_a2, u8 *, 0x713) * 0x7C;
    switch (*D_8008EE50) {
    case 0:
        if (((M2C_FIELD(func_800A8E84(temp_a2, temp_a1, temp_a2, arg0), u32 *, 0x10) >> 11) & 15) == 1) {
            temp_v1_2 = *temp_s1;
            if (temp_v1_2 == 0x2B || temp_v1_2 == 0x30) {
                func_800125D8();
            } else {
                func_80012628();
                break;
            }
        }
        func_800125D8();
        break;
    case 1:
        func_800B3488(temp_a2, temp_a1, temp_a2, arg0);
        func_80012628();
        break;
    case 2:
        if (func_800B3338(arg0, 0, temp_a2, arg0) != 0) {
            func_800125D8();
        }
        break;
    }
}
