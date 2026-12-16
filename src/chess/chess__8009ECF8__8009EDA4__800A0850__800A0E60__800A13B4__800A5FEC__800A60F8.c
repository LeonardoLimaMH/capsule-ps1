#include "common.h"
void func_800A60F8(void *arg0) {
    extern u8 D_80085428[];
    extern u8 D_8008ED68[];
    extern u16 D_8008EE4C[];
    extern s32 func_800CAECC(u8 *, s32, s32);
    extern s32 func_800C5BCC(void *);
    extern s32 func_800A8E34(u8 *, s32, s32);
    extern s32 func_800A8D08(s32, s32, s32);
    extern void func_800C9648(u8 *, void *, s32, s32, s32, s32);
    extern void func_800A7DCC(u8 *, u8 *, s32, s32);
    extern void func_800A74D8(s32, M2C_UNK, s32, s32);
    extern void func_800A77E8(s32, M2C_UNK, s32, s32);
    extern void func_800A7A60(u8 *, void *, s32, s32);

    register void *obj asm("s0") = arg0;
    u8 *state = D_80085428;
    s32 side = M2C_FIELD(obj, s32 *, 0x7C);
    s32 slot = M2C_FIELD(obj, s32 *, 0x80);
    s32 phase;
    s32 mode;
    s32 status;
    s16 scale;
    u32 time;
    register u32 flags asm("v0");
    register u32 offset asm("a0");
    u32 nextTime;
    u8 *board;
    u8 *speed;

    if (!func_800CAECC(state, side, slot)) {
        goto hide;
    }

    phase = M2C_FIELD(obj, u16 *, 0x7A);
    switch (phase) {
    case 0:
        if (state[1] != 0) {
            flags = M2C_FIELD(obj, u32 *, 0x38);
            M2C_FIELD(obj, u16 *, 0x7A) = 3;
            goto hideWithFlags;
        }
        offset = (u32)slot << 5;
        offset = (offset - slot) << 2;
        offset += side * 0x2E8;
        offset = (u32)state + offset;
        if (((u8 *)offset)[0x5FF] == 0) {
            goto hide;
        }
        mode = *D_8008EE4C;
        if ((mode == 5 || mode == 2 || mode == 3) &&
            side == state[0xBCA] && state[0xBEA] < 5U) {
            register s32 dividend asm("v1");
            register s32 newScale asm("v0");


            M2C_FIELD(obj, u32 *, 0x38) &= ~1;
            func_800A7310(state, obj, side, slot);
            func_800C9648(state, obj, side, slot, 1, 5);
            dividend = M2C_FIELD(obj, s16 *, 0x50) * 2;
            newScale = dividend / 5;
            offset = (u32)slot << 5;
            offset = (offset - slot) << 2;
            do {
                dividend = side * 3;
            } while (0);
            M2C_FIELD(obj, s16 *, 0x52) = newScale;
            M2C_FIELD(obj, s16 *, 0x50) = newScale;
            newScale = (u32)dividend * 0xF8;
            offset += newScale;
            offset = (u32)state + offset;
            M2C_FIELD(obj, s32 *, 0x8C) = func_800C942C(state, ((u8 *)offset)[0x60D]);
        } else {
            M2C_FIELD(obj, u32 *, 0x38) |= 1;
        }
        if (*D_8008EE4C != 14) {
            return;
        }
        M2C_FIELD(obj, u32 *, 0x38) |= 1;
        M2C_FIELD(obj, u16 *, 0x7A)++;
        /* Prossegue para a fase seguinte. */
    case 1:
        offset = (u32)slot << 5;
        offset = (offset - slot) << 2;
        offset += side * 0x2E8;
        offset = (u32)state + offset;
        M2C_FIELD(obj, s32 *, 0x8C) = func_800C942C(state, ((u8 *)offset)[0x60D]);
        M2C_FIELD(obj, u32 *, 0x3C) = 4;
        M2C_FIELD(obj, u16 *, 0x7A)++;
        /* Prossegue para a fase seguinte. */
    case 2:
        func_800A7310(state, obj, side, slot);
        func_800C9648(state, obj, side, slot, 1, 5);
        time = M2C_FIELD(obj, u32 *, 0x3C);
        if (time >= 28U) {
            M2C_FIELD(obj, u16 *, 0x7A)++;
        } else {
            scale = (M2C_FIELD(obj, s16 *, 0x50) * time) / 28;
            M2C_FIELD(obj, s16 *, 0x52) = scale;
            M2C_FIELD(obj, s16 *, 0x50) = scale;
        }
        speed = D_8008ED68;
        time = M2C_FIELD(obj, u32 *, 0x3C);
        if (speed[0x103] >= 2U) {
            nextTime = time + speed[0x103];
        } else {
            nextTime = time + 1;
        }
        M2C_FIELD(obj, u32 *, 0x3C) = nextTime;
        goto updateFlags;
    case 3:
        board = state + 0x5D0;
        status = func_800A8E34(board, side, slot);
        if (status == 2) {
            M2C_FIELD(obj, u32 *, 0x3C) = 0;
            M2C_FIELD(obj, u16 *, 0x7A)++;
            return;
        }
        if (status != 0) {
            M2C_FIELD(obj, u16 *, 0x7A) = 5;
            return;
        }
        if (func_800A8D08((s32)board, side, slot) != 0) {
            goto hide;
        }
        func_800A7310(state, obj, side, slot);
        func_800C9648(state, obj, side, slot, 1, 5);
        func_800A7DCC(state, obj, side, slot);
        func_800A74D8((s32)state, (M2C_UNK)obj, side, slot);
        func_800A77E8((s32)state, (M2C_UNK)obj, side, slot);
        func_800A7A60(state, obj, side, slot);
        goto updateFlags;
    case 4:
        if (func_800C5BCC(obj) == 0) {
            return;
        }
        flags = M2C_FIELD(obj, u32 *, 0x38);
        M2C_FIELD(obj, u16 *, 0x7A) = 5;
        goto hideWithFlags;
    case 5:
        if (func_800A8E34(state + 0x5D0, side, slot) == 0) {
            M2C_FIELD(obj, u16 *, 0x7A) = 3;
        }
        goto hide;
    }

updateFlags:
    if (state[0xBEA] < 5U) {
        flags = M2C_FIELD(obj, u32 *, 0x38);
        flags &= ~1;
        goto setFlags;
    }
hide:
    flags = M2C_FIELD(obj, u32 *, 0x38);
hideWithFlags:
    flags |= 1;
setFlags:
    M2C_FIELD(obj, u32 *, 0x38) = flags;
}
