#include "common.h"

void func_800A6E14(void)
{
    struct Estado {
        s32 unk0[7];
        s32 unk1C;
        s32 unk20[2];
        s32 unk28;
        s32 unk2C[13];
        s32 unk60;
        s32 unk64[13];
        s32 unk98;
        s32 unk9C[428];
        s32 unk74C;
        s32 unk750;
        s32 unk754;
        s32 unk758;
        s32 unk75C;
        s32 unk760;
        s32 unk764;
        s32 unk768;
        s32 unk76C;
        s32 unk770;
        s32 unk774;
        s32 unk778;
    };
    extern struct Estado D_800EEB9C;
    extern u8 D_8002E2AC[];
    register struct Estado *base asm("v0") = &D_800EEB9C;
    s32 i = 0;
    register struct Estado *q asm("a2");
    u8 *r;

    base->unk1C = 0;
    q = base;
    r = (u8 *)q;
    do {
        s32 j = 0;
        q->unk28 = 0;
        q->unk98 = 0;
        if (q->unk60 > 0) {
            s32 test = i < 2;
            struct Estado *c = q;
            s32 n;
            s32 *y = (s32 *)(r + 0x4c4);
            s32 *x = (s32 *)(r + 0xd4);
            do {
                *x = 0;
                if (test) *y = 0;
                y++;
                n = c->unk60;
                x++;
            } while (n > ++j);
        }
        q = (struct Estado *)((u8 *)q + 4);
        i++;
        r += 0x24;
    } while (i < 7);
    D_800EEB9C.unk74C = 0;
    D_800EEB9C.unk754 = 0;
    D_800EEB9C.unk75C = 0;
    D_800EEB9C.unk770 = 0;
    D_800EEB9C.unk778 = 0;
    D_800EEB9C.unk764 = 0;
    D_800EEB9C.unk768 = 0;
    func_80013668();
    func_80012200(D_8002E2AC);
}
