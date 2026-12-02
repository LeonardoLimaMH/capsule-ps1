#include "common.h"

extern u8 D_8008ED68[];
extern u8 D_800AD55C[];
extern s32 func_80015D14(u8 *);
extern void func_80016148(u8 *);
extern void SetPolyFT4(u8 *);
extern void SetShadeTex(u8 *, s32), SetSemiTrans(u8 *, s32);
extern u16 GetTPage(s32, s32, s32, s32);
extern u16 GetClut(s32, s32);
extern s32 rcos(s32), rsin(s32);

#define WORK (*(u8 **)D_8008ED68)
#define FADE (*(s32 *)(D_8008ED68 + 0xA74))
#define SCRW (*(s32 *)(D_8008ED68 + 0x108))
#define SCRH (*(s32 *)(D_8008ED68 + 0x10C))
#define O8(o) (*(u8 *)(obj + (o)))
#define OS8(o) (*(s8 *)(obj + (o)))
#define O16(o) (*(u16 *)(obj + (o)))
#define OS16(o) (*(s16 *)(obj + (o)))
#define O32(o) (*(u32 *)(obj + (o)))
#define F16(p, o) (*(u16 *)((p) + (o)))
#define FS16(p, o) (*(s16 *)((p) + (o)))

static inline s32 Etc981_fade(u8 c) {
    s32 f = FADE;
    if (f == 0x1000) return c;
    if (f < 0x1000) return (c * f) / 4096;
    return ((0xFF - c) * (f - 0x1000)) / 4096 + c;
}

static inline u8 *Etc981_alloc_prim(void) {
    u8 *w = WORK;
    u8 *p = *(u8 **)(w + 0x1090);
    u8 *next = 0;
    if (p && !(w + 0x4594 < p + 0x28)) next = p + 0x28;
    *(u8 **)(w + 0x1090) = next;
    return p;
}

static inline void Etc981_add_prim(u8 *obj, u8 *p) {
    u32 *ot = (u32 *)(WORK + OS16(0x4E) * 4 + 0x70);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = (u32 *)(WORK + OS16(0x4E) * 4 + 0x70);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

static inline u16 Etc981_clut(u8 *obj, u16 idx, s32 cx, u16 cy) {
    s32 x, y, v, q;
    s32 mode = O32(0x34) & 0x7F;
    if (mode == 0) {
        v = idx + OS16(0x64);
        q = v / 16;
        x = cx + (v - q * 16) * 16;
        y = (s16)cy + OS16(0x66) + q;
    } else if (mode == 1) {
        x = 0x100;
        y = 0x1FE;
    } else {
        x = 0x3F0;
        y = 0x17F;
    }
    return GetClut(x, y);
}

/* Elemento de 0x7C bytes da matriz [?][6] em +0x5E8 (0x2E8 = 6 * 0x7C). */
typedef struct {
    u8 unk0;
    u8 pad1[0x29];
    u8 unk2A;
    u8 pad2B[0x51];
} Etc7C;

typedef struct {
    u8 pad0[0x5E8];
    Etc7C unk5E8[1][6];
} EtcCtx;

/* Versões inline de func_800979BC e func_80097D8C (usadas por func_8009807C). */
static inline s32 Etc_GetVramAddr(s32 arg0) {
    if (arg0 < 10) {
        return arg0 * 0xE000 + (s32)0x80140000;
    }
    return (arg0 - 10) * 0xE000 + (s32)0x80124000;
}

static inline s32 Etc_FindPrev(EtcCtx *arg0, s32 arg1, s32 arg2) {
    register s32 ret asm("t1");
    s32 var_a1;
    u8 id;

    ret = 0;
    id = arg0->unk5E8[arg1][arg2].unk0;
    var_a1 = arg1;
    if (var_a1 != 0) {
        goto loop;
    }
    if (arg2 == 0) {
        goto end;
    }
loop:
    if (arg2 == 0) {
        goto wrap;
    }
dec:
    arg2--;
    goto check;
wrap:
    var_a1--;
    arg2 = 4;
check:
    if (id == arg0->unk5E8[var_a1][arg2].unk0) {
        register u32 temp asm("v0") = arg0->unk5E8[var_a1][arg2].unk2A;
        ret = temp + 1;
    }
    if (var_a1 != 0) {
        goto loop;
    }
    if (arg2 != 0) {
        goto dec;
    }
end:
    return ret;
}

s32 func_800979BC(s32 arg0) {
    register s32 a asm("v0");
    register s32 b asm("v1");

    if (arg0 >= 10) {
        a = 0x80124000;
        arg0 -= 10;
        b = arg0 * 0xE000;
    } else {
        a = arg0 * 0xE000;
        b = 0x80140000;
    }
    return a + b;
}

extern void (*D_800AEF98[])(void);

void func_800979FC(void) {
    extern u8 D_80085428[];
    register u8 *p asm("a1") = D_80085428;
    register s32 v1 asm("v1");
    register s32 s0 asm("s0");
    register s32 s1 asm("s1");
    s32 off1;
    s32 off2;
    s32 a0;

    off1 = p[0xD78] * 0x7C;
    off2 = p[0xD77] * 0x2E8;
    off1 += off2;
    off1 += (s32)p;
    a0 = *(u8 *)(off1 + 0x612);

    v1 = a0;
    if (a0 < 10) {
        s32 t = a0 * 0xE000;
        a0 = t + (s32)0x80140000;
    } else {
        a0 = 0x80124000;
        a0 = (v1 - 10) * 0xE000 + a0;
    }

    s0 = 0;
    func_8001A49C(a0, p);
    s1 = 0x03C00000;
    do {
        register s32 step asm("v0");
        func_80012A20(func_80019F30(0x20174, s0), 3, (s16)(s1 >> 16), 0x180);
        step = 0x00200000;
        s1 += step;
        s0++;
    } while (s0 < 2);
}

extern void (*D_800AEF98[])(void);

s32 func_80097AF0(s32 arg0, s32 arg1, s32 arg2)
{
  s8 *new_var;
  new_var = (s8 *) (arg0 + ((arg2 * 0x7C) + (arg1 * 0x2E8)));
  return (*((u8 *) (new_var + 0x5E8))) + 0x10D;
}

typedef struct { s16 x, y, w, h; } Etc97BRect;
extern void MoveImage(Etc97BRect *, s32, s32);
static inline void Etc97B_Draw(s32 handle, s32 offset) {
    extern u8 D_800AD55C[];
    extern void func_80012A20(s32, s32, s32, s32);
    register u8 *h asm("s1") = (u8 *)handle;
    register u8 *t asm("s2") = D_800AD55C + offset;
    register s32 i asm("s0") = 0;
    do {
        s32 a = *(s32 *)(h + 0xC);
        h += 4;
        func_80012A20(a, 3, (s16)(*(u16 *)t + (i++ << 5)), *(s16 *)(t + 2));
    } while (i < 2);
}
static inline void Etc97B_Move(s32 offset) {
    extern u8 D_800AD55C[];
    extern void MoveImage(Etc97BRect *, s32, s32);
    Etc97BRect r;
    register u8 *t asm("s2") = D_800AD55C + offset;
    register s32 x asm("s1") = 0x3C0;
    register s32 i asm("s0") = 0;
    do {
        r.x = x;
        x += 0x20;
        r.y = 0x180;
        r.w = 0x20;
        r.h = 0x80;
        MoveImage(&r, *(s16 *)t + (i++ << 5), *(s16 *)(t + 2));
    } while (i < 2);
}
void func_80097B24(u8 *base, s32 side, s32 slot) {
    extern s32 func_80019F30(u32, s32);
    extern void func_80012A20(s32, s32, s32, s32);
    s16 rect[4];
    s32 *p;
    s16 *t;
    register s32 i asm("s0");
    s32 x;
    s32 off;
    s32 image;
    register s32 ret asm("v0");
    u8 *entry;
    s32 index = slot * 124;

    index += side * 744;
    entry = (u8 *)((u32)base + index);
    if (entry[0x5E8] != 0x5C) {
        register s32 off asm("v0");
        register s32 mode asm("a1");
        register s16 *table asm("a1");
        s32 j;
        s32 id;
        id = entry[0x5E8];
        id += 0x10D;
        id |= 0x10000;
        ret = func_80019F30(id, 0);
        j = 0;
        table = (s16 *)D_800AD55C;
        t = (s16 *)((u8 *)table + (slot * 4 + side * 24));
        p = (s32 *)ret;
        mode = 3;
        do {
        image = p[3];
        p++;
        off = j << 5;
        j++;
        func_80012A20(image, mode, (s16)((u16)t[0] + off), t[1]);
        mode = 3;
        } while (j < 2);
    } else {
        register s16 *table asm("v0");
        register s16 *r asm("a0");
        i = 0;
        table = (s16 *)D_800AD55C;
        t = (s16 *)((u8 *)table + (slot * 4 + side * 24));
        x = 0x3C0;
    loop2:
        r = rect;
        rect[0] = x;
        x += 0x20;
        off = i << 5;
        i++;
        rect[1] = 0x180;
        rect[2] = 0x20;
        rect[3] = 0x80;
        MoveImage((Etc97BRect *)rect, t[0] + off, t[1]);
        if (i < 2) goto loop2;
    }
}

static inline s32 func_80097C6C_img(u8 *arg0, s32 arg1, s32 arg2) {
    return arg0[arg2 * 0x7C + arg1 * 0x2E8 + 0x5E8] + 0x10D;
}
void func_80097C6C(u8 *base, s32 side, s32 slot) {
    extern s32 func_80019F30(s32, s32);
    extern void func_80012A20(s32, s32, s32, s32);

    register s32 r_side asm("s1");
    s32 side_off;
    u8 *e;
    s32 slot_off;
    s32 k;
    u8 *h;
    u8 *e0;
    u8 *b2;

    r_side = side;
    side_off = r_side * 0x2E8;
    e0 = base + side_off + 0x5E8;
    slot_off = slot * 124;

    b2 = base + (slot_off + side_off);
    e = e0 + slot_off;
    k = e[0x26] * 2 + 2;
    h = (u8 *)func_80019F30((b2[0x5E8] + 0x10D) | 0x10000, 0);

    if (e[0x26] != 3) {
        s32 side_shift = r_side << 23;
        s32 x = 0x2800000;
        s32 i = 0;
        do {
            register s32 step asm("v0");
            func_80012A20(*(s32 *)(h + (k + i) * 4 + 0xC), 3, x >> 16, side_shift >> 16);
            i++;
            step = 0x200000;
            x += step;
        } while (i < 2);
    } else {
        func_80012A20(*(s32 *)(h + k * 4 + 0xC), 3, (s16)(slot * 32 + 0x2C0), (s32)(r_side << 23) >> 16);
    }
}

s32 func_80097D8C(s32 arg0, s32 arg1, s32 arg2)
{
  s32 var_a3;
  s32 var_a1;
  u8 *new_var;
  s32 var_a2;
  u8 temp_t0;
  void *temp_v1;
  var_a1 = arg1;
  var_a2 = arg2;
  new_var = (u8 *) (((s8 *) (arg0 + ((var_a2 * 0x7C) + (var_a1 * 0x2E8)))) + 0x5E8);
  temp_t0 = *new_var;
  var_a3 = 0;
  if (var_a1 != 0)
  {
    goto loop_2;
  }
  if (var_a2 == 0)
  {
    goto block_9;
  }
  loop_2:
  if (var_a2 == 0)
  {
    goto block_4;
  }

  block_3:
  var_a2 -= 1;

  goto block_5;
  block_4:
  var_a1 -= 1;

  var_a2 = 4;
  block_5:
  temp_v1 = arg0 + ((var_a2 * 0x7C) + (var_a1 * 0x2E8));

  if (temp_t0 != (*((u8 *) (((s8 *) temp_v1) + 0x5E8))))
  {
    goto block_7;
  }
  var_a3 = (*((u8 *) (((s8 *) temp_v1) + 0x612))) + 1;
  block_7:
  if (var_a1 != 0)
  {
    goto loop_2;
  }

  if (var_a2 != 0)
  {
    goto block_3;
  }
  block_9:
  return var_a3;

}

void func_80097E40(EtcCtx *arg0, s32 arg1) {
    extern void func_800979FC();
    extern void func_8001A464(s32, s32);
    extern void func_80019F30(s32, void *);
    extern void func_800190F4(s32, s32, s32, s32);
    s32 i;
    s32 slot = 5;

    for (i = 0; i < 2; i++) {
        s32 prev;
        s32 var_a1;
        s32 var_a2;
        u8 id;

        prev = 0;
        var_a1 = i;
        var_a2 = slot;
        id = arg0->unk5E8[i][slot].unk0;
        if (var_a1 != 0) {
            goto loop;
        }
        if (var_a2 == 0) {
            goto end;
        }
    loop:
        if (var_a2 == 0) {
            goto wrap;
        }
    dec:
        var_a2--;
        goto check;
    wrap:
        var_a1--;
        var_a2 = 4;
    check:
        if (id == arg0->unk5E8[var_a1][var_a2].unk0) {
            prev = arg0->unk5E8[var_a1][var_a2].unk2A + 1;
        }
        if (var_a1 != 0) {
            goto loop;
        }
        if (var_a2 != 0) {
            goto dec;
        }
    end:
        if (prev != 0) {
            arg0->unk5E8[i][slot].unk2A = prev - 1;
            continue;
        }
        if (i != 0 && arg0->unk5E8[1][slot].unk0 == arg0->unk5E8[0][slot].unk0) {
            arg0->unk5E8[i][slot].unk2A = 10;
            continue;
        }
        {
            u8 c = arg0->unk5E8[i][slot].unk0;
            s32 id_val = c + 0x10D;
            arg0->unk5E8[i][slot].unk2A = i + 10;
            if (c == 0x5C) {
                func_8001A464(0x174, Etc_GetVramAddr(arg0->unk5E8[i][slot].unk2A));
                ((u8 *)arg0)[0xD77] = i;
                ((u8 *)arg0)[0xD78] = slot;
                func_80019F30(0x174, func_800979FC);
            }
            func_8001A464(id_val, Etc_GetVramAddr(arg0->unk5E8[i][slot].unk2A));
            func_80019F30(id_val, 0);
        }
    }
    func_800190F4(0xFF, arg1, 0, 0);
}

void func_8009807C(EtcCtx *arg0, s32 arg1, s32 arg2) {
    extern void func_8001A49C();
    register s32 ret asm("t2") = 0;
    Etc7C *p = &arg0->unk5E8[arg1][arg2];

    if (arg2 != 5) {
        if (Etc_FindPrev(arg0, arg1, arg2) != 0) {
            ret = 1;
        }
    } else if (p->unk2A < 10 || arg1 != p->unk2A - 10) {
        ret = 1;
    }
    if (ret == 0) {
        func_8001A49C(Etc_GetVramAddr(p->unk2A));
    }
}

typedef struct { u32 hidden:1; u32 other:31; } Etc981_Flags;
static inline s32 Etc981_fade2(u8 *global, s32 c) {
    s32 f = *(s32 *)(global + 0xA74);
    if (f == 0x1000) return c;
    if (f < 0x1000) return (c * f) / 4096;
    return ((0xFF - c) * (f - 0x1000)) / 4096 + c;
}
static inline u8 *Etc981_alloc2(u8 *global) {
    u8 *w = *(u8 **)global;
    u8 *p = *(u8 **)(w + 0x1090);
    u8 *next = 0;
    if (p && !(w + 0x4594 < p + 0x28)) next = p + 0x28;
    *(u8 **)(w + 0x1090) = next;
    return p;
}
static inline void Etc981_add2(u8 *global, u8 *obj, u8 *p) {
    u32 *ot = (u32 *)(*(u8 **)global + OS16(0x4E) * 4 + 0x70);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = (u32 *)(*(u8 **)global + OS16(0x4E) * 4 + 0x70);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}
typedef struct {
    u8 *work;
    u8 pad4[0x104];
    s32 scrW;
    s32 scrH;
    u8 pad110[0x964];
    s32 fade;
} Ed981_t;
#define ED981 ((Ed981_t *)D_8008ED68)
static inline s32 Etc981_fade3(s32 c) {
    s32 f = ED981->fade;
    if (f == 0x1000) return c;
    if (f < 0x1000) return (c * f) / 4096;
    return ((0xFF - c) * (f - 0x1000)) / 4096 + c;
}
static inline u8 *Etc981_alloc3(void) {
    u8 *w = ED981->work;
    u8 *p = *(u8 **)(w + 0x1090);
    u8 *next = 0;
    if (p && !(w + 0x4594 < p + 0x28)) next = p + 0x28;
    *(u8 **)(w + 0x1090) = next;
    return p;
}
static inline void Etc981_add3(u8 *obj, u8 *p) {
    u32 *ot = (u32 *)(ED981->work + OS16(0x4E) * 4 + 0x70);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = (u32 *)(ED981->work + OS16(0x4E) * 4 + 0x70);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}
typedef struct {
    s16 x;
    s16 y;
    u8 *tp;
    u8 *cl;
    u16 clut;
    u16 u;
    u16 v;
    u16 flip;
    u16 w;
    u16 h;
    u8 pad18[0xC];
} Etc981_Frame;

typedef struct {
    s32 count;
    s32 pad04;
    Etc981_Frame *frames;
} Etc981_Anim;

static inline void Etc981_add_ot(u8 *global, u8 *obj, u8 *p) {
    u32 *ot = (u32 *)(OS16(0x4E) * 4 + (u32)*(u8 **)global + 0x70);
    *(u32 *)p = (*(u32 *)p & 0xFF000000) | (*ot & 0xFFFFFF);
    ot = (u32 *)(OS16(0x4E) * 4 + (u32)*(u8 **)global + 0x70);
    *ot = (*ot & 0xFF000000) | ((u32)p & 0xFFFFFF);
}

void func_800981F0(u8 *obj) {
    if ((((Etc981_Flags *)(obj + 0x38))->hidden) == 1) return;
    while (func_80015D14(obj + 0x14));
    if (*(u32 *)(obj + 0x18) == 0) return;
    if ((O32(0x38) >> 3) & 1) func_80016148(obj);
    if (OS16(0x54) == 0) {
        Etc981_Anim *anim;
        Etc981_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0, cx_s;
        u8 *p, *cl;
        u8 *global = D_8008ED68;
        anim = *(Etc981_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = Etc981_fade2(global, O8(0x58));
        g = Etc981_fade2(global, O8(0x59));
        b = Etc981_fade2(global, O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight = (*(s32 *)(scr + 0x10C)) / 2;

            x0 = OS16(0x46) + halfWidth;
            y0 = OS16(0x4A) + halfHeight;
        }
        x0 += OS8(0x56);
        cl = fr->cl;
        cy = F16(cl, 6) + O16(0x2E);
        y0 += OS8(0x57);
        cx = F16(cl, 4) + O16(0x2C);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            s32 sx = 0, sy = 0;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + OS16(0x66);
                    cq = adjusted + cq;
                    F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((O32(0x34) & 0x7F) == 1) {
                F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - OS8(0x56)) * OS16(0x50)) / 32;
            xb = (fr->w * OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - OS8(0x57)) * OS16(0x52)) / 32;
            yb = (fr->h * OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                F16(p, 8) = F16(p, 0x18) = xa / 128 + x0;
                F16(p, 0x10) = F16(p, 0x20) = xb / 128 + x0;
                if (FS16(p, 0x20) < FS16(p, 8)) sx = -1;
                F16(p, 0xA) = F16(p, 0x12) = ya / 128 + y0;
                F16(p, 0x1A) = F16(p, 0x22) = yb / 128 + y0;
                if (FS16(p, 0xA) > FS16(p, 0x22)) sy = -1;
            }
            tp = fr->tp;
            texX = FS16(tp, 4);
            texBaseX = F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((O32(0x80) * 4 + O32(0x7C) * 24) + (u32)D_800AD55C);
                tx = F16(e, 0);
                ty = F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((O32(0x80) * 4 + O32(0x7C) * 24) + (u32)D_800AD55C);
                tx = F16(e, 0) + 0x20;
                ty = F16(e, 2);
            } else {
                tx = texBaseX + O16(0x28);
                ty = F16(tp, 6) + O16(0x2A);
            }
            F16(p, 0x16) = GetTPage(0, (O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            Etc981_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    } else {
        Etc981_Anim *anim;
        Etc981_Frame *base, *fr;
        u8 r, g, b;
        u16 cy, cx;
        s32 x0, y0;
        u8 *p, *cl;
        s32 C, S;
        s32 sx, sy;
        s32 cx_s;
        u8 *global = D_8008ED68;
        anim = *(Etc981_Anim **)(obj + 0x18);
        base = anim->frames;
        fr = base + anim->count - 1;
        r = Etc981_fade2(global, O8(0x58));
        g = Etc981_fade2(global, O8(0x59));
        b = Etc981_fade2(global, O8(0x5A));
        {
            u8 *scr = D_8008ED68;
            s32 halfWidth = (*(s32 *)(scr + 0x108)) / 2;
            s32 halfHeight;
            x0 = OS16(0x46) + halfWidth;
            halfHeight = (*(s32 *)(scr + 0x10C)) / 2;
            cl = fr->cl;
            cy = F16(cl, 6) + O16(0x2E);
            y0 = OS16(0x4A) + halfHeight;
        }
        cx = F16(cl, 4) + O16(0x2C);
        C = rcos(OS16(0x54));
        S = rsin(OS16(0x54));
        x0 += OS8(0x56);
        y0 += OS8(0x57);
        if (fr < base) return;
        cx_s = (s16)cx;
        do {
            s32 xa, xb, ya, yb, t, tx, ty, u, v, w, flip;
            register u8 *tp asm("a0");
            s16 texX;
            register u32 texBaseX asm("a1");
            sx = 0;
            sy = 0;
            {
                u32 var_a2 = 0;
                u8 *ctx;
                p = *(u8 **)(*(u8 **)global + 0x1090);
                ctx = *(u8 **)global;
                if (p != 0) {
                    u32 end = (u32)(p + 0x28);
                    if ((u32)(ctx + 0x4594) >= end) {
                        var_a2 = end;
                    }
                }
                *(u32 *)(ctx + 0x1090) = var_a2;
            }
            SetPolyFT4(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, (O32(0x38) >> 6) & 1);
            p[4] = r;
            p[5] = g;
            p[6] = b;
            if ((O32(0x34) & 0x7F) == 0) {
                register s32 index asm("v1") = fr->clut;
                register s32 adjusted asm("v0") = OS16(0x64);
                register s32 cv asm("a2") = index + adjusted;
                register s32 cq asm("a1");

                adjusted = cv;
                if (cv < 0) adjusted = cv + 15;
                cq = adjusted >> 4;
                {
                    register s32 x asm("a0");

                    adjusted = (cv - cq * 16) * 16;
                    x = cx_s + adjusted;
                    adjusted = (s16)cy + OS16(0x66);
                    cq = adjusted + cq;
                    F16(p, 0xE) = GetClut(x, cq);
                }
            } else if ((O32(0x34) & 0x7F) == 1) {
                F16(p, 0xE) = GetClut(0x100, 0x1FE);
            } else {
                F16(p, 0xE) = GetClut(0x3F0, 0x17F);
            }
            xa = ((fr->x - OS8(0x56)) * OS16(0x50)) / 32;
            xb = (fr->w * OS16(0x50)) / 32 + xa;
            flip = fr->flip;
            if (flip & 2) { t = xa; xa = xb; xb = t; }
            ya = ((fr->y - OS8(0x57)) * OS16(0x52)) / 32;
            yb = (fr->h * OS16(0x52)) / 32 + ya;
            if (flip & 1) { t = ya; ya = yb; yb = t; }
            {
                s32 leftCos = xa * C;
                s32 topSin = ya * S;
                s32 rightCos = xb * C;
                s32 bottomSin = yb * S;
                s16 right;

                F16(p, 8) = (leftCos - topSin) / 524288 + x0;
                F16(p, 0x10) = (rightCos - topSin) / 524288 + x0;
                F16(p, 0x18) = (leftCos - bottomSin) / 524288 + x0;
                right = (rightCos - bottomSin) / 524288 + x0;
                F16(p, 0x20) = right;
                if (right < FS16(p, 8)) sx = -1;
            }
            {
                s32 topCos = ya * C;
                s32 rightSin = xb * S;
                s32 bottomCos = yb * C;
                s32 leftSin = xa * S;
                s16 bottom;

                F16(p, 0x12) = (rightSin + topCos) / 524288 + y0;
                F16(p, 0xA) = (leftSin + topCos) / 524288 + y0;
                F16(p, 0x1A) = (leftSin + bottomCos) / 524288 + y0;
                bottom = (rightSin + bottomCos) / 524288 + y0;
                F16(p, 0x22) = bottom;
                if (bottom < FS16(p, 0xA)) sy = -1;
            }
            tp = fr->tp;
            texX = FS16(tp, 4);
            texBaseX = F16(tp, 4);
            if (texX == 0x140) {
                u8 *e = (u8 *)((O32(0x80) * 4 + O32(0x7C) * 24) + (u32)D_800AD55C);
                tx = F16(e, 0);
                ty = F16(e, 2);
            } else if (texX == 0x160) {
                u8 *e = (u8 *)((O32(0x80) * 4 + O32(0x7C) * 24) + (u32)D_800AD55C);
                tx = F16(e, 0) + 0x20;
                ty = F16(e, 2);
            } else {
                tx = texBaseX + O16(0x28);
                ty = F16(tp, 6) + O16(0x2A);
            }
            F16(p, 0x16) = GetTPage(0, (O32(0x38) >> 4) & 3, (s16)tx, (s16)ty);
            w = fr->w;
            u = fr->u + ((tx & 0x20) << 2);
            if ((O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sx) {
                if (u > 0) u--;
                else w--;
            }
            v = u + w;
            if (v >= 0x100) v = 0xFF;
            if (OS16(0x50) >= 0x2000) {
                if (!sx) v--;
                else u++;
            }
            p[0xC] = u;
            p[0x1C] = u;
            p[0x24] = v;
            p[0x14] = v;
            w = fr->h;
            v = fr->v + (ty & 0x80);
            if ((O16(0x54) & 0xFFF) != 0) {
                w--;
            } else if (sy) {
                if (v > 0) v--;
                else w--;
            }
            { s32 h = w; w = v + h; }
            if (w >= 0x100) w = 0xFF;
            if (OS16(0x52) >= 0x2000) {
                if (!sy) w--;
                else v++;
            }
            p[0x25] = w;
            p[0x1D] = w;
            p[0xD] = v;
            p[0x15] = v;
            Etc981_add_ot(global, obj, p);
            fr--;
        } while (!(fr < base));
    }
}

void func_800991AC(u8 *arg0) {
    extern u8 D_80085A0D[];
    extern void func_800A4964(u8 *);
    extern s32 func_800372B4();
    extern s32 func_80020304(s32);
    extern s32 func_80019F30(s32, s32);
    extern void func_80015CD0(void *, s32, s32);

    u8 *s0 = arg0;
    u32 s1 = *D_80085A0D;
    register s32 v1 asm("v1");
    register s32 temp_v0 asm("v0");
    register s32 a0 asm("a0");
    s32 a1;

    func_800A4964(arg0);

    v1 = 1;
    if ((*(u32 *)(s0 + 0x38) & 1) == v1) {
        *(u32 *)(s0 + 0x3C) = 0;
        return;
    }

    if (*(s32 *)(s0 + 0x3C) == 0) {
        *(s16 *)(s0 + 0x24) = -1;
    }
    *(u32 *)(s0 + 0x3C) = v1;

    if ((*(u32 *)(s0 + 0x34) & 0x7F) == 0) {
        s32 ret = func_800372B4();
        a1 = 4;
        if (ret < 0x17D) {
            a1 = 3;
            if (ret < 0xBF) {
                a1 = 1;
                if (ret > 0) {
                    a1 = 2;
                }
            }
        }
        temp_v0 = s1 + 0x15;
        a0 = 0x60000;
        a0 |= temp_v0;
    } else {
        s32 temp;
        if (*(s16 *)(s0 + 0x24) >= 0) {
            return;
        }
        if (func_80020304(500) < 5) {
            temp_v0 = s1 + 0x15;
            temp = func_80019F30(temp_v0 | 0x70000, 0);
            func_80015CD0(s0 + 0x14, temp, 1);
            return;
        }
        temp_v0 = s1 + 0x15;
        a0 = 0x60000;
        a0 |= temp_v0;
        a1 = 5;
    }

    *(s32 *)(s0 + 0x18) = func_80019F30(a0, a1);
}

u8 *func_800992CC(u8 *arg0, u32 arg1) {
    extern void func_800991AC();
    extern void func_800161C4();
    extern u8 *func_80015B3C();
    u8 id = arg0[0x5E5];
    u8 *r = func_80015B3C(func_800991AC, func_800161C4, 1);
    func_80015EF8(r);
    *(s16 *)(r + 0x4A) = 0x78;
    *(s16 *)(r + 0x4E) = 4;
    *(s16 *)(r + 0x46) = 0;
    r[0x59] = 0;
    r[0x58] = 0;
    *(u32 *)(r + 0x34) = (*(u32 *)(r + 0x34) & ~0x7F) | (arg1 & 0x7F);
    if (arg1 != 0) {
        *(s32 *)(r + 0x18) = func_80019F30(id + 0x15 | 0x60000, 5);
    } else {
        *(s32 *)(r + 0x18) = func_80019F30(id + 0x15 | 0x60000, 1);
    }
    return r;
}

extern void (*D_800AEF98[])(void);

void func_80099394(void) {
    if (M2C_GFIELD(D_8008ED68, u16, 0xDC) == 2) {
        func_8001FD98(4);
    }
    D_800AEF98[M2C_GFIELD(D_8008ED68, u16, 0xDC)]();
}

void func_800993F8(void) {
    extern M2C_UNK D_80085428[];
    extern s16 D_800B3ACC[];
    func_80013668();
    (*D_800B3ACC) = 0;
    M2C_GFIELD(D_80085428, s8, 0x5CB) = 4;
    M2C_GFIELD(D_80085428, s8, 0) = 3;
    M2C_GFIELD(D_80085428, s8, 0x5D0) = 1;
    func_80012508(D_80085428);
}

void func_80099444(void) {
    extern int func_80012508();
    func_80019F30(9, func_80012508);
    func_80012508();
}

void func_80099474(void) {
    extern u8 D_80085428[];
    extern u8 D_800859F0[];
    extern s32 D_800B3AC8[];
    switch (M2C_GFIELD(D_8008ED68, u16, 0xE0)) {
    case 0:
        *D_800B3AC8 = 0;
        M2C_GFIELD(D_80085428, s16, 8) = 0x7003;
        if (M2C_GFIELD(D_8008ED68, s32, 0xA20) == 1 || !(M2C_GFIELD(D_80085428, u8, 0x5C8) & 4)) {
            goto b;
        }
        goto a;
    case 1:
        if (func_80019654()) {
            goto a;
        }
        break;
    case 2:
        func_800338DC(0x7003);
    a:
        func_80012578();
        break;
    case 3:
        if ((D_800859F0[0] & 4) && !(func_800337EC() & 0x80)) {
            break;
        }
    b:
        func_80012508();
        break;
    }
}

void func_80099570(void) {
    extern u8 D_80033450[];
    extern s8 D_800859F3[];
    extern s32 D_8008F788[];
    extern s32 func_80019F30(s32, s32);
    extern void func_80012A20(s32, s32, s32, s32);
    extern u8 *func_80032DB0(s32, s32, s32, s32, s32, void (*)(void));
    extern u8 *func_80032F50(s32, s32, s32, s32, u8 *);
    extern void func_80099AE4(void);
    extern void func_80099B18(void);
    extern void func_8002E708(void);
    extern void func_80012544(s32);
    extern void func_8001AD48(s32);
    extern void func_80012508(void);

    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 alt;
    s32 col;
    u8 *p;

    for (i = 0; i < 4; i++) {
        func_80012A20(func_80019F30(0x20009, i + 2), 1, 0, 0);
    }
    func_80012A20(func_80019F30(0x50009, 0), 1, 0, 0);

    p = func_80032DB0(-0x70, -0x68, 4, 9, 7, func_80099B18);
    *(s32 *)(p + 0x80) = 0;
    *(u32 *)(p + 0x30) = (*(u32 *)(p + 0x30) & ~0x1C0) | 0x40;

    p = func_80032DB0(0x20, -0x68, 4, 9, 0xF, func_80099B18);
    *(s32 *)(p + 0x80) = 1;

    p = func_80032DB0(-0x70, -0x10, 4, 9, 0x11, func_80099B18);
    *(s32 *)(p + 0x80) = 2;

    p = func_80032DB0(0x20, -0x10, 4, 9, 0x18, func_80099B18);
    *(s32 *)(p + 0x80) = 3;

    func_80032DB0(-0x88, 0x48, 4, 9, 0, func_80099AE4);

    alt = 0;
    j = 0;
    col = 0x70;
    y = -0xA0;
    do {
        register s32 cur_y asm("s2");
        x = -0xA0;
        cur_y = y;
        do {
            p = func_80032F50(x, cur_y, 5, (alt & 1) ? 0x1E : 0x1F, D_80033450);
            x += 0x40;
            alt++;
            *(s16 *)(p + 0x6A) = -1;
            *(s16 *)(p + 0x6E) = 1;
            p[0x5A] = col;
            p[0x59] = col;
            p[0x58] = col;
            *(u32 *)(p + 0x38) |= 8;
        } while (x < 0xA1);
        y += 0x40;
        j++;
        alt++;
    } while (j < 5);

    if (*D_8008F788 == 1) {
        func_8002E708();
        *D_800859F3 = 0;
        func_80012544(6);
    } else {
        func_8001AD48(4);
        func_80012508();
    }
}

void func_800997D4(void) {
    extern s32 D_8008F7D0[];
    if ((*D_8008F7D0) == 0) {
        func_80012508();
    }
}

void func_80099800(void) {
    extern u8 D_80085428[];
    extern u8 D_800AEF08[];
    extern s16 D_800B3ACC[8];
    extern void D_8001FF50(void);
    extern void func_8009C970(void);
    extern void func_800A4A28(void);
    extern void func_8002E714(void);
    extern void func_8002E708(void);
    extern void func_8001F1A8(s32, s32, s32, s32, s32, void *, s32, s32, s32);
    extern void func_80034AB0(s32);
    extern void func_80034BD8(s32, s32);
    extern void func_80033974(s32);
    extern void func_80012200(void (*)(void));

    u8 *d = D_80085428;
    u8 *ed;
    u32 a;
    s32 c;

    if (d[0x5CB] != 4) {
        func_8002E714();
        return;
    }

    func_8001F1A8(-0x80, 0x50, 0, 1, 0, D_800AEF08 + D_800B3ACC[0] * 36, 1, 0x12, 3);

    ed = D_8008ED68;
    a = *(u32 *)(ed + 0x88);
    if ((a & 0x1000) || (*(u32 *)(ed + 0x98) & 0x1000)) {
        if (D_800B3ACC[0] == 2) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 0;
        } else if (D_800B3ACC[0] == 3) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 1;
        }
    } else if ((a & 0x4000) || (*(u32 *)(ed + 0x98) & 0x4000)) {
        if (D_800B3ACC[0] == 0) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 2;
        } else if (D_800B3ACC[0] == 1) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 3;
        }
    } else if ((a & 0x8000) || (*(u32 *)(ed + 0x98) & 0x8000)) {
        if (D_800B3ACC[0] == 1) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 0;
        } else if (D_800B3ACC[0] == 3) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 2;
        }
    } else if ((a & 0x2000) || (*(u32 *)(ed + 0x98) & 0x2000)) {
        if (D_800B3ACC[0] == 0) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 1;
        } else if (D_800B3ACC[0] == 2) {
            func_80034AB0(0x84);
            D_800B3ACC[0] = 3;
        }
    }

    ed = D_8008ED68;
    if ((*(u32 *)(ed + 0x88) & 0x830) || (*(u32 *)(ed + 0x98) & 0x830)) {
        func_80034AB0(0x48);
        c = D_800B3ACC[0];
        switch (c) {
        case 0:
            func_80034BD8(-3, 0);
            func_80033974(0x7003);
            func_80013668();
            d[0] = 0;
            func_80012200(D_8001FF50);
            break;
        case 1:
            func_80034BD8(-3, 0);
            func_80033974(0x7003);
            func_80013668();
            d[0] = c;
            func_80012200(func_8009C970);
            break;
        case 2:
            func_80034BD8(-3, 0);
            func_80033974(0x7003);
            func_80013668();
            func_80012200(func_800A4A28);
            break;
        case 3:
            func_8002E708();
            d[0x5CB] = 0;
            D_800B3ACC[0] = 0;
            break;
        }
    }
}
