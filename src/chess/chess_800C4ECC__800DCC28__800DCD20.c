#include "common.h"

s32 func_800DCD20(s32 arg0)
{
    extern u8 D_80119660[];
    extern u8 D_8011970A[];
    u32 id;
    u8 *table;
    u32 count;
    u32 index;
    s8 column;
    s8 row;

    id = arg0 & 0xFF;
    table = D_80119660;
    count = func_800D7328(id, table) & 0xFF;
    if (count != 0) {
        index = table[func_800202A4(count) & 0xFF];
        row = index / 13U;
        column = index % 13U;
        func_800D90C0(id);
        func_800CFFF8(id, (u8)row, (u8)column);
        D_8011970A[0] = row;
        D_8011970A[1] = column;
        return 1;
    }
    return 0;
}

s32 func_800DCDE4(s32 arg0)
{
  extern u8 D_80118C18[];
  u8 *new_var;
  if (func_800202A4(100) < 10)
  {
    func_800D90C0(arg0 & 0xFF);
    *((u16 *) ((new_var = D_80118C18) + 0x5B4)) = (*((u16 *) ((new_var = D_80118C18) + 0x5B4))) + func_800202A4(300);
    return 1;
  }
  if (arg0)
  {
    return 0;
  }
  else
  {
    return 0;
  }
}

void func_800DCE48(void) {
    extern u8 D_80119710[];
    func_8001A998(D_80119710, 0x4C);
    func_800FE7B8();
}
