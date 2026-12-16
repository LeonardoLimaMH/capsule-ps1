#include "ghidra.h"
#include "common.h"

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B9248__800B97B4__800BB344", func_800BB344);

s32 func_800BB670(u8 *p, u8 *base, u8 *x, u8 *y) {
    extern u16 D_8008EE54[];
    extern void func_80012668(void);
    extern void func_800B91F0(u8 *, u8 *);
    u16 phase = *D_8008EE54;
    register u8 *targetInfo asm("a3") = *(u8 **)(y + 0x74);
    register u8 *info asm("t0") = *(u8 **)(x + 0x70);
    u8 *model = *(u8 **)(x + 0x78);
    s32 result = 0;
    u32 type;

    switch (phase) {
    case 0:
        if (x[0x22] == x[0x17]) {
            func_80012668();
        }
        break;
    case 1:
        x[0x24] = 0x45;
        *(u32 *)(x + 0x18) |= 0x10000;
        func_80012668();
        break;
    case 2:
        *(s32 *)(model + 0x84) = 1;
        *(s32 *)(model + 0x88) = 3;
        *(u16 *)(model + 0x6A) = *(u16 *)(targetInfo + 0x46);
        *(u16 *)(model + 0x6E) = *(u16 *)(targetInfo + 0x4A) - 0x1E;
        type = *(u32 *)(info + 0x8C);
        if (type < 2 || type == 7) {
            *(u16 *)(model + 0x72) = *(u16 *)(targetInfo + 0x4E);
        } else {
            *(u16 *)(model + 0x72) = *(u16 *)(targetInfo + 0x4E) - 7;
        }
        *(u16 *)(model + 0x74) = *(u16 *)(targetInfo + 0x50);
        *(u16 *)(model + 0x76) = *(u16 *)(targetInfo + 0x52);
        func_80012668();
        break;
    case 3:
        if (*(s16 *)(model + 0x24) != 0 || *(s32 *)(model + 0x20) != 2) {
            break;
        }
        if (*(s16 *)(base + 0x710) != 0) {
            *(u32 *)(y + 0x18) |= 2;
        } else if (*(u32 *)(y + 0x1C) & 0x20000) {
            func_800B91F0(base, y);
        }
        if (*(u16 *)(model + 0x26) != 0) {
            *(u32 *)(y + 0x1C) |= 8;
            func_80012668();
        }
        break;
    case 4:
        if (*(s16 *)(model + 0x24) == 0 && *(s32 *)(model + 0x20) == 7 &&
            *(u16 *)(model + 0x26) == 1) {
            *(s32 *)(model + 0x84) = 2;
            result = 1;
        }
        break;
    }
    return result;
}

s32 func_800BB880(s32 unused_arg0, s32 unused_arg1, void *arg2) {
    s32 var_a0;

    var_a0 = 0;
    if (M2C_FIELD(M2C_FIELD(arg2, void **, 0x70), s16 *, 0x24) < 0) {
        var_a0 = 1;
        {
            /* Preserve the initialized copy through v0; emits no asm instruction. */
            register s32 byte_value __asm__("$2") = var_a0;
            __asm__ volatile("" : "=r"(byte_value) : "0"(byte_value));
            M2C_FIELD(arg2, s8 *, 0x17) = byte_value;
        }
        M2C_FIELD(arg2, s32 *, 0x18) = (s32) (M2C_FIELD(arg2, s32 *, 0x18) ^ 0x08000000);
    }
    return var_a0;
}
