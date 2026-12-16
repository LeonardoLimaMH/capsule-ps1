#include "common.h"
void func_800B678C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    s32 limit = arg1[0x11];
    s32 r0 = arg1[0x15];
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 c0 = arg1[0x16];
    s32 i = 0;
    typedef u32 BoardRow[13];
    register BoardRow *board asm("s4") = (u32 (*)[13])D_801010B0[arg0[9]].f0;

    do {
        s32 c = c0;
        register s32 r asm("s0") = r0;
        s32 height = board[r][c] >> 19;
        s32 j = 0;

        p->f26 = 0;
        height &= 7;
        if (limit != 0) {
            do {
                register u32 shifted asm("v0");
                register s32 nextHeight asm("v1");
                s32 rise;
                s32 result;

                switch (i) {
                case 1:
                    c++;
                    goto move_up;
                case 2:
                    c++;
                    break;
                case 3:
                    c++;
                case 4:
                move_down:
                    r++;
                    break;
                case 5:
                    c--;
                    goto move_down;
                case 6:
                    c--;
                    break;
                case 7:
                    c--;
                case 0:
                move_up:
                    r--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 0) == 0) {
                    break;
                }
                shifted = board[r][c] >> 19;
                nextHeight = shifted & 7;
                rise = nextHeight - height;
                height = nextHeight;
                if (rise > 0) {
                    j += rise;
                    if (j >= limit) {
                        break;
                    }
                }
                result = func_800B75C4(p, c, r, j, 1);
                j++;
                if (result != 0) {
                    return;
                }
            } while (j < limit);
        }
        i++;
    } while (i < 8);
}