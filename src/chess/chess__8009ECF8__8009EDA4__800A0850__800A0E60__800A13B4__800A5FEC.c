#include "ghidra.h"
#include "matching.h"
#include "common.h"

void func_800A5FEC(void) {
    extern void func_800161C4();
    extern void func_800A70EC(void *);
    extern void func_800A71DC(void *);
    u8 *p;
    void (*callback)(void *);
    u32 i;
    s32 image;

    image = 0;
    i = 2;
    do {
        if (i != 5) {
            callback = func_800A71DC;
        } else {
            callback = func_800A70EC;
        }
        p = (u8 *)func_80015B3C(callback, func_800161C4, 4);
        func_80015EF8(p);
        *(s16 *)(p + 0x4a) = -80;
        *(s16 *)(p + 0x46) = 0;
        *(s16 *)(p + 0x4e) = 4;
        *(u32 *)(p + 0x34) = (*(u32 *)(p + 0x34) & ~0x7f) | (i & 0x7f);
        if (i == 3) {
            image = 0x37;
        } else if (i == 4) {
            image = 0x38;
        } else if (i == 5) {
            *(u32 *)(p + 0x38) = (*(u32 *)(p + 0x38) | 0x40) & ~0x30;
        }
        *(s32 *)(p + 0x18) = func_80019F30(0x60012, image);
        i++;
    } while ((s32)i < 6);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__8009ECF8__8009EDA4__800A0850__800A0E60__800A13B4__800A5FEC", func_800A60F8);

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

INCLUDE_ASM("asm/chess/nonmatchings/chess__8009ECF8__8009EDA4__800A0850__800A0E60__800A13B4__800A5FEC", func_800A6938);

void func_800A6DA8(void *arg0) {
    extern u8 D_80085428[];
    extern s32 func_800CAE6C(void *);
    extern void func_800CA730(u8 *, u8, s32 *, s32 *);
    extern s32 func_800A8E34(u8 *, s32, s32);
    extern void func_800AAAA0(u8 *, s32, s32, s32);
    extern void func_800A9A78(u8 *, s32, s32, s32, s32);
    extern void func_800A9C9C(u8 *, s32, s32, s32, s32);
    u8 *state = D_80085428;
    u8 *board = state + 0x5D0;
    s32 side = M2C_FIELD(arg0, s32 *, 0x7C);
    s32 selectedSide;
    s32 selectedPiece;
    s32 kind;
    s32 image;

    if (func_800CAE6C(board) >= 3 || *(s32 *)(state + 0x14) != 0 ||
        (u32)(state[0x5CB] - 1) < 2) {
        goto hide;
    }

    switch (board[0x610]) {
        case 1:
        case 2:
            func_800CA730(state, board[0x5FA], &selectedSide, &selectedPiece);
            if (selectedPiece == -1 || side != selectedSide) {
                goto hide;
            }
            if (func_800A8E34(board, side, selectedPiece) == 0) {
                goto show;
            }
            M2C_FIELD(arg0, u32 *, 0x38) |= 1;
            return;

        case 3:
        case 4:
            if (side == board[0x5FA]) {
                selectedSide = side;
                selectedPiece = (board + side)[0x5FB];
            } else {
                if (board[0x610] != 3) {
                    goto hide;
                }
                func_800CA730(state, board[0x5FA], &selectedSide, &selectedPiece);
                if (selectedPiece == -1 || side != selectedSide) {
                    goto hide;
                }
            }
            if (func_800A8E34(board, selectedSide, selectedPiece) != 0) {
                goto hide;
            }
            break;

        case 5:
            if (side == board[0x5FA]) {
                goto select;
            }
        case 0:
hide:
            M2C_FIELD(arg0, u32 *, 0x38) |= 1;
            return;

select:
            selectedSide = side;
            selectedPiece = (board + side)[0x6DB];
    }

show:
    M2C_FIELD(arg0, u32 *, 0x38) &= ~1;
    if (selectedPiece != 5) {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x98;
        M2C_FIELD(arg0, s16 *, 0x4A) = 0x2C;
        if (side != 0) {
            M2C_FIELD(arg0, s16 *, 0x46) += 0xB4;
        }
        if (board[0x610] == 1) {
            M2C_FIELD(arg0, s16 *, 0x4A) += 0x18;
        }
    } else {
        M2C_FIELD(arg0, s16 *, 0x46) = -0x98;
        M2C_FIELD(arg0, s16 *, 0x4A) = 0x2A;
        if (side != 0) {
            M2C_FIELD(arg0, s16 *, 0x46) += 0xCC;
        }
    }

    kind = M2C_FIELD(arg0, u32 *, 0x34) & 0x7F;
    if (kind != 0) {
        if (kind != 1) {
            return;
        }
        {
            register u8 *base asm("a0") = state;

            if (selectedPiece == 5) {
                s32 x = M2C_FIELD(arg0, s16 *, 0x46);
                s32 y = M2C_FIELD(arg0, s16 *, 0x4A);

                do {
                    image = 0x1C;
                } while (0);
                func_800AAAA0(base, selectedSide, x, y);
            } else {
                image = 0x17;
                if (board[0x610] == kind) {
                    image = 0x24;
                    func_800A9A78(state, selectedSide, selectedPiece,
                                  M2C_FIELD(arg0, s16 *, 0x46), M2C_FIELD(arg0, s16 *, 0x4A));
                } else {
                    s32 x;
                    s32 y;

                    do {
                        x = M2C_FIELD(arg0, s16 *, 0x46);
                    } while (0);
                    y = M2C_FIELD(arg0, s16 *, 0x4A);
                    func_800A9C9C(state, selectedSide, selectedPiece, x, y);
                }
            }
        }
    } else {
        if (selectedPiece == 5) {
            image = 0x1F;
            if ((board + selectedSide)[0x10] == 0) {
                image = selectedSide + 0x1D;
            }
        } else {
            image = 0x1A;
            if ((board + selectedSide)[0x10] == 0) {
                image = selectedSide + 0x18;
            }
        }
    }
    M2C_FIELD(arg0, s32 *, 0x18) = func_80019F30(0x60012, image);
}

void func_800A70EC(void *arg0) {
    extern u8 D_80085428[];
    M2C_UNK var_a1;
    s32 temp_s2;

    temp_s2 = M2C_GFIELD(D_80085428, u8, 0xBF4) - 5;
    if (func_800CAE6C(D_80085428 + 0x5D0) < 3) {
        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) | 1);
        return;
    }
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) & ~1);
    var_a1 = 0x32;
    if (M2C_GFIELD(D_80085428, s8, 0xBF8) != 5) {
        var_a1 = 0x33;
    }
    M2C_FIELD(arg0, s32 *, 0x18) = func_80019F30(0x60012, var_a1);
    func_8001F35C(-0x75, 0x2D, 0, 1, 0, M2C_GFIELD(D_80085428, s8, 0xBF8) + 1, 1, 3);
    func_800AA15C(D_80085428, temp_s2, M2C_GFIELD(D_80085428, s8, 0xBF8), -0x50, -0x42);
}

void func_800A71DC(void *arg0) {
    extern u8 D_80085428[];
    extern u32 D_8008ED84[];
    s32 var_a3;
    s32 temp_a0;
    s32 temp_s3;
    s32 var_a1;
    u8 temp_s2;
    u8 *temp_s4;
    u8 *p = D_80085428;

    temp_s4 = p + 0x5D0;
    temp_s2 = p[0xBF4];
    temp_s3 = temp_s2 - 5;
    if (func_800CAE6C(temp_s4) >= 3) {
        M2C_FIELD(arg0, s16 *, 0x4A) = -0x50;
        M2C_FIELD(arg0, s16 *, 0x46) = 0;
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x34) & 0x7F;
        M2C_FIELD(arg0, s32 *, 0x38) &= ~1;
        if (temp_a0 < 5) {
            if (temp_a0 < 3) {
                if (temp_a0 == 2) {
                    var_a1 = 0x36;
                    if (p[temp_s3 + 0x5E0] == 0) {
                        var_a1 = temp_s2 + 0x2F;
                    }
                    M2C_FIELD(arg0, s32 *, 0x18) = func_80019F30(0x60012, var_a1);
                }
            } else {
                var_a3 = 2;
                if (temp_a0 == 3) {
                    var_a3 = 1;
                }
                if ((p[0xBFA] != 0) ||
                    (func_8009DA94(temp_s4, temp_s3, p[0xBF8], var_a3) == (s8) p[0xBF8]) ||
                    !((*D_8008ED84 >> 4) & 1)) {
                    goto block_12;
                }
            }
        }
    } else {
block_12:
        M2C_FIELD(arg0, s32 *, 0x38) |= 1;
    }
}

typedef struct {
    u8 pad0[0x17];
    u8 unk17;
    u8 pad18[0xA];
    u8 unk22;
    u8 unk23;
    u8 pad24;
    u8 unk25;
    u8 pad26[2];
    u8 unk28;
    u8 pad29[0x7C - 0x29];
} Unit_800A7310;
typedef struct {
    u8 pad0[0x5E8];
    Unit_800A7310 units[2][6];
} Board_800A7310;
typedef struct {
    u8 pad0[0x14];
    u8 unk14[4];
    s32 unk18;
    s32 unk1C;
    u8 pad20[0x68];
    s32 unk88;
    s32 unk8C;
} Obj_800A7310;
s32 func_800A7310(Board_800A7310 *arg0, Obj_800A7310 *arg1, s32 arg2, s32 arg3) {
    extern s32 func_800A8994(Board_800A7310 *, s32, s32);
    extern s32 func_800C942C(Board_800A7310 *, u8);
    extern s32 func_800C9A34(Board_800A7310 *, Unit_800A7310 *, s32);
    extern void func_800A82A0(Obj_800A7310 *, s32 *, s32 *, Unit_800A7310 *);
    extern s32 func_800A7B30(Board_800A7310 *, Unit_800A7310 *, s32, s32);
    extern s32 func_80019F30(s32, s32);
    extern void func_80015CD0(void *, s32, u8);
    extern s32 func_800A7BB4(s32, s32, Unit_800A7310 *);
    extern s32 func_800A81D8(Board_800A7310 *, Obj_800A7310 *, s32, s32);

    s32 sp10;
    s32 sp14;
    Unit_800A7310 *unit;
    s32 s4;
    s32 s1;

    unit = &arg0->units[arg2][arg3];
    s4 = func_800A8994(arg0, arg2, arg3);
    sp14 = func_800C942C(arg0, unit->unk25);
    sp14 = func_800C9A34(arg0, unit, sp14);
    if (sp14 != arg1->unk8C) {
        func_800A82A0(arg1, &sp10, &sp14, unit);
    } else {
        sp10 = unit->unk17;
    }
    unit->unk22 = sp10;
    if (unit->unk28 == 0 && (sp10 & 0x80)) {
        s1 = func_800A7B30(arg0, unit, sp14, sp10);
        if (arg1->unk88 <= 0 || arg1->unk8C != sp14 || arg1->unk88 - 1 != s1) {
            func_80015CD0(arg1->unk14, func_80019F30(s4 | 0x70000, s1), unit->unk23);
            arg1->unk88 = s1 + 1;
        }
    } else {
        arg1->unk88 = 0;
        arg1->unk18 = func_80019F30(s4 | 0x60000, func_800A7BB4(sp14, sp10, unit));
        arg1->unk1C = 0;
    }
    arg1->unk8C = sp14;
    return func_800A81D8(arg0, arg1, arg2, arg3);
}
