#include "common.h"
void func_800B58EC(u8 *arg0) {
    extern u16 D_8008EE4C[];
    extern u16 D_8008EE50[];
    extern s32 (*D_80102018[])();
    extern void func_800125D8(void);
    extern void func_80012604(s32);
    extern void func_80012628(void);
    extern void func_8001264C(s16);
    extern void func_800220B8(void *);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern s32 func_800A070C(u8 *);
    extern s32 func_800A0850(u8 *, u32);
    extern void func_800AF1C0(s32);
    extern void func_800AF340(u8 *);
    extern void func_800AF81C(u8 *);
    extern void func_800B4518(u8 *);
    extern void func_800B48F0(u8 *);
    extern void func_800B4CA4(u8 *);
    extern void func_800DCE48(void);
    extern void func_800DCE78(void);
    u8 *board;
    u8 *unit;
    s32 team;
    s32 piece;
    s32 state;

    switch (*D_8008EE4C) {
    case 0:
        func_800125D8();
        /* Continua no caso 1. */
    case 1:
        switch ((s32)*D_8008EE50) {
        case 0:
            if (func_800A070C(arg0) != 0) {
                goto finish_setup;
            }
            goto wait_for_setup;
        case 1:
            goto update_setup;
        case 2:
            func_80012604(2);
            break;
        }
        break;
    case 2:
        func_800B4518(arg0);
        break;
    case 3:
        func_800B48F0(arg0);
        break;
    case 4:
        func_800B4CA4(arg0);
        break;
    case 5:
        switch ((s32)*D_8008EE50) {
        case 0:
            if (func_800A0850(arg0, arg0[0xBCA]) != 0) {
            finish_setup:
                func_800220B8(arg0);
                func_80012628();
            } else {
            wait_for_setup:
                func_8001264C(2);
            }
            break;
        case 1:
        update_setup:
            if (func_800220D4(arg0, 1, arg0[0xBCA], 0) != 0) {
                func_80012628();
            }
            break;
        case 2:
            func_80012604(7);
            break;
        }
        break;
    case 6:
        board = arg0 + 0x5D0;
        team = board[0x5FA];
        piece = (board + team)[0x5FB];
        unit = board + (team * 0x2E8 + 0x18) + piece * 0x7C;
        state = *D_8008EE50;
        switch (state) {
        case 0:
            func_800DCE48();
            func_80012628();
            break;
        case 1:
            func_800DCE78();
            if (D_80102018[unit[0]](arg0, board, unit) != 0) {
                func_80012604(0xE);
            }
            break;
        }
        break;
    case 7:
        func_800B5020(arg0);
        break;
    case 8:
        func_800B5184(arg0);
        /* Continua no caso 9. */
    case 9:
        func_800B52FC(arg0);
        break;
    case 10:
        func_800B5438(arg0);
        break;
    case 11:
        func_800AF1C0((s32)arg0);
        break;
    case 12:
        func_800AF340(arg0);
        break;
    case 13:
        func_800AF81C(arg0);
        break;
    case 14:
        func_800B5780(arg0);
        break;
    }
}