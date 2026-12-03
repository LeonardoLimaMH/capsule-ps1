#include "common.h"

extern u8 D_80100F38[];

extern u16 func_800B1260();

void func_800CF290(void) {
    u8 *p = D_80100F38 + (func_800B1260() & 0xFFFF) * 0x79C;

    *(s16 *)(p + 0x1D4) = 0;
    *(s16 *)(p + 0x1D6) = 0;
    *(s16 *)(p + 0x1D8) = 0;
}
