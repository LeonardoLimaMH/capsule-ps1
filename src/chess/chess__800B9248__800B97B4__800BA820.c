#include "common.h"
#include "ghidra.h"
extern void func_800BA4E0();


void func_800BA820(u8 *p) {
    extern u16 D_8008EE4C[];
    extern u16 D_8008EE50[];
    extern u8 D_8008EE6A[];
    extern void func_800125D8(void);
    extern void func_80012604(s32);
    extern void func_80012628(void);
    extern s32 func_800125AC(s32);
    extern void func_8001A998(void *, s32);
    extern void func_80034AB0(s32);
    extern void func_800A3FC0(u8 *, s32, s32, void *);
    extern void func_800A41C4(void *);
    extern s32 func_800A835C(u8 *, s32);
    extern void func_800A903C(u8 *, u8 *, s32, s32);
    extern s32 func_800B2ABC(u8 *, s32, u8 *, u8 *);
    extern s32 func_800B9020(u8 *, u8 *, s32);
    extern void func_800B9298(u8 *);
    extern void func_800B9684(u8 *);
    extern void func_800B9B88(u8 *);
    extern s32 func_800BB880(u8 *, u8 *, u8 *);
    extern s32 func_800BB8BC(u8 *, u8 *, u8 *);
    extern s32 func_800BB910(u8 *, u8 *, u8 *, s32, s32);
    extern s32 func_800C7F74(u8 *);
    extern s32 func_800C7FDC(u8 *, u8 *, s32, s32);
    extern s32 func_800CAF74(u8 *);
    s32 res;

    switch (*D_8008EE4C) {
    case 0: {
        s32 c = p[0xbca];
        s32 i = (p + c)[0xbcb];
        u8 *base = p + 0x5d0;
        u8 *x;
        s32 one = 1;

        func_8001A998(p + 0xcdc, 6);
        func_800CAF74(p + 0xc00);
        base[0x7a7] = 0;
        func_800A3FC0(p, c, i, func_800A41C4);
        base[0x615] = one;
        base[0x7a8] = func_800B9020(p, base, c);
        x = base + (i * 0x7c + c * 0x2e8);
        x[0x2f] = 0x81;
        x[0x3b] = 0;
        base[0x610] = 3;
        base[0x619] = one;
    proximo:
        func_800125D8();
        break;
    }
    case 1:
        func_800B9298(p);
        break;
    case 2:
        func_800B9684(p);
        break;
    case 3:
        func_800B97B4(p);
        goto proximo;
    case 4: {
        u8 *base = p + 0x5d0;
        s32 c = base[0x5fa];
        u8 *y_base = base + ((1 - c) * 0x2e8 + 0x18);
        s32 o = base[0x70c];
        u8 *bc = base + c;
        u8 *y = y_base + o * 0x7c;
        u8 *x = base + (c * 0x2e8 + 0x18) + bc[0x5fb] * 0x7c;

        res = func_800B2ABC(p, 0, x, y);
        goto testa_resultado;
    }
    case 5:
        func_800B9990(p);
        break;
    case 6:
        func_800B9B88(p);
        break;
    case 7:
        func_800B9E8C(p);
        break;
    case 8:
        func_800B9F9C(p);
        break;
    case 9: {
        u8 *base = p + 0x5d0;
        s32 c = base[0x5fa];
        u8 *y = base + ((1 - c) * 0x2e8 + 0x18) + base[0x70c] * 0x7c;

        switch (*y) {
        case 3:
            res = func_800BB880(p, base, y);
            goto testa_resultado;
        case 0x59:
            res = func_800BB8BC(p, base, y);
            goto testa_resultado;
        }
        break;
    }
    case 10:
        func_800BA108(p);
        break;
    case 11: {
        u8 *base = p + 0x5d0;
        s32 c = base[0x5fa];
        s32 o = base[0x70c];
        register u8 *contador asm("v1");
        register s32 valor asm("v0");

        if (base[0x720] == 0) {
            break;
        }
        valor = 1;
        do {
            contador = p + 0xbdb;
        } while (0);
        contador -= c;
        base[0x70d] = valor;
        valor = *contador + 1;
        *contador = valor;
        if ((u8)valor >= 5) {
            func_80034AB0(5);
            func_800A903C(p, base, 1 - c, o);
            func_80012604(0xc);
        } else {
            func_80034AB0(0x50);
            func_80012604(0xe);
        }
        break;
    }
    case 12:
        func_800BA274(p);
        break;
    case 13: {
        u8 *base = p + 0x5d0;
        s32 one = 1;
        s32 c = base[0x5fa];
        s32 o = base[0x70c];
        s32 n = one - c;
        u8 *y = base + (n * 0x2e8 + 0x18) + o * 0x7c;

        if (*y != 0x28) {
            break;
        }
        res = func_800BB910(p, base, y, n, o);
    testa_resultado:
        if (res != 0) {
            goto proximo;
        }
        break;
    }
    case 14:
        func_800BA3C4(p);
        break;
    case 15:
        ((void (*)())func_800BA4E0)(p, p[0xbca], 0);
        break;
    case 16: {
        u8 *base = p + 0x5d0;
        s32 fase = *D_8008EE50;
        switch (fase) {
        case 0:
            if (func_800C7F74(base) == 0) {
                goto proximo;
            }
            goto avanca;
        case 1 ... 10:
            if (func_800C7FDC(p, base, (fase - 1) / 5, (fase - 1) % 5) == 0) {
                break;
            }
        avanca:
            func_80012628();
            break;
        case 11:
            goto proximo;
        }
        break;
    }
    case 17: {
        u8 *base = p + 0x5d0;
        s32 c = base[0x5fa];
        s32 o = base[0x70c];
        s32 i = (base + c)[0x5fb];
        s32 n;
        u8 *x;
        u8 *y;

        *D_8008EE6A = 0;
        x = base + (c * 0x2e8 + 0x18) + i * 0x7c;
        n = 1 - c;
        base[0x614] = 0;
        y = base + (n * 0x2e8 + 0x18) + o * 0x7c;
        x[0x25] = func_800A835C(p, c);
        y[0x25] = func_800A835C(p, n);
        func_800125AC(10);
        break;
    }
    }
}
