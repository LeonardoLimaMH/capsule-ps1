#include "common.h"
void func_800A6938(void *arg0) {
    extern u8 D_80085428[], D_8008ED68[];
    extern u16 D_8008EE4C[];
    extern void func_800185F8(void *);
    extern s32 func_800A8E34(u8 *, s32, s32);
    extern s32 func_800A8D08(s32, s32, s32);
    extern s32 func_80019F30(s32, s32);
    extern void func_800C9648(u8 *, void *, s32, s32, s32, s32);
    extern void func_800A74D8(s32, M2C_UNK, s32, s32);
    extern void func_800A77E8(s32, M2C_UNK, s32, s32);
    extern void func_800A7A60(u8 *, void *, s32, s32);
    extern s32 func_800C5BCC(void *);
    extern s32 func_800A46B8(u8 *, u32, u32, s16 *);
    extern s16 func_800CD950(s16 *, void *);
    extern s32 func_800CAECC(u8 *, s32, s32);

    void *obj = arg0;
    u8 *state = D_80085428;
    s32 phase = M2C_FIELD(obj, u16 *, 0x7A);
    register s32 side asm("s2") = M2C_FIELD(obj, s32 *, 0x7C);
    register s32 piece asm("s1") = M2C_FIELD(obj, s32 *, 0x80);
    register u32 flags asm("v0");
    s16 pos[4];

    switch (phase) {
    case 0: {
        s32 mode;
        u8 *entry;

        if (state[1] != 0) {
            if (piece != 5) {
                func_800185F8(obj);
                return;
            }
            flags = M2C_FIELD(obj, u32 *, 0x38);
            M2C_FIELD(obj, u16 *, 0x7A) = 1;
            goto hideWithFlags;
        }
        entry = state + (piece * 0x7C + side * 0x2E8);
        if (entry[0x5FF] == 0) goto hide;
        mode = *D_8008EE4C;
        if (mode == 14) {
            if (piece != 5) {
                M2C_FIELD(obj, u16 *, 0x7A) = 4;
                M2C_FIELD(obj, u32 *, 0x3C) = 0;
            } else {
                M2C_FIELD(obj, u16 *, 0x7A) = 1;
            }
            goto clearHighlight;
        }
        if (mode != 5 && mode != 2 && mode != 3) goto clearHighlight;
        if (side != state[0xBCA] || piece == 5) goto clearHighlight;
        flags = M2C_FIELD(obj, u32 *, 0x38) | 0x40;
        goto setHighlight;
    clearHighlight:
        {
            register u32 mask asm("v1") = ~0x40U;
            flags = M2C_FIELD(obj, u32 *, 0x38);
            flags &= mask;
        }
    setHighlight:
        {
            register u8 *drawState asm("a0");
            register void *drawObj asm("a1");
            register s32 drawSide asm("a2");
            M2C_FIELD(obj, u32 *, 0x38) = flags;
            do {
                drawState = state;
                drawObj = obj;
                drawSide = side;
            } while (0);
            func_800C9648(drawState, drawObj, drawSide, piece, 0, (M2C_FIELD(obj, u32 *, 0x34) & 0x7F) - 1);
        }
        goto update;
    }
    case 1: {
        register u8 *board asm("a0") = state;
        s32 status;
        s32 image;
        s32 variant;
        u8 *entry;

        board += 0x5D0;
        status = func_800A8E34(board, side, piece);

        if (status == 2) {
            M2C_FIELD(obj, u32 *, 0x3C) = 0;
            M2C_FIELD(obj, u16 *, 0x7A)++;
            return;
        }
        if (status != 0) {
            M2C_FIELD(obj, u16 *, 0x7A) = 3;
            return;
        }
        {
            register u8 *sideState asm("v1") = state + side;
            variant = sideState[0xBDA];
        }
        image = variant + 0xE;
        if (variant == 0) image = 0xD;
        M2C_FIELD(obj, s32 *, 0x18) = func_80019F30(0x60012, image);
        entry = state + (piece * 0x7C + side * 0x2E8);
        entry[0x60A] = entry[0x5FF];
        if (func_800A8D08((s32)(state + 0x5D0), side, piece) != 0) goto hide;
        func_800C9648(state, obj, side, piece, 0, (M2C_FIELD(obj, u32 *, 0x34) & 0x7F) - 1);
        func_800A74D8((s32)state, (M2C_UNK)obj, side, piece);
        func_800A77E8((s32)state, (M2C_UNK)obj, side, piece);
        func_800A7A60(state, obj, side, piece);
        goto update;
    }
    case 2: {
        s32 ready = func_800C5BCC(obj);
        register s32 next asm("v1") = 3;
        if (ready == 0) return;
        flags = M2C_FIELD(obj, u32 *, 0x38);
        M2C_FIELD(obj, u16 *, 0x7A) = next;
        goto hideWithFlags;
    }
    case 3:
        if (func_800A8E34(state + 0x5D0, side, piece) == 0) {
            M2C_FIELD(obj, u16 *, 0x7A) = 1;
        }
        goto hide;
    case 4: {
        u8 *engine = D_8008ED68;
        u32 timer = M2C_FIELD(obj, u32 *, 0x3C);
        u8 *entry;
        u32 elapsed;

        if (engine[0x103] >= 2U) {
            elapsed = timer + engine[0x103];
        } else {
            elapsed = timer + 1;
        }
        M2C_FIELD(obj, u32 *, 0x3C) = elapsed;
        entry = state + (piece * 0x7C + side * 0x2E8);
        func_800A46B8(state, entry[0x5FD], entry[0x5FE], pos);
        pos[1] -= M2C_FIELD(obj, u32 *, 0x3C) * 30;
        M2C_FIELD(obj, u16 *, 0x4E) = func_800CD950(pos, obj);
        {
            register u8 *coords asm("a0") = D_8008ED68;
            M2C_FIELD(obj, u16 *, 0x46) -= M2C_FIELD(coords, s32 *, 0x108) / 2;
            M2C_FIELD(obj, u16 *, 0x4A) -= M2C_FIELD(coords, s32 *, 0x10C) / 2;
        }
        if (M2C_FIELD(obj, u32 *, 0x3C) < 10) {
            register s32 depth asm("v0") = M2C_FIELD(obj, u16 *, 0x4E);
            register s32 offset asm("v1") = M2C_FIELD(obj, u8 *, 0x34);
            depth -= 10;
            offset &= 0x7F;
            offset -= 1;
            M2C_FIELD(obj, volatile u16 *, 0x4E) = depth;
            depth -= offset;
            M2C_FIELD(obj, u16 *, 0x4E) = depth;
            if ((s16)depth < 6) {
                M2C_FIELD(obj, u16 *, 0x4E) = 6;
            }
        }
        if (M2C_FIELD(obj, u32 *, 0x3C) >= 0xA0) {
            state[0xD77] = 1;
            func_800185F8(obj);
        }
    }
    default:
    update:
        if (state[0xBEA] >= 5) goto hide;
        M2C_FIELD(obj, u32 *, 0x38) &= ~1U;
        if (func_800CAECC(state, side, piece) != 0) return;
    }
hide:
    flags = M2C_FIELD(obj, u32 *, 0x38);
hideWithFlags:
    M2C_FIELD(obj, u32 *, 0x38) = flags | 1;
}