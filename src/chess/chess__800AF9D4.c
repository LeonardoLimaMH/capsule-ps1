#include "common.h"

/* tabuleiros 13x13 por partida (0x34 bytes cada) */
extern struct {
    u32 (*b)[13];
    u8 _pad[0x2C];
    u16 unk30;
    u16 unk32;
} D_801010B0[];

void func_800AF9D4(void *arg0) {
    M2C_FIELD(arg0, s16 *, 0xBE2) = 0;
}

void func_800AF9DC(u8 *arg0) {
    extern u8 D_8008ED68[];
    u8 *s1 = D_8008ED68;
    u8 *q;
    if (func_800CAE6C(arg0 + 0x5D0) == 0 && (q = arg0 + arg0[0xBCA], q[0x5E0] == 0)) {
        if (*(s32 *)(s1 + (arg0[0xBCA] << 4) + 0x80) == 0) {
            u16 v = *(u16 *)(arg0 + 0xBE2) + 1;
            *(u16 *)(arg0 + 0xBE2) = v;
            if (v >= 0x3840) {
                if (v == 0x3840) {
                    func_800AFACC(arg0, 0);
                } else if (v == 0x3841) {
                    func_800AFBDC(arg0);
                } else {
                    *(u16 *)(arg0 + 0xBE2) = 0x3842;
                }
            }
        } else {
            if (*(u16 *)(arg0 + 0xBE2) >= 0x3840) {
                func_800AFCE0(arg0);
            }
            *(u16 *)(arg0 + 0xBE2) = 0;
        }
    }
}

void func_800AFACC(u8 *p, s32 param_2) {
    extern s32 func_800A8E34(u8 *, s32, s32);
    extern void func_8009C4B0(u8 *, s32, s32);

    u8 *base = p + 0x5d0;
    s32 team = 0;
    s32 var_s6 = 0x18;
    s32 var_s5 = 0;
    s32 piece;
    s32 var_s2;
    u8 *var_s1;
    s32 ret;

    do {
        piece = 0;
        if (param_2 == 0 || ((base[0x611] & 6) >> 1) == team) {
            var_s2 = var_s5;
            var_s1 = base + var_s6;
            do {
                if (param_2 != 0 || ((ret = func_800A8E34(base, team, piece)) == 0 && var_s1[0x28] == 0)) {
                    register u8 *q asm("v1") = base + var_s2;
                    ret = 3;
                    q[0x3e] = ret;
                    func_8009C4B0(p, team, piece);
                }
                var_s2 += 0x7c;
                piece++;
                var_s1 += 0x7c;
            } while (piece < 5);
        }
        var_s6 += 0x2e8;
        team++;
        var_s5 += 0x2e8;
    } while (team < 2);
}

void func_800AFBDC(s32 arg0) {
    extern u8 D_80063940[];
    u8 *table;
    s32 temp_s4;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *var_s0;

    temp_s4 = arg0 + 0x5D0;
    var_s2 = 0;
    table = D_80063940;
    var_s3 = 0x18;
    do {
        var_s1 = 0;
        var_s0 = temp_s4 + var_s3;
loop_2:
        if ((func_800A8E34(temp_s4, var_s2, var_s1) == 0) && (M2C_FIELD(var_s0, u8 *, 0x28) == 0)) {
            M2C_FIELD(var_s0, u8 *, 0x17) = 0x84;
            M2C_FIELD(var_s0, s8 *, 0x23) = 0;
            func_800A84A0(var_s0, var_s2, var_s1, 1);
            M2C_FIELD(var_s0, s8 *, 0x25) = func_800C94DC(arg0, ((u32) M2C_GFIELD(((M2C_FIELD(var_s0, u8 *, 0) * 0x3C) + table), u32, 0x18) >> 2) & 7);
        }
        var_s1 += 1;
        var_s0 += 0x7C;
        if (var_s1 < 5) {
            goto loop_2;
        }
        var_s2 += 1;
        var_s3 += 0x2E8;
    } while (var_s2 < 2);
}

void func_800AFCE0(s32 arg0) {
    s32 temp_s4;
    s32 var_s1;
    s32 var_s2;
    s32 var_s3;
    void *var_s0;

    temp_s4 = arg0 + 0x5D0;
    var_s2 = 0;
    var_s3 = 0x18;
    do {
        var_s1 = 0;
        var_s0 = temp_s4 + var_s3;
loop_2:
        if ((func_800A8E34(temp_s4, var_s2, var_s1) == 0) && (M2C_FIELD(var_s0, u8 *, 0x28) == 0)) {
            M2C_FIELD(var_s0, s8 *, 0x17) = 1;
            M2C_FIELD(var_s0, s8 *, 0x25) = func_800A835C(arg0, var_s2);
            func_800A84A0(var_s0, var_s2, var_s1, 0);
        }
        var_s1 += 1;
        var_s0 += 0x7C;
        if (var_s1 < 5) {
            goto loop_2;
        }
        var_s2 += 1;
        var_s3 += 0x2E8;
    } while (var_s2 < 2);
}

s32 func_800AFDB0(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    register u32 b asm("a1");
    register u32 *p asm("v1");
    register s32 off asm("v0");
    s32 v;

    b = (u32)D_801010B0[arg0[0x5D9]].b;
    if (arg3 < 0) {
        return 0;
    }
    if (arg4 < 0) {
        return 0;
    }
    if (arg3 >= 13) {
        return 0;
    }
    if (arg4 >= 13) {
        return 0;
    }
    off = arg4 << 2;
    p = (u32 *)(off + (arg3 * 52 + b));
    v = (*p >> 6) & 0x1FFF;
    if (v == 0) {
        return 0;
    }
    if (v >= 3) {
        return 3;
    }
    if (((u8 *)p)[3] == 0) {
        return 1;
    }
    if (arg1[0x15] == arg3 && arg1[0x16] == arg4) {
        return 1;
    }
    if (arg2[0x15] == arg3 && arg2[0x16] == arg4) {
        return 1;
    }
    return 2;
}

s32 func_800AFEA4(u8 *arg0, u8 *arg1, u8 *arg2, s32 arg3, s32 arg4) {
    u32 (*b)[13] = D_801010B0[arg0[0x5D9]].b;
    if (arg3 >= 0) {
        if (arg4 < 0) {
            return 0;
        }
        if (arg3 < 13 && arg4 < 13) {
            return ((b[arg3][arg4] >> 19) & 7) -
                   ((s32)(((b[arg1[0x15]][arg1[0x16]] >> 19) & 7) + ((b[arg2[0x15]][arg2[0x16]] >> 19) & 7)) >> 1);
        }
    }
    return 0;
}
