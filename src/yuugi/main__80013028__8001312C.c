#include "common.h"
#include "yuugi.h"

typedef struct {
    u32 mode;
    void *crect;
    u32 *caddr;
    void *prect;
    u32 *paddr;
} Tim;

extern s32 ReadTIM();
extern s32 func_80019F30();

s32 func_8001312C(s32 arg0, s32 arg1) {
    extern u8 D_8008ED68[];
    u8 *temp_a0;
    u8 *base = D_8008ED68;

    temp_a0 = base + arg0 * 0x22;
    if (((temp_a0[0x3D] >> 4) == 4) && (arg1 == 0)) {
        return temp_a0[0x3F] | (temp_a0[0x3E] << 8);
    }
    return 0xFFFF;
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main__80013028__8001312C", func_80013180);

void func_800131C0(void) {
    typedef struct {
        u32 now;
        volatile u32 old;
        u32 trig;
        u32 rel;
    } PadState;
    typedef struct {
        u8 unk0[0x80];
        PadState pad[2];
        u8 unkA0[4];
        u32 hold[2][4];
    } PadWork;
    extern PadWork D_8008ED68;
    extern void func_8004FEDC(void);
    extern void func_8004FEEC(void);
    u32 st[2];
    PadWork *w = &D_8008ED68;
    u8 *p;
    u32 v, cur, old, *c;
    s32 i, j;
    PadWork *pw;
    PadWork *pd;

    func_8004FEDC();
    for (i = 0; i < 2; i++) {
        p = (u8 *)w + i * 0x22;
        if ((p[0x3D] >> 4) == 4) {
            v = p[0x3F] | (p[0x3E] << 8);
        } else {
            v = 0xFFFF;
        }
        st[i] = ~v & 0xFFFF;
        func_8004FEEC();
        cur = st[i];
        old = w->pad[i].now;
        w->pad[i].old = old;
        w->pad[i].now = cur;
        w->pad[i].trig = ~old & cur;
        w->pad[i].rel = ~w->pad[i].now & w->pad[i].old;
    }
    i = 0;
    {
        register s32 bit asm("t1") = 1;
        pw = w;
        pd = &D_8008ED68;
        do {
            c = pw->hold[0];
            for (j = 0; j < 4; j++) {
                if (pd->pad[0].now & (bit << (j + 12))) {
                    c[j] += (((u8 *)w)[0x103] >= 2U) ? ((u8 *)w)[0x103] : 1;
                } else {
                    c[j] = 0;
                }
            }
            pw = (PadWork *)((u8 *)pw + 0x10);
            i++;
            pd = (PadWork *)((u8 *)pd + 0x10);
        } while (i < 2);
    }
}
