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

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800C7F74__800C867C__800C8DE0", func_800C8EF0);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800C7F74__800C867C__800C8DE0", func_800C9254);
