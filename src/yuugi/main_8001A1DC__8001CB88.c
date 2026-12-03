#include "common.h"
#include "yuugi.h"

void func_8001CB88(void) {
    extern s16 D_8008F6C6[];
    (*D_8008F6C6) = 0;
}

s32 func_8001CB94(s32 ch) {
    extern u8 D_8008ED68[];
    extern s32 D_80078CDC, D_80078CE0, D_80078CE4, D_80078CE8;
    extern s32 D_80078CEC, D_80078CF0, D_80078CF4, D_80078CF8;
    extern s32 func_8004FE6C(s32), func_8004E2BC(s32), func_8004E2CC(s32), _card_clear(s32);
    u8 *base = D_8008ED68;
    s32 r;

    func_8004FE6C(D_80078CDC);
    func_8004FE6C(D_80078CE0);
    func_8004FE6C(D_80078CE4);
    func_8004FE6C(D_80078CE8);
    while (func_8004E2BC(ch) == 0)
        ;
    do {
        register s32 ev asm("v0");
        if (func_8004FE6C(D_80078CDC) == 1) ev = 1;
        else if (func_8004FE6C(D_80078CE0) == 1) ev = 2;
        else if (func_8004FE6C(D_80078CE4) == 1) ev = 3;
        else {
            ev = func_8004FE6C(D_80078CE8);
            if (ev == 1) ev = 4;
            else ev = 0;
        }
        r = ev;
    } while (r == 0);
    r -= 1;
    if ((u32)(r - 1) < 2) goto out;
    if (r == 3) {
        func_8004FE6C(D_80078CEC);
        func_8004FE6C(D_80078CF0);
        func_8004FE6C(D_80078CF4);
        func_8004FE6C(D_80078CF8);
        while (_card_clear(ch) == 0)
            ;
        do {
            register s32 ev asm("v0");
            if (func_8004FE6C(D_80078CEC) == 1) ev = 1;
            else if (func_8004FE6C(D_80078CF0) == 1) ev = 2;
            else if (func_8004FE6C(D_80078CF4) == 1) ev = 3;
            else {
                ev = func_8004FE6C(D_80078CF8);
                if (ev == 1) ev = 4;
                else ev = 0;
            }
            r = ev;
        } while (r == 0);
        r -= 1;
        if (r != 0) {
out:
            *(s32 *)(base + 0x950) = r;
            return r;
        }
    }
    func_8004FE6C(D_80078CDC);
    func_8004FE6C(D_80078CE0);
    func_8004FE6C(D_80078CE4);
    func_8004FE6C(D_80078CE8);
    while (func_8004E2CC(ch) == 0)
        ;
    do {
        register s32 ev asm("v0");
        if (func_8004FE6C(D_80078CDC) == 1) ev = 1;
        else if (func_8004FE6C(D_80078CE0) == 1) ev = 2;
        else if (func_8004FE6C(D_80078CE4) == 1) ev = 3;
        else {
            ev = func_8004FE6C(D_80078CE8);
            if (ev == 1) ev = 4;
            else ev = 0;
        }
        r = ev;
    } while (r == 0);
    {
        s32 res = r - 1;
        *(s32 *)(base + 0x950) = res;
        return res;
    }
}
