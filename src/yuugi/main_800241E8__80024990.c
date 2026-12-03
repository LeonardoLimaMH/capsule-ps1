#include "common.h"
#include "yuugi.h"

void func_80024990(u8 *o, s32 a1, s32 a2, s32 a3) {
    typedef struct { u32 words[4]; } Blk10;
    typedef struct { u8 bytes[8]; } Blk8;
    typedef struct {
        u8 unk_0x00[0xD8];
        Blk10 fd8;
        Blk8 fe8;
        u8 unk_0xF0[0x88];
        s32 f178;
    } S69AD4;
    typedef struct {
        u8 unk_0x00[0x38];
        Blk10 f38;
        Blk8 f48;
        s32 f50;
    } S69E4C;
    extern S69AD4 D_80069AD4;
    extern S69E4C D_80069E4C;
    extern s32 D_8006AF30[];
    extern s16 D_80078C28, D_80078C2A, D_80078C2C;
    extern u8 *func_800254A0(void);
    S69AD4 *p;
    S69E4C *q;
    func_800254A0();
    *(s32 *)(o + 0x54) = 0;
    *(s32 *)(o + 0x50) |= 8;
    p = &D_80069AD4;
    p->f178 = a1 == 2 ? 4 : 5;
    q = &D_80069E4C;
    D_80078C28 = a1;
    D_80078C2A = a2;
    D_80078C2C = a3;
    {
        register s32 *table asm("v1") = D_8006AF30;

        q->f50 = table[a3];
    }
    q->f38 = D_80069AD4.fd8;
    q->f48 = D_80069AD4.fe8;
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990", func_80024A7C);
