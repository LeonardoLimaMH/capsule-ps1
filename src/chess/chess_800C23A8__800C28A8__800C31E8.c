#include "common.h"

void func_800C31E8(s32 arg0, s32 arg1) {
    typedef struct {
        u8 unk_00[0x54];
        s32 unk_54;
        s32 unk_58;
    } ChessUnk69E4C;
    typedef struct {
        s16 f0;
        s16 f2;
        s16 f4;
        s16 f6;
    } ChessUnk100FC0;
    extern ChessUnk69E4C D_80069E4C[];
    extern u8 D_80090EB4[];
    extern ChessUnk100FC0 D_80100FC0[];
    extern void func_800C2AEC(void);
    extern void func_800CB540(void);
    extern void func_800CD188(s32, s32);
    extern u8 *func_80015B3C(void (*)(), void (*)(), s32);
    extern void func_8001602C(u8 *);
    extern void func_8002CBDC(u8 *);
    extern void func_8002858C(s32, s32, u8 *, s32, s32);
    extern void func_800CB588(u8 *, s32);

    typedef struct {
        u8 bytes[5];
    } ChessOffsetTable;
    extern const ChessOffsetTable D_80098850;
    ChessOffsetTable arr = D_80098850;
    s32 sum = 0;
    s32 i = 0;

    do {
        u8 *obj;
        u8 *p;
        ChessUnk100FC0 *e;

        func_800CD188(i, sum);
        sum += arr.bytes[i];
        obj = func_80015B3C(func_800C2AEC, func_800CB540, 1);
        func_8001602C(obj);
        *(s32 *)(obj + 0x5C) = i;
        *(s32 *)(obj + 0x60) = 0;
        D_80069E4C->unk_58 = 2;
        D_80069E4C->unk_54 = 0;
        *(u8 **)(obj + 0x18) = D_80090EB4 + i * 0xBC;
        func_8002CBDC(obj);
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x10) = 0x2AA;
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x14) = 0x2AA;
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x18) = 0x2AA;
        if (i >= 2) {
            func_8002858C(0x13, i + 5, *(u8 **)(obj + 0x18), 0, i + 0x13);
        } else {
            s32 t = arg1 * 2;
            s32 n = i + 0xE;
            func_8002858C(0x13, t + n, *(u8 **)(obj + 0x18), 0, i + 0x13);
        }
        func_800CB588(obj, i);
        p = *(u8 **)(obj + 0x14);
        e = &D_80100FC0[i];
        *(s16 *)(p + 0xEC) = 0x30;
        *(s32 *)(p + 8) = 0x390;
        *(s16 *)(p + 0x20) = 0x4A0;
        *(s16 *)(p + 0x22) = 0xF60;
        *(s16 *)(p + 0x24) = 0x20;
        *(s32 *)(p + 0) = 0;
        *(s32 *)(p + 4) = 0;
        *(s32 *)(p + 0x10) = 0;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x18) = 0;
        *(s32 *)(p + 0x30) = e->f0 - e->f2 * 0x30;
        *(s32 *)(p + 0x34) = -(e->f4 * 0x30);
        *(s32 *)(p + 0x38) = -(e->f6 * 0x30);
        *(s32 *)(p + 0x40) = e->f2;
        *(s32 *)(p + 0x44) = e->f4;
        *(s32 *)(p + 0x48) = e->f6;
        *(s16 *)(p + 0x50) = 0x1000;
        *(s16 *)(p + 0x52) = 0x1000;
        *(s16 *)(p + 0x54) = 0;
        if (i < 2) {
            *(s16 *)(p + 0x58) = 0x55;
            *(s16 *)(p + 0x5A) = 0x55;
        } else if (i >= 3) {
            *(s16 *)(p + 0x58) = 0x55;
            *(s16 *)(p + 0x5A) = -0x55;
        } else {
            *(s16 *)(p + 0x58) = 0x55;
            *(s16 *)(p + 0x52) = 0x1000;
        }
        p[0x62] = 0x70;
        p[0x61] = 0x70;
        p[0x60] = 0x70;
        *(s16 *)(p + 0xD0) = 0xAF0;
        *(s16 *)(p + 0xCA) = 0xAF0;
        *(s16 *)(p + 0xC4) = 0xAF0;
        *(s16 *)(p + 0xE4) = 0x540;
        *(s16 *)(p + 0xE6) = 0x9C0;
        *(s16 *)(p + 0xE8) = 0xAC0;
        i++;
    } while (i < 5);
}
