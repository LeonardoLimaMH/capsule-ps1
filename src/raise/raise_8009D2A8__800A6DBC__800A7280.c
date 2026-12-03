#include "common.h"

u16 func_800A7280(s32 a, s32 b)
{
    typedef struct {
        s16 unk[10][3];
    } Struct_D_800ED504;
    extern Struct_D_800ED504 D_800ED504[];
    s32 i = 0;
    s32 neg = -1;
    Struct_D_800ED504 *base;
    u32 q;
    s16 *p;

    a &= 0xffff;
    base = D_800ED504;
    q = (u32)&base[a];
    p = (s16 *)(((u16)b * 6) + q);
    do {
        if (*p != neg) goto out;
        i++;
        p++;
    } while (i < 3);
out:
    return i;
}

extern u8 D_800916E8[];
extern s16 D_800EC588[][17];

extern s16 D_800ECB84[][17];

u16 func_800A72E0(s32 a, s32 b)
{
    typedef struct {
        s16 unk[10][3];
    } Struct_D_800ED2AC;
    extern Struct_D_800ED2AC D_800ED2AC[];
    s32 i = 0;
    s32 neg = -1;
    Struct_D_800ED2AC *base;
    u32 q;
    s16 *p;
    u16 last;

    a &= 0xffff;
    base = D_800ED2AC;
    q = (u32)&base[a];
    p = (s16 *)(((u16)b * 6) + q);
    do {
        s16 v = *p;
        last = *(volatile u16 *)p;
        if (v != neg) goto out;
        i++;
        p++;
    } while (i < 3);
out:
    return last;
}

void func_800A7340(s32 arg0, s32 arg1)
{
    typedef struct {
        u8 pad0[0x9E];
        u16 unk9E;
        u8 padA0[0x1E];
        s16 unkBE;
        u8 padC0[4];
        s32 unkC4, unkC8, unkCC;
        s16 unkD0, unkD2, unkD4, unkD6, unkD8, unkDA;
        s16 unkDC, unkDE, unkE0, unkE2, unkE4, unkE6;
    } Entry;
    extern u8 D_80091618[];
    extern u8 D_80063940[];
    extern s32 func_800D1548(void);
    if (func_800D1548() != 0) {
        u32 base = (u32)D_80091618;
        Entry *p = (Entry *)(base + (u16)arg0 * 0x1A8);
        u32 tab = (u32)D_80063940;
        u8 *src = (u8 *)(tab + (u16)arg1 * 0x3C);
        u32 value = src[0xB];
        p->unkBE = 0xFA;
        p->unk9E = value | 0x80;
        p->unkC4 = 0;
        p->unkC8 = 0;
        p->unkCC = 0;
        p->unkD0 = 0;
        p->unkD2 = 0x80;
        p->unkD4 = 0;
        p->unkD6 = 0;
        p->unkD8 = 0x80;
        p->unkDA = 0x80;
        p->unkDC = 0x80;
        p->unkDE = 0x80;
        p->unkE0 = 0x80;
        p->unkE2 = 0x80;
        p->unkE4 = 0x80;
        p->unkE6 = p->unk9E >> 1;
    } else {
        u32 base = (u32)D_80091618;
        Entry *p = (Entry *)(base + (u16)arg0 * 0x1A8);
        u32 tab = (u32)D_80063940;
        u8 *src = (u8 *)(tab + (u16)arg1 * 0x3C);
        u32 value = src[0xB];
        p->unkBE = 0xFA;
        p->unkC8 = 0;
        p->unkCC = 0;
        p->unkD0 = 0;
        p->unkD2 = 0;
        p->unkD4 = 100;
        p->unkD6 = 100;
        p->unkD8 = 0;
        p->unkDA = 0;
        p->unkDC = 0;
        p->unkDE = 0;
        p->unkE0 = 0;
        p->unkE2 = 0;
        p->unk9E = value | 0x80;
        p->unkE4 = 200;
        p->unkE6 = p->unk9E >> 1;
    }
}

void func_800A74C0(u16 a, u16 b)
{
    extern u8 D_80091618[];
    extern u16 D_800EBFF8[];
    u32 base = (u32)D_80091618;
    int off = a * 0x1A8;
    u32 tab = (u32)D_800EBFF8;
    u16 *s = (u16 *)(tab + b * 8);
    *(u16 *)(base + off + 0xE8) = s[0];
    *(u16 *)(base + off + 0xEA) = s[1];
    *(u16 *)(base + off + 0xEC) = s[2];
    *(u16 *)(base + off + 0xEE) = s[3];
}
