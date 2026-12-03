#include "common.h"
extern u16 D_8008EE54[];

s32 func_800C768C(s32 a0, s32 a1, u8 *a2) {
    s32 ret = 0;
    u32 flags;

    switch (*D_8008EE54) {
    case 0:
        if (a2[0x22] == a2[0x17]) {
            a2[0x17] = 0x8a;
            a2[0x23] = 1;
            a2[0x24] = 0x45;
            func_80034AB0(4);
            func_80012668();
            ret = 0;
        }
        break;

    case 1:
        if (*(s16 *)(*(s32 *)(a2 + 0x70) + 0x24) < 0) {
            a2[0x17] = 0x88;
            a2[0x23] = 1;
            func_80012668();
            ret = 0;
        }
        break;

    case 2:
        if (*(s16 *)(*(s32 *)(a2 + 0x70) + 0x24) < 0) {
            flags = *(u32 *)(a2 + 0x18);
            a2[0x17] = 0x88;
            a2[0x23] = 0;
            flags |= 0x40040;
            flags |= 0x1000000;
            *(u32 *)(a2 + 0x18) = flags;
            ret = 1;
        }
        break;
    }

    return ret;
}
