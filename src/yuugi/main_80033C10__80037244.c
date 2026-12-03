#include "common.h"
#include "yuugi.h"

typedef struct {
    u8 cmd;
    u8 arg;
    u8 pad[6];
    s32 value;
} Msg;

void func_80037244(s16 value, s8 arg)
{
  Msg m;
  m.cmd = 0x29;
  m.value = value;
  m.arg = arg;
  func_80036DB0(&m);
}

void func_8003727C(s16 value, s8 arg)
{
  Msg m;
  m.cmd = 0x2A;
  m.value = value;
  m.arg = arg;
  func_80036DB0(&m);
}

extern u8 D_800922F0[];

extern s32 SpuReadDecodedData(void *buf, s32 modo);

s32 func_800372B4(void)
{
    typedef struct {
        u16 flags;
        u8 pad[0x146];
        s32 status;
        u8 decoded[0x1000];
        s16 *a0, *a1, *b0, *b1;
        s32 energyA, energyB;
    } SoundState;
    SoundState *p = (SoundState *)D_800922F0;
    SoundState *r;
    s16 *a, *b;
    s32 i, v, other;

    if (p->flags & 3) {
        return 0;
    }

    v = SpuReadDecodedData(p->decoded, 5);
    p->status = v;
    if (v == 0) {
        a = p->a0;
        b = p->b0;
    } else {
        a = p->a1;
        b = p->b1;
    }

    ((SoundState *)D_800922F0)->energyA = 0;
    ((SoundState *)D_800922F0)->energyB = 0;
    for (i = 0; i < 256;) {
        ((SoundState *)D_800922F0)->energyA += (*a * *a) >> 8;
        ((SoundState *)D_800922F0)->energyB += (*b * *b) >> 8;
        i++;
        a++;
        b++;
    }
    r = (SoundState *)D_800922F0;
    v = ((s16 *)&r->energyA)[1];
    other = ((s16 *)&r->energyB)[1];
    r->energyA = v;
    r->energyB = other;
    return v;
}
