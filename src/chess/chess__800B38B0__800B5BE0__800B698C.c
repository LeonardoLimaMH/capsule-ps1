#include "ghidra.h"
#include "common.h"

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0__800B698C", func_800B698C);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0__800B698C", func_800B6B70);

void func_800B6D2C(u8 *arg0, u8 *arg1, s32 arg2) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern u8 func_800B7630();
    extern s32 func_800B6E24();
    u8 buf[0xA9];
    struct { u8 *p; s32 q; s32 f8; s32 fc; s32 f10; s32 f14; } s;
    struct { u8 a; u8 b; u8 c; u8 d; } t;
    s32 i;
    s32 x;
    s32 y;
    func_8001A998(buf, 0xA9);
    s.p = buf;
    s.q = D_801010B0[arg0[9]].f0;
    s.f10 = arg1[0x11];
    x = arg1[0x15];
    s.f8 = x;
    y = arg1[0x16];
    s.fc = y;
    s.f14 = 0;
    if (func_800B7630(arg0, arg2, x, y) == 0) {
        i = 0;
        do {
            t.a = arg1[0x15];
            t.b = arg1[0x16];
            t.c = i;
            t.d = 0;
            arg0[0x706] = 0;
            if (func_800B6E24(arg0, &s, &t) != 0) {
                return;
            }
            i++;
        } while (i < 4);
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0__800B698C", func_800B6E24);

void func_800B711C(u8 *arg0, u8 *arg1) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B7200();
    u8 buf[0xA9];
    struct { u8 *p; s32 q; s32 f8; s32 fc; s32 f10; s32 f14; } s;
    struct { u8 a; u8 b; u8 c; u8 d; } t;
    s32 i;
    func_8001A998(buf, 0xA9);
    s.p = buf;
    s.q = D_801010B0[arg0[9]].f0;
    s.f10 = arg1[0x11];
    s.f8 = arg1[0x15];
    s.fc = arg1[0x16];
    s.f14 = 0;
    i = 0;
    do {
        t.a = arg1[0x15];
        t.b = arg1[0x16];
        t.c = i;
        t.d = 0;
        arg0[0x706] = 0;
        if (func_800B7200(arg0, &s, &t) != 0) {
            return;
        }
        i++;
    } while (i < 4);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0__800B698C", func_800B7200);

INCLUDE_ASM("asm/chess/nonmatchings/chess__800B38B0__800B5BE0__800B698C", func_800B74BC);

s32 func_800B75C4(void *a, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *arg0 = a;
    arg0->e[arg0->f26].a = arg2;
    arg0->e[arg0->f26].b = arg1;
    arg0->f26++;
    if (arg0->f2 == arg2 && arg0->f3 == arg1 && arg0->f27 == arg3 + arg4) {
        return 1;
    }
    return 0;
}

u8 func_800B7630(u8 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    extern struct { s32 f0; u8 pad[0x30]; } D_801010B0[];
    extern s32 func_800B74BC();
    struct S { u8 pad0[2]; u8 f2; u8 f3; u8 pad4[4]; struct { u8 a; u8 b; } e[15]; u8 f26; u8 f27; };
    struct S *p = (struct S *)(arg0 + 0x6E0);
    s32 q = D_801010B0[arg0[9]].f0;
    if (*(u8 *)((u32)arg0 + arg1 + 0xE) == 1) {
        arg3++;
    } else {
        arg3--;
    }
    if (func_800B74BC(p, q, arg3, arg2, arg1 & 0xFF, 0) != 0 &&
        p->f2 == arg2 && p->f3 == arg3) {
        p->e[p->f26].a = arg2;
        p->e[p->f26].b = arg3;
        p->f26++;
        return 1;
    }
    return 0;
}
