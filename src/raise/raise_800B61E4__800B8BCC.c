#include "common.h"

s16 func_800B8BCC(void)
{
  unsigned int new_var;
  extern u16 D_800EFA4A[];
  extern u16 D_800EFA4C[];
  u16 temp_a0;
  new_var = *D_800EFA4C;
  temp_a0 = *D_800EFA4A;
  *D_800EFA4A = new_var;
  return (s16) (new_var - temp_a0);
}

typedef struct {
    u8 pad0[0x90];
    u16 unk90;
    u8 pad92[0x1A8 - 0x92];
} S_80091618;

typedef struct {
    u8 pad0[0x332];
    s16 unk332;
    s16 unk334;
    s16 unk336;
    s16 unk338;
    u8 pad33A[0x79C - 0x33A];
} S_80100F38;

extern S_80091618 D_80091618[];

extern S_80100F38 D_80100F38[];

extern s16 D_8010126A[];

extern s32 D_800EE9B8[];

extern u16 func_800B1260(s32);

extern void func_800E33E4(s32, s16 *, s16 *);

extern void func_800E3260(s32, s32, s32);

extern void func_800E355C(s32);

void func_800B8BF0(s32 arg0)
{
    u16 i = func_800B1260(arg0);

    if (i == 0xFFFF) {
        return;
    }
    if (D_800EE9B8[1 - arg0] == 1) {
        if (arg0 == 1) {
            D_80100F38[i].unk332 = D_80100F38[i].unk336;
            D_80100F38[i].unk334 = D_80100F38[i].unk338;
        } else {
            D_80100F38[i].unk336 = D_80100F38[i].unk332;
            D_80100F38[i].unk338 = D_80100F38[i].unk334;
        }
    } else if (D_800EE9B8[1 - arg0] == -1) {
        if (arg0 == 1) {
            D_80100F38[i].unk336 = D_80100F38[i].unk332;
            D_80100F38[i].unk338 = D_80100F38[i].unk334;
        } else {
            D_80100F38[i].unk332 = D_80100F38[i].unk336;
            D_80100F38[i].unk334 = D_80100F38[i].unk338;
        }
    } else if (D_80091618[i].unk90 != 0) {
        func_800E33E4(arg0, &D_8010126A[i * 0x3CE], &D_8010126A[i * 0x3CE + 1]);
    }
    D_80091618[i].unk90 = 0;
    D_800EE9B8[1 - arg0] = 0;
    func_800E3260(arg0, D_80100F38[i].unk332, D_80100F38[i].unk334);
    func_800E355C(arg0);
}

void func_800B8DDC(void) {
    extern s16 D_800ED88C[];
    (*D_800ED88C) = 0;
    func_800B7264(2);
}
