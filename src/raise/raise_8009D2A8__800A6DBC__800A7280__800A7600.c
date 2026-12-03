#include "common.h"

extern u8 D_800916E8[];
extern s16 D_800EC588[][17];
extern s16 D_800ECB84[][17];

s16 func_800A7600(s32 a)
{
    extern u8 D_80091618[];
    register u32 base asm("a0") = (u32)D_80091618;
    register u32 index asm("v0") = (u16)a;
    u32 e = base + index * 0x1A8;
    register s32 v asm("a0") = *(s16 *)(e + 0xE6);
    s32 n = v * 100;
    v = *(s16 *)(e + 0x9E);
    v = n / v;
    *(s16 *)(e + 0xC0) = v;
    if ((s16)v >= 0) {
        if ((s16)v < 0x97) {
            goto store;
        }
        v = 0x96;
    } else {
        v = 0;
    }
store:
    *(volatile s16 *)(e + 0xC0) = v;
    base = (u32)D_80091618;
    return *(s16 *)(base + (u16)a * 0x1A8 + 0xC0);
}
