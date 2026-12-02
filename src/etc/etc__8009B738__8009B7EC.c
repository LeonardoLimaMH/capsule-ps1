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

void func_8009B864(u8 *p) {
    extern u16 D_8008EE44[];
    extern u16 D_8008EE48[];
    extern volatile s32 D_800B3ADC[];
    extern u16 D_800AF180[];
    extern u16 D_800AF18C[];

    u32 fl = *(u32 *)(p + 0x38) & ~1;
    u16 x;
    u16 y;
    u16 e;

    *(u32 *)(p + 0x38) = fl;
    x = *(u16 *)(p + 0x80);
    y = *(u16 *)(p + 0x84);

    switch (D_8008EE44[0]) {
    case 4:
        *(s16 *)(p + 0x46) = (s16)x * 40 - 0xA0;
        {
            u16 tmp = D_800AF180[(s16)y];
            *(s16 *)(p + 0x4E) = 4;
            *(u16 *)(p + 0x4A) = tmp;
            *(u16 *)(p + 0x52) = D_800AF18C[(s16)y];
        }
        break;
    case 5:
        e = D_8008EE48[0];
        if (e == 2) {
            *(u16 *)(p + 0x4A) += 1;
        } else if (e == 3) {
            *(s16 *)(p + 0x46) = (s16)x * 40 - 0xA0;
            if ((s16)((s16)y / 3) != 0) {
                *(s16 *)(p + 0x4A) = ((s16)y - 3) * 40 + 0x78;
            } else {
                *(s16 *)(p + 0x4A) = (s16)y * 40 - 0xF0;
            }
            *(s16 *)(p + 0x4E) = 3;
            *(s16 *)(p + 0x52) = 0x1000;
        }
        break;
    case 6:
        e = D_8008EE48[0];
        if (e == 0) {
            *(u32 *)(p + 0x38) |= 8;
        } else if (e == 2) {
            *(s16 *)(p + 0x4A) = (s16)y * 40 + (s16)(((((u32)D_800B3ADC[0] & 1) ^ 1) << 2) - 0x78);
            *(u32 *)(p + 0x38) &= ~8;
        } else if (e == 3) {
            *(s16 *)(p + 0x6A) = ((s16)x / 4) ? 4 : -4;
            *(s16 *)(p + 0x6E) = 0;
        }
        break;
    case 7:
        e = D_8008EE48[0];
        if (e == 0) {
            *(s16 *)(p + 0x46) = (s16)x * 40 + (s16)(((((u32)D_800B3ADC[0] & 1) ^ 1) << 2) - 0xA0);
        } else if (e == 1) {
            *(u32 *)(p + 0x38) |= 8;
        } else if (e == 2) {
            *(u32 *)(p + 0x38) &= ~8;
            if (*(s32 *)(p + 0x80) < 4) {
                *(s16 *)(p + 0x46) = (s16)x * 40 - (((((u32)D_800B3ADC[0] & 1) ^ 1) << 2) + 0x118);
            } else {
                *(s16 *)(p + 0x46) = ((s16)x - 4) * 40 + (((((u32)D_800B3ADC[0] & 1) ^ 1) << 2) + 0x78);
            }
        }
        break;
    case 8:
    case 9:
    case 10:
        if (*(s32 *)(p + 0x80) < 4) {
            *(s16 *)(p + 0x46) = (s16)x * 40 - 0x118;
        } else {
            *(s16 *)(p + 0x46) = ((s16)x - 4) * 40 + 0x78;
        }
        *(s16 *)(p + 0x4A) = (s16)y * 40 - 0x78;
        *(s16 *)(p + 0x52) = 0x1000;
        break;
    default:
        *(u32 *)(p + 0x38) = fl | 1;
        break;
    }
}
