#include "common.h"

#define PL(a) (D_80100F38 + (func_800B1260(a) & 0xFFFF) * 0x79C)
#define P32(o) (*(s32 *)(p + (o)))
#define P16(o) (*(u16 *)(p + (o)))
#define PS16(o) (*(s16 *)(p + (o)))
extern u8 D_80100F38[];
extern s32 func_800B1260(s32);
extern void func_800CD530(s32);

s32 func_800C57A8(s32 a0) {
    typedef struct {
        u8 _p0[0x6E0];
        s32 arr[1];
    } S_EEB9C;
    extern s32 D_800EE5D0[];
    extern u8 D_800EEB9C[];
    extern s32 func_80019F30(s32, s32);

    u8 *p = PL(a0);
    s32 arg1_val;
    s32 v;

    arg1_val = D_800EE5D0[6] + ((S_EEB9C *)D_800EEB9C)->arr[PS16(0x2BA)];
    v = func_80019F30(D_800EE5D0[0] | 0x60000, arg1_val);
    *(s32 *)(*(u8 **)(p + 0x230 + PS16(0x2BA) * 4) + 0x18) = v;
    P16(0x37A) = 0;
    return v;
}

void func_800C5850(void *arg0, void *arg1, s32 arg2, s32 arg3, volatile int arg4)
{
  int new_var;
  *((s16 *) (((s8 *) arg1) + 0x46)) = (s16) ((*((u16 *) (((s8 *) arg0) + 0x46))) + arg2);
  new_var = 0x4A;
  *((s16 *) (((s8 *) arg1) + new_var)) = (s16) ((*((u16 *) (((s8 *) arg0) + 0x4A))) + arg3);
  *((s16 *) (((s8 *) arg1) + 0x4E)) = (s16) ((*((u16 *) (((s8 *) arg0) + 0x4E))) + arg4);
}
