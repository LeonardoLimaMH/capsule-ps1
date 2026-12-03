#include "common.h"
#include "yuugi.h"

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_80025050);

void func_80025448(void) {
    typedef struct { u32 words[4]; } Blk10;
    typedef struct { u8 bytes[8]; } Blk8;
    typedef struct {
        u8 unk_0x00[0xD8];
        Blk10 unk_0xD8;
        Blk8 unk_0xE8;
    } S69AD4;
    typedef struct {
        u8 unk_0x00[0x38];
        Blk10 unk_0x38;
        Blk8 unk_0x48;
    } S69E4C;
    extern S69AD4 D_80069AD4;
    extern S69E4C D_80069E4C;
    register S69AD4 *dst asm("v1") = &D_80069AD4;
    register S69E4C *src asm("v0") = &D_80069E4C;

    dst->unk_0xD8 = src->unk_0x38;
    dst->unk_0xE8 = src->unk_0x48;
}

u8 *func_800254A0(void)
{
    typedef struct { u32 words[4]; } Blk10;
    typedef struct { u8 bytes[8]; } Blk8;
    typedef struct {
        s32 words[3];
        u8 unk_0x0C[4];
        s16 halves[3];
    } Z69E6C;
    typedef struct {
        u8 unk_0x00[0xD8];
        Blk10 unk_0xD8;
        Blk8 unk_0xE8;
    } S69AD4;
    typedef struct {
        u8 unk_0x00[0x20];
        Z69E6C unk_0x20;
        Blk10 unk_0x38;
        Blk8 unk_0x48;
    } S69E4C;
    extern S69AD4 D_80069AD4;
    extern S69E4C D_80069E4C;
    S69E4C *dst = &D_80069E4C;
    S69AD4 *src = &D_80069AD4;
    Z69E6C *reset;
    s16 *halves;

    dst->unk_0x38 = src->unk_0xD8;
    dst->unk_0x48 = src->unk_0xE8;

    reset = &dst->unk_0x20;
    reset->words[0] = 0;
    reset->words[1] = 0;
    reset->words[2] = 0;
    halves = reset->halves;
    halves[0] = 0;
    halves[1] = 0;
    halves[2] = 0;
    return (u8 *)reset;
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_80025514);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_800255FC);
