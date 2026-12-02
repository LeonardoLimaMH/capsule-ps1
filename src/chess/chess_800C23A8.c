#include "common.h"

void func_800C23A8(u8 *arg0)
{
  struct D8ED68
  {
    u8 pad0[0x88];
    struct 
    {
      s32 btn;
      u8 pad[0xC];
    } pad_btn[2];
    u8 padA8[0x5B];
    u8 tick;
  };
  extern struct D8ED68 D_8008ED68[];
  extern u16 D_8008EE50[];
  s32 temp_s0_2;
  s32 temp_v1_2;
  u16 temp_v1;
  u16 var_v0_2;
  s32 temp_s0;
  u8 *temp_a0;
  temp_a0 = arg0 + 0x5D0;
  temp_s0 = temp_a0[0x5FA];
  switch (*D_8008EE50)
  {
    case 0:
      if (func_800B09B0(arg0) != 0)
    {
      func_80034AB0(0x57);
      func_80012628();
    }
      break;

    case 1:
      temp_s0_2 = func_800B7F34(arg0);
      func_800220B8(arg0);
      func_8009FDAC(arg0, temp_s0_2);
      *((u16 *) (arg0 + 0xC)) = 0;
      func_80012628();
      break;

    case 2:
      if (func_800212AC(arg0, 1, 2, 1) != 0)
    {
      func_80012628();
    }
      break;

    case 3:
      if (((u8 *) (((s32) temp_a0) + temp_s0))[0x10] != 0)
    {
      temp_v1 = *((u16 *) (arg0 + 0xC));
      if (D_8008ED68->tick >= 2U)
      {
        var_v0_2 = temp_v1 + D_8008ED68->tick;
      }
      else
      {
        var_v0_2 = temp_v1 + 1;
      }
      *((u16 *) (arg0 + 0xC)) = var_v0_2;
      if (((u32) (var_v0_2 & 0xFFFF)) >= 0x1FU)
      {
        func_800AECC4(temp_a0, temp_s0);
      }
    }
      temp_v1_2 = D_8008ED68->pad_btn[temp_s0].btn;
      if (!(temp_v1_2 & 0x20)) {
          if (!(temp_v1_2 & 0x40)) {
              break;
          }
      }
      func_80012628();
      break;

    case 4:
      if (func_800B0D70(arg0) != 0)
    {
      func_80012628();
    }
      break;

    case 5:
      func_80012604(9);
      break;

  }

}

void func_800C2524(u8 *arg0) {
    struct UnitGroups {
        u8 pad[0x18];
        u8 units[2][6][0x7C];
        struct {
            u8 pad[5];
            u8 mode;
        } state[2];
        u8 pad5F4[6];
        u8 side;
        u8 selection[2];
    };
    extern u8 D_801010B0[];
    u8 *base;
    u8 *unit;
    u8 *table;
    u8 *selection;
    s32 side;
    s32 value;

    base = arg0 + 0x5D0;
    side = base[0x5FA];
    selection = (u8 *)((s32)base + side);
    unit = ((struct UnitGroups *)base)->units[side][selection[0x5FB]];
    table = *(u8 **)(D_801010B0 + base[9] * 0x34);
    func_8001A998(arg0 + 0xCE6, 3);
    if (unit[0] == 0x17 && unit[0x29] == 1) {
        unit[0x29] = 2;
        value = 0xFF;
    } else {
        value = ((struct UnitGroups *)base)->state[side].mode;
        if (value != 0 && value != 4) {
            value = *(u32 *)(table + unit[0x15] * 0x34 + unit[0x16] * 4) & 0x3F;
        } else {
            value = 2;
        }
    }
    base[0x716] = value;
    switch (value) {
    case 3:
        func_80034AB0(0x58);
        func_800125AC(5);
        break;
    case 4:
        func_80034AB0(0x3A);
        func_800125AC(5);
        break;
    case 5:
        func_80034AB0(0x65);
        func_800125AC(5);
        break;
    case 6:
        func_80034AB0(0xA);
        func_800125AC(5);
        break;
    case 0xFF:
        func_80012604(3);
        break;
    default:
        func_80012604(4);
        break;
    }
}
