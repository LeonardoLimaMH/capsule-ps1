#include "common.h"

extern u8 D_8008ED68[];

extern s32 func_80019F30(s32, s32);

extern void func_800185F8(void *);

void func_800C63AC(u8 *arg0) {
    u8 *d = D_8008ED68;
    u32 v1;

    v1 = *(u32 *)(arg0 + 0x3C);
    v1 += (d[0x103] < 2) ? 1 : d[0x103];
    *(u32 *)(arg0 + 0x3C) = v1;

    switch (*(u16 *)(arg0 + 0x7A)) {
    case 0:
        if (v1 / 5 >= (*(u32 *)(arg0 + 0x34) & 0x7F)) {
            *(u32 *)(arg0 + 0x38) &= ~1;
            *(u16 *)(arg0 + 0x7A) += 1;
        }
        break;

    case 1:
        *(u16 *)(arg0 + 0x4A) -= 3;
        v1 = ((v1 / 5) + (*(u32 *)(arg0 + 0x34) & 0x7F)) & 7;
        if ((s32)v1 < 7) {
            *(s32 *)(arg0 + 0x18) = func_80019F30(0x60013, v1 + 0x2B);
        } else {
            func_800185F8(arg0);
        }
        break;
    }
}
