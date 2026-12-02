#include "common.h"

typedef struct {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
    u8 pad[0x108];
} S_80105320;

extern S_80105320 D_80105320[];

extern u8 D_800F07E4[];
extern u8 D_80100F38[];
void func_800E1780(void) {
    u16 i;
    s32 k;
    u8 *rec;

    for (i = 0; i < 6; i++) {
        rec = (u8 *)D_80105320 + i * 0x110;
        *(s16 *)(rec + 0) = 0;
        *(s16 *)(rec + 2) = 0;
        *(s16 *)(rec + 4) = 0;
        *(s16 *)(rec + 6) = 0;
        for (k = 0; k < 0x20; k++) {
            *(s16 *)(rec + k * 8 + 0x10) = 0;
            *(s16 *)(rec + k * 8 + 0x12) = 0;
            *(u8 **)(rec + 0xC) = D_800F07E4;
        }
    }
}

s32 func_800E17F8(s32 idx) {
    return D_80105320[idx & 0xFFFF].d == 0;
}

s32 func_800E1820(s32 idx) {
    return D_80105320[idx & 0xFFFF].a != 0;
}

void func_800E1848(s32 idx)
{
  s16 *new_var;
  u8 *new_var2;
  new_var2 = (u8 *) D_80105320;
  new_var = (s16 *) (new_var2 + (0x110 * (idx & 0xFFFF)));
  if (D_80105320)
  {
    *new_var = 0;
  }
  else
  {
    if (1)
    {
    }
    *new_var = 0;
  }
}

void func_800E186C(s32 unused, s32 idx) {
    u8 *rec = (u8 *)D_80105320 + (idx & 0xFFFF) * 0x110;
    u8 *slot = rec + *(s16 *)(rec + 2) * 8;
    s32 next;
    u8 *dst;
    s32 val;
    s32 val2;

    *(s16 *)(rec + 0) = 1;
    next = *(s16 *)(rec + 2) + 1;
    *(u16 *)(rec + 8) = *(u16 *)(slot + 0x10);
    *(u16 *)(rec + 0xA) = *(u16 *)(slot + 0x12);
    val = *(s32 *)(slot + 0x14);
    *(u16 *)(rec + 6) -= 1;
    *(s32 *)(rec + 0xC) = val;
    *(s16 *)(rec + 2) = next % 31;

    dst = D_80100F38 + (idx & 0xFFFF) * 0x79C;
    *(u16 *)(dst + 0x2C0) = *(u16 *)(dst + 0x2B8) = *(u16 *)(rec + 8);
    *(u16 *)(dst + 0x2C2) = *(u16 *)(dst + 0x2BA) = *(u16 *)(rec + 0xA);
    val2 = *(s32 *)(rec + 0xC);
    *(s16 *)(dst + 0x2C8) = 0;
    *(s16 *)(dst + 0x2CA) = 0;
    *(s32 *)(dst + 0x2BC) = val2;
}

void func_800E194C(s32 unused, s32 idx, s16 x, s16 y, s32 value) {
    u8 *rec = (u8 *)D_80105320 + (idx & 0xFFFF) * 0x110;
    u8 *slot = rec + *(s16 *)(rec + 4) * 8;
    s32 next;

    *(s16 *)(slot + 0x10) = x;
    *(s16 *)(slot + 0x12) = y;
    *(s32 *)(slot + 0x14) = value;
    next = *(s16 *)(rec + 4) + 1;
    *(u16 *)(rec + 6) += 1;
    *(s16 *)(rec + 4) = next % 31;
}

void func_800E19D0(s32 arg0) {
    extern u8 D_80091618[];
    extern u8 D_800FAE10[];
    extern u8 D_800FDE08[];
    extern u8 D_80100F38[];
    extern u16 func_800B1260(s32);
    extern void *func_800E2D7C(s32);
    extern void *func_800E3090(s32);
    extern void func_800D0730(void *, s16, s16, s16);
    register s32 s4_arg0 asm("s4") = arg0;
    register u32 side asm("s0");
    register s32 *temp_s0 asm("s0");
    register s32 side_arg asm("a0");
    register s32 temp_s3 asm("s3");
    u8 *temp_s1;
    u8 *temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_4;
    u16 temp_a1;
    u16 temp_a2;
    s32 temp_v0_3;
    register u32 fae10 asm("v0");
    register u8 *base_fde08 asm("v1");

    temp_v0 = func_800B1260(s4_arg0);
    side = 1;
    side -= (u32)s4_arg0;
    side_arg = s4_arg0;
    temp_v0 &= 0xFFFF;
    temp_s1 = (temp_v0 * 0x79C) + D_80100F38;
    temp_s2 = (temp_v0 * 0x1A8) + D_80091618;
    temp_v0_2 = (s32)func_800E2D7C(side_arg);
    side = (u16)side;
    base_fde08 = D_800FDE08;
    temp_s3 = side * 4;
    temp_s0 = (s32 *)(temp_s3 + base_fde08);
    *temp_s0 = temp_v0_2;
    if (temp_v0_2 != 0) {
        u8 *p_1cc = temp_s1 + 0x1CC;
        *(s16 *)(temp_s1 + 0x1D4) = 0;
        *(s16 *)(temp_s1 + 0x1D6) = 0;
        *(s16 *)(temp_s1 + 0x1D8) = 0;
        temp_a1 = *(u16 *)(temp_s2 + 0xA4);
        temp_a2 = *(u16 *)(temp_s2 + 0xA8);
        *(s16 *)(temp_s1 + 0x326) = 0;
        *(s16 *)(temp_s1 + 0x324) = 0;
        temp_v0_3 = (s16)temp_a1 * 8 - 9;
        temp_v0_3 = temp_a2 + temp_v0_3;
        *(u16 *)(temp_s1 + 0x336) = temp_a1;
        *(u16 *)(temp_s1 + 0x332) = temp_a1;
        *(u16 *)(temp_s1 + 0x338) = temp_a2;
        *(u16 *)(temp_s1 + 0x334) = temp_a2;
        *(s16 *)(temp_s1 + 0x32C) = temp_v0_3;
        *(s16 *)(temp_s1 + 0x32A) = temp_v0_3;
        func_800D0730(p_1cc, temp_a1 - 1, temp_a2 - 1, 0);
        *(s32 *)(temp_s2 + 0x178) = *temp_s0;
    }
    temp_v0_4 = (s32)func_800E3090(s4_arg0);
    fae10 = (u32)D_800FAE10;
    fae10 = temp_s3 + fae10;
    *(s32 *)fae10 = temp_v0_4;
    if (temp_v0_4 != 0) {
        *(s32 *)(temp_s2 + 0x17C) = temp_v0_4;
    }
}
