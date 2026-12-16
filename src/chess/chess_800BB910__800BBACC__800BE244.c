#include "ghidra.h"
#include "common.h"

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x18];
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
    u8 pad48[2];
    s16 unk4A;
    u8 pad4C[4];
    s16 unk50;
    s16 unk52;
    u8 pad54[4];
    u8 unk58;
    u8 unk59;
    u8 unk5A;
    u8 pad5B[0x1F];
    u16 unk7A;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
} UnkBBB54;
extern void func_800CA2C8(s16, s16, s16, s16, s16, s32);
typedef struct {
    u8 pad0[0x3C];
    u32 unk3C;
    u8 pad40[6];
    s16 unk46;
    u8 pad48[2];
    u16 unk4A;
    u8 pad4C[6];
    s16 unk52;
} UnkBCE0C;
typedef struct {
    u8 b0, b1, b2, b3;
} Tile800BE244;
typedef struct {
    Tile800BE244 (*board)[13];
    u8 pad[0x30];
} Stage800BE244;
typedef struct {
    u8 pad[0x88];
    struct {
        u32 flags;
        u8 pad[0xC];
    } pad88[2];
} Ed800BE244;
extern void func_800CA2C8(s16, s16, s16, s16, s16, s32);
extern void func_800CA2C8(s16, s16, s16, s16, s16, s32);
extern void func_800CA2C8(s16, s16, s16, s16, s16, s32);
extern void func_800CA2C8(s16, s16, s16, s16, s16, s32);

void func_800BE244(u8 *base, s32 c, s32 mode) {
    extern Stage800BE244 D_801010B0[];
    extern Ed800BE244 D_8008ED68[];
    extern s32 func_800A8E34(u8 *, s32, s32);
    register u8 *b asm("s3") = base;
    Tile800BE244 (*board)[13] = D_801010B0[b[9]].board;
    s32 side;
    s32 idx;
    register s32 dir asm("s4");
    s32 one;
    u8 *pair;
    register u8 *unit asm("a0");
    u8 *p;
    u32 flags;
    u8 v;
    s32 x, y;

    if (mode == 0) {
        side = 1 - c;
        idx = -1;
        dir = 1;
    } else {
        flags = D_8008ED68[0].pad88[c].flags;
        if (flags & 0x1000) {
            dir = -1;
        } else if (flags & 0x8000) {
            dir = -1;
        } else if (flags & 0x4000) {
            dir = 1;
        } else if (flags & 0x2000) {
            dir = 1;
        } else {
            return;
        }
        p = b + c * 2;
        v = board[p[0x601]][p[0x602]].b3;
        side = v >> 7;
        idx = (v & 0x7F) - 1;
    }
    one = 1;
    pair = b + c * 2;
next:
    if (dir > 0) {
        idx++;
        if (idx == 6) {
            side = one - side;
            idx = 0;
        }
    } else if (idx == 0) {
        side = one - side;
        idx = 5;
    } else {
        idx--;
    }
    if (func_800A8E34(b, side, idx) != 0) goto next;
    unit = b + (idx * 0x7C + side * 0x2E8);
    x = unit[0x2D];
    y = unit[0x2E];
    if (*(b + x * 13 + y + 0x630) != 2) goto next;
    pair[0x601] = x;
    pair[0x602] = y;
}

void func_800BE408(s32 arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0x5D0;
    func_8001A998(arg0 + 0xCB0, 0x2B);
    func_8001A998(arg0 + 0xCDC, 6);
    func_8001A998(arg0 + 0xCE2, 4);
    M2C_FIELD(temp_s1, s8 *, 0x712) = 0;
    M2C_FIELD(temp_s1, u8 *, 0x713) = 0xFF;
    func_800125D8();
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BBACC__800BE244", func_800BE46C);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BBACC__800BE244", func_800BE8F4);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BBACC__800BE244", func_800BEC20);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BBACC__800BE244", func_800BEE98);

void func_800BF0D0(s32 arg0, s32 arg1) {
    extern u8 D_8008ED68[];
    s32 sp10;
    s32 sp14;
    s32 flags;
    s32 c;
    s32 x;
    s32 y;
    s32 o;
    s32 state;
    u8 *pair;
    u8 *base;
    u8 *selection;
    register u8 *p asm("v0");
    register u8 *cell asm("v1");
    register s32 unit_offset asm("v1");
    u8 *unit;
    u8 *ed;

    base = (u8 *)(arg0 + 0x5D0);
    c = base[0x5FA];
    state = base[0x61A];
    selection = base + c;
    o = selection[0x5FB];
    if (state == 0 || state == 5) {
        if ((((M2C_FIELD(func_800A8E84(base), u32 *, 0x10) >> 21) & 7) ^ 1) != 0) {
            if (selection[0x10] != 0) {
                func_800AEA4C(base, c);
            }
            func_800C8EF0(arg0, c, base + (c * 2 + 0x601));
        } else {
            if (selection[0x10] != 0) {
                func_800AEBD0(base, c);
            }
            func_800BE244(base, c, 1);
        }
        if (base[0x61A] != 5) {
            if (arg1 == 2) {
                p = base + c * 2;
                base[0x7A8] = func_800A44E8(arg0, p[0x601], p[0x602]);
            }
            ed = D_8008ED68;
            flags = *(s32 *)(c * 0x10 + ed + 0x88);
            if (flags & 0x20) {
                p = base + c * 2;
                x = p[0x601];
                y = p[0x602];
                cell = (u8 *)(x * 13 + (u32)base + y);
                if (cell[0x630] == 2) {
                    func_80034AB0(0x48);
                    base[0x619] = 0;
                    base[0x7A7] = 1;
                    func_800CA730(arg0, c, &sp10, &sp14);
                    base[0x712] = *(u8 *)&sp10;
                    base[0x713] = *(u8 *)&sp14;
                    if ((base + c)[0x10] == 0) {
                        p = base + c * 6;
                        p[0x5F0] = x;
                        p[0x5F1] = y;
                    }
                    unit_offset = o * 0x7C;
                    unit_offset += c * 0x2E8;
                    cell = base + unit_offset;
                    cell[0x2F] = 1;
                    base[0x615] = 0;
                    if (arg1 != 1) {
                        base[0x614] = 0;
                    }
                    func_800125D8();
                    return;
                }
                func_80034AB0(0x4C);
                return;
            }
            if (flags & 0x40) {
                func_80034AB0(0x5D);
                pair = base + c * 2;
                base[0x7A7] = 1;
                unit = base + (o * 0x7C + c * 0x2E8);
                base[0x619] = 0;
                pair[0x601] = unit[0x2D];
                pair[0x602] = unit[0x2E];
                unit[0x2F] = 0x81;
                unit[0x3B] = 0;
                base[0x610] = 2;
                func_800125AC(3);
            }
        }
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800BB910__800BBACC__800BE244", func_800BF39C);

void func_800BF6A0(void *arg0) {
    extern u8 D_8008ED68[];
    u8 *s0;
    s32 idx;
    u8 *a1;
    s32 sub;
    s32 flags;
    u16 temp;
    u16 v;
    u8 *p;
    s32 offset;
    u8 *base;
    register u8 *global_base asm("v0");
    register s32 addr asm("v1");

    s0 = (u8 *)arg0 + 0x5D0;
    idx = s0[0x5FA];
    a1 = s0 + idx;
    sub = a1[0x5FB];
    base = D_8008ED68;
    switch (*(u16 *)(base + 0xE8)) {
    case 0:
        *(u16 *)((u8 *)arg0 + 0xC) = 0;
        func_80012628();
        break;
    case 1:
        if (s0[0x61A] != 0) {
            break;
        }
        if (a1[0x10] != 0) {
            temp = *(u16 *)((u8 *)arg0 + 0xC);
            if (base[0x103] >= 2) {
                v = temp + base[0x103];
            } else {
                v = temp + 1;
            }
            *(u16 *)((u8 *)arg0 + 0xC) = v;
            if ((u32)(v & 0xFFFF) >= 0x15) {
                func_800AECC4(s0, idx);
            }
        }
        global_base = D_8008ED68;
        addr = idx * 16 + (s32)global_base;
        flags = *(s32 *)(addr + 0x88);
        if (flags & 0x20) {
            if (func_800C9254(s0) != 0) {
                func_80034AB0(0x48);
                s0[0x619] = 0;
                func_8001264C(2);
                break;
            }
            func_80034AB0(0x4C);
            break;
        }
        if (flags & 0x40) {
            func_80034AB0(0x5D);
            s0[0x619] = 0;
            func_8001264C(3);
        }
        break;
    case 2:
        s0[0x7A7] = 1;
        s0[0x615] = 1;
        s0[0x614] = 0;
        func_800125D8();
        break;
    case 3:
        offset = sub * 0x7C;
        offset += idx * 0x2E8;
        p = s0 + offset;
        s0[0x7A7] = 1;
        s0[0x615] = 1;
        p[0x2F] = 1;
        func_800125AC(3);
        break;
    }
}
