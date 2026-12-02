#include "common.h"
void func_800AAE64(void *arg0) {
    typedef struct {
        u8 id;
        u8 unk1[8];
        u8 unk9[5];
    } Entry14;
    typedef struct {
        u8 id;
        u8 unk1[8];
        u8 unk9[5];
        u8 padE[0x2B - 0xE];
        u8 unk2B;
        u8 unk2C;
        u8 pad2D[0x7C - 0x2D];
    } Unit7C;
    typedef struct {
        u8 pad0[4];
        u8 unk4[2];
        u8 pad6[0x50 - 6];
        Entry14 entries[2][50];
        u8 pad5C8[0x5D0 - (0x50 + 100 * 14)];
        u8 unk5D0;
        u8 pad5D1[0x5DC - 0x5D1];
        u8 unk5DC;
        u8 unk5DD;
        u8 pad5DE[0x5E8 - 0x5DE];
        Unit7C units[2][6];
    } S_80085428;
    typedef struct {
        u8 pad0[0x14];
        u32 pad14_lo : 5;
        u32 owned0 : 1;
        u32 owned1 : 1;
        u32 pad14_hi : 25;
        u8 pad18[0x3C - 0x18];
    } Entry3C;
    S_80085428 *p = arg0;
    extern u16 D_8008EE48[];
    extern u8 D_800B3D20[], D_800B3D24[];
    extern s32 D_800B3D30[], D_800B3D4C[], D_800B3D50[], D_800B3D54[];
    extern u16 D_800B3D26[], D_800B3D28[], D_800B3D2A[], D_800B3D2C[];
    extern u32 D_800B3D34[];
    extern Entry3C D_80063940[];
    extern char D_800B3A08[], D_800B39D8[], D_800B39FC[], D_800B3A00[], D_800B3A14[], D_800B3A20[];
    extern void func_800AB78C(void);
    extern s32 func_800AB8E8(s32, s32);
    extern s32 func_800ABBF8(s32, s32, s32, s32);
    extern s32 func_8001F1A8(s32, s32, s32, s32, s32, char *, s32, s32, s32);
    extern s32 func_80034AB0(s32);
    extern s32 func_80012578(void), func_80012544(s32), func_800125AC(s32);

    s32 r, v, k;
    s32 t;
    func_800AB78C();
    switch ((*D_8008EE48)) {
    case 0:
        if ((*D_800B3D20) == 0) {
            (*D_800B3D20) = 1;
            return;
        }
        v = --(*D_800B3D30);
        if (v >= 0) return;
        *(volatile u16 *)D_800B3D2C = 0;
        *(volatile u16 *)D_800B3D2A = 0;
        *(volatile u16 *)D_800B3D28 = 0;
        t = *(volatile u8 *)D_800B3D24;
        (*D_800B3D20) = 0;
        (*D_800B3D26) = 0;
        if (t) {
            func_800125AC(2);
            return;
        }
    advance:
        func_80012578();
        return;
    case 1:
        r = func_800AB8E8(0, (*D_800B3D50));
        (*D_800B3D50) = r;
        if (p->units[0][r].unk2B == 1) return;
        func_800ABBF8(0, r, -0x90, 0x10);
        if (!(*D_800B3D24)) return;
        func_800ABBF8(1, (*D_800B3D54), 0x10, 0x10);
        return;
    case 2:
        r = func_800AB8E8(1, (*D_800B3D54));
        (*D_800B3D54) = r;
        if (p->units[1][r].unk2B == 1) return;
        func_800ABBF8(1, r, 0x10, 0x10);
        if ((*D_800B3D24)) return;
        func_800ABBF8(0, (*D_800B3D50), -0x90, 0x10);
        return;
    case 3:
        if (!(*D_800B3D20)) return;
        func_8001F1A8(-0x3C, 0x18, 0, 1, 0, D_800B3A08, 1, 5, 2);
        func_8001F1A8(-0x3C, 0x28, 0, 1, 0, D_800B39D8, 1, 9, 2);
        func_8001F1A8(-0x2C, 0x40, (*D_800B3D4C) == 0 ? 3 : 0, 1, 0, D_800B39FC, 1, 2, 2);
        func_8001F1A8(4, 0x40, (*D_800B3D4C) ? 3 : 0, 1, 0, D_800B3A00, 1, 3, 2);
        if ((*D_800B3D34) & 0xA000) (*D_800B3D4C) ^= 1;
        if ((*D_800B3D34) & 0x20) {
            if ((*D_800B3D4C) == 0) {
                func_80034AB0(0x48);
                (*D_800B3D30) = 0x40;
                (*D_800B3D20) = 0;
                goto advance;
            }
        } else if (!((*D_800B3D34) & 0x40)) {
            return;
        }
        func_80034AB0(0x5D);
        (*D_800B3D20) = 0;
        if ((*D_800B3D24) != 0) {
            func_800125AC(1);
        } else {
            func_800125AC(2);
        }
        return;
    case 4:
        v = --(*D_800B3D30);
        if (v > 0) return;
        t = (*D_800B3D20);
        if (t == 0) {
            (*D_800B3D30) = 0;
            (*D_800B3D20) = 1;
            return;
        }
        if (t != 1) goto advance;
        (*D_800B3D30) = 0x40;
        (*D_800B3D20) = 2;
        return;
    case 5: {
        u8 t2 = p->units[0][*D_800B3D50].unk2C;
        u8 t1;
        u8 x;
        if (p->unk5D0 != 0) {
            register s32 *other asm("a0") = D_800B3D54;
            x = p->entries[0][(s8)t2].id;
            t1 = p->units[1][*other].unk2C;
            p->entries[0][(s8)t2].id = p->entries[1][(s8)t1].id;
            p->entries[1][(s8)t1].id = x;
            for (k = 0; k < 8; k++) {
                x = p->entries[0][(s8)t2].unk1[k];
                p->entries[0][(s8)t2].unk1[k] = p->entries[1][(s8)t1].unk1[k];
                p->entries[1][(s8)t1].unk1[k] = x;
            }
            for (k = 0; k < 5; k++) {
                x = p->entries[0][(s8)t2].unk9[k];
                p->entries[0][(s8)t2].unk9[k] = p->entries[1][(s8)t1].unk9[k];
                p->entries[1][(s8)t1].unk9[k] = x;
            }
            if (D_80063940[p->entries[1][(s8)t1].id].owned1 != 1) p->unk4[1]++;
            D_80063940[p->entries[1][(s8)t1].id].owned1 = 1;
        } else {
            p->entries[0][(s8)t2].id = p->units[1][*D_800B3D54].id;
            for (k = 0; k < 8; k++) p->entries[0][(s8)t2].unk1[k] = p->units[1][*D_800B3D54].unk1[k];
            for (k = 0; k < 5; k++) p->entries[0][(s8)t2].unk9[k] = p->units[1][*D_800B3D54].unk9[k];
        }
        if (D_80063940[p->entries[0][(s8)t2].id].owned0 != 1) p->unk4[0]++;
        D_80063940[p->entries[0][(s8)t2].id].owned0 = 1;
        func_80012544(8);
        return;
    }
    case 6:
        if (!(*D_800B3D20)) return;
        func_8001F1A8(-0x4B, 0x18, 1, 1, 0, D_800B3A14, 1, 5, 2);
        func_8001F1A8(-0x4B, 0x27, 1, 1, 0, D_800B3A20, 1, 0xA, 2);
        func_8001F1A8(-0x30, 0x40, (*D_800B3D4C) == 0 ? 3 : 0, 1, 0, D_800B39FC, 1, 2, 2);
        func_8001F1A8(4, 0x40, (*D_800B3D4C) ? 3 : 0, 1, 0, D_800B3A00, 1, 3, 2);
        if ((*D_800B3D34) & 0xA000) (*D_800B3D4C) ^= 1;
        if ((*D_800B3D34) & 0x20) {
            if ((*D_800B3D4C) == 0) {
                func_80034AB0(0x48);
                func_80012544(8);
                return;
            }
        } else if (!((*D_800B3D34) & 0x40)) {
            return;
        }
        func_80034AB0(0x5D);
        (*D_800B3D20) = 0;
        if ((*D_800B3D24) == 0) {
            func_800125AC(1);
        } else {
            func_800125AC(2);
        }
        return;
    }
    return;
}