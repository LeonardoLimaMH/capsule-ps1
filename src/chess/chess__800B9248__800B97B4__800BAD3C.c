#include "ghidra.h"
#include "common.h"

s32 func_800BAD3C(u8 *p, u8 *base, u8 *x, u8 *y) {
    extern u16 D_8008EE54[];
    extern void func_80012668(void);
    extern void func_800B91F0(u8 *, u8 *);
    u8 *info = *(u8 **)(x + 0x70);
    u8 *model = *(u8 **)(x + 0x78);
    s32 result = 0;
    u16 distance;
    s32 state;

    switch (*D_8008EE54) {
    case 0:
        if (x[0x22] == x[0x17]) {
            func_80012668();
        }
        break;
    case 1:
        *(u32 *)(x + 0x18) |= 0x10000;
        x[0x24] = info[0x8C] + 0x49;
        func_80012668();
        break;
    case 2:
        *(s32 *)(model + 0x84) = 1;
        *(s32 *)(model + 0x88) = 3;
        *(u16 *)(model + 0x6A) = *(u16 *)(info + 0x46);
        *(u16 *)(model + 0x6E) = *(u16 *)(info + 0x4A);
        if (*(s32 *)(info + 0x8C) != 4) {
            distance = *(u16 *)(info + 0x4E) - 2;
        } else {
            distance = *(u16 *)(info + 0x4E) + 2;
        }
        *(u16 *)(model + 0x72) = distance;
        *(u16 *)(model + 0x74) = *(u16 *)(info + 0x50);
        *(u16 *)(model + 0x76) = *(u16 *)(info + 0x52);
        func_80012668();
        break;
    case 3:
        if (*(s32 *)(model + 0x20) == 0) {
            if (*(s16 *)(model + 0x24) != 0) {
                break;
            }
            if (*(s16 *)(base + 0x710) != 0) {
                *(u32 *)(y + 0x18) |= 2;
            } else if (*(u32 *)(y + 0x1C) & 0x20000) {
                func_800B91F0(base, y);
            }
            if (*(u16 *)(info + 0x26) == 1) {
                *(u32 *)(y + 0x1C) |= 8;
            }
        }
        if (*(s16 *)(model + 0x24) == 0) {
            state = *(s32 *)(model + 0x20);
            if (state == 2 && *(u16 *)(model + 0x26) == 1) {
                *(s32 *)(model + 0x84) = state;
                result = 1;
            }
        }
        break;
    }
    return result;
}
