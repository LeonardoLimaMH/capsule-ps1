#include "common.h"

s32 func_800BB8BC(s32 arg0, u8 *arg1, s32 *arg2) {
    register s32 val asm("v0");
    register s32 v1 asm("v1");
    u8 *a3;
    
    a3 = arg1;
    v1 = 0;
    val = *(s16 *)(arg2[0x70/4] + 0x24);
    if (val < 0) {
        val = 1;
        *(u8 *)((u8 *)arg2 + 0x17) = 1;
        val = 1;
        func_800A87C8(arg0, 1 - a3[0x5fa], a3[0x70c], 0);
        a3 = (u8 *)v1;
        v1 = 1;
    }
    val = v1;
    return val;
}
