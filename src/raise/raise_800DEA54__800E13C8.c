#include "common.h"

typedef struct { u8 pad[0x110]; u16 field; u8 tail[0x96]; } Record_800E1388;


s32 func_800E13C8(u32 a, u32 b)
{
    extern u8 D_80091618[];
    u32 base = (u32)D_80091618;
    register s32 one asm("a0");
    u16 field;

    a &= 0xFFFF;
    b &= 0xFFFF;
    field = *(u16 *)(base + a * 0x1A8 + 0x110);
    one = 1;
    if (field == one) {
        return 0;
    }
    if (b != 0xFFFF && *(u16 *)(base + b * 0x1A8 + 0x110) == one) {
        return 0;
    }
    return 1;
}
