#include "common.h"

typedef struct { u8 pad[0x110]; u16 field; u8 tail[0x96]; } Record_800E1388;

extern Record_800E1388 D_80091618[];

s32 func_800E14C4(u32 a)
{
    extern u8 D_80100F38[];
    u32 mbase = (u32)D_80091618;
    u8 *p;
    u32 f;
    register u32 wbase asm("v1");
    u8 *work;
    register u32 one asm("v1");

    a &= 0xFFFF;
    p = (u8 *)(mbase + a * 0x1A8);
    if (*(s16 *)(p + 0x19C) != 0) {
        return 1;
    }
    wbase = (u32)D_80100F38;
    work = (u8 *)(wbase + a * 0x79C);
    f = *(u32 *)(work + 0x798);
    one = 1;
    if (((f >> 3) & 1) == one) {
        return 1;
    }
    return (f >> 4) & 1;
}
