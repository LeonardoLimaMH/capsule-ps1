#include "ghidra.h"
#include "common.h"

void func_800B5BE0(void *arg0) {
    extern u8 D_80085428[];
    M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) & ~1);
    if (M2C_GFIELD(D_80085428, u8, 0xD77) == 0xFF) {
        func_800185F8();
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x34) & 0x7F) {
        func_800B4400(D_80085428);
    }
}

void func_800B5C4C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, s32, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 i;
    u32 s7 = arg1[0x15];
    u32 s6 = arg1[0x16];
    s32 q = D_801010B0[arg0[9]].f0;
    s32 x;
    s32 y;

    for (i = 0; i < 8; i++) {
        y = s7;
        x = s6;
        p->f26 = 0;
        switch (i) {
        case 1:
            x++;
            goto case_0;
        case 2:
            x++;
            break;
        case 3:
            x++;
        case 4:
        case_4:
            y++;
            break;
        case 5:
            x--;
            goto case_4;
        case 6:
            x--;
            break;
        case 7:
            x--;
        case 0:
        case_0:
            y--;
            break;
        }

        if (func_800B74BC(p, q, x, y, arg2 & 0xFF, 1) != 0) {
            if (func_800B75C4(p, x, y, p->f27, 0) != 0) {
                break;
            }
        }
    }
}

void func_800B5DA0(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 limit = arg1[0x11];
    u32 (*board)[13];
    s32 r0 = arg1[0x15];
    s32 c0 = arg1[0x16];
    s32 i = 0;

    board = (u32 (*)[13])D_801010B0[arg0[9]].f0;

    do {
        s32 r = r0;
        s32 c = c0;
        s32 height = board[r][c] >> 19;
        s32 j = 0;
        u32 (*row)[13];

        p->f26 = 0;
        height &= 7;
        if (limit != 0) {
            row = &board[r];
            do {
                register u32 shifted asm("v0");
                register s32 nextHeight asm("v1");
                s32 rise;

                switch (i) {
                case 0:
                    row--;
                    r--;
                    break;
                case 1:
                    c++;
                    break;
                case 2:
                    row++;
                    r++;
                    break;
                case 3:
                    c--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 1) == 0) {
                    break;
                }
                shifted = (*row)[c] >> 19;
                nextHeight = shifted & 7;
                rise = nextHeight - height;
                height = nextHeight;
                if (rise > 0) {
                    j += rise;
                    if (j >= limit) {
                        break;
                    }
                }
                if (func_800B75C4(p, c, r, j, 1) != 0) {
                    return;
                }
                j++;
            } while (j < limit);
        }
        i++;
    } while (i < 4);
}

void func_800B5F8C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern u8 func_800B7630(u8 *, u32, u32, s32);
    extern s32 func_800B74BC(void *, void *, s32, s32, u32, s32);
    extern s32 func_800B75C4(void *, s32, s32, s32, s32);
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    register struct S *p asm("s3") = (struct S *)(arg0 + 0x6E0);
    s32 r0 = arg1[0x15];
    s32 c0 = arg1[0x16];
    register s32 limit asm("s7") = arg1[0x11];
    u32 (*board)[13] = (u32 (*)[13])D_801010B0[arg0[9]].f0;
    register s32 i asm("s4");

    if (func_800B7630(arg0, arg2, r0, c0) != 0) {
        return;
    }

    i = 0;
    do {
        s32 r = r0;
        register s32 c asm("s1") = c0;
        register s32 j asm("s5") = 0;

        p->f26 = 0;
        if (limit != 0) {
            do {
                switch (i) {
                case 0:
                    c++;
                    goto move_up;
                case 1:
                    c++;
                    goto move_down;
                case 2:
                    c--;
                move_down:
                    r++;
                    break;
                case 3:
                    c--;
                move_up:
                    r--;
                    break;
                }
                if (func_800B74BC(p, board, c, r, (u8)arg2, 1) == 0) {
                    break;
                }
                if (((board[r][c] >> 6) & 0x1FFF) != 2) {
                    s32 result = func_800B75C4(p, c, r, j, 1);
                    j++;
                    if (result != 0) {
                        return;
                    }
                    continue;
                }
                if (p->f2 == r && p->f3 == c) {
                    break;
                }
                p->e[p->f26].a = r;
                p->e[p->f26].b = c;
                do {
                    p->f26++;
                } while (0);
                j++;
            } while (j < limit);
        }
        i++;
    } while (i < 4);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0", func_800B61C4);

void func_800B63CC(u8 *arg0, u8 *arg1, s32 arg2) {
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

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0", func_800B65CC);
