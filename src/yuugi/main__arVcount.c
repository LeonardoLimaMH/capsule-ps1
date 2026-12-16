#include "common.h"
#include "yuugi.h"

void GsClearVcount(void) {
    ResetRCnt(0xF2000001);
}

void func_80013350(void) {
    extern M2C_UNK D_8008ED68[];
    if (((M2C_GFIELD(D_8008ED68, s32, 0x34) == 0) | (M2C_GFIELD(D_8008ED68, s32, 0x88) == 0x800)) != 0) {
        M2C_GFIELD(D_8008ED68, s32, 0xC4) = GetRCnt(0xF2000001);
    }
}

s32 func_800133A4(void)
{
  extern u8 D_8008ED68[];
  s32 *p = (s32 *)D_8008ED68;
  p[5] = p[5] + 1;
  return 0;
}

void func_800133C4(void) {
    extern u8 D_8008ED68[];
    u8 *d = D_8008ED68;
    func_8004FEDC();
    func_8004FE3C(0xF2000003, 2, 0x1000, func_800133A4);
    func_8004FE7C(*(s32 *)(d + 0x10));
    SetRCnt(0xF2000003, 1, 0x1000);
    StartRCnt(0xF2000003);
    func_8004FEEC();
}

void func_80013440(int arg0)
{
  extern M2C_UNK D_8008ED68[];
  u16 temp_v0;
  if (((struct 
  {
    u8 _p[0xFE];
    u16 v;
  } *) D_8008ED68)->v != arg0)
  {
    ((struct 
    {
      u8 _p[0xFE];
      u16 v;
    } *) D_8008ED68)->v = arg0;
    ((struct 
    {
      u8 _p[0xFC];
      u16 v;
    } *) D_8008ED68)->v = 0U;
  }
  temp_v0 = ((struct 
  {
    u8 _p[0xFC];
    u16 v;
  } *) D_8008ED68)->v + 1;
  ((struct 
  {
    u8 _p[0xFC];
    u16 v;
  } *) D_8008ED68)->v = temp_v0;
  if (((u32) (temp_v0 & 0xFFFF)) >= 0x41U)
  {
    ((struct 
    {
      u8 _p[0xF4];
      s32 v;
    } *) D_8008ED68)->v = 1;
    ResetRCnt(0xF2000003);
    ((struct 
    {
      u8 _p[0xFC];
      u16 v;
    } *) D_8008ED68)->v = 0U;
    ((struct 
    {
      u8 _p[0xFE];
      u16 v;
    } *) D_8008ED68)->v = 0xFFU;
  }
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main__arVcount", func_800134BC);

extern u8 D_8008ED68[];
extern s32 D_800508E8[];

void func_800135A8(void) {
    u8 *d = D_8008ED68;

    if (d[0x105] != 0) {
        if (--d[0x106] != 0) {
            return;
        }
        d[0x105] = 0;
        d[0x104] = 0;
        return;
    }
    if (*(s32 *)(d + 0x88) == D_800508E8[d[0x104]]) {
        d[0x104]++;
        d[0x106] = 0x40;
        if (d[0x104] >= 10) {
            d[0x105] = 1;
            d[0x106] = 0;
        }
        return;
    }
    if (*(s32 *)(d + 0x88) != 0) {
        d[0x105] = 0;
        d[0x104] = 0;
        return;
    }
    if (--d[0x106] == 0) {
        d[0x104] = 0;
    }
}

void func_80013668(void) {
    extern s32 D_80078B7C;
    u32 b = 0x90;
    u32 a = 0xC000;
    u8 *p;
    func_80013C14((void *)D_80078B7C, 0xC588);
    p = (u8 *)D_80078B7C;
    *(s32 *)(p + 0xC578) = (s32)p;
    *(s32 *)(p + 0xC57C) = b;
    *(s32 *)(p + 0xC584) = 0;
    *(s32 *)(p + 0xC580) = a / b;
    func_8001611C(0);
}

typedef struct Node_800136C8 {
    u16 size;
    u16 prio;
    struct Node_800136C8 *prev;
    struct Node_800136C8 *next;
    void (*funcC)(struct Node_800136C8 *);
    void (*func10)(struct Node_800136C8 *);
} Node_800136C8;
typedef struct Manager_800136C8 {
    u8 pad_0[0xC000];
    Node_800136C8 *nodes[0x155];
    u32 count;
    Node_800136C8 *heads[8];
    Node_800136C8 *first;
    s32 b;
    s32 c;
    u32 overflow;
} Manager_800136C8;
Node_800136C8 *func_800136C8(void (*arg0)(Node_800136C8 *), void (*arg1)(Node_800136C8 *), s32 arg2, u32 prio) {
    extern Manager_800136C8 *D_80078B7C;
    Node_800136C8 *node;
    Node_800136C8 *next;
    register Node_800136C8 *head asm("v0");
    s32 size;
    u32 count;
    s32 i;

    if (prio >= 8) {
        prio = 7;
    }

    node = D_80078B7C->first;
    next = node->next;
    size = 0x90;
    if (next != NULL) {
        do {
            if (node < next) {
                node = next;
            }
            next = next->next;
        } while (next != NULL);
    }

    node = (Node_800136C8 *)((u8 *)node + node->size);
    count = D_80078B7C->count;
    if (count != 0) {
        node = D_80078B7C->nodes[count];
        D_80078B7C->count = count - 1;
    }

    if ((u32)size + (u32)node > (u32)D_80078B7C + 0xC000) {
        return NULL;
    }

    func_80013C14(node, size);
    node->size = size;
    node->prio = prio;

    i = prio;
    if (i >= 0) {
        register u32 offset asm("a0") = 0xC558;
        do {
            head = *(Node_800136C8 **)((u8 *)D_80078B7C + i * 4 + offset);
            if (head != NULL) {
                if (head->next == NULL) {
                    head->next = node;
                    node->prev = head;
                    node->next = NULL;
                } else {
                    node->next = head->next;
                    head->next->prev = node;
                    head->next = node;
                    node->prev = head;
                }
                break;
            }
            i--;
        } while (i >= 0);
    }

    if (i == -1) {
        i = prio + 1;
        if (i < 8) {
            register u32 offset asm("a3") = 0xC558;
            register Manager_800136C8 *mgr asm("a2") = D_80078B7C;
            u32 scaled = i * 4;
            u8 *cursor = (u8 *)(scaled + (u32)mgr);
            do {
                register Node_800136C8 *candidate asm("v1") = *(Node_800136C8 **)(cursor + offset);
                if (candidate != NULL) {
                    register u8 *p asm("v0") = (u8 *)mgr + 0x8000;
                    register Node_800136C8 *first asm("v1") = *(Node_800136C8 **)(p + 0x4578);
                    first->prev = node;
                    node->next = first;
                    *(Node_800136C8 **)(p + 0x4578) = node;
                    node->prev = NULL;
                    break;
                }
                i++;
                cursor += 4;
            } while (i < 8);
        }
    }

    if (i == 8) {
        D_80078B7C->first = node;
        node->prev = NULL;
        node->next = NULL;
    }

    node->funcC = arg1;
    node->func10 = arg0;
    D_80078B7C->heads[prio] = node;
    return node;
}

typedef struct Node_80013A68 {
    u16 size;
    u16 prio;
    struct Node_80013A68 *prev;
    struct Node_80013A68 *next;
    void (*funcC)(struct Node_80013A68 *);
    void (*func10)(struct Node_80013A68 *);
} Node_80013A68;

typedef struct Manager_80013928 {
    u8 pad_0[0xC000];
    Node_80013A68 *nodes[0x155];
    u32 count;
    Node_80013A68 *heads[8];
    Node_80013A68 *first;
    s32 b;
    s32 c;
    u32 overflow;
} Manager_80013928;

void func_80013920(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main__arVcount", func_80013928);

extern void func_80013928(Node_80013A68 *);
INCLUDE_ASM("asm/yuugi/nonmatchings/main__arVcount", func_80013A68);

void func_80013B84(void *arg0) {
    struct { s32 f0; s32 f4; u32 n; s32 a[1]; } *s = arg0;
    u32 i;

    if (s->f4 != 0) {
        func_80012A20(s->f4, 1, 0, 0);
    }
    for (i = 0; i < s->n; i++) {
        func_80012A20(s->a[i], 1, 0, 0);
    }
}

#include "ghidra.h"
void func_80013C14(undefined4 *param_1,int param_2)

{
  if (param_2 < 0) {
    param_2 = param_2 + 3;
  }
  for (param_2 = param_2 >> 2; 0 < param_2; param_2 = param_2 + -1) {
    *param_1 = 0;
    param_1 = param_1 + 1;
  }
  return;
}

extern s32 D_8008FC10[];
extern s32 D_80078B7C;
void func_80013C44(void) {
    extern s32 D_8008FC10[];
    s32 i = 2;
    s32 *p = D_8008FC10;
    p += 18;
    do {
        *p = 0;
        i--;
        p -= 9;
    } while (i >= 0);
}

extern u8 *func_80015B3C();
extern void func_80015EF8(), func_80015B00(), func_800161C4();
extern s32 func_80020304(), func_80019F30();
typedef struct S_80013C6C {
    u8 pad00[0x18];
    s32 unk18;
    u8 pad1C[0x18];
    u32 b34_0 : 7;
    u32 b34_7 : 25;
    u32 b38_0 : 1;
    u32 b38_1 : 2;
    u32 b38_3 : 1;
    u32 b38_4 : 2;
    u32 b38_6 : 1;
    u32 b38_7 : 25;
    u8 pad3C[0xA];
    s16 unk46;
    u8 pad48[2];
    s16 unk4A;
    u8 pad4C[2];
    s16 unk4E;
    u8 pad50[0x18];
    s32 unk68;
} S_80013C6C;
void *func_80013C6C(s32 a0) {
    struct Obj {
        u8 pad00[0x18];
        s32 unk18;
        u8 pad1C[0x18];
        u32 unk34;
        u32 unk38;
        u8 pad3C[0xA];
        s16 unk46;
        u8 pad48[2];
        s16 unk4A;
        u8 pad4C[2];
        s16 unk4E;
        u8 pad50[0x18];
        s32 unk68;
    } *o, *q;
    register s32 r asm("v0");
    register u32 v asm("a1");
    register u32 flags asm("a0");
    register u32 mask asm("v1");
    u32 f, t;
    u16 h46, h4A;

    o = (struct Obj *)func_80015B3C(func_80015B00, func_800161C4, 4);
    func_80015EF8(o);
    o->unk38 &= ~1;
    r = func_80020304(2);
    flags = o->unk34;
    mask = ~0x7F;
    v = flags & mask;
    v |= r & 0x7F;
    o->unk34 = v;
    if (a0 == 0) {
        o->unk18 = func_80019F30(0x6000E, (v & 0x7F) + 0x256);
    } else {
        o->unk18 = func_80019F30(0x6000E, (v & 0x7F) + 0x237);
    }
    o->unk46 = 0xE0;
    o->unk4A = -0x3C - func_80020304(0x3C);
    o->unk4E = a0 == 0 ? 0xA : 0x401;
    f = o->unk38;
    o->unk68 = -0x3000;
    o->unk38 = f | 8;
    if (a0 == 0) {
        o->unk38 = (f | 0x48) & ~0x30;
        q = (struct Obj *)func_80015B3C(func_80015B00, func_800161C4, 4);
        func_80015EF8(q);
        q->unk38 &= ~1;
        q->unk18 = func_80019F30(0x6000E, (o->unk34 & 0x7F) + 0x237);
        h46 = o->unk46;
        t = q->unk38;
        q->unk46 = h46;
        h4A = o->unk4A;
        q->unk4E = 0x401;
        q->unk68 = -0x3000;
        q->unk38 = t | 8;
        q->unk4A = h4A;
    }
    return o;
}

void func_80013DFC(void) {
    extern void SetSprt(void *);
    extern void SetShadeTex(void *, s32);
    extern void SetSemiTrans(void *, s32);
    extern void func_80018610(s32, s32);

    u8 *g = D_8008ED68;
    u32 scroll;
    u16 clut;
    s32 wrap;
    register u32 ticks asm("a0");
    register u32 multiple asm("v0");
    register s32 brightness asm("a1");
    register s32 fade asm("v1");
    register s32 shade asm("a0");
    register s32 baseShade asm("a1");
    register s32 scaled asm("v0");
    u8 color;
    s32 factor;
    s32 i;
    s32 j;
    register s32 odd asm("s5");
    register s32 upper asm("s4");
    register u32 addressMask asm("s7");
    register s32 tileSize asm("s6");

    ticks = *(u32 *)(g + 0x20) / 5;
    scroll = ticks / 320;
    clut = (*(volatile u8 *)(g + 0x25) << 6) + 0x7813;
    multiple = scroll << 2;
    multiple += scroll;
    do {
        multiple <<= 6;
    } while (0);
    brightness = *(volatile u8 *)(g + 0x26);
    fade = *(volatile u8 *)(g + 0x2A);
    do {
        ticks -= multiple;
    } while (0);
    scroll = ticks;
    if ((u32)fade < (u32)brightness) {
        color = brightness - fade;
    } else {
        color = 0;
    }
    shade = color;
    factor = *(s32 *)(g + 0xA6C);
    baseShade = shade;
    if (factor == 0x1000) {
        scaled = shade;
    } else if (factor < 0x1000) {
        scaled = (shade * factor) / 0x1000;
    } else {
        scaled = ((0xFF - shade) * (factor - 0x1000)) / 0x1000 + baseShade;
    }
    color = scaled;
    i = 0;
    tileSize = 0x80;
    addressMask = 0xFFFFFF;
    wrap = tileSize - scroll;
    do {
        j = 0;
        odd = i & 1;
        upper = i < 2;
        do {
            register u8 *p asm("s0");
            u8 *base;
            u8 *end;
            u8 *next = 0;
            s32 left;

            p = *(u8 **)(*(u8 **)g + 0x1090);
            base = *(u8 **)g;
            if (p != 0) {
                end = p + 0x14;
                if ((u32)end <= (u32)(base + 0x4594)) {
                    next = end;
                }
            }
            *(u8 **)(base + 0x1090) = next;
            SetSprt(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, 0);

            p[6] = color;
            p[5] = color;
            p[4] = color;
            if (odd != 0) {
                p[0xC] = tileSize;
            } else {
                p[0xC] = 0;
            }
            p[0xD] = tileSize;
            *(s16 *)(p + 0x10) = tileSize;
            if (!upper) {
                *(s16 *)(p + 0x12) = 0x70;
            } else {
                *(s16 *)(p + 0x12) = tileSize;
            }
            *(u16 *)(p + 0xE) = clut;
            if (odd != 0) {
                *(s16 *)(p + 8) = wrap;
            } else {
                register s32 leftEdge asm("v0") = -scroll;
                *(s16 *)(p + 8) = leftEdge;
            }
            if (j != 0) {
                *(s16 *)(p + 8) += 0x140;
            }

            left = *(s16 *)(p + 8);
            if (left < 0) {
                register s32 right asm("v0") = left + *(s16 *)(p + 0x10);
                if (right > 0) {
                    register s32 clippedWidth asm("a0") = right;
                    u8 width = p[0x10];
                    u8 u = p[0xC];
                    *(s16 *)(p + 8) = 0;
                    *(s16 *)(p + 0x10) = clippedWidth;
                    p[0xC] = u + (width - clippedWidth);
                }
            }
            if (!upper) {
                *(s16 *)(p + 0xA) = tileSize;
            } else {
                *(s16 *)(p + 0xA) = 0;
            }
            left = *(s16 *)(p + 8);
            if (left < 0x140 && left + *(s16 *)(p + 0x10) > 0) {
                register u32 lenMask asm("a1") = 0xFF000000;
                register u8 *ot asm("a0");
                register u32 address asm("v1");
                u32 tag;
                *(u32 *)p = (*(u32 *)p & lenMask) |
                            (*(u32 *)(*(u8 **)g + 0x107C) & addressMask);
                ot = *(u8 **)g;
                tag = *(u32 *)(ot + 0x107C);
                address = (u32)p & addressMask;
                *(u32 *)(ot + 0x107C) = (tag & lenMask) | address;
            }

            if (j == 1 && odd != 0) {
                s32 page = 0x1C;
                if (!upper) {
                    page = 0x1D;
                }
                func_80018610(page, 0x403);
            }
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);

    {
        register s32 lower asm("s4");
        register s32 height asm("s5");
        register s32 x0 asm("s6");
        register s32 x1 asm("s7");
        register s32 span asm("v0");

        i = 0;
        height = 0x80;
        span = 0x100;
        x0 = span - scroll;
        do {
            j = 0;
            lower = i & 1;
            x1 = x0 + 0x140;
            do {
                register u8 *p asm("s0");
                u8 *base;
                u8 *end;
                u8 *next = 0;
                s32 left;

                p = *(u8 **)(*(u8 **)g + 0x1090);
                base = *(u8 **)g;
                if (p != 0) {
                    end = p + 0x14;
                    if ((u32)end <= (u32)(base + 0x4594)) {
                        next = end;
                    }
                }
                *(u8 **)(base + 0x1090) = next;
                SetSprt(p);
                SetShadeTex(p, 0);
                SetSemiTrans(p, 0);

                p[6] = color;
                p[5] = color;
                p[4] = color;
                if (lower != 0) {
                    p[0xC] = 0x40;
                } else {
                    p[0xC] = 0;
                }
                p[0xD] = height;
                *(s16 *)(p + 0x10) = 0x40;
                if (lower != 0) {
                    *(s16 *)(p + 0x12) = 0x70;
                } else {
                    *(s16 *)(p + 0x12) = height;
                }
                *(u16 *)(p + 0xE) = clut;
                *(s16 *)(p + 8) = x0;
                if (j != 0) {
                    *(s16 *)(p + 8) = x1;
                }

                left = *(s16 *)(p + 8);
                if (left < 0) {
                    register s32 right asm("v0") = left + *(s16 *)(p + 0x10);
                    if (right > 0) {
                        register s32 clippedWidth asm("a0") = right;
                        u8 width = p[0x10];
                        u8 u = p[0xC];
                        *(s16 *)(p + 8) = 0;
                        *(s16 *)(p + 0x10) = clippedWidth;
                        p[0xC] = u + (width - clippedWidth);
                    }
                }
                if (lower != 0) {
                    *(s16 *)(p + 0xA) = height;
                } else {
                    *(s16 *)(p + 0xA) = 0;
                }
                left = *(s16 *)(p + 8);
                if (left < 0x140 && left + *(s16 *)(p + 0x10) > 0) {
                    register u32 addressMask2 asm("a0") = 0xFFFFFF;
                    register u32 lenMask asm("a1") = 0xFF000000;
                    register u8 *ot asm("v1");
                    u32 tag;
                    *(u32 *)p = (*(u32 *)p & lenMask) |
                                (*(u32 *)(*(u8 **)g + 0x107C) & addressMask2);
                    ot = *(u8 **)g;
                    tag = *(u32 *)(ot + 0x107C);
                    addressMask2 &= (u32)p;
                    *(u32 *)(ot + 0x107C) = (tag & lenMask) | addressMask2;
                }
                if (j == 1) {
                    func_80018610(0x1E, 0x403);
                }
                j++;
            } while (j < 2);
            i++;
        } while (i < 2);
    }
}

void func_800142E4(void) {
    extern void SetSprt(void *);
    extern void SetShadeTex(void *, s32);
    extern void SetSemiTrans(void *, s32);
    extern void func_80018610(s32, s32);

    u8 *g = D_8008ED68;
    u32 scroll;
    u16 clut;
    s32 wrap;
    register u32 ticks asm("v0");
    register s32 brightness asm("a0");
    register s32 fade asm("v1");
    register s32 positive asm("v0");
    register s32 baseShade asm("a1");
    register s32 shade asm("a0");
    register s32 scaled asm("v0");
    s32 color;
    s32 factor;
    s32 i;
    s32 j;
    register s32 odd asm("s5");
    s32 firstX;
    register u32 addressMask asm("s4");
    register s32 tileSize asm("s7");
    register s32 x0 asm("s5");
    s32 x1;

    ticks = *(u32 *)(g + 0x20) / 5;
    clut = (*(volatile u8 *)(g + 0x25) << 6) + 0x7813;
    brightness = *(volatile u8 *)(g + 0x26);
    fade = *(volatile u8 *)(g + 0x2A);
    ticks &= 0x1FF;
    scroll = ticks;
    positive = (u32)fade < (u32)brightness;
    color = brightness - fade;
    if (!positive) {
        color = 0;
    }

    shade = (u8)color;
    factor = *(s32 *)(g + 0xA6C);
    baseShade = shade;
    if (factor == 0x1000) {
        scaled = shade;
    } else if (factor < 0x1000) {
        scaled = (shade * factor) / 0x1000;
    } else {
        scaled = ((0xFF - shade) * (factor - 0x1000)) / 0x1000 + baseShade;
    }

    color = scaled;
    i = 0;
    tileSize = 0x80;
    addressMask = 0xFFFFFF;
    do {
        s32 offset;
        register s32 col asm("v0");
        j = 0;
        odd = i & 1;
        offset = scroll;
        col = i << 7;
        firstX = col - offset;
        wrap = firstX + 0x200;
        do {
            register u8 *p asm("s0");
            u8 *base;
            u8 *end;
            u8 *next = 0;
            s32 left;
            s32 visible;

            p = *(u8 **)(*(u8 **)g + 0x1090);
            base = *(u8 **)g;
            if (p != 0) {
                end = p + 0x14;
                if ((u32)end <= (u32)(base + 0x4594)) {
                    next = end;
                }
            }
            *(u8 **)(base + 0x1090) = next;
            SetSprt(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, 0);

            p[6] = color;
            p[5] = color;
            p[4] = color;
            if (odd != 0) {
                p[0xC] = tileSize;
            } else {
                p[0xC] = 0;
            }
            p[0xD] = tileSize;
            *(s16 *)(p + 0x10) = tileSize;
            *(s16 *)(p + 0x12) = tileSize;
            *(u16 *)(p + 0xE) = clut;
            *(s16 *)(p + 8) = firstX;
            if (j != 0) {
                *(s16 *)(p + 8) = wrap;
            }

            left = *(s16 *)(p + 8);
            visible = left < 0x140;
            if (left < 0) {
                register s32 right asm("v0") = left + *(s16 *)(p + 0x10);
                if (right > 0) {
                    register s32 clippedWidth asm("a0") = right;
                    u8 width = p[0x10];
                    u8 u = p[0xC];
                    *(s16 *)(p + 8) = 0;
                    *(s16 *)(p + 0x10) = clippedWidth;
                    p[0xC] = u + (width - clippedWidth);
                }
                left = *(s16 *)(p + 8);
                visible = left < 0x140;
            }
            *(s16 *)(p + 0xA) = 0;
            if (visible && left + *(s16 *)(p + 0x10) > 0) {
                register u32 lenMask asm("a1") = 0xFF000000;
                register u8 *ot asm("a0");
                register u32 address asm("v1");
                u32 tag;
                *(u32 *)p = (*(u32 *)p & lenMask) |
                            (*(u32 *)(*(u8 **)g + 0x107C) & addressMask);
                ot = *(u8 **)g;
                tag = *(u32 *)(ot + 0x107C);
                address = (u32)p & addressMask;
                *(u32 *)(ot + 0x107C) = (tag & lenMask) | address;
            }

            if (j == 1 && odd != 0) {
                s32 page = 0x1C;
                if (i >= 2) {
                    page = 0x1D;
                }
                func_80018610(page, 0x403);
            }
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);

    i = 0;
    do {
        tileSize = 0x80;
        addressMask = 0xFFFFFF;
    } while (0);
    do {
        s32 offset;
        register s32 col asm("v0");
        j = 0;
        offset = scroll;
        col = i << 7;
        x0 = col - offset;
        x1 = x0 + 0x200;
        do {
            register u8 *p asm("s0");
            u8 *base;
            u8 *end;
            u8 *next = 0;
            s32 left;
            s32 visible;

            p = *(u8 **)(*(u8 **)g + 0x1090);
            base = *(u8 **)g;
            if (p != 0) {
                end = p + 0x14;
                if ((u32)end <= (u32)(base + 0x4594)) {
                    next = end;
                }
            }
            *(u8 **)(base + 0x1090) = next;
            SetSprt(p);
            SetShadeTex(p, 0);
            SetSemiTrans(p, 0);

            p[6] = color;
            p[5] = color;
            p[4] = color;
            p[0xC] = 0;
            p[0xD] = tileSize;
            *(s16 *)(p + 0x10) = tileSize;
            *(s16 *)(p + 0x12) = 0x70;
            *(u16 *)(p + 0xE) = clut;
            *(s16 *)(p + 8) = x0;
            if (j != 0) {
                *(s16 *)(p + 8) = x1;
            }

            left = *(s16 *)(p + 8);
            visible = left < 0x140;
            if (left < 0) {
                register s32 right asm("v0") = left + *(s16 *)(p + 0x10);
                if (right > 0) {
                    register s32 clippedWidth asm("a0") = right;
                    u8 width = p[0x10];
                    u8 u = p[0xC];
                    *(s16 *)(p + 8) = 0;
                    *(s16 *)(p + 0x10) = clippedWidth;
                    p[0xC] = u + (width - clippedWidth);
                }
                left = *(s16 *)(p + 8);
                visible = left < 0x140;
            }
            *(s16 *)(p + 0xA) = tileSize;
            if (visible && left + *(s16 *)(p + 0x10) > 0) {
                register u8 *ot asm("a0");
                register u32 address asm("v1");
                u32 tag;
                *(u32 *)p = (*(u32 *)p & 0xFF000000) |
                            (*(u32 *)(*(u8 **)g + 0x107C) & addressMask);
                ot = *(u8 **)g;
                tag = *(u32 *)(ot + 0x107C);
                address = (u32)p & addressMask;
                *(u32 *)(ot + 0x107C) = (tag & 0xFF000000) | address;
            }
            j++;
        } while (j < 2);
        i++;
    } while (i < 4);

    func_80018610(0x1E, 0x403);
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main__arVcount", func_80014728);

INCLUDE_ASM("asm/yuugi/nonmatchings/main__arVcount", func_80014C4C);

void func_80014D30(s32 a0, s32 a1, s32 a2) {
    extern u8 D_8008ED68[];
    s32 i;
    u8 *d = D_8008ED68;
    *(s32 *)(d + 0x20) = 0;
    d[0x24] = a0;
    d[0x28] = 0;
    if (a0 != 0) {
        d[0x25] = 4;
        d[0x26] = 0x60;
    } else {
        d[0x25] = a2;
        d[0x26] = 0x60;
    }
    if (a1 != 0) {
        d[0x27] = 1;
        d[0x26] = 0x20;
        for (i = 0; i < 4; i++) {
            func_80014C4C(i);
        }
        d[0x29] = 0;
    } else {
        d[0x27] = 0;
        d[0x29] = 0;
    }
    d[0x2A] = 0;
    d[0x2B] = 0;
    *(s32 *)(d + 0x2C) = 0;
}

void func_80014DD8(void) {
    u8 *d = D_8008ED68;
    s32 state;
    s32 i;
    u8 count;
    register s32 next asm("a1");
    if (d[0x99A] != 1 && (state = d[0x28]) != 0) {
        if (state == 1) {
            count = d[0x26] - 1;
            d[0x26] = count;
            i = 0;
            if (count == 0) {
                d[0x28] = 2;
                d[0x27] = state;
                *(s32 *)(d + 0x20) = 0;
                do {
                    func_80014C4C(i);
                    i++;
                } while (i < 4);
            }
        } else if (state == 2) {
            d[0x28] = 0;
        } else if (state == 3) {
            next = 4;
            {
                register s32 mode asm("v0") = next;
                d[0x26] = 0;
                d[0x28] = mode;
            }
            if (d[0x24] == 0) next = d[0x25];
            d[0x25] = next;
            d[0x27] = 0;
            *(s32 *)(d + 0x20) = 0;
        } else if (state == 4) {
            count = d[0x26] + 1;
            d[0x26] = count;
            if (count >= 0x60U) d[0x28] = 0;
        }
    }
}

void func_80014EE0(void) {
    extern u8 D_8008FC80[];
    extern void SetSprt(void *);
    extern void SetShadeTex(void *, s32);
    extern void SetSemiTrans(void *, s32);
    extern void func_80018610(s32, s32);
    extern u32 func_800202A4(u32);

    s32 half;
    s32 scroll;
    s32 factor;
    s32 shade;
    s32 column;
    s32 color;
    u8 *g = D_8008ED68;
    register u32 addressMask asm("s7");
    u8 *entries;
    register s32 row asm("s5");
    register s32 col asm("s4");
    register s32 offset asm("s3");

    scroll = (*(u32 *)(g + 0x20) / 5) & 0x1FF;
    factor = *(s32 *)(g + 0xA6C);
    if (factor == 0x1000) {
        shade = 0x80;
    } else if (factor < 0x1000) {
        shade = (factor << 7) / 0x1000;
    } else {
        s32 shadeRange = 0x7F;
        s32 delta = factor - 0x1000;
        shade = (delta * shadeRange) / 0x1000 + 0x80;
    }
    color = shade;
    column = scroll / 128;
    if ((column << 7) == scroll - 0x20) {
        func_80014C4C((column + 3) % 4);
    }

    half = 0;
    entries = D_8008FC80;
    addressMask = 0xFFFFFF;
    do {
        row = 0;
        do {
            col = 0;
            offset = row << 6;
            do {
                register u8 *p asm("s2");
                u8 *base;
                u8 *end;
                u8 *next = 0;
                u8 *entry;
                register s32 phase asm("s0");
                s32 size;
                register s32 left asm("a0");
                s32 v;
                s32 vIndex;
                u32 tile;
                register u8 *coords asm("v1");

                p = *(u8 **)(*(u8 **)g + 0x1090);
                base = *(u8 **)g;
                if (p != 0) {
                    end = p + 0x14;
                    if ((u32)end <= (u32)(base + 0x4594)) {
                        next = end;
                    }
                }
                *(u8 **)(base + 0x1090) = next;
                SetSprt(p);
                SetShadeTex(p, 0);
                SetSemiTrans(p, 0);

                coords = (u8 *)offset;
                coords = (u8 *)(coords + (u32)entries);
                p[6] = color;
                p[5] = color;
                p[4] = color;
                if (coords[4] < 6) {
                    p[0xC] = coords[4] * 8 - 0x80;
                } else {
                    p[0xC] = 0xB8;
                }
                coords = (u8 *)offset;
                coords = (u8 *)(coords + (u32)entries);
                tile = coords[4];
                vIndex = coords[5];
                if (tile < 5) {
                    v = vIndex * 8;
                } else {
                    v = vIndex * 16;
                }
                entry = (u8 *)offset;
                entry = (u8 *)(entry + (u32)entries);
                p[0xD] = v - 0x80;
                size = 8;
                if (entry[4] >= 5) {
                    size = 16;
                }
                *(s16 *)(p + 0x10) = size;
                *(s16 *)(p + 0x12) = size;
                *(u16 *)(p + 8) = *(u16 *)entry - scroll;
                *(u16 *)(p + 0xA) = *(u16 *)(entry + 2);
                if (half != 0) {
                    *(u16 *)(p + 8) += 0x200;
                }

                phase = (*(u32 *)(g + 0x20) + *(s16 *)entry) % (u32)(entry[7] + 0xC8);
                if (phase == 0) {
                    entry[7] = func_800202A4(0x96);
                }
                if (entry[6] != 0 && phase >= 0x1E && phase < 0x28) {
                    phase = 1;
                } else if (((u8 *)offset + (u32)entries)[6] >= 2 && phase >= 0x32 && phase < 0x3C) {
                    phase = 1;
                } else if (((u8 *)offset + (u32)entries)[6] >= 3 && phase >= 0x46 && phase < 0x50) {
                    phase = 1;
                } else {
                    phase = 0;
                }
                {
                    register s32 paletteOffset asm("v1") = phase << 6;
                    *(u16 *)(p + 0xE) = 0x7BD3 - paletteOffset;
                }

                left = *(s16 *)(p + 8);
                if (left < 0x140) {
                    register s32 right asm("v0") = left + *(s16 *)(p + 0x10);
                    if (right > 0) {
                        register u32 lenMask asm("a1") = 0xFF000000;
                        register u8 *ot asm("a0");
                        register u32 address asm("v1");
                        u32 tag;

                        *(u32 *)p = (*(u32 *)p & lenMask) |
                                    (*(u32 *)(*(u8 **)g + 0x1078) & addressMask);
                        ot = *(u8 **)g;
                        tag = *(u32 *)(ot + 0x1078);
                        address = (u32)p & addressMask;
                        *(u32 *)(ot + 0x1078) = (tag & lenMask) | address;
                    }
                }
                col++;
                offset += 8;
            } while (col < 8);
            row++;
        } while (row < 4);
        half++;
    } while (half < 2);

    func_80018610(0x1B, 0x402);
}

void func_800152C8(void) {
    extern u8 D_8008ED68[];
    extern void func_80013DFC(void);
    extern void func_800142E4(void);
    extern void func_80014728(void);
    extern void func_80014EE0(void);
    u8 *d = D_8008ED68;
    u32 t;
    s32 n;
    s32 i;
    u8 tmp;

    func_80014DD8();
    if (d[0x27] == 0) {
        u8 mode = d[0x24];
        if (mode == 0) {
            func_80013DFC();
        } else if (mode == 1) {
            func_800142E4();
        } else if (mode == 2) {
            func_80014728();
        }
    }
    if (d[0x99A] != 1) {
        *(s32 *)(d + 0x20) += d[0x103] ? d[0x103] : 1;
    }
    if (d[0x27] != 0) {
        func_80014EE0();
    }
    if (d[0x99A] != 1 && d[0x29] != 0) {
        t = *(u32 *)(d + 0x2C);
        if (t % 720 == 0) {
            if (t % 1440 == 0) {
                *(u8 **)(d + 0x9BC) = func_80013C6C(0);
            } else {
                func_80013C6C(1);
            }
        }
        *(u32 *)(d + 0x2C) += d[0x103] ? d[0x103] : 1;
    }
    n = d[0x103] ? d[0x103] : 1;
    for (i = 0; i < n; i++) {
        if (d[0x2B] == 1) {
            tmp = d[0x2A] + 1;
            d[0x2A] = tmp;
            if (tmp >= 0x20) {
                d[0x2B] = 0;
            }
        } else if (d[0x2B] == 2) {
            tmp = d[0x2A] - 1;
            d[0x2A] = tmp;
            if (tmp == 0) {
                d[0x2B] = 0;
            }
        }
    }
}

void func_800154C4(void)
{
  M2C_UNK *new_var;
  extern u8 D_8008ED68[];
  new_var = (M2C_UNK *) D_8008ED68;
  func_80012A20(func_80019F30(0x2000E, 0x29), 1, 0, 0);
  ((struct 
  {
    u8 _p[0x29];
    s8 v;
  } *) new_var)->v = 1;
  ((struct 
  {
    u8 _p[0x2C];
    s32 v;
  } *) new_var)->v = 0;
  ((struct 
  {
    u8 _p[0x2A];
    s8 v;
  } *) new_var)->v = 0;
  ((struct 
  {
    u8 _p[0x2B];
    s8 v;
  } *) new_var)->v = 1;
}
