#include "common.h"

s32 func_800C7DD8(arg0, arg1, arg2, arg3)
u8 *arg0;
u8 *arg1;
s32 arg2;
s32 arg3;
{
    typedef struct {
        u32 (*b)[13];
        u8 _pad[0x30];
    } BoardEntry;
    extern BoardEntry D_801010B0[];
    register u8 *t2 asm("t2") = arg1;
    register BoardEntry *a1 asm("a1") = D_801010B0;
    u32 (*b)[13];
    u32 cell;
    s32 x;
    s32 y;
    u8 pos;

    b = a1[arg0[9]].b;
    if (t2[0] == 0x2E) {
        pos = t2[0x29];
        if (pos != 0) {
            x = (pos >> 4) - 1;
            y = (pos & 0xF) - 1;
            if ((u32)x >= 13 || y < 0 || y >= 13) {
                t2[0x29] = 0xFE;
                return 0;
            }

            cell = b[x][y];
            if ((s32)(cell & 0x3F) < 2 || ((cell >> 6) & 0x1FFF) != 1) {
                t2[0x29] = 0xFE;
                return 0;
            }

            if (x != t2[0x15] || y != t2[0x16]) {
                if (((u8 *)&b[x][y])[3] != 0) {
                    t2[0x29] = 0xFE;
                    return 0;
                }
            }

            ((u8 *)&b[t2[0x15]][t2[0x16]])[3] = 0;
            t2[0x15] = x;
            t2[0x16] = y;
            ((u8 *)&b[x][y])[3] = (arg2 << 7) | (arg3 + 1);
            t2[0x29] = 0xFF;
            return 1;
        }
    }
    return 0;
}

void __udivdi3(void)
{
  int new_var3;
  int new_var2;
  int new_var;
  int *new_var4;
 new_var3 = 0; new_var4 = &new_var3; new_var2 = *new_var4; func_800C7DD8(new_var); new_var2 = new_var2; new_var = new_var2;
}
