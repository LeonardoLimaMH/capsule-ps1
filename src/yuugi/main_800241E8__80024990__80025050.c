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

static inline void aplicar_deslocamento_25514(u8 *posicao, u8 *deslocamento)
{
    s32 x = *(s32 *)(posicao + 0x44);
    s32 dx = *(s32 *)(deslocamento + 0x20);
    s32 z = *(s32 *)(posicao + 0x4C);
    s32 dz = *(s32 *)(deslocamento + 0x28);

    *(s32 *)(posicao + 0x44) = x + dx;
    *(s32 *)(posicao + 0x4C) = z + dz;
}

void func_80025514(u8 *o)
{
    extern u8 D_80069AD4[];
    extern u8 D_80069E4C[];
    extern u8 D_80085428[];
    extern s32 D_8006AF70[];

    u8 *p = D_80069AD4;
    s32 *offset;

    if (*(s32 *)(p + 0x178) != 5) {
        return;
    }
    if (D_80085428[0] != 1) {
        aplicar_deslocamento_25514(p, D_80069E4C);
        return;
    }
    if (*(s32 *)(o + 0x54) != 0) {
        aplicar_deslocamento_25514(p, D_80069E4C);
        return;
    }

    offset = D_8006AF70;
    if (offset[0] == 0 && offset[2] == 0) {
        offset[0] = 0;
        offset[1] = 0;
        offset[2] = 0;
        aplicar_deslocamento_25514(p, D_80069E4C);
    } else {
        register u8 *base asm("v1");

        volatile s32 *pending = D_8006AF70;
        s32 dx, dz;
        s32 x, z;

        dx = pending[0];
        dz = pending[2];
        pending[0] = 0;
        pending[1] = 0;
        pending[2] = 0;
        base = D_80069AD4;
        x = *(s32 *)(base + 0x44);
        z = *(s32 *)(base + 0x4C);
        x += dx;
        z += dz;
        *(s32 *)(base + 0x44) = x;
        *(s32 *)(base + 0x4C) = z;
    }
}

void func_800255FC(s32 arg0)
{
    extern u8 D_80069E4C[];
    extern u8 D_80085428[];
    extern u8 D_80100F38[];
    extern u16 func_800B1260(s32);

    if (arg0 != 0) {
        switch (*D_80085428) {
        case 0:
            {
                u8 *q = D_80100F38 + func_800B1260(arg0) * 0x79C;
                u8 *p = D_80069E4C;

                *(s32 *)D_80069E4C = (*(s16 *)(q + 0x33E) - p[0x11]) * 100;
                *(s32 *)(p + 4) = (*(s16 *)(q + 0x340) - p[0x10]) * 100;
                *(s32 *)(p + 8) = (*(s16 *)(q + 0x33C) - p[0x12]) * 50;
            }
            break;
        case 1:
            {
                u8 *p = D_80069E4C;
                s32 x = p[0x14] - p[0x11];
                s32 y = p[0x15] - p[0x10];
                s32 z;

                *(s32 *)D_80069E4C = x * 100;
                z = p[0x1B] - p[0x12];
                *(s32 *)(p + 4) = y * 100;
                *(s32 *)(p + 8) = z * 50;
            }
            break;
        }
    }
}
