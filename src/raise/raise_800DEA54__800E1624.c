#include "common.h"

extern u8 D_80100F38[];

s32 func_800E1624(s32 idx) {
    u8 *obj = D_80100F38 + (idx & 0xFFFF) * 0x79C;
    s16 v = *(s16 *)(obj + 0x37E);

    if (v == 1) {
        return 1;
    }
    return v == 2;
}
