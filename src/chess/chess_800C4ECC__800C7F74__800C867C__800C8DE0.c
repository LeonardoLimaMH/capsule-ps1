#include "common.h"

char func_800C8DE0(s32 arg0, u8 *p, s32 idx)
{
    extern u32 D_8008ED68[][4];
    extern s32 D_80069C4C[];
    extern char func_800201D8(s32);
    u8 c;
    s32 i;
    u32 flags;
    u8 n;

    c = func_800201D8(idx);
    flags = D_8008ED68[idx][0x22];
    if (flags & 0x20) {
        p[0x72D] = 0;
    } else if (flags & 0x40) {
        p[0x72D] = 0;
    }

    if (c == 0) {
        if (*D_80069C4C == 5)
            return 0;
        i = 1;
        if ((n = p[0x72D]) == 0)
            return 0;
        c = p[0x722];
        if (i < (s32)n) {
            do {
                (p + i)[0x721] = (p + i)[0x722];
                i++;
            } while (i < p[0x72D]);
        }
        p[0x72D]--;
    }

    if (*D_80069C4C != 5) {
        return c;
    }

    n = p[0x72D];
    if (n < 10) {
        p[0x72D] = n + 1;
        (p + n)[0x722] = c;
    }
    return 0;
}

void func_800C8EF0(u8 *arg0, s32 player, u8 *arg2)
{
    extern u32 D_8008ED68[][4];
    extern s32 D_80069C4C[];
    extern u8 D_801010B0[];
    extern char func_800201D8(s32);
    extern void func_80034AB0(s32);
    register u8 *p asm("s2") = arg0 + 0x5D0;
    u32 map = *(u32 *)(D_801010B0 + p[9] * 0x34);
    register u8 *row asm("s1") = arg2;
    register u8 pending asm("a1") = func_800201D8(player);
    u8 *column = row + 1;
    u8 input;
    u32 flags;
    s32 i;
    u8 n;
    s32 bit;
    s32 direction;

    flags = D_8008ED68[player][0x22];
    if (flags & 0x20) {
        p[0x72D] = 0;
    } else if (flags & 0x40) {
        p[0x72D] = 0;
    }

    if (pending == 0) {
        input = 0;
        if (*D_80069C4C == 5)
            goto move;
        i = 1;
        if ((n = p[0x72D]) == 0)
            goto move;
        pending = p[0x722];
        if (i < (s32)n) {
            do {
                (p + i)[0x721] = (p + i)[0x722];
                i++;
            } while (i < p[0x72D]);
        }
        p[0x72D]--;
    }

    input = pending;
    if (*D_80069C4C == 5) {
        n = p[0x72D];
        if (n < 10) {
            p[0x72D] = n + 1;
            (p + n)[0x722] = pending;
        }
        input = 0;
    }

move:
    bit = 0;
    do {
        if (!((input >> bit) & 1))
            goto next;
        direction = (bit + ((p + player)[0x605] & 0xFE)) & 7;
        if (direction == 0) {
            register s32 x asm("v1");
            s32 y;

            ++*column;
            y = *column;
            x = *row;
            if ((*(s32 *)(y * 4 + (x * 0x34 + map)) & 0x3F) >= 2) {
                register s32 limit asm("v0") = 13;

                if (y != limit)
                    goto sound;
            }
            *column = y - 1;
        } else if (direction == 4) {
            register s32 x asm("v1");
            s32 y;

            --*column;
            y = *column;
            x = *row;
            if ((*(s32 *)(y * 4 + (x * 0x34 + map)) & 0x3F) >= 2) {
                register s32 limit asm("v0") = 0xFF;

                if (y != limit)
                    goto sound;
            }
            *column = y + 1;
        } else if (direction == 2) {
            s32 x;
            register s32 y asm("v1");

            --*row;
            y = *column;
            x = *row;
            if ((*(s32 *)(y * 4 + (x * 0x34 + map)) & 0x3F) >= 2) {
                register s32 limit asm("v0") = 0xFF;

                if (x != limit)
                    goto sound;
            }
            *row = x + 1;
        } else if (direction == 6) {
            s32 x;
            register s32 y asm("v1");

            ++*row;
            y = *column;
            x = *row;
            if ((*(s32 *)(y * 4 + (x * 0x34 + map)) & 0x3F) >= 2) {
                register s32 limit asm("v0") = 13;

                if (x != limit)
                    goto sound;
            }
            *row = x - 1;
        }
        goto next;

sound:
        func_80034AB0(0x84);
next:
        bit += 2;
    } while (bit < 8);
}

extern u8 *func_800A8E84(s32);

extern s32 func_800A8E34(s32, s32, s32);

s32 func_800C9254(s32 arg0)
{
    s32 i;
    s32 j;
    s32 off;
    s32 off2;
    u8 *p;

    if (((*(u32 *)(func_800A8E84(arg0) + 0x10) >> 7) & 0xF) == 1) {
        return 1;
    }

    for (i = 0, off2 = 0; i < 2; i++, off2 += 0x2E8) {
        j = 0;
        for (off = off2; j < 6; j++, off += 0x7C) {
            if (func_800A8E34(arg0, i, j) == 0) {
                register s32 terrain asm("v0") = 2;

                p = (u8 *)(arg0 + off);
                if (*(u8 *)(arg0 + p[0x2D] * 13 + p[0x2E] + 0x630) == terrain) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
