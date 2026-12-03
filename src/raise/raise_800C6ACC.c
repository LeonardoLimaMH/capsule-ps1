#include "common.h"

extern u8 D_80100F38[];

extern u16 func_800B1260(s32);

u8 *func_800C6ACC(s32 unused, s32 ctx) {
    u8 *obj = D_80100F38 + (func_800B1260(ctx) & 0xFFFF) * 0x79C;
    register u8 *pc asm("a0") = *(u8 **)(obj + 0x2BC);
    register u8 *next asm("v0");
    register s32 arg asm("a0");

    next = pc + 1;
    *(u8 **)(obj + 0x2BC) = next;
    arg = pc[1];
    next++;
    *(u8 **)(obj + 0x2BC) = next;
    *(s16 *)(obj + 0x36A) = arg;
    return next;
}
