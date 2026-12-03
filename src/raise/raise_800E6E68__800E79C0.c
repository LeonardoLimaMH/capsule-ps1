#include "common.h"

extern u8 D_800859F2[];
extern u8 D_800F2C68[];

s32 func_800E79C0(s32 value) {
    return value * *(s32 *)(D_800F2C68 + ((*D_800859F2) & 7) * 4);
}

s32 func_800E79F4(s32 arg0)
{
  int new_var;
  int new_var2;
  extern u8 D_800859F2[];
  extern M2C_UNK D_800F2C7C[];
  new_var = (*D_800859F2) & 7;
  new_var2 = new_var;
  new_var = new_var * 4;
  return arg0 * (*(new_var2 + D_800F2C7C));
}

s32 func_800E7A28(id)
u16 id;
{
    extern u8 D_80085428[];
    extern u8 D_80091618[];
    register u8 *flags asm("v0") = D_80085428;
    register u8 *entry asm("a1") = flags + id;
    register s32 state asm("v1") = entry[0xD7C];
    register s32 result asm("v0") = 2;

    if (state == result) {
        register u8 *base asm("v0") = D_80091618;
        u8 *rec = base + id * 0x1A8;
        if (*(s16 *)(rec + 0xD6) >= 0x97) {
            *(s16 *)(rec + 0x1A4) = 0x47;
            result = 1;
        } else {
            entry[0xD7C] = 0;
            result = 0;
        }
    } else {
        result = 0;
    }
    return result;
}

s32 func_800E7AA0(s32 id) {
    extern u8 D_80085428[];
    extern struct { u8 pad0[0xD4]; s16 unkD4; u8 padD6[0x1A4 - 0xD6]; s16 unk1A4; u8 pad1A6[2]; } D_80091618[];
    u8 *flags = D_80085428;
    u8 *entry;

    id &= 0xFFFF;
    entry = flags + id;
    if (entry[0xD7C] == 1) {
        if (D_80091618[id].unkD4 >= 0x97) {
            D_80091618[id].unk1A4 = 0x47;
            return 1;
        }
        entry[0xD7C] = 0;
    }
    return 0;
}

s32 func_800E7B18(u16 arg0) {
    typedef struct {
        u8 pad[0x1A4];
        u16 unk1A4;
        u8 pad1A6[2];
    } S_91618;
    extern u8 D_80091618[];
    extern u8 D_80085428[];
    register S_91618 *base asm("v1") = (S_91618 *)D_80091618;
    S_91618 *r = &base[arg0];
    register s32 result asm("v0");

    if (r->unk1A4 == 0) {
        u8 *entry = D_80085428 + arg0;

        r->unk1A4 = 0;
        entry[0xD7C] = 0;
        result = 1;
    } else {
        r->unk1A4 -= 1;
        result = 0;
    }
    return result;
}

INCLUDE_ASM("asm/raise/nonmatchings/raise_800E6E68__800E79C0", func_800E7B80);
