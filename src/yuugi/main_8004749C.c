#include "common.h"
#include "yuugi.h"

typedef struct { u8 minute; u8 second; u8 sector; u8 track; } CdlLOC;
s32 func_8004749C(CdlLOC *pos, s32 a1, s32 a2, s32 mode) {
    extern struct { s32 x90; s32 x94; s32 x98; s32 x9c; s32 a0; s32 a4; s32 a8; s32 ac; s32 b0; s32 b4; s32 b8; s32 bc; } D_80073390;
    extern void func_800475CC();
    extern void func_80047778();
    extern s32 ER_active();
    extern CdlLOC *DsLastPos();
    extern s32 DsPacket();
    extern s32 VSync();
    extern s32 DsDataCallback();
    CdlLOC loc;
    s32 r;

    if (D_80073390.bc == 1 || ER_active() != 0) {
fail:
        return 0;
    }
    D_80073390.x9c = 0x200;
    D_80073390.a0 = a2;
    D_80073390.a4 = a1;
    if (pos == 0) {
        loc = *DsLastPos(0);
    } else {
        loc = *pos;
    }
    mode |= 0x20;
    r = DsPacket(mode & 0xFF, &loc, 6, func_800475CC, -1);
    if (r == 0) {
        goto fail;
    }
    D_80073390.b4 = VSync(-1);
    if (D_80073390.a8 & 1) {
        D_80073390.b0 = DsDataCallback(func_80047778);
    }
    D_80073390.bc = 1;
    return r;
}
