#include "common.h"

void func_800B61E4(void) {
    extern u8 D_800EE5D0[];
    extern s32 D_800EF2FC[];
    func_800B6D98(0x1A, 0x1E4, 0x35, 3, 0, D_800EE5D0, (*D_800EF2FC), 1, 0, 0, 2, 1);
}

void func_800B6248(void) {
    extern u8 D_800EE5D0[];
    extern s32 D_800EF318[];
    func_800B6D98(1, 0x178, 0xC8, 9, 0, D_800EE5D0, (*D_800EF318), 1, 0, 1, 2, 1);
}

void func_800B62AC(void) {
    extern u8 D_800EE5D0[];
    extern s32 D_800EF318[];
    func_800B6D98(1, -0xBC, 0xC8, 9, 0, D_800EE5D0, (*D_800EF318), 1, 0, 1, 2, 1);
}

void func_800B6310(void *arg0) {
    typedef struct {
        u8 _p00[0x38];
        s32 unk38;
        u8 _p3C[0xA];
        u16 unk46;
        u16 unk48;
        u16 unk4A;
    } Obj;
    typedef struct {
        u8 _p00[8];
        u8 unk08[8];
        u16 unk10;
        u8 _p12[0x78];
        u16 unk8A;
        u8 _p8C[0x11C];
    } S_91618;
    typedef struct {
        u8 _p00[0x1C];
        Obj *unk1C;
        u8 _p20[0x8C];
        Obj *unkAC;
        u8 _pB0[0x69C];
        Obj *unk74C;
        u8 _p750[4];
        Obj *unk754;
        u8 _p758[0xC];
        Obj *unk764;
        Obj *unk768;
        s32 unk76C;
        Obj *unk770;
        s32 unk774;
        Obj *unk778;
    } S_EEB9C;
    extern u16 D_8006AF80[];
    extern u16 D_8008EE44[];
    extern S_91618 D_80091618[];
    extern S_EEB9C D_800EEB9C[];
    extern s32 D_800EF308[];
    extern void func_8001F1A8(s32, s32, s32, s32, s32, u8 *, s32, u32, s32);
    extern void func_80013920(void *);
    S_EEB9C *ctx = D_800EEB9C;
    s32 active;
    s32 otherActive;

    if (arg0 == ctx->unk764 || arg0 == ctx->unk768) {
        if (*D_8008EE44 != 0x28) {
            goto finish;
        }
        goto update_obj;
    }
    if (arg0 == ctx->unk770) {
        active = ctx->unk76C;
        if (active != 1) {
            goto finish;
        }
        if (*D_8006AF80 == 0xFFFF || D_80091618[*D_8006AF80].unk10 == 0xFFFF) {
            goto clear_selection;
        }
        if ((((Obj *)arg0)->unk38 & 1) == active) {
            goto finish;
        }
        func_8001F1A8((s16)(((Obj *)arg0)->unk46 + 8), (s16)(((Obj *)arg0)->unk4A + 7), 0, 1, 0,
                      D_80091618[*D_8006AF80].unk08, 0, 8, 5);
        goto finish;

    clear_selection:
        *D_800EF308 = 0;
        goto hide_obj;
    } else if (arg0 == ctx->unk778) {
        if (*D_8006AF80 == 0xFFFF || D_80091618[*D_8006AF80].unk8A == 0xFFFF) {
            ctx->unk774 = 0;
        hide_obj:
            ((Obj *)arg0)->unk38 |= 1;
        } else {
            otherActive = ctx->unk774;
            if (otherActive != 1 || (((Obj *)arg0)->unk38 & 1) == otherActive) {
                goto finish;
            }
            func_8001F1A8((s16)(((Obj *)arg0)->unk46 + 8), (s16)(((Obj *)arg0)->unk4A + 7), 0, 1, 0,
                          D_80091618[D_80091618[*D_8006AF80].unk8A].unk08, 0, 8, 5);
        }
    } else if (arg0 == ctx->unk74C) {
        if (((Obj *)arg0)->unk38 & 1) {
            goto finish;
        }
        func_800B74A4();
        if (!(ctx->unk754->unk38 & 1)) {
            func_800B78C4();
        }
    } else if (arg0 == ctx->unkAC) {
        func_800B7A94();
    } else if (arg0 == ctx->unk1C) {
        func_800B821C();
    }
finish:
    if (*D_8008EE44 >= 0x41U) {
    update_obj:
        func_80013920(arg0);
    }
}

void func_800B6624(void *arg0)
{
    typedef struct {
        u8 _p00[0x18C];
        void *unk18C;
        u8 _p190[0x8C];
        void *unk21C;
        u8 _p220[0x8];
        s16 unk228;
        u8 _p22A[0x572];
    } Player;
    typedef struct {
        u16 unk0;
        u8 _p02[0x176];
        s32 unk178;
        u8 _p17C[0x2C];
    } Slot;
    extern s16 D_80078C20[];
    extern s16 D_80078C28[];
    extern u16 D_8008EE44[];
    extern struct {
        u8 _p00[0x18];
        u32 unk18;
        u8 _p1C[0x4];
        u32 unk20;
        u8 _p24[0x18];
    } D_80063940[];
    extern struct {
        u8 _p00[0x36];
        u16 unk36;
        u16 unk38;
    } D_8006AFCC;
    extern Slot D_80091618[];
    extern Player D_80100F38[];
    extern s16 D_800F1A68[];
    typedef struct {
        u8 _p00[3];
        u8 unk3;
        u8 _p04;
    } Effect;
    extern Effect D_800F07D4[];
    register void *obj asm("s5") = arg0;
    register u32 flags asm("a0");
    register u32 flags1 asm("v1");
    register u32 flags2 asm("v1");
    s32 r;
    u16 id;
    u32 k;
    register u32 v asm("v1");
    u32 raw;
    s16 x;
    s16 *t;
    Player *p;
    s32 mode;

    flags = M2C_FIELD(obj, u32 *, 0x34);
    if (((flags >> 8) & 1) != D_80078C20[0]) {
        p = &D_80100F38[(u16)func_800B1260((flags >> 9) & 1)];
        func_80013920(obj);
        if (obj == p->unk18C) {
            p->unk18C = 0;
        }
        return;
    }
    if (D_8008EE44[0] > 0x40) {
        func_80013920(obj);
        return;
    }
    mode = D_80078C28[0];
    if (mode == 1) {
        register Slot *q asm("s4");
        register Slot *slots asm("v1");
        register u32 slotOffset asm("v0");
        if ((M2C_FIELD(obj, u32 *, 0x38) & 1) == mode) {
            return;
        }
        r = func_800B1260((flags >> 9) & 1);
        p = &D_80100F38[(u16)r];
        do {
            slots = D_80091618;
        } while (0);
        slotOffset = (u16)r * sizeof(*slots);
        q = (Slot *)(slotOffset + (u8 *)slots);
        id = q->unk0;
        if (obj != p->unk21C) {
            return;
        }
        if (p->unk228 == mode && func_800E16EC() == 0) {
            return;
        }
        flags1 = M2C_FIELD(obj, u32 *, 0x34);
        switch ((flags1 >> 10) & 3) {
        case 0: {
            register u32 kindBits asm("v0");
            kindBits = flags1 >> 12;
            k = kindBits & 0xF;
            if (k - 4 < 2 || k == 8) {
                raw = D_80063940[id].unk18 >> 17;
            } else {
                raw = D_80063940[id].unk18 >> 14;
            }
            v = raw & 7;
            if (v == mode) {
                goto recuo_1;
            }
            if (v == 7) {
                goto avanco_1;
            }
            x = 0;
            goto aplicar_1;
        recuo_1:
            x = -8;
            goto aplicar_1;
        avanco_1:
            x = 8;
        aplicar_1:
            func_800C5850(D_80091618[(u16)r].unk178, obj, x, 0x10, -5);
            break;
        }
        case 1: {
            register u32 kindBits asm("v0");
            register u32 kind asm("a0");
            register u32 range asm("v0");
            kindBits = flags1 >> 12;
            kind = kindBits & 0xF;
            do {
                range = kind - 10;
            } while (0);
            if (range < 3) {
                register s16 *offsets asm("a2");
                register u32 row asm("a3");
                register s32 column asm("v0");
                register s32 columnOffset asm("a0");
                register u32 rowOffset asm("v1");

                raw = D_80063940[id].unk20;
                offsets = D_800F1A68;
                do {
                    row = (raw >> 15) & 0xF;
                } while (0);
                do {
                    column = (s16)kind - 10;
                    column = (s32)((u32)column << 16);
                    column >>= 16;
                    columnOffset = column * 3;
                } while (0);
                rowOffset = row << 3;
                rowOffset += row;
                rowOffset += columnOffset;
                rowOffset <<= 1;
                t = (s16 *)(rowOffset + (u8 *)offsets);
                func_800C5850(q->unk178, obj, t[0], t[1], (s16)(t[2] - 5));
            } else if (kind == 0xE) {
                register void *target asm("a1");
                register u32 pattern asm("v0");
                register u32 variant asm("a3");
                register Effect *effects asm("v1");
                register u32 effectOffset asm("v0");
                Effect *effect;

                target = obj;
                pattern = D_80063940[id].unk20;
                effects = D_800F07D4;
                do {
                    variant = pattern >> 15;
                    variant &= 0xF;
                } while (0);
                effectOffset = variant << 2;
                effectOffset += variant;
                effect = (Effect *)(effectOffset + (u8 *)effects);
                func_800C5850(q->unk178, target, 0, effect->unk3, -5);
            }
            break;
        }
        }
    }
    mode = 1;
    if (D_8006AFCC.unk36 == mode || D_8006AFCC.unk38 == mode) {
        Slot *q2;
        register Slot *slots asm("v1");
        register u32 slotOffset asm("v0");
        r = func_800B1260((M2C_FIELD(obj, u32 *, 0x34) >> 9) & 1);
        p = &D_80100F38[(u16)r];
        do {
            slots = D_80091618;
        } while (0);
        slotOffset = (u16)r * sizeof(*slots);
        q2 = (Slot *)(slotOffset + (u8 *)slots);
        id = q2->unk0;
        if (obj != p->unk21C) {
            return;
        }
        flags2 = M2C_FIELD(obj, u32 *, 0x34);
        switch ((flags2 >> 10) & 3) {
        case 0: {
            register u32 kindBits asm("v0");
            kindBits = flags2 >> 12;
            k = kindBits & 0xF;
            if (k - 4 < 2 || k == 8) {
                raw = D_80063940[id].unk18 >> 17;
            } else {
                raw = D_80063940[id].unk18 >> 14;
            }
            v = raw & 7;
            if (v == mode) {
                goto recuo_2;
            }
            if (v == 7) {
                goto avanco_2;
            }
            x = 0;
            goto aplicar_2;
        recuo_2:
            x = -8;
            goto aplicar_2;
        avanco_2:
            x = 8;
        aplicar_2:
            func_800C5850(D_80091618[(u16)r].unk178, obj, x, 0x10, -5);
            break;
        }
        case 1: {
            register u32 kindBits asm("v0");
            register u32 kind asm("a0");
            register u32 range asm("v0");
            kindBits = flags2 >> 12;
            kind = kindBits & 0xF;
            do {
                range = kind - 10;
            } while (0);
            if (range < 3) {
                register s16 *offsets asm("a2");
                register u32 row asm("a3");
                register s32 column asm("v0");
                register s32 columnOffset asm("a0");
                register u32 rowOffset asm("v1");

                raw = D_80063940[id].unk20;
                offsets = D_800F1A68;
                do {
                    row = (raw >> 15) & 0xF;
                } while (0);
                do {
                    column = (s16)kind - 10;
                    column = (s32)((u32)column << 16);
                    column >>= 16;
                    columnOffset = column * 3;
                } while (0);
                rowOffset = row << 3;
                rowOffset += row;
                rowOffset += columnOffset;
                rowOffset <<= 1;
                t = (s16 *)(rowOffset + (u8 *)offsets);
                func_800C5850(q2->unk178, obj, t[0], t[1], (s16)(t[2] - 5));
            } else if (kind == 0xE) {
                register void *target asm("a1");
                register u32 pattern asm("v0");
                register u32 variant asm("a3");
                register Effect *effects asm("v1");
                register u32 effectOffset asm("v0");
                Effect *effect;

                target = obj;
                pattern = D_80063940[id].unk20;
                effects = D_800F07D4;
                do {
                    variant = pattern >> 15;
                    variant &= 0xF;
                } while (0);
                effectOffset = variant << 2;
                effectOffset += variant;
                effect = (Effect *)(effectOffset + (u8 *)effects);
                func_800C5850(q2->unk178, target, 0, effect->unk3, -5);
            }
            break;
        }
        }
    }
}

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */
typedef struct {
    u8 _p00[0x34];
    u32 unk34;
    u32 unk38;
} Obj_800B6624;

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

void func_800B6C48(void *arg0) {
    typedef struct {
        u8 _p00[0x14];
        u8 unk14[0x1C];
        u32 unk30;
        u32 unk34;
        u32 unk38 : 1;
        u32 _b38 : 31;
        s32 unk3C;
        u8 _p40[0x40];
        s32 unk80;
        u8 _p84[0x8];
        s32 unk8C;
    } S_Obj;
    typedef struct {
        u8 _p00[0x13];
        u8 unk13;
        u8 _p14[0x28];
    } S_63940;
    typedef struct {
        u8 _p00[0x178];
        s32 unk178;
        u8 _p17C[0x2C];
    } S_91618;
    extern S_63940 D_80063940[];
    extern s16 D_80078C28[];
    extern S_91618 D_80091618[];
    S_Obj *o = arg0;

    if (*D_80078C28 == 1) {
        if (o->unk38 == 1) {
            return;
        }
        func_800C5850(D_80091618[(o->unk34 >> 12) & 0xF].unk178, o, 0, -(D_80063940[o->unk8C].unk13 & 0x3F), -1);
    }
    if (o->unk38 == 0 && func_80015E60(o) == 1) {
        o->unk38 = 1;
    }
    if (o->unk3C == 0x4B0) {
        if (o->unk38 == 1) {
            o->unk38 = 0;
            func_80015CD0(o->unk14, o->unk80, 3);
            o->unk30 = (o->unk30 & ~7) | 3;
        }
        o->unk3C = 0;
    } else {
        o->unk3C++;
    }
}

typedef struct {
    u8 _p00[0x8];
    s32 unk8;
    u8 _p0C[0x4];
    s32 unk10;
    u8 _p14[0x4];
    s32 unk18;
    u8 _p1C[0x8];
    s32 unk24;
    u8 _p28[0x38];
    s32 unk60[7];
    s32 unk7C[7];
    s32 *unk98[14];
    s32 unkD0;
    u8 _pD4[0x2F4];
    s32 unk3C8[1][9];
} S_800EEB9C;

INCLUDE_ASM("asm/raise/nonmatchings/raise_800B61E4", func_800B6D98);

INCLUDE_ASM("asm/raise/nonmatchings/raise_800B61E4", func_800B6FA0);

void func_800B70A0(s32 arg0)
{
  extern u8 D_800859F2[];
  void **new_var;
  int new_var2;
  extern M2C_UNK D_800EEB9C[];
  s32 temp_a0;
  s32 temp_v1;
  s32 temp_v1_2;
  new_var2 = 0x74C;
  temp_a0 = arg0 << 0x10;
  if (temp_a0 == 0)
  {
    if (func_800D1548() == 0)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + new_var2)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + new_var2)))) + 0x38))) | 1);
      new_var = (void **) (((s8 *) D_800EEB9C) + 0x754);
      if ((*D_800859F2) & 8)
      {
        *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x754)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*new_var)) + 0x38))) | 1);
        *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x75C)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x75C)))) + 0x38))) | 1);
      }
      if (((struct 
      {
        u8 _p[0x76C];
        s32 v;
      } *) D_800EEB9C)->v == 1)
      {
        temp_v1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x770)))) + 0x38));
        if ((temp_v1 & 1) != ((struct 
        {
          u8 _p[0x76C];
          s32 v;
        } *) D_800EEB9C)->v)
        {
          *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x770)))) + 0x38)) = (s32) (temp_v1 | 1);
        }
      }
      if (((struct 
      {
        u8 _p[0x774];
        s32 v;
      } *) D_800EEB9C)->v == 1)
      {
        temp_v1_2 = *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x778)))) + 0x38));
        if ((temp_v1_2 & 1) != ((struct 
        {
          u8 _p[0x774];
          s32 v;
        } *) D_800EEB9C)->v)
        {
          *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x778)))) + 0x38)) = (s32) (temp_v1_2 | 1);
        }
      }
    }
  }
  else
    if (func_800D1548(temp_a0) == 0)
  {
    *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + new_var2)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + new_var2)))) + 0x38))) & (~1));
    if ((*D_800859F2) & 8)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x754)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x754)))) + 0x38))) & (~1));
      *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x75C)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x75C)))) + 0x38))) & (~1));
    }
    if (((struct 
    {
      u8 _p[0x76C];
      s32 v;
    } *) D_800EEB9C)->v == 1)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x770)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x770)))) + 0x38))) & (~1));
    }
    if (((struct 
    {
      u8 _p[0x774];
      s32 v;
    } *) D_800EEB9C)->v == 1)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x778)))) + 0x38)) = (s32) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) D_800EEB9C) + 0x778)))) + 0x38))) & (~1));
    }
  }
}

void func_800B7264(s32 arg0) {
    extern M2C_UNK D_800EEB9C[];
    M2C_FIELD(D_800EEB9C, s32 *, 0) = arg0;
    M2C_FIELD(D_800EEB9C, s32 *, 4) = 0x20;
    M2C_FIELD(D_800EEB9C, s32 *, 0x740) = 0;
    func_800B6FA0();
}

void func_800B7298(s32 arg0) {
    typedef struct {
        u8 _p00[0x46];
        s16 unk46;
        s16 unk48;
        s16 unk4A;
    } Obj;
    extern s16 D_800ED88C[];
    extern Obj *D_800EFF6C[];
    extern struct {
        u8 _p00[0x1C];
        Obj *unk1C;
        u8 _p20[0x8];
        Obj *unk28[7];
        u8 _p44[0x708];
        Obj *unk74C;
        u8 _p750[0x4];
        Obj *unk754;
        u8 _p758[0x4];
        Obj *unk75C;
        u8 _p760[0x10];
        Obj *unk770;
        u8 _p774[0x4];
        Obj *unk778;
    } D_800EEB9C[];
    s32 i;

    switch (arg0) {
    case 0:
        break;
    case 1:
        if (*D_800ED88C == 1) {
            (*D_800EFF6C)->unk4A -= 2;
        }
        D_800EEB9C->unk1C->unk46 += 6;
        for (i = 0; i < 7; i++) {
            D_800EEB9C->unk28[i]->unk46 += 6;
        }
        D_800EEB9C->unk74C->unk46 -= 6;
        D_800EEB9C->unk754->unk46 -= 6;
        D_800EEB9C->unk75C->unk46 -= 6;
        D_800EEB9C->unk770->unk46 -= 6;
        D_800EEB9C->unk778->unk46 += 6;
        break;
    case 2:
        if (*D_800ED88C == 1) {
            (*D_800EFF6C)->unk4A += 2;
        }
        D_800EEB9C->unk1C->unk46 -= 6;
        for (i = 0; i < 7; i++) {
            D_800EEB9C->unk28[i]->unk46 -= 6;
        }
        D_800EEB9C->unk74C->unk46 += 6;
        D_800EEB9C->unk754->unk46 += 6;
        D_800EEB9C->unk75C->unk46 += 6;
        D_800EEB9C->unk770->unk46 += 6;
        D_800EEB9C->unk778->unk46 -= 6;
        break;
    }
}

void func_800B74A4(void) {
    typedef struct {
        u8 _p00[0x46];
        s16 unk46;
        s16 unk48;
        s16 unk4A;
    } Obj;
    typedef struct {
        u8 _p00[0xDC];
        u16 unkDC;
        u8 _pDE[0x8BC];
        u8 unk99A;
    } Sys;
    extern u16 D_8006AF80[];
    extern Sys D_8008ED68[];
    extern struct {
        u8 _p00[0x8A];
        u16 unk8A;
        u8 _p8C[0x11C];
    } D_80091618[];
    extern struct {
        u8 _p00[0x73C];
        s32 unk73C;
        u8 _p740[0xC];
        Obj *unk74C;
    } D_800EEB9C[];
    extern struct {
        u8 _p00[0x384];
        s16 unk384;
        s16 unk386;
        u8 _p388[0x414];
    } D_80100F38[];
    Sys *sys;
    s32 i;
    s32 sel;

    sys = D_8008ED68;
    i = 0;
    if ((u32)(sys->unkDC - 0xF) < 0x32) {
        do {
            if (i == D_800EEB9C->unk73C && i != *D_8006AF80) {
                sel = 1;
            } else {
                sel = i == D_80091618[*D_8006AF80].unk8A;
            }
            if (D_80100F38[i].unk384 == 1
                && (i == *D_8006AF80 || i == D_80091618[*D_8006AF80].unk8A)
                && sys->unk99A != D_80100F38[i].unk384
                && (s16)(D_80100F38[i].unk386 % 32) >= 0x10) {
            } else {
                func_8001F35C((s16)(D_800EEB9C->unk74C->unk46 + 0x32 + i * 0xD), (s16)(D_800EEB9C->unk74C->unk4A + 8), sel, 0, i != *D_8006AF80, i + 1, 1, 3);
            }
            i++;
        } while (i < 6);
    }
}

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

void func_800B768C(void) {
    typedef struct {
        u8 _p00[0x46];
        u16 unk46;
        u16 unk48;
        u16 unk4A;
    } Obj;
    typedef struct {
        u8 _p00[0x10];
        u16 unk10;
        u8 _p12[0x196];
    } S_91618;
    typedef struct {
        u8 _p00[0x73C];
        s32 unk73C;
    } S_EEB9C;
    typedef struct {
        u8 _p00[0x14];
        Obj *unk14;
    } S_EFF58;
    extern u16 D_8006AF80[];
    extern S_91618 D_80091618[];
    extern S_EEB9C D_800EEB9C[];
    extern S_EFF58 D_800EFF58[];
    s32 i;
    s32 c;
    S_EEB9C *p1;
    S_91618 *q;
    S_EFF58 *p2;

    i = 0;
    p1 = D_800EEB9C;
    q = D_80091618;
    p2 = D_800EFF58;
    do {
        if (i == p1->unk73C) {
            c = 1;
        } else if (i == *D_8006AF80) {
            c = 3;
        } else {
            c = (q[i].unk10 != 0xFFFF) * 2;
        }
        func_8001F35C((s16)(p2->unk14->unk46 + i * 0xD + 0x32), (s16)(p2->unk14->unk4A + 8), c, 0, 0, i + 1, 1, 5);
        i++;
    } while (i < 6);
}

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

void func_800B77AC(s32 a0, s32 a1) {
    typedef struct {
        u8 _p00[0x38];
        u32 unk38;
        u8 _p3C[0x18];
        s16 unk54;
        u8 _p56[0x22];
        s16 unk78;
    } Obj;
    extern struct {
        u8 _p00[0x754];
        Obj *unk754;
    } D_800EEB9C[];

    D_800EEB9C->unk754->unk38 &= ~8;
    D_800EEB9C->unk754->unk54 = ((a0 % 12) << 12) / 12;
    D_800EEB9C->unk754->unk54 += (a1 * 0x155) / 60;
    D_800EEB9C->unk754->unk78 = 0;
}

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

void func_800B786C(s32 a0) {
    typedef struct {
        u8 _p00[0x38];
        u32 unk38;
        u8 _p3C[0x18];
        s16 unk54;
        u8 _p56[0x22];
        s16 unk78;
    } Obj;
    extern struct {
        u8 _p00[0x75C];
        Obj *unk75C;
    } D_800EEB9C[];

    D_800EEB9C->unk75C->unk38 &= ~8;
    D_800EEB9C->unk75C->unk54 = (a0 << 12) / 60;
    D_800EEB9C->unk75C->unk78 = 0;
}

void func_800B78C4(void) {
    typedef struct {
        u8 _p00[0x38];
        u32 unk38;
        u8 _p3C[0x18];
        s16 unk54;
        u8 _p56[0x22];
        s16 unk78;
    } Obj;
    extern struct {
        u16 unk0;
        u16 unk2;
        s32 unk4;
    } D_8006AF80[];
    extern struct {
        u8 _p00[0x754];
        Obj *unk754;
        u32 unk758;
        Obj *unk75C;
    } D_800EEB9C[];
    s32 tempo;
    s32 total;
    s32 hora;
    s32 minuto;
    s32 resto;
    s32 intervalo;

    tempo = D_8006AF80->unk4;
    if (D_8006AF80->unk0 != 0xFFFF) {
        total = func_800B4704(1);
        resto = tempo % total;
        intervalo = total / 24;
        hora = resto / intervalo;
        minuto = (resto % intervalo) / (intervalo / 60);
        hora %= 12;
        D_800EEB9C->unk754->unk38 &= ~8;
        D_800EEB9C->unk754->unk54 = (hora << 12) / 12;
        D_800EEB9C->unk754->unk54 += (minuto * 0x155) / 60;
        D_800EEB9C->unk754->unk78 = 0;
        D_800EEB9C->unk75C->unk38 &= ~8;
        D_800EEB9C->unk75C->unk54 = (minuto << 12) / 60;
        D_800EEB9C->unk75C->unk78 = 0;
    }
}

s32 func_800B7A5C(void) {
    return 0;
}

s32 func_800B7A64(void) {
    return 0;
}

s32 func_800B7A6C(void) {
    return 4;
}

void func_800B7A74(void) {

}

s32 func_800B7A7C(void) {
    return 4;
}

void func_800B7A84(void) {

}

void func_800B7A8C(void) {

}

INCLUDE_ASM("asm/raise/nonmatchings/raise_800B61E4", func_800B7A94);

void func_800B7E68(void) {

}

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

/* Objeto de carta/sprite usado por func_800B6624 (flags em 0x34/0x38). */

void *func_800B6D98(s32 arg0, s32 arg1, s32 arg2, s16 arg3, u16 arg4, void *arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, u16 arg10, s16 arg11);

s32 func_800B7E70(s32 i)
{
  extern S_800EEB9C D_800EEB9C;
  S_800EEB9C *p = &D_800EEB9C;
  register short n;
  s32 *list;
  s32 k;
  for (k = 0; k < p->unk60[i]; k++)
  {
    if (p->unk3C8[i][k] == 1)
    {
      return 1;
    }
  }

  return 0;
}

void func_800B7ED8(s32 arg0) {
    typedef struct {
        u8 _p00[0x38];
        u32 b38_0 : 1;
        u32 _b38_1 : 31;
    } Obj;
    typedef struct {
        u8 _p00[0x10];
        s32 unk10;
        u8 _p14[8];
        Obj *unk1C;
        u8 _p20[8];
        Obj *unk28[7];
    } State;
    extern State D_800EEB9C[];
    s32 i;

    D_800EEB9C->unk10 = arg0;
    D_800EEB9C->unk1C->b38_0 = arg0;
    for (i = 0; i < 7; i++) {
        D_800EEB9C->unk28[i]->b38_0 = arg0;
    }
}

void func_800B7F40(s32 mode) {
    typedef struct Obj {
        u8 pad[0x38];
        u32 f38_0 : 1;
        u32 f38_1 : 3;
        u32 f38_4 : 2;
        u32 f38_6 : 1;
        u32 f38_7 : 25;
    } Obj;
    extern u8 D_800EEB9C[];
    u8 *base = D_800EEB9C;
    Obj *obj = *(Obj **)(base + 0x1C);

    *(s32 *)(base + 0x14) = mode;
    obj->f38_6 = mode != 1;
}

s32 func_800B7F74(s32 arg0, s32 arg1) {
    extern S_800EEB9C D_800EEB9C;
    return D_800EEB9C.unk3C8[arg0][arg1] == 1;
}

void func_800B7FA8(s32 arg0) {
    typedef struct {
        u8 _p00[0x38];
        u32 b38_0 : 1;
        u32 _b38_1 : 5;
        u32 b38_6 : 1;
        u32 _b38_7 : 25;
    } Obj;
    typedef struct {
        u8 _p00[8];
        s32 unk8;
        u8 _p0C[4];
        s32 unk10;
        s32 unk14;
        s32 unk18;
        Obj *unk1C;
        u8 _p20[4];
        s32 unk24;
        Obj *unk28[7];
        u8 _p44[0x1C];
        s32 unk60[7];
        u8 _p7C[0x1C];
        Obj *unk98[7];
        u8 _pB4[0x20];
        Obj *unkD4[7][9];
        u8 _p1D0[0x2F4];
        Obj *unk4C4[7][9];
    } State;
    extern State D_800EEB9C[];
    u32 val;
    s32 i;
    s32 j;

    D_800EEB9C->unk18 = arg0;
    val = arg0 != 1;
    D_800EEB9C->unk98[D_800EEB9C->unk24]->b38_0 = val;
    if (D_800EEB9C->unk24 == 5) {
        if (D_800EEB9C->unk8 == 1) {
            s32 temp = arg0 == 1;
            D_800EEB9C->unk10 = temp;
            D_800EEB9C->unk1C->b38_0 = temp;
            for (i = 0; i < 7; i++) {
                D_800EEB9C->unk28[i]->b38_0 = temp;
            }
            {
                s32 temp2 = arg0 != 1;
                D_800EEB9C->unk14 = temp2;
                D_800EEB9C->unk1C->b38_6 = temp2 != 1;
            }
        }
        func_800B5BA0(arg0);
        func_800B70A0((s16)(1 - arg0));
    } else {
        for (j = 0; j < D_800EEB9C->unk60[D_800EEB9C->unk24]; j++) {
            D_800EEB9C->unkD4[D_800EEB9C->unk24][j]->b38_0 = val;
            if (D_800EEB9C->unk24 < 2) {
                D_800EEB9C->unk4C4[D_800EEB9C->unk24][j]->b38_0 = val;
            }
        }
    }
}
