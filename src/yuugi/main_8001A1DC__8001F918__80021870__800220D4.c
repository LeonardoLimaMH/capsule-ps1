#include "common.h"

#include "yuugi.h"

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

extern u8 *func_80015B3C();

extern void func_80015EF8(), func_800227D4(), func_800161C4();

extern s32 func_80019F30();

extern u8 D_8008ED68[];

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

s32 func_800220D4(u8 *p, s32 a1, s32 a2, s32 mode) {
    extern u8 D_8008F702[];
    extern void func_800158C4(u32);
    extern s32 func_80020458(void *), func_80020464(void *);
    extern void func_80022700(u8 *);
    extern void func_8001E388(void);
    extern s32 *func_8001E284(void);
    extern void func_8001E2BC(void *, s32, s32, s32, s32, s32);
    s32 ret = 0;

    if (*D_8008F702 == 1) {
        if (p[0x12] != 0 && mode != 3) {
            func_800158C4(*(s16 *)(p + 0x1C));
        }
        return 0;
    }

    switch (p[0x10]) {
    case 0:
        if (mode == 0 && func_80020458(p) == 0) {
            goto reset;
        }
        if (mode == 3 && func_80020464(p) == 0) {
            goto reset;
        }
        if (mode == 2 && func_80020458(p) == 0) {
            u8 *state = p + 0x10;
            s32 allowed;
            if (*(s32 *)(state + 0x14) == 0x1A) {
                switch (*(s32 *)(state + 0x18)) {
                case 0:
                case 1:
                case 3:
                case 7:
                case 8:
                case 9:
                case 30:
                case 31:
                case 32:
                case 35:
                    allowed = 1;
                    break;
                default:
                    allowed = 0;
                    break;
                }
            } else {
                allowed = 0;
            }
            if (allowed == 0) {
            reset:
                *(s32 *)(p + 0x14) = 0;
                *(s32 *)(p + 0x24) = 0;
                *(s32 *)(p + 0x28) = 0;
                p[0x12] = 0;
                return 1;
            }
        }
        func_80021BB4(p, a1, a2, mode);
        if (mode == 3) {
            u8 *obj;
            register u32 flags30 asm("v1");
            register u32 flags38 asm("v0");
            register u32 clear asm("a0");
            register s32 height asm("v0");

            obj = func_80015B3C(func_80022700, func_800161C4, 2);
            func_80015EF8(obj);
            do {
                *(s32 *)(obj + 0x18) = func_80019F30(0x6000E, 0x7E);
                H(0x46) = 0x98;
            } while (0);
            height = 4;
            do {
                flags30 = W(0x30);
                clear = ~0x30U;
            } while (0);
            H(0x4E) = height;
            do {
                flags38 = W(0x38);
            } while (0);
            flags30 &= clear;
            flags38 |= 1;
            flags30 |= 0x20;
            W(0x38) = flags38;
            flags38 |= 0x40;
            flags38 &= clear;
            W(0x30) = flags30;
            W(0x38) = flags38;
        }
        goto advance;
    case 1: {
        register u8 *state asm("a1") = p + 0x10;
        register u32 timer asm("a0") = *(u16 *)(state + 0xE);
        register u32 remaining asm("v1");
        register u32 offset asm("v0");
        register u32 next asm("v0");
        u8 *game;

        state[2] = 1;
        offset = timer << 1;
        do {
            remaining = timer;
        } while (0);
        offset += timer;
        *(s16 *)(state + 0xC) = offset;
        if (remaining == 0) {
            goto advance;
        }
        game = D_8008ED68;
        if (game[0x103] >= 2U) {
            next = remaining - game[0x103];
        } else {
            next = remaining - 1;
        }
        *(u16 *)(state + 0xE) = next;
        break;
    }
    case 2: {
        u8 *state = p + 0x10;
        func_8001E388();
        *(s32 **)(state + 0x10) = func_8001E284();
        func_8001E2BC(*(s32 **)(state + 0x10), *(s32 *)(state + 4), -0x50, 0x38, 0, 2);
        *(u16 *)(state + 0xE) = 0;
        goto advance;
    }
    case 3:
        func_80021EA8(p, a1, a2, mode);
        break;
    case 4: {
        register u8 *state asm("a0") = p + 0x10;
        register u32 timer asm("a1") = *(u16 *)(state + 0xE);
        register u32 reachedLimit asm("v1");
        register u32 offset asm("v0");

        state[2] = 1;
        offset = timer << 1;
        do {
            reachedLimit = *(u16 *)(state + 0xE);
        } while (0);
        offset += timer;
        *(s16 *)(state + 0xC) = offset;
        do {
            reachedLimit = reachedLimit < 0x20U;
            reachedLimit ^= 1;
        } while (0);
        if (reachedLimit) {
            goto advance;
        }
        {
            u8 *game = D_8008ED68;
            u16 current = *(u16 *)(p + 0x1E);
            u16 next;
            if (game[0x103] >= 2U) {
                next = current + game[0x103];
            } else {
                next = current + 1;
            }
            *(u16 *)(p + 0x1E) = next;
            break;
        }
    }
    advance:
        p[0x10]++;
        break;
    case 5:
        ret = 1;
        *(s32 *)(p + 0x14) = 0;
        *(s32 *)(p + 0x24) = 0;
        *(s32 *)(p + 0x28) = 0;
        p[0x12] = 0;
        break;
    }

    if (p[0x12] != 0 && mode != 3) {
        func_800158C4(*(s16 *)(p + 0x1C));
    }
    return ret;
}

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))

#define H(o) (*(s16 *)(obj + (o)))

#define W(o) (*(u32 *)(obj + (o)))
