#include "common.h"
#include "yuugi.h"

INCLUDE_ASM("asm/yuugi/nonmatchings/main_80047600", func_80047600);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_80047600", func_80047778);

s32 func_8004784C(s32 arg0) {
    extern s32 D_800733B4[];
    extern void func_800478D0(void);
    s32 r;

    if (VSync(-1) > D_800733B4[0] + 0x4B0) {
        r = -1;
        func_800478D0();
    } else {
        r = D_800733B4[-4];
    }
    DsReady(arg0);
    return r;
}

s32 func_800478BC(s32 arg0) {
    extern s32 D_800733C0;
    s32 temp_v0;

    temp_v0 = D_800733C0;
    D_800733C0 = arg0;
    return temp_v0;
}

void func_800478D0(void) {
    extern s32 D_800733BC[];
    if (D_800733BC[0] == 1) {
        DsFlush();
        ER_clear();
        if (D_800733BC[-5] & 1) {
            DsDataCallback(D_800733BC[-3]);
        }
        func_80044BC4(1, 0);
        DsCommand(9, 0, 0, -1);
    }
    D_800733BC[0] = 0;
}
