#include "common.h"

void func_800C349C(void) {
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
    } ChessUnk100FE8;
    typedef struct {
        u8 bytes[3];
    } ChessOffsetTable3;

    extern ChessUnk69E4C D_80069E4C[];
    extern u8 D_80090EB4[];
    extern ChessUnk100FE8 D_80100FE8[];
    extern const ChessOffsetTable3 D_80098858[];
    extern void func_800C2AEC(void);
    extern void func_800CB540(void);
    extern void func_800CD188(s32, s32);
    extern u8 *func_80015B3C(void (*)(), void (*)(), s32);
    extern void func_8001602C(u8 *);
    extern void func_8002CBDC(u8 *);
    extern void func_8002858C(s32, s32, u8 *, s32, s32);
    extern void func_800CB588(u8 *, s32);

    ChessOffsetTable3 arr = *D_80098858;
    s32 sum = 0;
    s32 i = 0;

    do {
        u8 *obj;
        u8 *p;
        ChessUnk100FE8 *e;

        func_800CD188(i, sum);
        sum += arr.bytes[i];
        obj = func_80015B3C(func_800C2AEC, func_800CB540, 1);
        func_8001602C(obj);
        *(s32 *)(obj + 0x60) = 1;
        *(s32 *)(obj + 0x5C) = i;
        D_80069E4C->unk_54 = 0;
        D_80069E4C->unk_58 = 2;
        *(u8 **)(obj + 0x18) = D_80090EB4 + i * 0xBC;
        func_8002CBDC(obj);
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x10) = 0x400;
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x14) = 0x400;
        *(s32 *)(*(u8 **)(obj + 0x18) + 0x18) = 0x400;
        func_8002858C(0x13, i + 7, *(u8 **)(obj + 0x18), 0, i + 0x13);
        func_800CB588(obj, i);
        p = *(u8 **)(obj + 0x14);
        e = &D_80100FE8[i];
        *(s16 *)(p + 0xEC) = 0x30;
        *(s32 *)(p + 8) = 0x420;
        *(s16 *)(p + 0x22) = 0xF60;
        *(s32 *)(p + 0) = 0;
        *(s32 *)(p + 4) = 0;
        *(s32 *)(p + 0x10) = 0;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x18) = 0;
        *(s16 *)(p + 0x20) = 0x400;
        *(s16 *)(p + 0x24) = 0;
        *(s32 *)(p + 0x30) = e->f0 - e->f2 * 0x30;
        *(s32 *)(p + 0x34) = -(e->f4 * 0x30);
        *(s32 *)(p + 0x38) = -(e->f6 * 0x30);
        *(s32 *)(p + 0x40) = e->f2;
        *(s32 *)(p + 0x44) = e->f4;
        *(s32 *)(p + 0x48) = e->f6;
        *(s16 *)(p + 0x50) = 0x1000;
        *(s16 *)(p + 0x52) = 0x1000;
        *(s16 *)(p + 0x54) = 0;
        if (i == 0) {
            *(s16 *)(p + 0x58) = 0x55;
            *(s16 *)(p + 0x5A) = 0x55;
        } else if (i == 2) {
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
    } while (i < 3);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C23A8__800C28A8__800C31E8__800C349C", func_800C372C);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C23A8__800C28A8__800C31E8__800C349C", func_800C3944);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C23A8__800C28A8__800C31E8__800C349C", func_800C3B54);

void func_800C3D9C(arg0)
u8 *arg0;
{
    extern u16 D_8008EE50[];
    extern int func_800CA69C();
    extern int func_800A11C0();
    extern int func_8001264C();
    extern int func_800220B8();
    extern int func_80012628();
    extern int func_800220D4();
    extern int func_800125D8();

    switch (*D_8008EE50) {
    case 0:
        if (func_800A11C0(arg0, func_800CA69C(arg0), 0) != 0) {
            goto label_220b8;
        }
        func_8001264C(2);
        return;
    case 1:
        if (func_800220D4(arg0, 1, func_800CA69C(arg0), 0) != 0) {
            func_80012628();
        }
        return;
    case 2:
        if (func_800A11C0(arg0, 1 - func_800CA69C(arg0), 1) != 0) {
label_220b8:
            func_800220B8(arg0);
            func_80012628();
            return;
        }
        func_8001264C(4);
        return;
    case 3:
        if (func_800220D4(arg0, 1, 1 - func_800CA69C(arg0), 0) != 0) {
            func_80012628();
        }
        return;
    case 4:
        func_800125D8();
        return;
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C23A8__800C28A8__800C31E8__800C349C", func_800C3EC4);
