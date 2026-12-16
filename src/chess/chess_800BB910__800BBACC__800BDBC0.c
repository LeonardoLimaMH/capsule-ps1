#include "common.h"
void func_800BDBC0(void *context) {
    extern u16 D_8008EE4C[];
    extern void func_800125D8(void);
    extern void func_800B48F0(u8 *);
    extern void func_800B5020(u8 *);
    extern void func_800B5184(u8 *);
    extern void func_800B5438(u8 *);
    extern void func_800B5780(u8 *);
    extern void func_800BA684(u8 *);
    extern void func_800BE408(s32);
    extern void func_800BE46C(u8 *, s32);
    extern void func_800BE8F4(u8 *);
    extern void func_800BEC20(u8 *);
    extern void func_800BEE98(u8 *);
    extern void func_800BF0D0(s32, s32);
    extern void func_800BF39C(u8 *);
    extern void func_800BF6A0(void *);
    extern void func_800BF86C(u8 *, s32);
    extern void func_800BF9B0(void *);
    extern void func_800BFA84(u8 *, s32);
    extern void func_800BFC70(u8 *);
    extern void func_800BFD34(u8 *);
    extern void func_800BFE18(u8 *, s32);
    extern void func_800BFFAC(u8 *, s32);
    extern void func_800C01F4(u8 *);
    extern void func_800C0440(u8 *);
    extern void func_800C0658(u8 *, s32);
    extern void func_800C087C(u32);
    extern void func_800C08AC(u8 *);
    extern void func_800C0A94(s32);
    extern void func_800C0BEC(u8 *);
    extern void func_800C0E6C(u8 *);
    extern void func_800C11F8(u8 *);
    extern void func_800C13F0(u8 *);
    extern void func_800C1528(u8 *);
    extern void func_800C1658(u8 *);
    extern void func_800C1890(u8 *, s32, s32);
    extern void func_800C1A50(u8 *);
    extern void func_800C1A78(void *);
    extern void func_800C23A8(u8 *);
    u8 *arg0 = context;

    switch (arg0[0xBEE]) {
    case 0:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 0);
            break;
        case 3:
            func_800BF86C(arg0, 0);
            break;
        case 4:
            func_800BFA84(arg0, 0);
            break;
        case 5:
            func_800BFC70(arg0);
            break;
        case 6:
            func_800BFE18(arg0, 1);
            break;
        case 7:
            func_800C0A94((s32)arg0);
            break;
        case 8:
            func_800C0BEC(arg0);
            break;
        case 9:
            func_800C1528(arg0);
            break;
        case 10:
            func_800C1890(arg0, 0, 1);
            break;
        case 11:
            func_800C1658(arg0);
            break;
        case 12:
            func_800BA684(arg0);
            break;
        case 13:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 1:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 2);
            break;
        case 2:
            func_800BF6A0(arg0);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 2);
            break;
        case 5:
            func_800BFE18(arg0, 0);
            break;
        case 6:
            func_800BFFAC(arg0, 2);
            break;
        case 7:
            func_800C01F4(arg0);
            break;
        case 8:
            func_800C0440(arg0);
            break;
        case 9:
            func_800C0E6C(arg0);
            break;
        case 10:
            func_800C1890(arg0, 1, 1);
            break;
        case 11:
            func_800BA684(arg0);
            break;
        case 12:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 2:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 1);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 2);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 1);
            break;
        case 5:
            func_800BFE18(arg0, 0);
            break;
        case 6:
            func_800BFFAC(arg0, 1);
            break;
        case 7:
            func_800C0658(arg0, 0);
            break;
        case 8:
            func_800C0E6C(arg0);
            break;
        case 9:
            func_800C1890(arg0, 1, 1);
            break;
        case 10:
            func_800BA684(arg0);
            break;
        case 11:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 3:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 0);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 0);
            break;
        case 5:
            func_800BFE18(arg0, 1);
            break;
        case 6:
            func_800BFFAC(arg0, 4);
            break;
        case 7:
            func_800C0658(arg0, 1);
            break;
        case 8:
            func_800C0E6C(arg0);
            break;
        case 9:
            func_800C1890(arg0, 1, 1);
            break;
        case 10:
            func_800BA684(arg0);
            break;
        case 11:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 4:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 0);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 0);
            break;
        case 5:
            func_800BFD34(arg0);
            break;
        case 6:
            func_800BFE18(arg0, 1);
            break;
        case 7:
            func_800C0A94((s32)arg0);
            break;
        case 8:
            func_800C13F0(arg0);
            break;
        case 9:
            func_800C1658(arg0);
            break;
        case 10:
            func_800125D8();
            break;
        case 11:
            func_800BA684(arg0);
            break;
        case 12:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 5:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 2);
            break;
        case 2:
            func_800BF6A0(arg0);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 2);
            break;
        case 5:
            func_800BFE18(arg0, 0);
            break;
        case 6:
            func_800BFFAC(arg0, 2);
            break;
        case 7:
            func_800C0440(arg0);
            break;
        case 8:
            func_800C11F8(arg0);
            break;
        case 9:
            func_800125D8();
            break;
        case 10:
            func_800BA684(arg0);
            break;
        case 11:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 6:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BEE98(arg0);
            break;
        case 3:
            func_800BF0D0((s32)arg0, 0);
            break;
        case 4:
            func_800BF86C(arg0, 1);
            break;
        case 5:
            func_800BFA84(arg0, 4);
            break;
        case 6:
            func_800BFE18(arg0, 0);
            break;
        case 7:
            func_800BFFAC(arg0, 0);
            break;
        case 8:
            func_800C087C((u32)arg0);
            break;
        case 9:
            func_800125D8();
            break;
        case 10:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 7:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE8F4(arg0);
            break;
        case 2:
            func_800B48F0(arg0);
            break;
        case 3:
            func_800B5020(arg0);
            break;
        case 4:
            func_800B5184(arg0);
            /* Continua no próximo caso. */
        case 5:
            func_800C08AC(arg0);
            break;
        case 6:
            func_800BFE18(arg0, 0);
            break;
        case 7:
            func_800B5438(arg0);
            break;
        case 8:
            func_800B5780(arg0);
            break;
        }
        break;
    case 8:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 2);
            break;
        case 2:
            func_800BF6A0(arg0);
            break;
        case 3:
            func_800BF86C(arg0, 1);
            break;
        case 4:
            func_800BFA84(arg0, 3);
            break;
        case 5:
            func_800BFE18(arg0, 2);
            break;
        case 6:
            func_800BFFAC(arg0, 3);
            break;
        case 7:
            func_800125D8();
            break;
        case 8:
            func_800C1A78(arg0);
            break;
        }
        break;
    case 9:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 1);
            break;
        case 3:
            func_800BEC20(arg0);
            break;
        case 4:
            func_800BF39C(arg0);
            break;
        case 5:
            func_800BF86C(arg0, 1);
            break;
        case 6:
            func_800BFA84(arg0, 4);
            break;
        case 7:
            func_800BFE18(arg0, 1);
            break;
        case 8:
            func_800BFFAC(arg0, 0);
            break;
        case 9:
            func_800C087C((u32)arg0);
            break;
        case 10:
            func_800125D8();
            break;
        case 11:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 10:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 2);
            break;
        case 2:
            func_800BF6A0(arg0);
            break;
        case 3:
            func_800BF86C(arg0, 0);
            break;
        case 4:
            func_800BFA84(arg0, 3);
            break;
        case 5:
            func_800BFE18(arg0, 0);
            break;
        case 6:
            func_800BFFAC(arg0, 3);
            break;
        case 7:
            func_800C23A8(arg0);
            break;
        case 8:
            func_800BF9B0(arg0);
            break;
        case 9:
            func_800C1A50(arg0);
            break;
        }
        break;
    case 11:
        switch (*D_8008EE4C) {
        case 0:
            func_800BE408((s32)arg0);
            break;
        case 1:
            func_800BE46C(arg0, 0);
            break;
        case 2:
            func_800BF0D0((s32)arg0, 0);
            break;
        case 3:
            func_800BF86C(arg0, 0);
            break;
        case 4:
            func_800BFA84(arg0, 0);
            break;
        case 5:
            func_800BFC70(arg0);
            break;
        case 6:
            func_800BFE18(arg0, 1);
            break;
        case 7:
            func_800125D8();
            break;
        case 8:
            func_800C1658(arg0);
            break;
        case 9:
            func_800BA684(arg0);
            break;
        case 10:
            func_800C1A50(arg0);
            break;
        }
        break;
    }
}