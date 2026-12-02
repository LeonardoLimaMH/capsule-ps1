#include "common.h"

void func_8009B7EC(u8 *arg0) {
    extern u16 D_8008ED68[];
    extern s32 D_800B3AEC[];
    u8 *d = (u8 *)D_8008ED68;

    if (*(u16 *)(d + 0xDC) == 9 && *(u16 *)(d + 0xE0) != 0) {
        s32 mask = ~1;
        s32 flags = *(s32 *)(arg0 + 0x38);
        s32 item = *(s32 *)(arg0 + 0x84);
        s32 expected = *D_800B3AEC;
        *(s32 *)(arg0 + 0x38) = flags & mask;
        if (item == expected) {
            arg0[0x5A] = 0x80;
            arg0[0x59] = 0x80;
            arg0[0x58] = 0x80;
        } else {
            arg0[0x5A] = 0x30;
            arg0[0x59] = 0x30;
            arg0[0x58] = 0x30;
        }
    } else {
        *(s32 *)(arg0 + 0x38) |= 1;
    }
}

INCLUDE_ASM("asm/etc/nonmatchings/etc__8009B738__8009B7EC", func_8009B864);
