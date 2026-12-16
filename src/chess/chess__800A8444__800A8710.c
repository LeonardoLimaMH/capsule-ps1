#include "ghidra.h"
#include "matching.h"
#include "common.h"

s32 func_800A8710(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 D_80063940[][15];
    u32 (*table)[15] = D_80063940;
    u8 b;

    arg0 += (arg2 * 0x7C) + (arg1 * 0x2E8);
    b = *(u8 *)(arg0 + 0x5E8);
    return ((table[b][2] >> 8) & 0xF) == 1;
}

extern u8 D_8006B2A4[];

extern s32 rsin(s32);

u32 func_800A8770(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 D_80063940[][15];
    u32 (*table)[15] = D_80063940;
    u8 b;

    arg0 += (arg2 * 0x7C) + (arg1 * 0x2E8);
    b = *(u8 *)(arg0 + 0x5E8);
    return (table[b][2] >> 8) & 0xF;
}

extern s32 rsin(s32);

void func_800A87C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    register s32 base asm("t0") = arg0;
    register s32 off asm("a0");
    if (arg2 != 5) {
        off = arg2 * 0x7C;
        off += arg1 * 0x2E8;
        off = base + off;
        func_80028200(*(u8 *)(off + 0x5E8), arg3 & 0xFFFF);
    } else {
        func_80034AB0(0x48);
    }
}

extern s32 rsin(s32);

u32 func_800A8830(s32 arg0, s32 arg1, s32 arg2) {
    extern u32 D_80063940[][15];
    register s32 off asm("a3");
    u32 result;

    off = arg2 * 0x7C;
    off += arg1 * 0x2E8;
    arg0 += off;
    if (*(u8 *)(arg0 + 0x5E8) == 0x63) {
        result = func_800CA664(*(s16 *)(*(s32 *)(arg0 + 0x658) + 0x64));
    } else {
        result = (D_80063940[*(u8 *)(arg0 + 0x5E8)][2] >> 12) & 3;
    }
    return result;
}

extern s32 rsin(s32);

s16 func_800A88C4(s16 a) {
     return 0x4020 / a;

}

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

s16 func_800A88E8(u8 c, s16 d) {
    typedef struct {
        u8 pad0[0x10];
        u32 f10_0 : 24;
        u32 f10_24 : 6;
        u32 f10_30 : 4 __attribute__((packed));
        u32 f14_2 : 30;
        u8 pad18[0x24];
    } S_800A88E8;
    extern S_800A88E8 D_80063940[];
    return (s32)(D_80063940[c].f10_24 * (D_80063940[c].f10_30 * 8 + 0x100)) / d;
}

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

s32 func_800A8954(s32 arg0) {
    register s32 a asm("v0");
    register s32 b asm("v1");

    if (arg0 >= 10) {
        a = 0x80124000;
        arg0 -= 10;
        b = arg0 * 0xE000;
    } else {
        a = arg0 * 0xE000;
        b = 0x80140000;
    }
    return a + b;
}

s32 func_800A8994(s32 arg0, s32 arg1, s32 arg2)
{
  u8 *new_var;
  new_var = (u8 *) (((s8 *) (arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8)))) + 0x5E8);
  return (*new_var) + 0x10D;
}

s32 func_800A89C8(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_a1;
  s32 var_a2;
  s32 var_a3;
  u8 temp_t0;
  unsigned int new_var;
  void *temp_v1;
  var_a1 = arg1;
  var_a2 = arg2;
  new_var = arg0 + ((var_a2 * 0x7C) + (var_a1 * 0x2E8));
  temp_t0 = *((u8 *) (((s8 *) new_var) + 0x5E8));
  var_a3 = 0;
  if (var_a1 != 0)
  {
    goto loop_2;
  }
  if (var_a2 == 0)
  {
    goto block_9;
  }
  loop_2:
  if (var_a2 == 0)
  {
    goto block_4;
  }

  block_3:
  var_a2 -= 1;

  goto block_5;
  block_4:
  var_a1 -= 1;

  var_a2 = 4;
  block_5:
  temp_v1 = arg0 + ((var_a2 * 0x7C) + (var_a1 * 0x2E8));

  if (temp_t0 != (*((u8 *) (((s8 *) temp_v1) + 0x5E8))))
  {
    goto block_7;
  }
  var_a3 = (*((u8 *) (((s8 *) temp_v1) + 0x612))) + 1;
  block_7:
  if (var_a1 != 0)
  {
    goto loop_2;
  }

  if (var_a2 != 0)
  {
    goto block_3;
  }
  block_9:
  return var_a3;

}

s32 func_800A8A7C(s32 arg0, s32 arg1, s32 arg2) {
    register s32 var_a0 asm("a0");
    register s32 var_a3 asm("a3");
    s32 var_t0;
    s32 var_t1;
    u8 temp_t2;
    unsigned int new_var;
    register void *temp_v1 asm("v1");

    new_var = arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8));
    temp_t2 = *((u8 *)((s8 *)new_var + 0x5E8));
    var_t0 = 0;
    var_t1 = 0;
loop_1:
    var_a0 = 0;
    var_a3 = var_t1;
loop_2:
    temp_v1 = (void *)(arg0 + var_a3);
    if (((var_t0 != arg1) || (var_a0 != arg2)) &&
        (*(u8 *)((s8 *)temp_v1 + 0x5E8) == temp_t2)) {
        return *(u8 *)((s8 *)temp_v1 + 0x612) + 1;
    }
    var_a0 += 1;
    var_a3 += 0x7C;
    if (var_a0 >= 5) {
        var_t0 += 1;
        var_t1 += 0x2E8;
        if (var_t0 >= 2) {
            return 0;
        }
        goto loop_1;
    }
    goto loop_2;
}

extern s32 rsin(s32);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800A8B14);

s32 func_800A8D08(s32 arg0, s32 arg1, s32 arg2)
{
  int new_var;
  new_var = arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8));
  return (((u32) (*((u32 *) (((s8 *) new_var) + 0x30)))) >> 0x19) & 3;
}

s32 func_800A8D44(s32 arg0, s32 arg1, s32 arg2)
{
  s32 *new_var;
  new_var = (s32 *) (((s8 *) (arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8)))) + 0x30);
  return (*new_var) & 0x08000000;
}

s32 func_800A8D7C(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = ((s8 *) (arg0 + ((arg2 * 0x7C) + ((long) (arg1 * 0x2E8))))) + 0x30;
  return (*((s32 *) new_var)) & 0x10000000;
}

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

s32 func_800A8DB4(s32 arg0, s32 arg1, s32 arg2)
{
    s32 p;
    s32 v;
    p = arg2 * 0x7C;
    p += arg1 * 0x2E8;
    v = *(s32 *) (arg0 + p + 0x30);
    if (v & 0x2000000) {
        return 1;
    }
    return (v & 0x20000000) > 0;
}

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

s32 func_800A8E08(s32 arg0, u32 arg1, s32 arg2)
{
    arg1 >>= 30;
    if (arg1 == 0) {
        return 0;
    }
    if (arg2 == 0) {
        if (arg1 == 1) {
            return 0;
        }
    }
    return 1;
}

s32 func_800A8E34(s32 arg0, s32 arg1, s32 arg2)
{
    s32 p;
    s32 v;
    p = arg2 * 0x7C;
    p += arg1 * 0x2E8;
    v = *(s32 *) (arg0 + p + 0x30);
    if (v & 0x100) {
        return 2;
    }
    return (v & 0x200) > 0;
}

extern s32 rsin(s32);

u8 *func_800A8E84(s32 arg0)
{
  u8 a = *((u8 *) (arg0 + 0x5FA));
  s32 p = arg0 + ((*((u8 *) (arg0 + a + 0x5FB)) * 0x7C) + (a * 0x2E8));
  return D_8006B2A4 + *((u8 *) (p + 0x18)) * 0x58;
}

u8 *func_800A8EE8(s32 arg0, s32 arg1, s32 arg2)
{
  s32 p = arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8));
  return D_8006B2A4 + *((u8 *) (p + 0x18)) * 0x58;
}

u8 *func_800A8F3C(s32 arg0) {
    extern u8 D_8006B2A4[];
    s32 a = *(u8 *) (arg0 + 0x70C);
    s32 b = *(u8 *) (arg0 + 0x5FA);
    s32 p = arg0 + ((a * 0x7C) + ((1 - b) * 0x2E8));
    return D_8006B2A4 + *((u8 *) (p + 0x18)) * 0x58;
}

s32 func_800A8FA0(void *arg0) {
    u8 val = *(u8 *)((u8 *)arg0 + 0x16);
    
    switch (val) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            return 1;
        case 7:
        case 8:
        case 9:
        case 10:
            return 2;
        case 11:
        case 12:
        case 13:
        case 14:
            return 3;
        case 15:
        case 16:
        case 17:
        case 18:
            return 4;
        case 0:
        case 19:
        default:
            return 0;
    }
}

void *func_800A8FFC(void *arg0)
{
  u8 temp_v0;
  s8 *new_var;
  temp_v0 = *((u8 *) (((s8 *) arg0) + 0x5FA));
  new_var = (s8 *) (arg0 + temp_v0);
  return (arg0 + ((temp_v0 * 0x2E8) + 0x18)) + ((*((u8 *) (new_var + 0x5FB))) * 0x7C);
}

void func_800A903C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 p;
    if (arg3 != 5) {
        func_80028200(*(u8 *) (arg0 + (arg2 * 0x2E8 + arg3 * 0x7C) + 0x5E8), 2);
    } else {
        func_80034AB0(0x48);
    }
    p = arg1 + (arg3 * 0x7C + arg2 * 0x2E8);
    *(u32 *) (p + 0x30) |= 0x100;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800A9100);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

void func_800A924C(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    extern struct {
        u8 pad[0x108];
        s32 x;
        s32 y;
    } D_8008ED68[];
    extern s32 func_800A46B8(u8 *, u32, u32, s16 *);
    extern s16 func_800CD950(s16 *, u8 *);
    s16 buf3[4];
    s16 buf1[4];
    s16 buf2[4];

    func_800A46B8(arg0, arg0[0xCB4], arg0[0xCB5], buf1);
    func_800A46B8(arg0, arg0[0xCB6], arg0[0xCB7], buf2);

    switch (arg3) {
    case 0:
    case 1:
        func_800A93DC(buf2, buf1, buf3, 0x1C, arg0[0xCD9], 100);
        break;
    case 2:
        func_800A93DC(buf2, buf1, buf3, 0x3C, arg0[0xCD9], 300);
        break;
    case 3:
        func_800A954C(buf2, buf1, buf3, 8, arg0[0xCD9]);
        break;
    case 4:
        func_800A954C(buf2, buf1, buf3, 8, arg0[0xCD9]);
        if (arg2 == 1) {
            buf3[1] -= 0x32;
        }
        break;
    }

    *(s16 *)(arg1 + 0x4E) = func_800CD950(buf3, arg1);
    *(s16 *)(arg1 + 0x46) -= D_8008ED68[0].x / 2;
    *(s16 *)(arg1 + 0x4A) -= D_8008ED68[0].y / 2;
}

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);

extern s32 rsin(s32);
void func_800A93DC(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    register s32 t1 asm("t1") = arg4;
    register s32 a2 asm("a2");
    register s32 a1 asm("a1");
    register s32 t0 asm("t0");
    register s32 v1 asm("v1");
    s32 half;
    s32 mid;
    s32 s0;
    s32 diff;

    M2C_FIELD(arg2, s16 *, 0) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 0) - ((s32) ((M2C_FIELD(arg1, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0)) * t1) / arg3));
    M2C_FIELD(arg2, s16 *, 4) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 4) - ((s32) ((M2C_FIELD(arg1, s16 *, 4) - M2C_FIELD(arg0, s16 *, 4)) * t1) / arg3));

    half = arg3 / 2;
    a2 = M2C_FIELD(arg0, s16 *, 2);
    a1 = M2C_FIELD(arg1, s16 *, 2);
    t0 = arg5;
    if (a1 < a2) {
        s0 = a1 - t0;
    } else {
        s0 = a2 - t0;
    }
    mid = arg3 / 2;
    if (mid < t1) {
        s0 = M2C_FIELD(arg0, s16 *, 2) - s0;
        diff = arg3 - t1;
        v1 = (s0 * rsin((diff << 10) / half)) / 4096;
        M2C_FIELD(arg2, s16 *, 2) = (s16) ((u16) M2C_FIELD(arg0, u16 *, 2) - v1);
    } else {
        s0 = M2C_FIELD(arg1, s16 *, 2) - s0;
        diff = mid - t1;
        v1 = (s0 * rsin(((diff << 10) / half) + 0x400)) / 4096;
        M2C_FIELD(arg2, s16 *, 2) = (s16) ((u16) M2C_FIELD(arg1, u16 *, 2) - v1);
    }
}

void func_800A954C(void *arg0, void *arg1, void *arg2, s32 arg3, s32 arg4) {
    M2C_FIELD(arg2, s16 *, 0) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 0) - ((s32) ((M2C_FIELD(arg1, s16 *, 0) - M2C_FIELD(arg0, s16 *, 0)) * arg4) / arg3));
    M2C_FIELD(arg2, s16 *, 4) = (s16) ((u16) M2C_FIELD(arg1, s16 *, 4) - ((s32) ((M2C_FIELD(arg1, s16 *, 4) - M2C_FIELD(arg0, s16 *, 4)) * arg4) / arg3));
    if ((arg3 / 2) < arg4) {
        M2C_FIELD(arg2, u16 *, 2) = (u16) M2C_FIELD(arg0, u16 *, 2);
        return;
    }
    M2C_FIELD(arg2, u16 *, 2) = (u16) M2C_FIELD(arg1, u16 *, 2);
}

s32 func_800A95F8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    extern u8 D_8008ED68[];
    extern void SetPolyF4();
    extern void SetSemiTrans();
    extern s32 GetTPage();
    extern void func_80018610();
    u8 *g = D_8008ED68;
    s32 w;
    s32 ot;
    s32 h;

    if (arg5 < 2) {
        s32 tx = arg3 + 0x35;
        s32 dy;
        s32 ty;
        arg3 = tx + *(s32 *)(g + 0x108) / 2;
        dy = *(s32 *)(g + 0x10C) / 2;
        if (arg5 != 0) {
            ty = arg4 + 0x28;
        } else {
            ty = arg4 + 0x10;
        }
        arg4 = ty + dy;
        w = (arg2 * 0x34) >> 16;
        h = 6;
        ot = 5;
    } else {
        s32 tx;
        s32 ty;
        w = (arg2 * 0x5D) >> 16;
        h = 8;
        ot = 3;
        tx = arg3 + 0x2C;
        arg3 = tx + *(s32 *)(g + 0x108) / 2;
        ty = arg4 + 0x72;
        arg4 = ty + *(s32 *)(g + 0x10C) / 2;
    }

    if (w != 0 || arg2 != 0) {
        u8 *poly;
        u8 *next;
        u8 *base;
        s32 off;
        if (w == 0) {
            w = 1;
        }
        poly = *(u8 **)(*(u8 **)g + 0x1090);
        next = 0;
        base = *(u8 **)g;
        if (poly != 0) {
            if ((u32)(poly + 0x18) <= (u32)(base + 0x4594)) {
                next = poly + 0x18;
            }
        }
        *(u8 **)(base + 0x1090) = next;
        SetPolyF4(poly);
        SetSemiTrans(poly, 0);
        *(s16 *)(poly + 0x14) = arg3 + w;
        *(s16 *)(poly + 0xC) = arg3 + w;
        *(s16 *)(poly + 0x16) = arg4 + h;
        *(s16 *)(poly + 0x12) = arg4 + h;
        poly[4] = 0xAF;
        poly[5] = 0xAF;
        *(s16 *)(poly + 0x10) = arg3;
        *(s16 *)(poly + 0x8) = arg3;
        *(s16 *)(poly + 0xE) = arg4;
        *(s16 *)(poly + 0xA) = arg4;
        poly[6] = 0x20;
        off = ot * 4;
        *(u32 *)poly = (*(u32 *)poly & 0xFF000000) | (*(u32 *)(off + (u32)*(u8 **)g + 0x70) & 0xFFFFFF);
        *(u32 *)(off + (u32)*(u8 **)g + 0x70) = (*(u32 *)(off + (u32)*(u8 **)g + 0x70) & 0xFF000000) | ((u32)poly & 0xFFFFFF);
        func_80018610(GetTPage(0, 0, 0, 0) & 0xFFFF, ot);
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800A9810);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800A9A78);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800A9C9C);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800A8444__800A8710", func_800AA15C);

void func_800AAAA0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s16 D_80100F38[];
    extern s32 D_80100F3C[];
    s16 temp_s0;

    temp_s0 = arg3 + 0x1D;
    func_8001F35C((s16) (arg2 + 0x40), temp_s0, (*D_80100F38), 0, 0, 5 - M2C_FIELD((arg0 + arg1), u8 *, 0xBDA), 1, (*D_80100F3C));
    func_800188F0((s16) (arg2 + 0x2D), temp_s0, 3, 0, (*D_80100F3C));
    func_800A9810(arg0, arg1, arg2, arg3, 0);
}

extern s32 rsin(s32);

void func_800AAB8C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    extern s32 D_80100F40[];
    s16 temp_s0;

    arg2 += 5;
    arg3 += 7;
    func_8001F1A8((s16) arg2, (s16) arg3, 0, 0, 0, D_80100F40, 0, 7, 3);
    temp_s0 = arg3 + 0xE;
    func_800188F0((s16) (arg2 + 4), temp_s0, 3, 0, 3);
    func_8001F35C((s16) (arg2 + 0x1A), temp_s0, 0, 0, 0, 5 - M2C_FIELD((arg0 + arg1), u8 *, 0xBDA), 1, 3);
    func_800A9810(arg0, arg1, arg2, arg3, 2);
}

extern s32 rsin(s32);

u8 *func_800AACAC(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5) {
    extern void func_800AADE0();
    extern u8 *func_80015B3C();
    extern void func_80015EF8();
    extern s32 func_80019F30();
    extern void func_80015CD0();
    extern void func_800A81D8();
    s32 s2;
    s32 s3;
    u8 *s0;

    s2 = *(s32 *)(arg1 + 0x7C);
    s3 = *(s32 *)(arg1 + 0x80);
    s0 = func_80015B3C(arg5, func_800AADE0, 4);
    func_80015EF8(s0);
    *(u8 **)(s0 + 0x40) = arg1;
    *(u32 *)(s0 + 0x30) = (*(u32 *)(s0 + 0x30) & ~0x30) | 0x10;
    *(u32 *)(s0 + 0x30) = (*(u32 *)(s0 + 0x30) & ~0x1C0) | 0x40;
    *(u32 *)(s0 + 0x38) |= 1;
    *(s32 *)(s0 + 0x7C) = *(s32 *)(arg1 + 0x7C);
    *(s32 *)(s0 + 0x80) = *(s32 *)(arg1 + 0x80);
    *(s32 *)(s0 + 0x84) = 0;
    func_80015CD0(s0 + 0x14, func_80019F30((*(u8 *)(arg0 + (s2 * 0x2E8 + s3 * 0x7C) + 0x5E8) + 0x10D) | 0x70000, arg2), arg3);
    func_800A81D8(arg0, s0, s2, s3);
    return s0;
}

#define CHESS_QUAD_O8(o) (*(u8 *)(obj + (o)))

#define CHESS_QUAD_OS8(o) (*(s8 *)(obj + (o)))

#define CHESS_QUAD_O16(o) (*(u16 *)(obj + (o)))

#define CHESS_QUAD_OS16(o) (*(s16 *)(obj + (o)))

#define CHESS_QUAD_O32(o) (*(u32 *)(obj + (o)))

#define CHESS_QUAD_F16(p, o) (*(u16 *)((p) + (o)))

#define CHESS_QUAD_FS16(p, o) (*(s16 *)((p) + (o)))

typedef struct { u32 hidden:1; u32 other:31; } ChessQuad_Flags;

static inline s32 ChessQuad_fade(u8 *global, s32 c) {
    s32 f = *(s32 *)(global + 0xA74);
    if (f == 0x1000) return c;
    if (f < 0x1000) return (c * f) / 4096;
    return ((0xFF - c) * (f - 0x1000)) / 4096 + c;
}

typedef struct {
    s16 x;
    s16 y;
    u8 *tp;
    u8 *cl;
    u16 clut;
    u16 u;
    u16 v;
    u16 flip;
    u16 w;
    u16 h;
    u8 pad18[0xC];
} ChessQuad_Frame;

typedef struct {
    s32 count;
    s32 pad04;
    ChessQuad_Frame *frames;
} ChessQuad_Anim;

static inline void ChessQuad_add_ot(u8 *global, u8 *obj, u8 *p) {
    u32 *ot = (u32 *)(CHESS_QUAD_OS16(0x4E) * 4 + (u32)*(u8 **)global + 0x70);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = (u32 *)(CHESS_QUAD_OS16(0x4E) * 4 + (u32)*(u8 **)global + 0x70);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

void func_800AADE0(u8 *obj) {
    extern u8 D_8008ED68[];
    extern u16 D_80100BC4[];
    extern s32 func_80015D14(u8 *);
    extern void func_80016148(u8 *);
    extern void SetPolyFT4(u8 *);
    extern void SetShadeTex(u8 *, s32), SetSemiTrans(u8 *, s32);
    extern u16 GetTPage(s32, s32, s32, s32);
    extern u16 GetClut(s32, s32);
    extern s32 rcos(s32);

    if ((((ChessQuad_Flags *)(obj + 0x38))->hidden) == 1) return;
    while (func_80015D14(obj + 0x14));
    if (*(u32 *)(obj + 0x18) == 0) return;
    if ((CHESS_QUAD_O32(0x38) >> 3) & 1) func_80016148(obj);
    if (CHESS_QUAD_OS16(0x54) == 0) {
        ChessQuad_Anim *anim;
        ChessQuad_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0, cx_s;
        u8 *p, *cl;
        u8 *global = D_8008ED68;
        anim = *(ChessQuad_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = ChessQuad_fade(global, CHESS_QUAD_O8(0x58));
        g = ChessQuad_fade(global, CHESS_QUAD_O8(0x59));
        b = ChessQuad_fade(global, CHESS_QUAD_O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight = (*(s32 *)(scr + 0x10C)) / 2;

            x0 = CHESS_QUAD_OS16(0x46) + halfWidth;
            y0 = CHESS_QUAD_OS16(0x4A) + halfHeight;
        }
        x0 += CHESS_QUAD_OS8(0x56);
        cl = fr->cl;
        cy = CHESS_QUAD_F16(cl, 6) + CHESS_QUAD_O16(0x2E);
        y0 += CHESS_QUAD_OS8(0x57);
        cx = CHESS_QUAD_F16(cl, 4) + CHESS_QUAD_O16(0x2C);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            s32 sx = 0, sy = 0;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (CHESS_QUAD_O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((CHESS_QUAD_O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = CHESS_QUAD_OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + CHESS_QUAD_OS16(0x66);
                    cq = adjusted + cq;
                    CHESS_QUAD_F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((CHESS_QUAD_O32(0x34) & 0x7F) == 1) {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - CHESS_QUAD_OS8(0x56)) * CHESS_QUAD_OS16(0x50)) / 32;
            xb = (fr->w * CHESS_QUAD_OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - CHESS_QUAD_OS8(0x57)) * CHESS_QUAD_OS16(0x52)) / 32;
            yb = (fr->h * CHESS_QUAD_OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                CHESS_QUAD_F16(p, 8) = CHESS_QUAD_F16(p, 0x18) = xa / 128 + x0;
                CHESS_QUAD_F16(p, 0x10) = CHESS_QUAD_F16(p, 0x20) = xb / 128 + x0;
                if (CHESS_QUAD_FS16(p, 0x20) < CHESS_QUAD_FS16(p, 8)) sx = -1;
                CHESS_QUAD_F16(p, 0xA) = CHESS_QUAD_F16(p, 0x12) = ya / 128 + y0;
                CHESS_QUAD_F16(p, 0x1A) = CHESS_QUAD_F16(p, 0x22) = yb / 128 + y0;
                if (CHESS_QUAD_FS16(p, 0xA) > CHESS_QUAD_FS16(p, 0x22)) sy = -1;
            }
            tp = fr->tp;
            texX = CHESS_QUAD_FS16(tp, 4);
            texBaseX = CHESS_QUAD_F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0);
                ty = CHESS_QUAD_F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0) + 0x20;
                ty = CHESS_QUAD_F16(e, 2);
            } else {
                tx = texBaseX + CHESS_QUAD_O16(0x28);
                ty = CHESS_QUAD_F16(tp, 6) + CHESS_QUAD_O16(0x2A);
            }
            CHESS_QUAD_F16(p, 0x16) = GetTPage(0, (CHESS_QUAD_O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (CHESS_QUAD_OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (CHESS_QUAD_OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            ChessQuad_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    } else {
        ChessQuad_Anim *anim;
        ChessQuad_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0;
        u8 *p, *cl;
        s32 C, S;
        s32 sx, sy;
        s32 cx_s;
        u8 *global = D_8008ED68;
        anim = *(ChessQuad_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = ChessQuad_fade(global, CHESS_QUAD_O8(0x58));
        g = ChessQuad_fade(global, CHESS_QUAD_O8(0x59));
        b = ChessQuad_fade(global, CHESS_QUAD_O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight;
            x0 = CHESS_QUAD_OS16(0x46) + halfWidth;
            halfHeight = (*(s32 *)(scr + 0x10C)) / 2;
            cl = fr->cl;
            cy = CHESS_QUAD_F16(cl, 6) + CHESS_QUAD_O16(0x2E);
            y0 = CHESS_QUAD_OS16(0x4A) + halfHeight;
        }
        cx = CHESS_QUAD_F16(cl, 4) + CHESS_QUAD_O16(0x2C);
        C = rcos(CHESS_QUAD_OS16(0x54));
        S = rsin(CHESS_QUAD_OS16(0x54));
        x0 += CHESS_QUAD_OS8(0x56);
        y0 += CHESS_QUAD_OS8(0x57);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            sx = 0;
            sy = 0;
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (CHESS_QUAD_O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((CHESS_QUAD_O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = CHESS_QUAD_OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + CHESS_QUAD_OS16(0x66);
                    cq = adjusted + cq;
                    CHESS_QUAD_F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((CHESS_QUAD_O32(0x34) & 0x7F) == 1) {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - CHESS_QUAD_OS8(0x56)) * CHESS_QUAD_OS16(0x50)) / 32;
            xb = (fr->w * CHESS_QUAD_OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - CHESS_QUAD_OS8(0x57)) * CHESS_QUAD_OS16(0x52)) / 32;
            yb = (fr->h * CHESS_QUAD_OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                s32 leftCos = xa * C;
                s32 topSin = ya * S;
                s32 rightCos = xb * C;
                s32 bottomSin = yb * S;
                s16 right;

                CHESS_QUAD_F16(p, 8) = (leftCos - topSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x10) = (rightCos - topSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x18) = (leftCos - bottomSin) / 524288 + x0;
                right = (rightCos - bottomSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x20) = right;
                if (right < CHESS_QUAD_FS16(p, 8)) sx = -1;
            }
            {
                s32 topCos = ya * C;
                s32 rightSin = xb * S;
                s32 bottomCos = yb * C;
                s32 leftSin = xa * S;
                s16 bottom;

                CHESS_QUAD_F16(p, 0x12) = (rightSin + topCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0xA) = (leftSin + topCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0x1A) = (leftSin + bottomCos) / 524288 + y0;
                bottom = (rightSin + bottomCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0x22) = bottom;
                if (bottom < CHESS_QUAD_FS16(p, 0xA)) sy = -1;
            }
            tp = fr->tp;
            texX = CHESS_QUAD_FS16(tp, 4);
            texBaseX = CHESS_QUAD_F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0);
                ty = CHESS_QUAD_F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0) + 0x20;
                ty = CHESS_QUAD_F16(e, 2);
            } else {
                tx = texBaseX + CHESS_QUAD_O16(0x28);
                ty = CHESS_QUAD_F16(tp, 6) + CHESS_QUAD_O16(0x2A);
            }
            CHESS_QUAD_F16(p, 0x16) = GetTPage(0, (CHESS_QUAD_O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (CHESS_QUAD_OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (CHESS_QUAD_OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            ChessQuad_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    }
}

void func_800ABD9C(u8 *obj) {
    extern u8 D_8008ED68[];
    extern u16 D_80100BC4[];
    extern s32 func_80015D14(u8 *);
    extern void func_80016148(u8 *);
    extern void SetPolyFT4(u8 *);
    extern void SetShadeTex(u8 *, s32), SetSemiTrans(u8 *, s32);
    extern u16 GetTPage(s32, s32, s32, s32);
    extern u16 GetClut(s32, s32);
    extern s32 rcos(s32);

    if ((((ChessQuad_Flags *)(obj + 0x38))->hidden) == 1) return;
    while (func_80015D14(obj + 0x14));
    if (*(u32 *)(obj + 0x18) == 0) return;
    if ((CHESS_QUAD_O32(0x38) >> 3) & 1) func_80016148(obj);
    if (CHESS_QUAD_OS16(0x54) == 0) {
        ChessQuad_Anim *anim;
        ChessQuad_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0, cx_s;
        u8 *p, *cl;
        u8 *global = D_8008ED68;
        anim = *(ChessQuad_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = ChessQuad_fade(global, CHESS_QUAD_O8(0x58));
        g = ChessQuad_fade(global, CHESS_QUAD_O8(0x59));
        b = ChessQuad_fade(global, CHESS_QUAD_O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight = (*(s32 *)(scr + 0x10C)) / 2;

            x0 = CHESS_QUAD_OS16(0x46) + halfWidth;
            y0 = CHESS_QUAD_OS16(0x4A) + halfHeight;
        }
        x0 += CHESS_QUAD_OS8(0x56);
        cl = fr->cl;
        cy = CHESS_QUAD_F16(cl, 6) + CHESS_QUAD_O16(0x2E);
        y0 += CHESS_QUAD_OS8(0x57);
        cx = CHESS_QUAD_F16(cl, 4) + CHESS_QUAD_O16(0x2C);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            s32 sx = 0, sy = 0;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (CHESS_QUAD_O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((CHESS_QUAD_O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = CHESS_QUAD_OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + CHESS_QUAD_OS16(0x66);
                    cq = adjusted + cq;
                    CHESS_QUAD_F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((CHESS_QUAD_O32(0x34) & 0x7F) == 1) {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - CHESS_QUAD_OS8(0x56)) * CHESS_QUAD_OS16(0x50)) / 32;
            xb = (fr->w * CHESS_QUAD_OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - CHESS_QUAD_OS8(0x57)) * CHESS_QUAD_OS16(0x52)) / 32;
            yb = (fr->h * CHESS_QUAD_OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                CHESS_QUAD_F16(p, 8) = CHESS_QUAD_F16(p, 0x18) = xa / 128 + x0;
                CHESS_QUAD_F16(p, 0x10) = CHESS_QUAD_F16(p, 0x20) = xb / 128 + x0;
                if (CHESS_QUAD_FS16(p, 0x20) < CHESS_QUAD_FS16(p, 8)) sx = -1;
                CHESS_QUAD_F16(p, 0xA) = CHESS_QUAD_F16(p, 0x12) = ya / 128 + y0;
                CHESS_QUAD_F16(p, 0x1A) = CHESS_QUAD_F16(p, 0x22) = yb / 128 + y0;
                if (CHESS_QUAD_FS16(p, 0xA) > CHESS_QUAD_FS16(p, 0x22)) sy = -1;
            }
            tp = fr->tp;
            texX = CHESS_QUAD_FS16(tp, 4);
            texBaseX = CHESS_QUAD_F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0);
                ty = CHESS_QUAD_F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0) + 0x20;
                ty = CHESS_QUAD_F16(e, 2);
            } else {
                tx = texBaseX + CHESS_QUAD_O16(0x28);
                ty = CHESS_QUAD_F16(tp, 6) + CHESS_QUAD_O16(0x2A);
            }
            CHESS_QUAD_F16(p, 0x16) = GetTPage(0, (CHESS_QUAD_O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (CHESS_QUAD_OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (CHESS_QUAD_OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            ChessQuad_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    } else {
        ChessQuad_Anim *anim;
        ChessQuad_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0;
        u8 *p, *cl;
        s32 C, S;
        s32 sx, sy;
        s32 cx_s;
        u8 *global = D_8008ED68;
        anim = *(ChessQuad_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = ChessQuad_fade(global, CHESS_QUAD_O8(0x58));
        g = ChessQuad_fade(global, CHESS_QUAD_O8(0x59));
        b = ChessQuad_fade(global, CHESS_QUAD_O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight;
            x0 = CHESS_QUAD_OS16(0x46) + halfWidth;
            halfHeight = (*(s32 *)(scr + 0x10C)) / 2;
            cl = fr->cl;
            cy = CHESS_QUAD_F16(cl, 6) + CHESS_QUAD_O16(0x2E);
            y0 = CHESS_QUAD_OS16(0x4A) + halfHeight;
        }
        cx = CHESS_QUAD_F16(cl, 4) + CHESS_QUAD_O16(0x2C);
        C = rcos(CHESS_QUAD_OS16(0x54));
        S = rsin(CHESS_QUAD_OS16(0x54));
        x0 += CHESS_QUAD_OS8(0x56);
        y0 += CHESS_QUAD_OS8(0x57);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            sx = 0;
            sy = 0;
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (CHESS_QUAD_O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((CHESS_QUAD_O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = CHESS_QUAD_OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + CHESS_QUAD_OS16(0x66);
                    cq = adjusted + cq;
                    CHESS_QUAD_F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((CHESS_QUAD_O32(0x34) & 0x7F) == 1) {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                CHESS_QUAD_F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - CHESS_QUAD_OS8(0x56)) * CHESS_QUAD_OS16(0x50)) / 32;
            xb = (fr->w * CHESS_QUAD_OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - CHESS_QUAD_OS8(0x57)) * CHESS_QUAD_OS16(0x52)) / 32;
            yb = (fr->h * CHESS_QUAD_OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                s32 leftCos = xa * C;
                s32 topSin = ya * S;
                s32 rightCos = xb * C;
                s32 bottomSin = yb * S;
                s16 right;

                CHESS_QUAD_F16(p, 8) = (leftCos - topSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x10) = (rightCos - topSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x18) = (leftCos - bottomSin) / 524288 + x0;
                right = (rightCos - bottomSin) / 524288 + x0;
                CHESS_QUAD_F16(p, 0x20) = right;
                if (right < CHESS_QUAD_FS16(p, 8)) sx = -1;
            }
            {
                s32 topCos = ya * C;
                s32 rightSin = xb * S;
                s32 bottomCos = yb * C;
                s32 leftSin = xa * S;
                s16 bottom;

                CHESS_QUAD_F16(p, 0x12) = (rightSin + topCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0xA) = (leftSin + topCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0x1A) = (leftSin + bottomCos) / 524288 + y0;
                bottom = (rightSin + bottomCos) / 524288 + y0;
                CHESS_QUAD_F16(p, 0x22) = bottom;
                if (bottom < CHESS_QUAD_FS16(p, 0xA)) sy = -1;
            }
            tp = fr->tp;
            texX = CHESS_QUAD_FS16(tp, 4);
            texBaseX = CHESS_QUAD_F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0);
                ty = CHESS_QUAD_F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((CHESS_QUAD_O32(0x80) * 4 + CHESS_QUAD_O32(0x7C) * 24) + (u32)D_80100BC4);
                tx = CHESS_QUAD_F16(e, 0) + 0x20;
                ty = CHESS_QUAD_F16(e, 2);
            } else {
                tx = texBaseX + CHESS_QUAD_O16(0x28);
                ty = CHESS_QUAD_F16(tp, 6) + CHESS_QUAD_O16(0x2A);
            }
            CHESS_QUAD_F16(p, 0x16) = GetTPage(0, (CHESS_QUAD_O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (CHESS_QUAD_OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((CHESS_QUAD_O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (CHESS_QUAD_OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            ChessQuad_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    }
}
