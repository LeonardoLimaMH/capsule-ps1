#include "common.h"

void func_800CF1B4(void) {
    typedef struct {
        u8 unk_0x0[0x1EC];
        s16 x, y, z;
        u8 unk_0x1F2[0xA];
        s16 tx, ty, tz;
        u8 unk_0x202[2];
        s16 vx, vy, vz;
        u8 unk_0x20A[2];
        s32 lim, dx2, diff, dz2;
        u8 unk_0x21C[0x580];
    } RaiseObject;
    extern RaiseObject D_80100F38[];
    extern u16 func_800B1260(void);
    extern s32 func_8001AB74(s32);
    u16 k = func_800B1260();
    RaiseObject *p = &D_80100F38[k];
    s32 x, z, dx, dz, diff;

    *(volatile u16 *)&p->x = (u16)p->x + (u16)p->vx;
    x = p->x - p->tx;
    dx = x * x;
    *(volatile u16 *)&p->z = (u16)p->z + (u16)p->vz;
    z = p->z - p->tz;
    dz = z * z;
    p->dx2 = dx;
    p->dz2 = dz;
    diff = p->lim - (p->dx2 + p->dz2);
    p->diff = diff;
    p->y = (u16)p->ty - ((s16)func_8001AB74(diff) * 2);
}
