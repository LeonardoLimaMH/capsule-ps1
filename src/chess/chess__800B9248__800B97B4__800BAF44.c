#include "common.h"
s32 func_800BAF44(u8 *p, u8 *base, u8 *x, u8 *y, s32 o) {
    extern u16 D_8008EE54[];
    extern struct { u8 pad[0x103]; u8 speed; } D_8008ED68[];
    extern s32 D_8008EE74[];
    extern void func_80012668(void);
    extern s32 func_800A46B8(u8 *, u32, u32, s16 *);
    extern s32 func_800A88C4();
    extern s32 func_800A88E8(u8, s32);
    extern void func_800B91F0(u8 *, u8 *);
    extern s32 func_800CD950(s16 *, u8 *);
    extern s32 rsin(s32);
    s16 pos[4];
    s16 from[4];
    s16 to[4];
    u8 obj[0x90];
    register u8 *info asm("s4") = *(u8 **)(y + 0x74);
    u8 *model = *(u8 **)(x + 0x78);
    s32 result = 0;
    register s32 duration asm("a0");
    register s32 n asm("v1");
    register s16 *v asm("s0");
    s32 dx;
    s32 dz;
    s32 height;
    s32 offset;
    s32 value;
    register s32 adjustment asm("v0");
    s32 count;
    u16 timer;
    s32 left;
    u16 ticks;

    switch (*D_8008EE54) {
    case 0:
        if (x[0x22] == x[0x17]) {
            func_80012668();
        }
        break;
    case 1:
    case 5:
        x[0x24] = 0x45;
        *(u32 *)(x + 0x18) |= 0x10000;
        func_80012668();
        break;
    case 2:
    case 6:
        *(s32 *)(model + 0x84) = 1;
        *(s32 *)(model + 0x88) = 1;
        base[0x709] = 20;
        func_80012668();
    case 3:
    case 7:
        func_800A46B8(p, y[0x15], y[0x16], from);
        func_800A46B8(p, x[0x15], x[0x16], to);
        count = base[0x709];
        if (D_8008ED68[0].speed >= 2) {
            left = count - D_8008ED68[0].speed;
        } else {
            left = count - 1;
        }
        base[0x709] = left;
        n = base[0x709];
        duration = 20;
        dx = ((from[0] - to[0]) * n) / duration;
        dz = ((from[2] - to[2]) * n) / duration;
        pos[0] = from[0] - dx;
        v = pos;
        v[2] = from[2] - dz;
        value = rsin(((duration - n) * 0x400) / duration) * 150;
        if (value < 0) {
            value += 0xFFF;
        }
        v[1] = to[1] - (value >> 12);
        *(s16 *)(model + 0x6A) = pos[0];
        *(s16 *)(model + 0x6E) = pos[1];
        *(s16 *)(model + 0x72) = pos[2];
        if (base[0x709] == 0) {
            func_80012668();
        }
        break;
    case 4:
    case 8:
        func_800A46B8(p, y[0x15], y[0x16], from);
        *(s16 *)(model + 0x6E) += 8;
        pos[0] = *(s16 *)(model + 0x6A);
        pos[1] = *(s16 *)(model + 0x6E);
        pos[2] = *(s16 *)(model + 0x72);
        func_800CD950(pos, obj);
        height = 0x2300 / (*(s16 *)(info + 0x4E) - 5);
        value = *(u16 *)(obj + 0x4A) - *D_8008EE74 / 2;
        offset = value - height;
{
        register s32 e asm("a1") = *(u16 *)(info + 0x4E);
        if (o != 5) {
            e -= 5; e <<= 16; e >>= 16;
            adjustment = func_800A88E8(*y, e);
        } else {
            value = func_800A88C4((s16)(e - 5));
        }
}
        if ((s16)offset >= (s16)(*(u16 *)(info + 0x4A) - adjustment)) {
            if (*(s16 *)(base + 0x710) != 0) {
                *(u32 *)(y + 0x18) |= 2;
            } else {
                if (*(u32 *)(y + 0x1C) & 0x20000) {
                    func_800B91F0(base, y);
                }
            }
            if (*D_8008EE54 == 8) {
                *(u32 *)(y + 0x1C) |= 8;
            }
            *(s32 *)(model + 0x84) = 2;
            func_80012668();
        }
        break;
    case 9:
        *(u16 *)(p + 0xC) = 0;
        func_80012668();
        break;
    case 10:
        ticks = *(u16 *)(p + 0xC);
        if (D_8008ED68[0].speed >= 2) {
            timer = ticks + D_8008ED68[0].speed;
        } else {
            timer = ticks + 1;
        }
        *(u16 *)(p + 0xC) = timer;
        if (timer > 40) {
            base[0x60D] = 2;
            result = 1;
        }
        break;
    }
    return result;
}