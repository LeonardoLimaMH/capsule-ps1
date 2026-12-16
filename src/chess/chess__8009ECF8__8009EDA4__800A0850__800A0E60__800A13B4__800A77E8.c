#include "ghidra.h"
#include "matching.h"
#include "common.h"

void func_800A77E8(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3)
{
    s32 base;
    s32 piece;
    s32 bit;
    u32 flags;

    base = arg0 + arg2 * 0x2E8;
    base += 0x5E8;
    piece = base + arg3 * 0x7C;
    flags = M2C_FIELD(piece, u32 *, 0x1C);
    bit = 0;
    do {
        if ((flags >> bit) & 1) {
            switch (bit) {
            case 8:
                func_80034AB0(6);
                func_800C523C(arg0, arg1, arg2, arg3);
                func_800C5928(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x100;
                break;
            case 9:
                func_800EE02C(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x200;
                break;
            case 10:
                func_800EE224(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x400;
                break;
            case 11:
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x800;
                break;
            case 12:
                func_800C553C(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x1000;
                break;
            case 13:
                func_800EE434(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x2000;
                break;
            case 14:
                func_800EE690(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x4000;
                break;
            case 15:
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x8000;
                break;
            case 18:
                func_800EF1FC(arg0, arg1, arg2, arg3);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x40000;
                break;
            case 3:
                func_800C44BC(arg0, arg1, arg2, arg3, 0);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x8;
                break;
            case 4:
                func_800C44BC(arg0, arg1, arg2, arg3, 1);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x10;
                break;
            case 5:
                func_800C44BC(arg0, arg1, arg2, arg3, 2);
                M2C_FIELD(piece, u32 *, 0x1C) ^= 0x20;
                break;
            }
        }
        bit++;
    } while (bit < 0x20);
}

void func_800A7A60(s32 arg0, M2C_UNK arg1, s32 arg2, s32 arg3) {
    register s32 i asm("s0");
    register u32 flags asm("s3");
    register s32 p asm("v1");
    p = arg0 + arg2 * 0x2E8;
    p += arg3 * 0x7C;
    i = 0;
    flags = M2C_FIELD(p, u32 *, 0x600);
    do {
        if (((flags >> i) & 1) && i == 0x12) {
            func_800C4E94(arg0, arg1, arg2, arg3);
        }
        i++;
    } while (i < 0x20);
}

s32 func_800A7B30(s32 arg0, u8 *arg1, s32 arg2, u32 arg3) {
    s32 ret = 0;

    switch (arg3 & 0x7F) {
    case 0:
        break;
    case 1:
        ret = arg2;
        break;
    case 2:
        ret = arg2 + 0x13;
        break;
    case 4:
        ret = 0x1B;
        break;
    case 5:
        ret = 0x1C;
        break;
    case 6:
        ret = arg2 + 0x31;
        break;
    case 7:
    case 8:
    case 9:
        ret = arg2 + 0x39;
        break;
    case 10:
        ret = arg2 + 0x46;
        if (*arg1 != 'R') {
            ret = arg1[0x24] + arg2;
        }
        break;
    }
    return ret;
}
