#include "common.h"

extern u8 D_800916E8[];
extern s16 D_800EC588[][17];
extern s16 D_800ECB84[][17];

s32 func_800A7F20(s32 a0) {
    typedef struct {
        u16 id;
        u8 pad2[0xB8];
        s16 unkBA;
        u8 padBC[0x2];
        s16 unkBE;
        u8 padC0[0x12];
        s16 unkD2[8];
        u8 padE2[0x1A8 - 0xE2];
    } Mon1A8;
    typedef struct {
        u8 pad0[0x11];
        u8 unk11;
        u8 pad12[0x3C - 0x12];
    } MonInfo3C;
    typedef union {
        s16 s[15];
        u16 u[15];
    } RowEC7A8;
    typedef struct {
        RowEC7A8 r0;
        RowEC7A8 r1;
        RowEC7A8 r2;
        RowEC7A8 r3;
    } TabEC7A8;
    extern Mon1A8 D_80091618[];
    extern MonInfo3C D_80063940[];
    extern TabEC7A8 D_800EC7A8;
    extern s32 func_800E6A1C(u16, s16);

    s32 sum = 0;
    Mon1A8 *base = D_80091618;
    s32 off = (u16)a0 * 0x1A8;
    register u8 *p_d2 asm("v1") = (u8 *)base + 0xD2;
    register s16 *pv asm("a3") = (s16 *)(off + p_d2);
    register u8 s2 asm("s2") = D_80063940[((Mon1A8 *)(off + (u8 *)base))->id].unk11;
    register s16 i asm("a2");
    s16 r;
    s32 v;
    register s32 d;
    u16 k;
    Mon1A8 *e;

    i = 2;
    {
        register s16 next asm("v0");
        do {
            if ((u16)(i - 3) < 2) {
                sum += D_800EC7A8.r3.s[i] * (0xFF - *pv);
            } else {
                sum += D_800EC7A8.r3.u[i] * *(u16 *)pv;
            }
            next = i + 1;
            i = next;
            pv++;
        } while (next < 8);
    }
    r = (s16)sum / 100;
    r = r / 51;
    if (r >= 5) {
        r = 4;
    }
    k = a0;
    v = func_800E6A1C(k, r);
    {
        Mon1A8 *base2 = D_80091618;
        e = &base2[k];
    }
    d = e->unkBE;
    e->unkBA = v;
    if (d < 200) {
        e->unkBA = v - 1;
        if (d < 100) {
            e->unkBA = v - 2;
        }
    } else if (d < 301) {
        e->unkBA = v + 1;
    } else {
        e->unkBA = v - 1;
        if (d >= 401) {
            e->unkBA = v - 2;
        }
    }
    {
        register Mon1A8 *base3 = D_80091618;
        Mon1A8 *f = &base3[(u16)a0];
        if (f->unkBA < 0) {
            f->unkBA = 0;
        }
        {
            register u16 old asm("v0") = f->unkBA;
            f->unkBA = s2 + old;
        }
        if (f->unkBA >= 10) {
            f->unkBA = 9;
        }
        return f->unkBA;
    }
}
