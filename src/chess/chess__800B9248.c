#include "ghidra.h"
#include "common.h"

void func_800B9248(undefined4 param_1,char *param_2)

{
  func_80034AB0(0x41);
  if (*param_2 == 'E') {
    param_2[0x17] = -0x78;
    param_2[0x23] = '\x01';
    *(undefined4 *)(*(int *)(param_2 + 0x70) + 0x88) = 0;
  }
  return;
}

void func_800B9298(s32 arg0)
{
    extern u8 D_8008ED68[];
    extern void func_800AE8AC(u8 *, s32);
    extern char func_800C8DE0(s32, u8 *, s32);
    extern s32 func_800B90FC(u8 *, s32);
    extern void func_800CA730(u8 *, s32, u32 *, s32 *);
    extern u8 *func_800A8EE8(s32, s32, s32);
    extern s32 func_800D8894(s32, s32);
    extern void func_800125D8(void);
    extern void func_800125AC(s32);
    s32 game = arg0;
    register u8 *base asm("s4") = (u8 *)(game + 0x5D0);
    s32 state = base[0x61A];
    s32 side = base[0x5FA];
    register s32 action asm("a0");

    if (state == 0 || state == 5) {
        register u8 *board asm("s3");
        register char mask asm("s7");
        s32 bit;
        s32 flags;
        register u8 *input asm("v0");

        if ((base + side)[0x10] != 0) {
            func_800AE8AC(base, side);
        }
        board = base;
        mask = func_800C8DE0(game, base, side);
        bit = 0;
        do {
            if (((u8)mask >> bit) & 1) {
                register s32 direction asm("s0") = 0;
                register s32 angle asm("s1") = 2;
                register s32 rawTarget asm("v0") = bit + ((board + side)[0x605] & 0xFE);
                register s32 target asm("s5") = rawTarget & 7;
                do {
                    register s32 rounded asm("v0");
                    register s32 correction asm("v1");
                    rounded = angle;
                    correction = direction * 2;
                    if (angle < 0) {
                        rounded = correction + 9;
                    }
                    if (target == angle - ((rounded >> 3) * 8) &&
                        board[0x7A8] != direction &&
                        func_800B90FC(board, direction) != 0) {
                        board[0x7A8] = direction;
                        func_80034AB0(0x84);
                    }
                    direction++;
                    angle += 2;
                } while (direction < 4);
            }
            bit += 2;
        } while (bit < 8);

        {
            register s32 waitMode asm("t0") = 5;
            if (base[0x61A] == waitMode) {
                return;
            }
        }
        input = D_8008ED68;
        flags = *(s32 *)(side * 0x10 + input + 0x88);
        if (flags & 0x20) {
            u8 *pair;
            s32 x;
            s32 y;
            register s32 cellType asm("s7");

            pair = base + side * 2;
            x = pair[0x601];
            y = pair[0x602];
            cellType = (x * 13 + base + y)[0x630];
            if (cellType == 2) {
                u32 nextSide;
                s32 nextSlot;
                u8 *selection;
                s32 stride;
                s32 offset;
                s32 result;
                register u8 *unit asm("v1");

                func_80034AB0(0x48);
                base[0x7A7] = 1;
                base[0x619] = 0;
                func_800CA730((u8 *)game, side, &nextSide, &nextSlot);
                selection = base + side;
                base[0x70C] = (u8)nextSlot;
                if (selection[0x10] == 0) {
                    u8 *prev = base + side * 6;
                    prev[0x5F0] = x;
                    prev[0x5F1] = y;
                }
                offset = selection[0x5FB] * 0x7C;
                stride = side * 0x2E8;
                unit = base + (offset + stride);
                unit[0x2F] = 1;
                base[0x615] = 0;
                unit = func_800A8EE8((s32)base, nextSide, nextSlot);
                if (((*(u32 *)(unit + 0x10) >> 2) & 0x1F) == 0xB) {
                    register s32 slot asm("v0") = nextSlot;
                    register s32 reserveSlot asm("t0") = 5;
                    if (slot != reserveSlot) {
                        register s32 targetOffset asm("a0") = slot * 0x7C;
                        targetOffset += nextSide * 0x2E8;
                        {
                            register s32 from asm("a1") = side << 7;
                            if ((base + targetOffset)[0x40] == 0) {
                                register s32 to asm("a0");
                                register s32 slotId asm("v0");
                                slotId = selection[0x5FB];
                                to = (u8)nextSide;
                                from |= slotId + 1;
                                to <<= 7;
                                slotId = (u8)nextSlot;
                                from &= 0xFF;
                                to |= slotId + 1;
                                result = func_800D8894(to & 0xFF, from) & 0xFF;
                                *(s16 *)(base + 0x710) = result;
                                if (result != 0) {
                                    goto selected;
                                }
                            }
                        }
                    }
                }
                func_800125D8();
                return;
            selected:
                base[0x614] = cellType;
                action = 7;
                goto submit;
            }
            func_80034AB0(0x4C);
            return;
        }
        if (flags & 0x40) {
            u8 *selection;
            register s32 stride asm("a1");
            register u8 *pair asm("a0");
            register s32 pairOffset asm("a0");
            register s32 slot asm("v1");
            register s32 offset asm("v0");
            register s32 sideTriple asm("v1");

            func_80034AB0(0x5D);
            selection = base + side;
            base[0x7A7] = 1;
            base[0x619] = 0;
            slot = selection[0x5FB];
            pairOffset = side * 2;
            offset = slot * 0x7C;
            do {
                sideTriple = pairOffset + side;
            } while (0);
            stride = sideTriple * 0xF8;
            offset = (base + (offset + stride))[0x2D];
            pair = base + pairOffset;
            pair[0x601] = offset;
            pair[0x602] = (base + (selection[0x5FB] * 0x7C + stride))[0x2E];
            {
                register u8 *current asm("v0") = base + (selection[0x5FB] * 0x7C + stride);
                register s32 mode asm("v1");
                do {
                    mode = 0x81;
                } while (0);
                current[0x2F] = mode;
            }
            action = 3;
            (base + (selection[0x5FB] * 0x7C + stride))[0x3B] = 0;
            base[0x610] = 2;
        submit:
            func_800125AC(action);
        }
    }
}
