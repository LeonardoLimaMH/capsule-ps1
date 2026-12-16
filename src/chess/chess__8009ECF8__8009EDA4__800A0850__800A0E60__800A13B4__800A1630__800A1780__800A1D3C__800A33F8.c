#include "common.h"
void func_800A33F8(u8 *arg0) {
    extern u16 D_8008EE4C[];
    extern u16 D_8008EE50[];
    extern s32 func_800A04C8(u8 *, s32);
    extern void func_800A5FEC(u8 *);
    extern void func_800125D8(void);
    extern void func_8001264C(s16);
    extern void func_800220B8(void *);
    extern void func_80012628(void);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern void func_80012604();
    extern void func_80033878(s32);
    extern s16 func_800337EC(void);
    extern void func_800A3080(u8 *);
    extern void func_800B0F1C(void *);
    extern void SsQuit(void);
    extern void func_800125AC();
    u16 timer;
    u8 *base;
    register u8 *obj asm("a0");

    switch (*D_8008EE4C) {
    case 0:
        obj = arg0;
        if (arg0[1] != 0) {
            arg0[0xD77] = 6;
            func_800A5FEC(obj);
            func_800125D8();
            base = arg0 + 0x5D0;
            goto encerra;
        }
        switch (*D_8008EE50) {
        case 0:
            if (func_800A04C8(arg0, 0) != 0) {
                goto avanca;
            }
            func_8001264C(2);
            break;
        case 1:
            if (func_800220D4(arg0, 1, 0, 0) != 0) {
                func_80012628();
            }
            break;
        case 2:
            if (func_800A04C8(arg0, 1) != 0) {
avanca:
                func_800220B8(arg0);
                func_80012628();
            } else {
                func_8001264C(4);
            }
            break;
        case 3:
            if (func_800220D4(arg0, 1, 1, 0) != 0) {
                func_80012628();
            }
            break;
        case 4:
            func_80012604(1);
            break;
        }
        break;
    case 1:
        func_80033878(0x8005);
        M2C_FIELD(arg0, u16 *, 0xC) = 0;
        func_800125D8();
        break;
    case 2:
        timer = M2C_FIELD(arg0, u16 *, 0xC) + 1;
        M2C_FIELD(arg0, u16 *, 0xC) = timer;
        if (timer >= 200 || !(func_800337EC() & 1)) {
            func_800A3080(arg0);
            func_800125D8();
        }
        break;
    case 3:
        if (arg0[0xD77] == 6) {
            func_800A5FEC(arg0);
            func_800125D8();
        }
        break;
    case 4:
        base = arg0 + 0x5D0;
encerra:
        arg0[0xBCA] = 1 - arg0[0x5DA];
        func_800B0F1C(base);
        M2C_FIELD(arg0, u32 *, 0xBB8) = 0;
        SsQuit();
        func_800125AC(12);
        break;
    }
}