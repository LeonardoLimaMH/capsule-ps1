#include "common.h"
#include "ghidra.h"



s32 func_800DDB38(u8 *arg0, s32 arg1, s32 arg2) {
    extern int func_800DDE7C();
    register u8 *q asm("a0");
    u16 y;
    register u16 x asm("a2");

    q = func_80020CE4(arg0, &func_800DDE7C, 5);
    x = *(u16 *)(arg0 + 0x64);
    *(u16 *)(q + 0x64) = x;
    y = *(u16 *)(arg0 + 0x66);
    *(s32 *)(q + 0x38) = (*(s32 *)(q + 0x38) | 0x40) & ~0x30 | 0x10;
    q[0x5A] = arg2;
    q[0x59] = arg2;
    q[0x58] = arg2;
    *(s16 *)(q + 0x7A) = arg2;
    *(s32 *)(q + 0x84) = arg1;
    *(u16 *)(q + 0x66) = y;
    return 0;
}
