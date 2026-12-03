#include "common.h"

typedef struct { u32 unk0; u32 unk4; u32 unk8; u8 pad[0x30]; } D63940_t;

static inline u8 roll_800D8B6C(s16 chance) {
    if (func_800202A4(100) < chance) {
        return 1;
    }
    return 0;
}

u8 func_800D8B6C(u8 arg0, u8 arg1) {
    typedef struct {
        u8 pad0[0x14];
        u16 unk14;
        u8 pad16[0x58 - 0x16];
    } D6B2A4_t;
    typedef struct {
        u32 (*board)[13];
    } D118C18_t;
    extern D63940_t D_80063940[];
    extern D6B2A4_t D_8006B2A4[];
    extern u8 D_80085428[];
    extern D118C18_t D_80118C18;
    extern s32 func_800202A4(s32);

    u8 *base = D_80085428;
    u8 *p1 = base + (((arg0 & 0x7F) - 1) * 0x7C + ((arg0 & 0xFF) >> 7) * 0x2E8);

    if (p1[0x5E8] == 0x35) {
        s32 t1 = (D_80118C18.board[p1[0x5FD]][p1[0x5FE]] >> 19) & 7;
        u8 *p2 = base + (((arg1 & 0x7F) - 1) * 0x7C + ((arg1 & 0xFF) >> 7) * 0x2E8);
        s32 t2 = (D_80118C18.board[p2[0x5FD]][p2[0x5FE]] >> 19) & 7;
        if (t1 >= t2) {
            return 0;
        }
    }
    {
        D6B2A4_t *b = D_8006B2A4;
        D63940_t *c = D_80063940;
        u8 *base2 = D_80085428;
        u8 *p = base2 + (((arg0 & 0x7F) - 1) * 0x7C + ((arg0 & 0xFF) >> 7) * 0x2E8);
        u16 chance = b[(c[p[0x5E8]].unk8 >> 17) & 0x7F].unk14;
        return roll_800D8B6C((s16)chance);
    }
}
