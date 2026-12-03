#include "common.h"

typedef struct {
    u8 _p0[0x10];
    u16 unk10;
    u8 _p12[0x72];
    u16 unk84;
    u8 _p86[0x4];
    u16 unk8A;
    u8 _p8C[0x11C];
} S_80091618;

extern s32 func_800B8700(u16, s32, s32);

void func_8009B088(void) {
    extern u16 D_8006AF80[];
    extern u8 D_8008ED68[];
    extern S_80091618 D_80091618[];
    extern u32 *D_800EFF4C[];
    s32 i = 0;
    u16 current = *D_8006AF80;
    s32 found;
    u8 *base;

    for (; i < 6; i++) {
        found = D_80091618[i].unk10;
        if (found == 0xFFFF || i == current) {
            found = 0;
        } else {
            found = D_80091618[i].unk8A;
            if (found != 0xFFFF) {
                found = 0;
            } else {
                found = D_80091618[i].unk84 < 3U;
            }
        }
        if (found) {
            break;
        }
    }

    base = D_8008ED68;
    *(s32 *)(base + 0x99C) = i;
    *(s32 *)(base + 0x9A0) = 0;
    *(s32 *)(base + 0x9A4) = 0x54;
    *(s32 *)(base + 0x9A8) = 0;
    *(s32 *)(base + 0x9AC) = 0;

    func_800B8700(0x18, *D_8006AF80, 1);

    *(u32 *)((u8 *)*D_800EFF4C + 0x38) |= 1;
}
