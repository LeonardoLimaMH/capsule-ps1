#include "common.h"

typedef struct {
    s16 unk_0;
    s16 unk_2;
    u16 idx;
    u16 cnt;
    s16 unk_8;
    s16 a[32];
    s16 b[32];
    s16 c[32];
} D_80100E60_t;

extern D_80100E60_t D_80100E60;
extern u8 D_80100F38[];
extern s32 func_800B1260(s32);
extern s32 func_800E1820(s32);
extern s32 func_800E17F8(s32);
extern void func_800C0EE8(s32, s16, s16);

INCLUDE_ASM("asm/raise/nonmatchings/raise_800C0898", func_800C0898);

void func_800C0BC8(s16 a0, s16 a1, s16 a2) {
    D_80100E60_t *d = &D_80100E60;
    u16 i = d->idx;
    s16 c = d->cnt + 1;
    d->cnt = c;
    d->cnt = c % 32;
    d->a[(s16)i] = a0;
    d->b[(s16)i] = a1;
    d->c[(s16)i] = a2;
    if ((s16)i != 31) {
        d->idx = i + 1;
    } else {
        d->idx = 0;
    }
}

void func_800C0C40(void) {
    func_800C0C98();
}

void func_800C0C60(void) {
    func_800C0CF0();
    func_800C0D48();
    func_800C0DD4();
    func_800C0C98();
}

#include "common.h"

void func_800C0C98(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_80012A20(func_80019F30(0x2000E, var_s0 + 0xF), 1, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 6);
}

#include "common.h"

void func_800C0CF0(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_80012A20(func_80019F30(0x5000F, var_s0), 1, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 0xA);
}

#include "common.h"

void func_800C0D48(void) {
    s32 var_s0;
    s32 var_s0_2;

    var_s0 = 0;
    do {
        func_80012A20(func_80019F30(0x2000F, var_s0), 1, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 0x1C);
    var_s0_2 = 0;
    do {
        func_80012A20(func_80019F30(0x2000E, var_s0_2 + 0x1A), 1, 0, 0);
        var_s0_2 += 1;
    } while (var_s0_2 < 5);
}

void func_800C0DD4(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_800284C8(0xF, var_s0);
        var_s0 += 1;
    } while (var_s0 < 0xA);
}

void func_800C0E14(void) {

}

void func_800C0E1C(s32 a0, s32 a1, s32 a2) {
    u16 k = func_800B1260(a0);
    if (k != 0xFFFF) {
        if (func_800E1820(k) != 0 || func_800E17F8(k) == 0) {
            func_800C0EE8(a0, (s16)a1, (s16)a2);
        } else {
            u8 *p = D_80100F38 + k * 0x79C;
            *(s16 *)(p + 0x2C0) = a1;
            *(s16 *)(p + 0x2C2) = a2;
            *(s16 *)(p + 0x2C8) = 1;
        }
    }
}

void func_800C0EE8(s32 a0, s16 a1, s16 a2) {
    extern s32 D_800F0C94[];
    extern void func_800C17D8(s32);
    extern void func_800E194C(s32, s32, s16, s16, s32);
    s32 k = func_800B1260(a0);
    s32 v;
    register const s32 *base asm("v1");
    const s32 *p;

    if ((u16)k == 0xFFFF) {
        return;
    }

    switch (a1) {
    case 0:
        v = D_800F0C94[0];
        func_800C17D8(a0);
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        base = D_800F0C94;
        p = base + a2;
        v = p[1];
        break;
    case 5:
        base = D_800F0C94;
        p = base + a2;
        v = p[0x17];
        func_800C17D8(a0);
        break;
    case 6:
    default:
        base = D_800F0C94;
        p = base + a2;
        v = p[0x25];
        break;
    }

    func_800E194C(a0, (u16)k, a1, a2, v);
}
