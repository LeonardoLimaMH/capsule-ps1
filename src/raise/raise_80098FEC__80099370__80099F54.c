#include "common.h"

INCLUDE_ASM("asm/raise/nonmatchings/raise_80098FEC__80099370__80099F54", func_80099F54);

INCLUDE_ASM("asm/raise/nonmatchings/raise_80098FEC__80099370__80099F54", func_8009A64C);

typedef struct {
    u8 pad_0[0x14];
    s32 unk_14;
    s32 unk_18;
    u8 pad_1C[0x14];
    u32 unk_30_lo : 6;
    u32 unk_30_b : 3;
    u32 unk_30_hi : 23;
    u32 prio : 7;
    u32 unk_34_hi : 25;
    u8 pad_38[0xE];
    s16 x;
    u8 pad_48[2];
    s16 y;
    u8 pad_4C[2];
    s16 unk_4E;
    u8 pad_50[0x1A];
    s16 unk_6A;
    u8 pad_6C[2];
    s16 unk_6E;
    u8 pad_70[0xC];
    s32 unk_7C;
} Obj_8009AA50;

typedef struct { u8 pad_0[0x10]; u16 field_10; u8 pad_12[0x78]; u16 field_8A; u8 tail[0x11C]; } Rec_8009AA50;

void func_8009AA50(void) {
    extern Rec_8009AA50 D_80091618[];
    extern s32 D_8008F708[];
    extern u16 D_8006AF80[];
    extern u8 D_800E8AA4[];
    extern Obj_8009AA50 *func_80015B3C(s32 (*)(u8 *), void (*)(void), s32);
    extern void func_80015EF8(Obj_8009AA50 *);
    extern void func_80015CD0(void *, s32, s32);
    extern void func_800BE020(s32);
    extern s32 func_80019F30(s32, s32);
    extern s32 func_8009A64C(u8 *);
    extern void func_800161C4(void);
    Obj_8009AA50 *o;
    s32 x;
    s32 i;
    s32 j;

    func_800BE020(4);
    o = func_80015B3C(func_8009A64C, func_800161C4, 2);
    func_80015EF8(o);
    func_80015CD0(&o->unk_14, func_80019F30(0x7000E, 0xD), 0);
    o->x = D_8008F708[0] * 80 + 0x158;
    o->unk_6A = -10;
    o->y = -0x28;
    o->unk_4E = 4;
    o->prio = 0xF;

    for (i = 0; i < 2; i++) {
        o = func_80015B3C(func_8009A64C, func_800161C4, 2);
        func_80015EF8(o);
        o->unk_18 = func_80019F30(0x6000E, i + 0xEB);
        o->x = i * 0x50 + 0x158;
        o->unk_6A = -10;
        o->y = -0x28;
        o->unk_4E = 4;
        o->prio = 0xE;
    }

    for (i = 0; i < 2; i++) {
        o = func_80015B3C(func_8009A64C, func_800161C4, 2);
        func_80015EF8(o);
        o->unk_18 = func_80019F30(0x6000E, i ? 0xFA : 0xED);
        if (i == 1) {
            o->x = 0x100;
        } else {
            o->x = -0x220;
        }
        if (i == 1) {
            o->unk_6A = -10;
        } else {
            o->unk_6A = 10;
        }
        o->y = -0x70;
        o->unk_4E = 4;
        o->prio = i + 2;
    }

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            if (i == 0) {
                x = D_8006AF80[0];
            } else {
                x = D_80091618[D_8006AF80[0]].field_8A;
            }
            o = func_80015B3C(func_8009A64C, func_800161C4, 2);
            func_80015EF8(o);
            if (i == 0) {
                o->x = -0x218;
                o->unk_6A = 10;
            } else {
                o->x = 0x1B8;
                o->unk_6A = -10;
            }
            o->y = -0x10;
            o->unk_4E = 4;
            switch (j) {
            case 0:
                o->prio = i + 0xB;
                o->unk_18 = func_80019F30(0x6000E, D_800E8AA4[D_80091618[x].field_10] + 0x83);
                o->x += 8;
                o->y += 0x30;
                break;
            case 1:
                o->prio = i + 9;
                o->unk_18 = func_80019F30(0x6000E, x + 0xDB);
                o->unk_7C = x;
                o->x += 8;
                o->y += 8;
                break;
            case 2:
                o->prio = 7;
                o->unk_18 = func_80019F30(0x6000E, 0xEE);
                break;
            }
        }
    }

    o = func_80015B3C(func_8009A64C, func_800161C4, 2);
    func_80015EF8(o);
    o->unk_30_b = 1;
    func_80015CD0(&o->unk_14, func_80019F30(0x7000E, 0xF), 0);
    o->x = -0x18;
    o->y = 0x1B8;
    o->unk_6E = -10;
    o->unk_4E = 4;
    o->prio = 0xD;
}

#include "ghidra.h"

extern u8 D_8008ED68[];
extern s32 func_800994FC(u8 *);

s32 func_8009AEC8(u8 *o)
{
  u8 *w = D_8008ED68;
  int new_var;
  if ((w[0x99A] != 1) && ((*((u16 *) (o + 0x7A))) == 0))
  {
    *((s32 *) (o + 0x34)) = ((*((s32 *) (o + 0x34))) & (~0x7F)) | 0x10;
    *((s16 *) (o + 0x46)) = 0x2C - ((*((s32 *) (w + 0x108))) / 2);
    new_var = (*((s32 *) (D_8008ED68 + 0x10C))) / 2;
    *((s16 *) (o + 0x6E)) = -10;
    *((s16 *) (o + 0x4E)) = 5;
    *((s16 *) (o + 0x4A)) = 0x268 - new_var;
  }
  return func_800994FC(o);
}

extern s32 func_8009A64C(u8 *);

s32 func_8009AF70(u8 *o)
{
  u8 *w = D_8008ED68;
  int new_var;
  if ((w[0x99A] != 1) && ((*((u16 *) (o + 0x7A))) == 0))
  {
    *((s32 *) (o + 0x34)) = ((*((s32 *) (o + 0x34))) & (~0x7F)) | 0x10;
    *((s16 *) (o + 0x46)) = 0x2C - ((*((s32 *) (w + 0x108))) / 2);
    new_var = (*((s32 *) (w + 0x10C))) / 2;
    *((s16 *) (o + 0x6E)) = -10;
    *((s16 *) (o + 0x4E)) = 5;
    *((s16 *) (o + 0x4A)) = 0x268 - new_var;
  }
  return func_8009A64C(o);
}

typedef struct { u8 pad_0[0x10]; ushort field_10; u8 pad_12[0x72]; ushort field_84; u8 pad_86[0x4]; ushort field_8A; u8 tail[0x11C]; } Record_8009B018;
bool func_8009B018(uint param_1)

{
    extern u16 D_8006AF80[];
    extern M2C_UNK D_80091618[];
    u32 base_D_80091618=(u32)D_80091618;

  int iVar1;

  iVar1 = param_1 * 0x1a8;
  if (((Record_8009B018 *)(base_D_80091618 + (iVar1)))->field_10 != 0xFFFF) {
    if (param_1 == (*D_8006AF80)) {
      return false;
    }
    if (((Record_8009B018 *)(base_D_80091618 + (iVar1)))->field_8A == 0xFFFF) {
      return ((Record_8009B018 *)(base_D_80091618 + (iVar1)))->field_84 < 3;
    }
  }
  return false;
}
