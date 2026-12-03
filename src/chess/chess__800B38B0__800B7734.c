#include "common.h"
#include "ghidra.h"


s32 func_800B7734(s32 arg0, s32 arg1, u8 *arg2, u8 *arg3) {
    register s32 d asm("v0");
    register s32 e asm("v1");

    d = arg2[0x15];
    e = arg3[0x15];
    d -= e;
    if (d < 0) {
        d = -d;
    }
    if (d < 2) {
        d = arg2[0x16];
        d -= arg3[0x16];
        if (d < 0) {
            d = -d;
        }
        if (d < 2) {
            return 1;
        }
    }
    return 0;
}
