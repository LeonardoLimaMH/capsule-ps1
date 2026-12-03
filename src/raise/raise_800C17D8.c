#include "common.h"

extern u8 D_80100F38[];

extern u16 func_800B1260(void);

void func_800C17D8(void) {
    u8 *p = D_80100F38 + func_800B1260() * 0x79C;
    s16 i = 0;
    do {
        u32 *q = *(u32 **)(p + i * 4 + 0x230);
        i++;
        q[0xE] |= 1;
    } while (i < 9);
    i = 0;
    do {
        u32 *q = *(u32 **)(p + i * 4 + 0x278);
        i++;
        q[0xE] |= 1;
    } while (i < 7);
    (*(u32 **)(p + 0x184))[0xE] |= 1;
    (*(u32 **)(p + 0x18C))[0xE] |= 1;
}
