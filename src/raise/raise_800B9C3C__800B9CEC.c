#include "common.h"

s32 func_800B9CEC(void) {
    extern u16 D_8006AF80[];
    extern u8 D_80091618[];
    typedef struct {
        u8 _p0[0x10];
        u16 f10;
        u8 _p12[0x84 - 0x12];
        u16 f84;
        u8 _p86[0x8A - 0x86];
        u16 f8a;
        u8 _p8c[0x1A8 - 0x8C];
    } RSlot;
    RSlot *s;
    RSlot *cur;
    register u16 i asm("a0");
    s32 result;

    if (D_8006AF80[0] == 0xFFFF) {
        return 0;
    }
    s = (RSlot *)D_80091618;
    cur = &s[D_8006AF80[0]];
    if (cur->f10 == 0xFFFF || cur->f8a != 0xFFFF || cur->f84 >= 3) {
        return 0;
    }
    if (func_800ACDE0() == 1) {
        return 0;
    }
    result = func_800E0DF8();
    i = 0;
    if (result == 1) {
        return 0;
    }
    {
        register u16 selected asm("a2") = *(volatile u16 *)D_8006AF80;
        RSlot *base = s;
        do {
            if (i != selected) {
                RSlot *t = (RSlot *)(i * sizeof(RSlot));
                t = (RSlot *)((u8 *)t + (u32)base);
                if (t->f10 != 0xFFFF && t->f8a == 0xFFFF && t->f84 < 3) {
                    return 1;
                }
            }
            i++;
        } while (i < 6);
    }
    return 0;
}
