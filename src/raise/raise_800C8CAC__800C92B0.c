#include "common.h"


static inline void Raise_SetC92B0(s32 *a, s32 n, u8 *o) {
    s32 flags;
    func_80015CD0(o + 0x14, func_80019F30(a[0] | 0x70000, a[6] + n), 0);
    *(s16 *)(o + 0x66) = 0;
    *(s32 *)(o + 0x7C) = n;
    flags = *(s32 *)(o + 0x30) & ~0x1C0;
    *(s32 *)(o + 0x30) = (flags & ~0x30) | 0x10;
}

void func_800C92B0(void) {
    typedef struct {
        u8 pad[0x20];
        u32 unk20;
        u8 pad2[0x18];
    } Entry3C;
    extern Entry3C D_80063940[];
    extern u8 D_80091618[];
    extern s32 D_800EE650[], D_800EE670[], D_800EE690[];
    extern u8 D_80100F38[];
    extern s32 func_800B1260(void);
    register u8 *base asm("v1");
    u16 k;
    u16 id;
    u8 *p;
    u8 *o;
    u8 *slot;
    s32 n;
    s32 *a;
    s32 kind;

    k = func_800B1260();
    base = D_80091618;
    id = *(u16 *)(base + k * 0x1A8);
    p = D_80100F38 + k * 0x79C;
    if (*(s16 *)(p + 0x2BA) == 0xE) {
        kind = (D_80063940[id].unk20 >> 15) & 0xF;
        switch (kind) {
        case 0: a = D_800EE650; n = 0x11; break;
        case 1: a = D_800EE670; n = 0xE; break;
        case 2:
        default: a = D_800EE690; n = 0xD; break;
        }
        slot = p + *(s16 *)(p + 0x2BA) * 4;
        o = *(u8 **)(slot + 0x258);
        Raise_SetC92B0(a, n, o);
    } else if (*(s16 *)(p + 0x2BA) == 0xC && ((D_80063940[id].unk20 >> 15) & 0xF) == 1) {
        a = D_800EE670;
        n = 0xB;
        {
            s32 flags;
            register s32 mask asm("v1") = 0x70000;
            s32 x = ((volatile s32 *)a)[0] | mask;
            s32 y = ((volatile s32 *)a)[6] + n;
            o = *(u8 * volatile *)(p + 0x288);
            func_80015CD0(o + 0x14, func_80019F30(x, y), 0);
            *(s16 *)(o + 0x66) = 0;
            *(s32 *)(o + 0x7C) = n;
            flags = *(s32 *)(o + 0x30) & ~0x1C0;
            *(s32 *)(o + 0x30) = (flags & ~0x30) | 0x10;
        }
    }
}
