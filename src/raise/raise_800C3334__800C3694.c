#include "common.h"

extern u8 D_80100F38[];

extern s32 func_800B1260(s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))

extern s32 func_800CE128(s32), func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32);


/* stub-ret: mixed */
extern u8 D_80100F38[];

extern s32 func_800B1260(s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))

extern s32 D_8008ED80[];

extern s32 func_800D06D4(s32, s32);

extern void func_800CE164(s32), func_800CE204(s32, s32);


/* stub-ret: mixed */
extern u8 D_80100F38[];

extern s32 func_800B1260(s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))

extern s32 func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32);

#define RAISE_DIRECTION(direction, dx, dy) \
    switch (direction) { \
    case 0: (dx) = 1; (dy) = 0; break; \
    case 1: (dx) = 1; (dy) = -1; break; \
    case 2: (dx) = 0; (dy) = -1; break; \
    case 3: (dx) = -1; (dy) = -1; break; \
    case 4: (dx) = -1; (dy) = 0; break; \
    case 5: (dx) = -1; (dy) = 1; break; \
    case 6: (dx) = 0; (dy) = 1; break; \
    case 7: default: (dx) = 1; (dy) = 1; break; \
    }

s32 func_800C3694(u8 *arg0, s32 arg1) {
    extern u8 D_80063940[], D_80091618[];
    extern s32 D_800EE9B8[];
    extern s16 D_800F0748[], D_800F0750[], D_800F0758[], D_800F07D0[];
    extern void func_800CE638(u8 *, s32);
    extern void func_800CE87C(), func_800CEAC0();
    extern void func_800CEC68(s32, s32, s32);
    extern s32 func_800D1548(void);
    extern s32 func_800D3CB0(s32), func_800D3BD8(s32);
    extern s32 func_800D3F88(s32, s32, s32);
    extern s32 func_800CF304(s32), func_800CF4BC(s32, s32, s32);
    extern s32 func_800D2B34(s32);
    extern void func_800CC1FC(s32, s32, s32);
    extern void func_800D0730(void *, s16, s16, s16);
    register u8 *obj asm("s5") = arg0;
    register s32 side asm("s3") = arg1;
    s32 player = func_800B1260(side);
    s32 idx = (u16)player;
    u8 *p = D_80100F38 + idx * 0x79C;
    s32 one = 1;
    register s32 x asm("s6");
    register s32 y asm("s7");
    register s32 destX asm("t1");
    s32 phase;
    register s32 destY asm("t0");
    register s32 subphase asm("v1");
    register s32 result asm("v0");
    s32 dx, dy, dir;
    s32 offset, countdown;
    register s32 callSide asm("a0");
    register s32 callDir asm("a1");
    register s32 callMode asm("a2");
    register u16 *slot asm("a1");
    register s32 monster asm("a0");
    register u8 *monsterBase asm("v1");
    register s32 chosen asm("a1");
    register s32 posOrArg asm("a0");

    do {
        x = PS16(0x332);
        y = PS16(0x334);
        destX = PS16(0x336);
    } while (0);
    phase = PS16(0x344);
    destY = PS16(0x338);

    switch (phase) {
    case 0:
        P16(0x344) = one;
        func_800CE638(obj, side);
        break;
    case 1:
        P16(0x344) = 2;
        P16(0x342) = 0;
        func_800CE638(obj, side);
        break;
    case 2:
        subphase = PS16(0x342);
        switch (subphase) {
        case 0:
            func_800CEC68(side, x, y);
            P16(0x324) = P16(0x326);
            P16(0x32A) = P16(0x32C);
            if (func_800D1548() != one) {
                if (PS16(0x37E) != 0) {
                    result = func_800D3CB0(side);
                    do { P16(0x326) = result; } while (0);
                    dir = (s16)result;
                    RAISE_DIRECTION((s16)dir, dx, dy);
                    P16(0x336) = P16(0x332) + dx;
                    {
                        register s32 row asm("v1") = P16(0x334) + dy;
                        P16(0x338) = row;
                        {
                            register s32 base asm("v0") = PS16(0x336) * 8;
                            base -= 9;
                            row += base;
                        }
                        P16(0x32C) = row;
                    }
                    if ((s16)func_800D3F88(side, dx, dy) == 0xFF) {
                        P16(0x37E) = 1;
                    } else {
                        P16(0x37E) = 2;
                    }
                    goto prepare;
                }
                if (func_800D3BD8(side) != 0 && *(u16 *)(D_80091618 + idx * 0x1A8) == 4) {
                    if (PS16(0x228) != one && ((func_800202A4(100) + *D_8008ED80) & 1)) {
                        result = func_800D3CB0(side);
                        do { P16(0x326) = result; } while (0);
                        dir = (s16)result;
                        if ((s16)dir == -1) {
                            goto cancelSpecial;
                        }
                        RAISE_DIRECTION((s16)dir, dx, dy);
                        P16(0x336) = P16(0x332) + dx;
                        {
                            register s32 row asm("v1") = P16(0x334) + dy;
                            P16(0x338) = row;
                            {
                                register s32 base asm("v0") = PS16(0x336) * 8;
                                base -= 9;
                                row += base;
                            }
                            P16(0x32C) = row;
                        }
                        if ((s16)func_800D3F88(side, dx, dy) == 0xFF) {
                            P16(0x37E) = 2;
                            P32(0x798) = (P32(0x798) & ~3) | 1;
                        } else {
                            P16(0x37E) = 0;
                        }
                        goto prepare;
                    } else {
                        result = func_800CF304(side);
                        do { *(volatile u16 *)(p + 0x326) = result; } while (0);
                        dir = (s16)result;
                        if ((s16)dir == -1) {
cancelSpecial:
                            P16(0x342) = 3;
                            P16(0x326) = P16(0x324);
                            func_800CE638(obj, side);
                            P16(0x37E) = 0;
                            break;
                        }
                        callSide = side;
                        callDir = PS16(0x326);
                        callMode = 1;
                        P16(0x37E) = 0;
                        goto setDestination;
                    }
                } else {
                    result = func_800CF304(side);
                    do { P16(0x326) = result; } while (0);
                    callDir = (s16)result;
                    callSide = side;
                    if (callDir == -1) {
                        goto cancel;
                    }
                    callMode = 1;
                    goto setDestination;
                }
            } else {
                result = func_800CF304(side);
                do { P16(0x326) = result; } while (0);
                callDir = (s16)result;
                callSide = side;
                if (callDir == -1) {
cancel:
                    P16(0x342) = 3;
                    P16(0x326) = P16(0x324);
                    func_800CE638(obj, side);
                    break;
                }
            }
            callMode = 1;
setDestination:
            P16(0x32C) = func_800CF4BC(callSide, callDir, callMode);
prepare:
            PS16(0x328) = func_800D06D4(PS16(0x324), PS16(0x326));
            P16(0x342) = 1;
            func_800CE638(obj, side);
            func_800CDFDC(side);
            break;
        case 1:
            if ((*D_8008ED80 & 3) == 3) {
                if (PS16(0x328) == 0) {
                    s32 movement = PS16(0x37E);
                    if (movement == phase) {
                        offset = func_800CE128(PS16(0x326));
                        func_800CE4B8(side, (s32)obj, *D_800F0758 + offset, 0);
                    } else if (movement == one) {
                        if (func_800D2B34(side) == one) {
                            register s32 baseMessage asm("v0");
                            register s32 quadrant asm("a2");
                            register s32 objArg asm("a1");
                            register s32 sideArg asm("a0");
                            quadrant = PS16(0x326);
                            baseMessage = *D_800F0750;
                            objArg = (s32)obj;
                            if (quadrant < 0) {
                                quadrant += 3;
                                sideArg = side;
                            } else {
                                sideArg = side;
                            }
                            quadrant >>= 2;
                            quadrant = baseMessage + quadrant;
                            func_800CE4B8(sideArg, objArg, quadrant, 0);
                        } else {
                            func_800CE4B8(side, (s32)obj, *D_800F07D0, 0);
                        }
                    } else {
                        offset = func_800CE128(PS16(0x326));
                        func_800CE4B8(side, (s32)obj, *D_800F0748 + offset, 0);
                    }
                    countdown = 50 / (PS16(0x374) + 1);
                    P16(0x328) = countdown;
                    P16(0x220) = countdown;
                    func_800CED80(side, PS16(0x32A), PS16(0x32C));
                    P16(0x342) = 2;
                } else {
                    func_800CE164(side);
                    func_800CE204(side, (s32)obj);
                }
            }
            func_800CE87C(obj, side, x, y);
            break;
        case 2:
            func_800CEAC0(obj, side, x, y, destX, destY);
            phase = PS16(0x37E);
            if (phase == one && func_800D2B34(side) == phase) {
                u8 *slots;
                register u8 *entry asm("v0");
                do { slots = D_80091618; } while (0);
                slot = (u16 *)(idx * 0x1A8 + slots);
                monsterBase = D_80063940;
                monster = *slot;
                entry = monster * 0x3C + monsterBase;
                if (*(u16 *)(obj + 0x20) == ((*(s32 *)(entry + 0x24) & 0x1F) - 2) &&
                    *(s16 *)(obj + 0x24) == 0) {
                    chosen = *(volatile u16 *)slot;
                    posOrArg = side;
                    goto select;
                } else {
                    do { monsterBase = D_80063940; } while (0);
                    entry = monster * 0x3C + monsterBase;
                    if (*(u16 *)(obj + 0x20) == (((*(u32 *)(entry + 0x24) >> 5) & 0x1F) - 2) &&
                        *(s16 *)(obj + 0x24) == 0) {
                        register u8 *slotsAgain asm("a1");
                        register s32 playerIndex asm("v1");
                        posOrArg = side;
                        do { slotsAgain = D_80091618; } while (0);
                        playerIndex = (u16)player;
                        chosen = *(u16 *)(playerIndex * 0x1A8 + slotsAgain);
select:
                        func_800CC1FC(posOrArg, chosen, 0);
                    }
                }
            }
            if (PS16(0x328) <= 0) {
                func_800CF290(side);
                P16(0x328) = 1;
                P16(0x342) = 3;
            } else {
                P16(0x328)--;
                func_800CF13C(side);
            }
            break;
        case 3:
            func_800CE638(obj, side);
            if (PS16(0x328) <= 0) {
                func_80025EF8(side);
                if (PS16(0x37E) != phase) {
                    posOrArg = (s32)(p + 0x1CC);
                    goto finishMove;
                }
                if ((s16)func_800D3F88(side, 0, 0) != 0xFF) {
                    posOrArg = (s32)(p + 0x1CC);
                    goto finishMove;
                }
                func_80034AB0(0x4B);
                posOrArg = (s32)(p + 0x1CC);
finishMove:
                P16(0x344) = 3;
                P16(0x342) = 0;
                D_800EE9B8[1 - side] = 0;
                func_800D0730((void *)posOrArg, (s16)(P16(0x336) - 1), (s16)(P16(0x338) - 1), 0);
            } else {
                P16(0x328)--;
            }
            break;
        }
        break;
    default:
        func_800CE638(obj, side);
        if (PS16(0x37E) != 0) {
            if ((s16)func_800D3F88(side, 0, 0) != 0xFF) {
                P16(0x37E) = 0;
                P32(0x798) = (P32(0x798) & ~3) | 2;
            }
            if (PS16(0x37E) == 0) {
                goto advance;
            }
        } else {
advance:
            P32(0x2BC)++;
        }
        P16(0x344) = 0;
        break;
    }
    return P32(0x2BC);
}


/* stub-ret: mixed */
extern u8 D_80100F38[], D_80091618[];

extern s32 func_800B1260(s32), func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32), func_800CB438(s32, s32, s32, s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))


/* stub-ret: mixed */
extern u8 D_80100F38[], D_80091618[];

extern s32 func_800B1260(s32), func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32), func_800CB438(s32, s32, s32, s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))


/* stub-ret: mixed */
extern u8 D_80100F38[], D_80091618[];

extern s32 func_800B1260(s32), func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32), func_800CB438(s32, s32, s32, s32);

#define P32(o) (*(s32 *)(p + (o)))

#define P16(o) (*(u16 *)(p + (o)))

#define PS16(o) (*(s16 *)(p + (o)))

extern u8 D_80100F38[], D_80091618[], D_80063940[];

extern s16 D_800F0758[];

extern s32 func_800B1260(s32), func_800CE128(s32), func_80015E60(s32);

extern void func_800CE4B8(s32, s32, s32, s32), func_800CC1FC(s32, s32, s32);
