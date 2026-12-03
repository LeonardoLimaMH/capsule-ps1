#include "common.h"

typedef struct { u32 unk0; u32 unk4; u32 unk8; u8 pad[0x30]; } D63940_t;

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0__800D4F74__800D862C", func_800D862C);

s32 func_800D888C(void) {
    return 0;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0__800D4F74__800D862C", func_800D8894);

static inline u8 roll_800D8B6C(s16 chance) {
    if (func_800202A4(100) < chance) {
        return 1;
    }
    return 0;
}
INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0__800D4F74__800D862C", func_800D8B6C);

static inline u8 roll_800D8D48(u8 arg0) {
    typedef struct { u8 pad[0x14]; u16 unk14; u8 pad2[0x58 - 0x16]; } D6B2A4_8D48;
    extern D63940_t D_80063940[];
    extern D6B2A4_8D48 D_8006B2A4[];
    extern u8 D_80085428[];
    extern s32 func_800202A4(s32);
    u8 *base = D_80085428;
    u8 *p = base + (((arg0 & 0x7F) - 1) * 0x7C + ((arg0 & 0xFF) >> 7) * 0x2E8);
    s32 chance = D_8006B2A4[(D_80063940[p[0x5E8]].unk8 >> 17) & 0x7F].unk14;
    s32 r = func_800202A4(100);
    {
        register s32 t asm("s0") = chance << 16;
        chance = t >> 16;
    }
    if (r < chance) {
        return 1;
    }
    return 0;
}
