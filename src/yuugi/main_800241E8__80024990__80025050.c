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

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_800254A0);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_80025514);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_800241E8__80024990__80025050", func_800255FC);
