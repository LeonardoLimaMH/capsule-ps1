#include "common.h"
void func_800B40F0(arg0)
u8 *arg0;
{
    extern void func_800125AC(s32);
    extern void func_80012604(s32);
    extern u8 *func_800A8E84(u8 *);
    struct {
        u8 pad[0x5ED];
        struct {
            u8 val;
            u8 pad[5];
        } unk[2];
    } *base = (void *)(arg0 + 0x5D0);
    s32 team = ((u8 *)base)[0x5FA];
    s32 action;

    switch ((s8)(((u8 *)base)[0x625] + 2)) {
    case 2:
        if (((u8 *)base + team)[0x10] == 0) {
            base->unk[team].val = 1;
        }
        ((u8 *)base)[0x619] = 0;
        action = 4;
        break;
    case 3:
        action = 6;
        if (((u8 *)base + team)[0x10] == 0) {
            base->unk[team].val = 2;
        }
        ((u8 *)base)[0x619] = 0;
        ((u8 *)base)[0x610] = 2;
        break;
    case 4: {
        u8 *selected = (u8 *)base + team;
        u8 *piece;
        register s32 row asm("a0");
        s32 column;
        register s32 offset asm("a1");

        if (selected[0x10] == 0) {
            base->unk[team].val = 3;
        }
        ((u8 *)base)[0x619] = 0;
        piece = func_800A8E84((u8 *)base);
        row = team * 3;
        column = selected[0x5FB];
        offset = column * 0x7C;
        offset += row * 0xF8;
        ((u8 *)base)[0x61E] = func_800B3C4C(piece, ((u8 *)base + offset)[0x18]);
        action = 9;
        break;
    }
    case 5:
        ((u8 *)base)[0x619] = 0;
        action = 10;
        break;
    case 0:
        func_800B3AE4(arg0);
        func_80012604(0);
        return;
    default:
        action = 2;
        ((u8 *)base)[0x610] = 1;
        ((u8 *)base)[0x619] = 1;
        break;
    }
    func_800125AC(action);
}