#include "common.h"
void func_800CEFA0(u8 *arg0) {
    extern u8 D_8008ED68[];
    extern u8 D_800859F3[];
    register u8 *p = arg0;
    u8 *ctx = D_8008ED68;
    u8 *model = *(u8 **)(p + 0x18);
    s32 bit;
    u8 mode = *D_800859F3;

    if (mode == 1) {
        *(u32 *)(p + 0x50) |= 1;
    } else if (mode == 3) {
        *(u32 *)(p + 0x50) &= ~1;
    }
    bit = *(u32 *)(p + 0x50) & 1;
    if (bit == 1) {
        return;
    }
    if (*(u16 *)(p + 0x4E) != 0 && func_800248C8(p) != 0) {
        return;
    }
    if (ctx[0xA66] != 0) {
        *(u16 *)(p + 0x4E) = 1;
    }

    switch (*(u16 *)(p + 0x4E)) {
    case 1:
        PushMatrix();
        func_8002CEC0(model);
        switch (*(s32 *)(model + 8)) {
        case 0:
            func_8002AF9C(model, ctx);
            break;
        case 1:
            func_800CE73C(model, ctx);
            break;
        case 2:
            func_800CE9E4(model, ctx);
            break;
        case 3:
            func_8002B4D0(model, ctx);
            break;
        }
        PopMatrix();
        goto advance;
    case 2:
        PushMatrix();
        func_8002CEC0(model);
        switch (*(s32 *)(model + 8)) {
        case 0:
            func_8002AF9C(model, ctx);
            break;
        case 1:
            func_800CE73C(model, ctx);
            break;
        case 2:
            func_800CE9E4(model, ctx);
            break;
        case 3:
            func_8002B4D0(model, ctx);
            break;
        }
        PopMatrix();
    case 0:
advance:
        (*(u16 *)(p + 0x4E))++;
        break;
    case 3:
        PushMatrix();
        func_8002CEC0(model);
        switch (*(s32 *)(model + 8)) {
        case 0:
            func_8002AF9C(model, ctx);
            break;
        case 1:
            func_800CE73C(model, ctx);
            break;
        case 2:
            func_800CE9E4(model, ctx);
            break;
        case 3:
            func_8002B4D0(model, ctx);
            break;
        }
        PopMatrix();
        break;
    case 4:
        break;
    }
}