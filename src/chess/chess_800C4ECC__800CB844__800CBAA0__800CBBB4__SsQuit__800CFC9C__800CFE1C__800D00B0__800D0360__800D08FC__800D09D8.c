#include "common.h"

typedef struct { u32 unk0; u32 unk4; u32 unk8; u8 pad[0x30]; } D63940_t;

s32 func_800D09D8(arg0, arg1)
u8 arg0, arg1;
{
    typedef struct {
        u8 x, y, unk2, unk3, unk4, unk5, unk6;
    } ChessUnit;
    typedef struct {
        s16 unk0[4];
        u8 unk8[8];
        ChessUnit units[2][6];
        u8 grid[13][13];
    } ChessState;
    extern struct {
        u8 pad0[0xA];
        u8 depth;
        u8 pad1[0x392 - 0xB];
        ChessState states[4];
    } D_80118C18;
#define UNIT(id) D_80118C18.states[D_80118C18.depth].units[(u8)(id) >> 7][((id) & 0x7F) - 1]
    s32 d;
    u8 r;

    d = UNIT(arg0).x - UNIT(arg1).x;
    r = (d < 0) ? (u8)(UNIT(arg1).x - UNIT(arg0).x) : (u8)d;
    if (r != 0) {
        return r;
    }
    d = UNIT(arg0).y - UNIT(arg1).y;
    r = (d < 0) ? (u8)(UNIT(arg1).y - UNIT(arg0).y) : (u8)d;
    return r;
#undef UNIT
}

s32 func_800D0B4C(u8 arg0, u8 arg1) {
    extern s32 D_80118C18[];
    u8 *p;
    u32 cell;
    s32 n;
    u32 base;

    if (arg0 < 13 && arg1 < 13) {
        base = D_80118C18[0];
        p = (u8 *)(arg1 * 4 + (arg0 * 0x34 + base));
        cell = *(u32 *)p;
        n = (cell >> 6) & 0x1FFF;
        if (n != 0 && n < 3) {
            if ((s32)(cell & 0x3F) < 2) {
                return 2;
            }
            if (p[3] == 0) {
                return n == 2;
            }
        }
    }
    return 2;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8", func_800D0BDC);
