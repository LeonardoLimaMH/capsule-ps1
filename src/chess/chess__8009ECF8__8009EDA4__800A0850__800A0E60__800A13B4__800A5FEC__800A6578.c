#include "ghidra.h"
#include "matching.h"
#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x1C];
    u32 b0 : 1;
    u32 rest : 31;
    s32 unk3C;
    u8 pad40[0x26];
    s16 unk66;
    u8 pad68[0x12];
    u16 unk7A;
    s32 unk7C;
    s32 unk80;
    s32 unk84;
} Obj_800A6578;

void func_800A6578(void *arg0) {
    extern u8 D_80085428[];
    extern u16 D_8008EE4C[];
    extern s32 func_800A8E34(u8 *, s32, s32);
    extern void func_800C4ECC();
    extern void func_80034AB0(s32);
    extern s32 func_800C5BCC(void *);
    extern s32 func_800A8D44(u8 *, s32, s32);
    extern s32 func_800A8DB4(u8 *, s32, s32);
    extern s32 func_800A8D7C(u8 *, s32, s32);
    extern s32 func_80019F30(s32, s32);
    extern void func_800C9648(u8 *, void *, s32, s32, s32, s32);
    extern void func_800A7A60(u8 *, void *, s32, s32);
    extern s32 func_800CAECC(u8 *, s32, s32);

    Obj_800A6578 *obj = arg0;
    s32 alternate = 0;
    u8 *state = D_80085428;
    register s32 side asm("s2") = obj->unk7C;
    register s32 piece asm("s3") = obj->unk80;
    s32 phase = obj->unk7A;
    s32 sprite = obj->unk84;
    register u8 *board asm("s0");
    u8 *query;
    register s32 image asm("a1");
    register s32 bank asm("a0");

    switch (phase) {
    case 0: {
        register u32 pieceOffset asm("a0") = (u32)piece << 5;
        s32 mode;

        if (state[1] != 0) {
            obj->unk7A = 1;
            obj->b0 = 1;
            return;
        }
        pieceOffset = (pieceOffset - piece) << 2;
        pieceOffset += side * 0x2E8;
        pieceOffset += (s32)state;
        if (((u8 *)pieceOffset)[0x5FF] == 0) {
            obj->b0 = 1;
            return;
        }
        obj->b0 = 0;
        mode = *D_8008EE4C;
        if (mode == 14) {
            obj->unk7A++;
            goto setBoard;
        }
        if (mode != 5 && mode != 2 && mode != 3) {
            board = state + 0x5D0;
            goto setQuery;
        }
        board = state + 0x5D0;
        if (side != state[0xBCA]) {
            goto setQuery;
        }
        query = board;
        if (piece != 5 && state[0xBEA] == 0) {
            alternate = 1;
        }
        goto update;
    }
    case 1: {
        s32 status = func_800A8E34(state + 0x5D0, side, piece);
        register u8 *effectState asm("a0") = state;

        if (status == 2) {
            register void *effectObj asm("a1") = obj;
            register s32 position asm("v0") = side * 0x2E8;
            register s32 pieceBytes asm("a2");

            position += 0x5E8;
            position += (s32)effectState;
            do {
                pieceBytes = (u32)piece << 5;
            } while (0);
            pieceBytes = (u32)(pieceBytes - piece) << 2;
            func_800C4ECC(effectState, effectObj, (u8 *)(position + pieceBytes));
            obj->unk3C = 0;
            func_80034AB0(0);
            obj->unk7A++;
            return;
        }
        if (status != 0) {
            obj->unk7A = 3;
            return;
        }
        goto setBoard;
    }
    case 2: {
        s32 ready = func_800C5BCC(obj);
        if (ready != 0) {
            register s32 next asm("v1") = 3;
            obj->unk7A = next;
            obj->b0 = 1;
        }
        return;
    }
    case 3:
        if (func_800A8E34(state + 0x5D0, side, piece) == 0) {
            obj->unk7A = 1;
        }
        obj->b0 = 1;
        return;
    }

setBoard:
    board = state + 0x5D0;
setQuery:
    query = board;
update:
    if (func_800A8D44(query, side, piece) != 0) {
        obj->b0 = 1;
        return;
    }
    if (state[0xBEA] < 5) {
        bank = 0x60012;
        if (alternate == 0) {
            if (func_800A8DB4(board, side, piece) == 0) {
                if (func_800A8D7C(board, side, piece) == 0) {
                    bank = 0x60012;
                    image = sprite + 5;
                    goto loadImage;
                }
                bank = 0x60012;
                image = sprite + 8;
                goto loadImage;
            }
            if (func_800A8D7C(board, side, piece) == 0) {
                bank = 0x60012;
                image = 0xB;
                goto loadImage;
            }
            bank = 0x60012;
            image = 2;
            goto loadImage;
        }
        image = 4;
loadImage:
        obj->unk18 = func_80019F30(bank, image);
        obj->unk66 = (state + side)[0x5E2];
    } else {
        obj->unk18 = func_80019F30(0x60012, 1);
        if (piece != 5) {
            obj->unk66 = (state + side)[0x5E2];
        } else {
            obj->unk66 = 8;
        }
    }
    func_800C9648(state, obj, side, piece, 0, 0);
    func_800A7A60(state, obj, side, piece);
    if (func_800CAECC(state, side, piece) == 0) {
        obj->b0 = 1;
    } else {
        obj->b0 = 0;
    }
}
