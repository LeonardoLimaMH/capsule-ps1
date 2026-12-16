#include "common.h"

void func_8009E040(void) {

}

void func_8009E048(void) {
    func_8009E23C();
}

/* rand-u16: 0x8006AF80 1 0,1,2,3,5,9 */
/* rand-mem: 0x800EFF74 4 8 */
extern u8 D_80091618[], D_800EFF58[], D_800EC084[];
extern u16 D_8006AF80[];
extern s32 func_800A8CD0(s32, void *);
extern void func_800BAD64(s32);
extern s32 func_800E1B30(void);

s32 func_8009E068(void)
{
  s32 v;
  u8 (*new_var)[];
  new_var = &D_80091618;
  *((u16 *) (((*new_var) + ((*D_8006AF80) * 0x1A8)) + 0x10)) = ((struct 
  {
    u8 _p[0x1C];
    u16 v;
  } *) D_800EFF58)->v;
  v = func_800A8CD0(6, D_800EC084 + (((struct 
  {
    u8 _p[0x1C];
    s32 v;
  } *) D_800EFF58)->v * 12));
  *((u16 *) (((*new_var) + ((*D_8006AF80) * 0x1A8)) + 0x92)) = v;
  func_800BAD64(2);
  return func_800E1B30();
}

extern s16 D_800ED880[];
extern void func_800E2AA0(s32, s32, s32);
s32 func_8009E12C(void)
{
  if (*D_800ED880 > 0)
  {
    if (*D_800ED880 == 8)
    {
      u8 (*new_var)[];
      new_var = &D_80091618;
      func_800E2AA0(*((u16 *) (((*new_var) + (*D_8006AF80) * 0x1A8) + 0x10)), 1, 0);
    }
    *D_800ED880 = *D_800ED880 - 1;
    return 0;
  }
  *D_800ED880 = 0x10;
  return 1;
}

s32 func_8009E1C4(void) {
    extern s16 D_800ED88C[];
    extern s32 D_800F0550[];
    extern s32 D_800F0578[];
    s32 temp_v0;

    temp_v0 = func_8009DFAC();
    if (temp_v0 == -1) {
        (*D_800ED88C) = 0;
        func_800BCF98(1);
        (*D_800F0550) = (*D_800F0578);
    }
    return temp_v0;
}

void func_8009E21C(void) {
    func_8009DFAC();
}

s32 func_8009E23C(void) {
    extern u8 D_80103EDC[];
    extern u8 D_8008ED68[];
    extern s32 D_8008EDF0[];
    extern s16 D_800ED87A[];
    extern void func_800D1598(void *);
    extern void func_80034AB0(s32);
    extern void func_8009DC78(s32);
    extern void func_800BAD64(s32);
    extern void func_8009E3A8(s32);
    extern void func_8009E508(s32);

    typedef struct {
        u8 pad0[0x88];
        s32 unk88;
        u8 pad8C[0x1C];
        s32 unkA8;
        s32 padAC;
        s32 unkB0;
    } Work_8ED68;

    typedef struct {
        u8 pad0[8];
        s32 unk8;
        u8 padC[0x10];
        u16 unk1C;
    } Work_EFF58;

    Work_8ED68 *s0 = (Work_8ED68 *)D_8008ED68;
    Work_EFF58 *s1;
    s32 flags;
    u8 (*new_var)[];

    func_800D1598(D_80103EDC);
    s1 = (Work_EFF58 *)D_800EFF58;
    if (s1->unk8 == 1 && *D_800ED87A != s1->unk8) {
        flags = s0->unk88;
        if (flags & 0x20) {
            func_80034AB0(0x48);
            new_var = &D_80091618;
            *((u16 *) (((*new_var) + ((*D_8006AF80) * 0x1A8)) + 0x10)) = s1->unk1C;
            func_8009DC78(0);
            return -1;
        }
        if (flags & 0x40) {
            func_80034AB0(0x5D);
            func_8009DC78(0);
            func_800BAD64(2);
            return -2;
        }
        if (flags & 0x8000) {
            func_8009E3A8(1);
        } else if (s0->unkB0 != 0) {
            func_8009E508(1);
        }
        if (*D_8008EDF0 & 0x2000) {
            func_8009E3A8(0);
            return 0;
        }
        if (s0->unkA8 != 0) {
            func_8009E508(0);
        }
    }
    return 0;
}

void func_8009E3A8(s32 a0) {
    extern s16 D_800ED878[];
    extern s16 D_800ED87A[];
    extern s16 D_800ED87C[];
    extern s16 D_800ED87E[];
    extern void func_800BB310(s32, s32);
    extern void func_80034AB0(s32);
    typedef struct {
        u8 _p[0x1C];
        s32 v;
    } Work;
    s32 mode = a0;
    s32 i;

    switch (mode) {
    case 0:
        *D_800ED878 = 1;
        *D_800ED87A = 1;
        *D_800ED87C = 12;
        *D_800ED87E = 8;
        ((Work *)D_800EFF58)->v = (((Work *)D_800EFF58)->v + 1) % 7;
        for (i = 0; i < 7; i++) {
            func_800BB310(i, 0);
        }
        break;
    case 1:
        *D_800ED878 = -1;
        *D_800ED87A = mode;
        *D_800ED87C = 12;
        *D_800ED87E = 8;
        ((Work *)D_800EFF58)->v = (((Work *)D_800EFF58)->v + 6) % 7;
        for (i = 0; i < 7; i++) {
            func_800BB310(-i, 0);
        }
        break;
    }
    func_80034AB0(0x84);
}

void func_8009E508(s32 a)
{
  extern s16 D_800EEA78[];
  extern s32 D_8008ED68[];
  s32 *d = D_8008ED68;
  s32 v = d[D_800EEA78[a] + 0x29];
  if (v != 7 && (v & 7) == 7)
  {
    func_8009E3A8(a);
  }
}

void func_8009E568(void) {
    extern s16 D_800ED88C[];
    func_800BBF9C();
    (*D_800ED88C) = 0;
    func_800BBC28(1);
}

s32 func_8009E598(void) {
    extern s16 D_800ED88E[];
    struct Ent_E598 {
        u8 pad[0x12];
        u16 unk12;
        u16 unk14[3];
        u16 pad1A;
        s32 unk1C[3][3];
        u8 tail[0x1A8 - 0x40];
    };
    s32 temp_v0;
    s32 i;
    register s32 pos asm("v0");
    u8 (*base)[];
    temp_v0 = func_8009ED54();
    if (temp_v0 == -1) {
        if (*D_800ED88E == 0) {
            i = 0;
            ((struct Ent_E598 *)(D_80091618 + *D_8006AF80 * 0x1A8))->unk12 = 0;
            do {
                base = &D_80091618;
                ((struct Ent_E598 *)(*base + *D_8006AF80 * 0x1A8))->unk14[i] = 0xFFFF;
                pos = *D_8006AF80 * 0x1A8;
                pos = i * 12 + pos;
                pos = pos + (s32)*base;
                ((struct Ent_E598 *)pos)->unk1C[0][0] = -1;
                pos = *D_8006AF80 * 0x1A8;
                pos = i * 12 + pos;
                pos = pos + (s32)*base;
                ((struct Ent_E598 *)pos)->unk1C[0][1] = -1;
                pos = *D_8006AF80 * 0x1A8;
                pos = i * 12 + pos;
                pos = pos + (s32)*base;
                ((struct Ent_E598 *)pos)->unk1C[0][2] = -1;
                i++;
            } while (i < 3);
        } else {
            *D_800ED88E = 1;
        }
        func_800A0014(0, 0, 0);
        func_800A04B8();
        func_800CC3E4();
    }
    return temp_v0;
}

void func_8009E72C(void) {
    func_8009F3D4();
}

INCLUDE_ASM("asm/raise/nonmatchings/raise_8009D2A8__8009E040", func_8009E74C);

void func_8009ED34(void) {
    func_8009ED54();
}

s32 func_8009ED54(void)
{
  typedef struct {
    u8 pad[0x84];
    s32 f84;
    s32 f88;
  } T_ED54;
  T_ED54 *d = (T_ED54 *) D_800EFF58;
  if (d->f88 > 0)
  {
    d->f88 = d->f88 - 1;
    func_800BBC40(d->f84);
    return 0;
  }
  d->f84 = 0;
  return -1;
}

typedef struct {
    u8 pad0[0x38];
    u32 unk38;
} Obj_9EDA0;

typedef struct {
    u8 pad0[0x114];
    s32 unk114;
    u8 pad118[0x120 - 0x118];
    Obj_9EDA0 *unk120[14];
    u8 pad158[0x21C - 0x158];
    s32 unk21C[14];
    s32 unk254[14];
    s32 unk28C;
} Work_9EDA0;

static inline s32 step_9EDA0(Work_9EDA0 *w, s32 n, s32 s0, s32 *cnt, s32 check0) {
    w->unk114 = n;
    if (n == s0) {
        *cnt = 0;
        return 1;
    }
    (*cnt)++;
    if (!((w->unk120[n]->unk38 >> 6) & 1)) {
        if (w->unk21C[n] != -1) {
            w->unk28C = w->unk254[n];
        }
        return 1;
    }
    if (check0 && n == 0) {
        w->unk114 = s0;
        return 2;
    }
    return 0;
}
s32 func_8009EDA0(s32 a0) {
    extern s32 func_800A0014(s32, s32, s32);
    extern void func_80034AB0(s32);
    extern s32 D_800F006C[];

    s32 cnt = 0;
    Work_9EDA0 *w;
    s32 s0;
    s32 r;

    func_800A0014(2, 0, 0);
    w = (Work_9EDA0 *)D_800EFF58;
    s0 = w->unk114;
    switch (a0) {
    case 2: {
        u8 *mon = D_80091618;
        if (*(u16 *)(mon + *D_8006AF80 * 0x1A8 + 0x10) == 0) {
            Work_9EDA0 *w2 = w;
            do {
                s32 n = w2->unk114 > 0 ? w2->unk114 - 1 : s0;
                register s32 m asm("v0");
                w2->unk114 = n;
                m = n;
                if (m == s0) {
                    cnt = 0;
                    r = 1;
                } else {
                    Work_9EDA0 *q;
                    register u32 flags asm("v1");
                    m <<= 2;
                    q = (Work_9EDA0 *)(m + (u32)w2);
                    cnt++;
                    flags = q->unk120[0]->unk38;
                    if (!((flags >> 6) & 1)) {
                        if (q->unk21C[0] != -1) {
                            w2->unk28C = q->unk254[0];
                        }
                        r = 1;
                    } else if (n == 0) {
                        w2->unk114 = s0;
                        r = 2;
                    } else {
                        r = 0;
                    }
                }
            } while (r == 0);
        } else {
            do {
                r = step_9EDA0(w, w->unk114 > 0 ? w->unk114 - 1 : s0, s0, &cnt, 0);
            } while (r == 0);
        }
        break;
    }
    case 3:
        do {
            r = step_9EDA0(w, w->unk114 < 13 ? w->unk114 + 1 : s0, s0, &cnt, 0);
        } while (r == 0);
        break;
    }
    func_800A0014(1, 0, cnt);
    if (s0 != *D_800F006C) {
        func_80034AB0(0x84);
    }
    return 1;
}

s32 func_8009F00C(s32 arg0) {
    typedef struct {
        u8 _p00[0x38];
        u32 unk38;
    } Obj_EFF58;

    typedef struct {
        u8 _p000[0x114];
        s32 unk114;
        u8 _p118[0x21C - 0x118];
        s32 unk21C[14];
        s32 unk254[14];
        s32 unk28C;
        u8 _p290[0x2A0 - 0x290];
        Obj_EFF58 *unk2A0[14][3];
    } Work_8009F00C;

    s32 var_s1 = -1;
    s32 var_a0;

    func_800A0014(2, 0, 0);
    switch (arg0) {
    case 2:
        if (((Work_8009F00C *)D_800EFF58)->unk21C[((Work_8009F00C *)D_800EFF58)->unk114] != -1) {
            var_s1 = ((Work_8009F00C *)D_800EFF58)->unk28C;
            do {
                if (((Work_8009F00C *)D_800EFF58)->unk28C < ((Work_8009F00C *)D_800EFF58)->unk21C[((Work_8009F00C *)D_800EFF58)->unk114] - 1) {
                    var_a0 = ((Work_8009F00C *)D_800EFF58)->unk28C + 1;
                } else {
                    var_a0 = 0;
                }
                ((Work_8009F00C *)D_800EFF58)->unk28C = var_a0;
            } while ((((Work_8009F00C *)D_800EFF58)->unk2A0[((Work_8009F00C *)D_800EFF58)->unk114][var_a0]->unk38 >> 6) & 1);
        }
        break;
    case 3:
        if (((Work_8009F00C *)D_800EFF58)->unk21C[((Work_8009F00C *)D_800EFF58)->unk114] != -1) {
            var_s1 = ((Work_8009F00C *)D_800EFF58)->unk28C;
            do {
                if (((Work_8009F00C *)D_800EFF58)->unk28C > 0) {
                    var_a0 = ((Work_8009F00C *)D_800EFF58)->unk28C - 1;
                } else {
                    var_a0 = ((Work_8009F00C *)D_800EFF58)->unk21C[((Work_8009F00C *)D_800EFF58)->unk114] - 1;
                }
                ((Work_8009F00C *)D_800EFF58)->unk28C = var_a0;
            } while ((((Work_8009F00C *)D_800EFF58)->unk2A0[((Work_8009F00C *)D_800EFF58)->unk114][var_a0]->unk38 >> 6) & 1);
        }
        break;
    }
    func_800A0014(1, 0, 0);
    if (var_s1 != ((Work_8009F00C *)D_800EFF58)->unk28C) {
        func_80034AB0(0x84);
    }
    return 1;
}

void func_8009F1C4(s32 arg0) {
    struct S100F38 {
        u8 pad0[0x336];
        s16 unk336;
        s16 unk338;
        u8 pad33A[0x79C - 0x33A];
    };
    struct S91618 {
        u8 pad0[0x10];
        u16 unk10;
        u8 pad12[0x1A8 - 0x12];
    };
    extern u16 D_8006AF80[];
    extern s16 D_80078C22[];
    extern u8 D_80091618[];
    extern u8 D_80100F38[];

    switch (arg0) {
    case 0: {
        u8 *base = D_80100F38;
        struct S100F38 *p = (struct S100F38 *)((*D_8006AF80) * 0x79C + base);
        if (*D_80078C22 + 1 < p->unk338) {
            p->unk338--;
        }
        break;
    }
    case 1: {
        u8 *base = D_80100F38;
        struct S100F38 *p = (struct S100F38 *)((*D_8006AF80) * 0x79C + base);
        if (p->unk338 < 8) {
            p->unk338++;
        }
        break;
    }
    case 2: {
        u8 *base = D_80100F38;
        struct S100F38 *p = (struct S100F38 *)((*D_8006AF80) * 0x79C + base);
        if (*D_80078C22 + 1 < p->unk336) {
            p->unk336--;
        }
        break;
    }
    case 3: {
        u8 *base = D_80100F38;
        struct S100F38 *p = (struct S100F38 *)((*D_8006AF80) * 0x79C + base);
        if (p->unk336 < 8) {
            p->unk336++;
        }
        break;
    }
    }
    {
        u8 *base = D_80100F38;
        u16 idx = *D_8006AF80;
        u8 *base2 = D_80091618;
        struct S100F38 *p = (struct S100F38 *)(idx * 0x79C + base);
        struct S91618 *q = (struct S91618 *)(idx * 0x1A8 + base2);
        func_800A99AC(p->unk336 - 1, p->unk338 - 1, q->unk10);
    }
    func_80034AB0(0x84);
}

static inline s32 sub1_9F3D4(s32 x) {
    return x - 1;
}

s32 func_8009F3D4(void) {
    extern u16 D_80069AB4[];
    extern u16 D_8006AF80[];
    extern s16 D_80078C22[];
    extern u8 D_8008ED68[];
    extern u8 D_80091618[];
    extern s16 D_800ED888[];
    extern s16 D_800ED88C[];
    extern s16 D_800EEA78[];
    extern s16 D_800EEA7A[];
    extern s16 D_800EEA7C[];
    extern s16 D_800EEA7E[];
    extern u8 D_800EFF58[];
    extern u32 D_800EFFE4[];
    extern s32 D_800EFFE8[];
    extern u16 D_800F2CB0[];
    extern u16 D_800F2CB2[];
    extern u16 D_800F2CB4[];
    extern u8 D_80100F38[];
    extern u8 D_80103EE0[];
    extern void func_80034AB0(s32);
    extern void func_800BBC28(s32);
    extern void func_800D1598(void *);
    extern void func_800A04B8(void);
    extern void func_800A0424(void);
    extern s32 func_800A00E4(void);
    extern s32 func_800A021C(void);
    extern void func_800A9738(s32);
    extern void func_800CCFA4(s32, s32, s32);
    extern void func_800CCF2C(s32, s32, s32);
    typedef struct {
        u8 pad0[0x84];
        s32 unk84;
        s32 unk88;
        s32 unk8C;
        s32 unk90;
        u8 pad94[0x114 - 0x94];
        s32 unk114;
        u8 pad118[0x21C - 0x118];
        s32 unk21C[14];
        s32 unk254[14];
        s32 unk28C;
    } Work;

    u8 *input = D_8008ED68;
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a1_2;
    s32 temp_a1_4;
    s32 temp_a3_2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1_2;
    s32 temp_v1_4;
    register s32 var_s1 asm("s1");
    register s32 var_v0 asm("v0");
    s32 var_v0_2;
    u16 temp_a1;
    u16 temp_a1_3;
    void *temp_a3;
    void *temp_t0;
    void *temp_v0_5;
    void *temp_v1;
    void *temp_v1_3;

    var_s1 = 0;
    if ((*D_800ED888) != 0) {
        (*D_800ED888) = (u16) (*D_800ED888) - 1;
        goto block_50;
    }
    (*D_800F2CB2) = (*D_8006AF80);
    (*D_800F2CB4) = M2C_GFIELD((((*D_800F2CB2) * 0x1A8) + (u8 *)D_80091618), u16, 0x10);
    switch ((*D_800EFFE4)) {
    case 0: {
        Work *work = (Work *)D_800EFF58;
        if (work->unk84 == 1) {
            if (work->unk88 > 0) {
                work->unk88 = (s32) (work->unk88 - 1);
                func_800BBC40(1);
            } else {
                work->unk84 = 0;
            }
            goto block_51;
        }
        func_800D1598(D_80103EE0);
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x20) {
            if (work->unk114 == 0xD) {
                u8 *monBase;
                func_80034AB0(0x48);
                (*D_800ED88C) = 1;
                monBase = D_80091618;
                M2C_GFIELD((((*D_800F2CB2) * 0x1A8) + monBase), u16, 0x12) = (u16)work->unk90;
                func_800BBC28(2);
                func_800B7ED8(1);
                func_800B7F40(0);
                return -1;
            }
            if (work->unk21C[work->unk114] != -1) {
                s32 slot = work->unk254[work->unk114];
                work->unk8C = 1;
                work->unk28C = slot;
                func_800A0014(0, 0, 0);
                return 0;
            }
            if ((s32) work->unk90 == 3) {
block_14:
                func_80034AB0(0x5D);
                return 0;
            }
            {
                u8 *monBase;
                u16 b0;
                func_80034AB0(0x48);
                temp_a1 = (u16) work->unk114 + 3;
                monBase = D_80091618;
                temp_v1 = ((*D_800F2CB2) * 0x1A8) + monBase;
                *(volatile u16 *)D_800F2CB0 = temp_a1;
                b0 = *(volatile u16 *)D_800F2CB0;
                M2C_GFIELD((((s32) work->unk90 * 2) + temp_v1), u16, 0x14) = temp_a1;
                temp_a0 = D_80069AB4[b0];
                work->unk90++;
                (*D_80078C22) = temp_a0 - 1;
                M2C_GFIELD(temp_v1, u16, 0x12) = (u16)work->unk90;
                func_800A04B8();
                work->unk8C = 2;
                (*D_800ED88C) = 1;
                func_800BBC28(2);
                var_v0 = (u32)var_s1 << 16;
                goto block_49;
            }
        }
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x40) {
            func_80034AB0(0x5D);
            if ((s32) work->unk90 > 0) {
                u8 *monBase;
                temp_a1_2 = (s32) work->unk90 - 1;
                work->unk90 = temp_a1_2;
                func_800CCFA4(1, temp_a1_2, 0);
                func_800CC40C();
                monBase = D_80091618;
                temp_v1_2 = (*D_800F2CB2) * 0x1A8;
                temp_a3 = temp_v1_2 + monBase;
                M2C_GFIELD((((s32) work->unk90 * 2) + temp_a3), u16, 0x14) = 0xFFFF;
                M2C_GFIELD((((s32) work->unk90 * 0xC) + temp_v1_2 + monBase), s32, 0x1C) = -1;
                (*D_80078C22) = 0;
                M2C_GFIELD((((s32) work->unk90 * 0xC) + temp_v1_2 + monBase), s32, 0x20) = -1;
                (*D_800ED888) = 8;
                M2C_GFIELD(temp_a3, u16, 0x12) = (u16)work->unk90;
                func_800A0424();
                var_v0 = (u32)var_s1 << 16;
                goto block_49;
            }
            (*D_800ED88C) = 0;
            func_800BBC28(2);
            return -2;
        }
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x1000) {
            goto move_8009EDA0_2;
        }
        if (M2C_GFIELD(input, s32, 0xA4) != 0) {
            temp_v0 = M2C_GFIELD(*D_800EEA7C * 4 + D_8008ED68, s32, 0xA4);
            if (temp_v0 == 7) {
                goto reset_8009EDA0_2;
            }
            var_s1 = 0;
            if ((temp_v0 & 7) != 7) {
                goto done_8009EDA0_2;
            }
move_8009EDA0_2:
            var_s1 = func_8009EDA0(2);
            goto done_8009EDA0_2;
reset_8009EDA0_2:
            var_s1 = 0;
        }
done_8009EDA0_2:
            ;
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x4000) {
            goto move_8009EDA0_3;
        }
        if (M2C_GFIELD(input, s32, 0xAC) != 0) {
            temp_v0_2 = M2C_GFIELD(*D_800EEA7E * 4 + D_8008ED68, s32, 0xA4);
            if (temp_v0_2 == 7) {
                goto reset_8009EDA0_3;
            }
            var_s1 = 0;
            if ((temp_v0_2 & 7) != 7) {
                goto done_8009EDA0_3;
            }
move_8009EDA0_3:
            var_s1 = func_8009EDA0(3);
            goto done_8009EDA0_3;
reset_8009EDA0_3:
            var_s1 = 0;
        }
done_8009EDA0_3:
            ;
        goto block_48;
    }
    case 1: {
        func_800D1598(D_80103EE0);
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x20) {
            Work *work = (Work *)D_800EFF58;
            if ((s32) work->unk90 != 3) {
                u8 *monBase;
                u16 b0;
                func_80034AB0(0x48);
                temp_a1_3 = (u16) work->unk28C + (work->unk114 * 3);
                monBase = D_80091618;
                (*D_800F2CB0) = temp_a1_3;
                temp_v1_3 = ((*D_800F2CB2) * 0x1A8) + monBase;
                b0 = *(volatile u16 *)D_800F2CB0;
                M2C_GFIELD((((s32) work->unk90 * 2) + temp_v1_3), u16, 0x14) = temp_a1_3;
                temp_a0_2 = D_80069AB4[b0];
                work->unk90++;
                (*D_80078C22) = temp_a0_2 - 1;
                M2C_GFIELD(temp_v1_3, u16, 0x12) = (u16)work->unk90;
                func_800A04B8();
                work->unk8C = 2;
                (*D_800ED88C) = 1;
                func_800BBC28(2);
                var_v0 = (u32)var_s1 << 16;
                goto block_49;
            }
            goto block_14;
        }
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x40) {
            u8 *monBase;
            func_80034AB0(0x5D);
            (*D_800ED888) = 8;
            monBase = D_80091618;
            M2C_GFIELD((((*D_800F2CB2) * 0x1A8) + monBase), u16, 0x12) = (u16)((Work *)D_800EFF58)->unk90;
            ((Work *)D_800EFF58)->unk8C = 0;
        } else {
            if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x1000) {
                goto move_8009F00C_2;
            }
            if (M2C_GFIELD(input, s32, 0xA4) != 0) {
                temp_v0_3 = M2C_GFIELD(*D_800EEA7C * 4 + D_8008ED68, s32, 0xA4);
                if (temp_v0_3 == 7) {
                    goto reset_8009F00C_2;
                }
                var_s1 = 0;
                if ((temp_v0_3 & 7) != 7) {
                    goto done_8009F00C_2;
                }
move_8009F00C_2:
                var_s1 = func_8009F00C(2);
                goto done_8009F00C_2;
reset_8009F00C_2:
                var_s1 = 0;
            }
done_8009F00C_2:
                ;
            if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x4000) {
                goto move_8009F00C_3;
            }
            if (M2C_GFIELD(input, s32, 0xAC) != 0) {
                temp_v0_4 = M2C_GFIELD(*D_800EEA7E * 4 + D_8008ED68, s32, 0xA4);
                if (temp_v0_4 == 7) {
                    goto reset_8009F00C_3;
                }
                var_s1 = 0;
                if ((temp_v0_4 & 7) != 7) {
                    goto done_8009F00C_3;
                }
move_8009F00C_3:
                var_s1 = func_8009F00C(3);
                goto done_8009F00C_3;
reset_8009F00C_3:
                var_s1 = 0;
            }
done_8009F00C_3:
                ;
        }
block_48:
        var_v0 = (u32)var_s1 << 16;
block_49:
        if (var_v0 != 0) {
            return 0;
        }
block_50:
block_51:
        func_800A0014(0, 0, 0);
        return 0;
    }
    case 2: {
        Work *work = (Work *)D_800EFF58;
        if (work->unk84 == 2) {
            if (work->unk88 > 0) {
                work->unk88 = (s32) (work->unk88 - 1);
                func_800BBC40(2);
                var_v0_2 = 0;
            } else {
                work->unk84 = 0;
                var_v0_2 = -1;
            }
            if (var_v0_2 != 0) {
                u16 idx = *D_8006AF80;
                u8 *monBase = D_80091618;
                u8 *w100Base = D_80100F38;
                temp_v0_5 = (idx * 0x79C) + w100Base;
                func_800A967C(M2C_GFIELD(temp_v0_5, s16, 0x336) - 1, M2C_GFIELD(temp_v0_5, s16, 0x338) - 1, M2C_GFIELD(((idx * 0x1A8) + monBase), u16, 0x10));
                func_800A9738(1);
                func_800CCAA8(1, (*D_800EFFE8) - 1, (*D_800F2CB0));
                return 0;
            }
            break;
        }
        func_800D1598(D_80103EE0);
        (*D_800F2CB2) = (*D_8006AF80);
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x20) {
            if (func_800A00E4() != 0) {
                goto verify_coordinates;
            }
block_60:
            func_80034AB0(0x4C);
            return 0;
verify_coordinates:
            if (func_800A021C() != 0) {
                u8 *monBase;
                u8 *w100Base;
                s32 off12;
                func_800CC40C();
                monBase = D_80091618;
                w100Base = D_80100F38;
                off12 = sub1_9F3D4(work->unk90) * 0xC;
                temp_a3_2 = (*D_800F2CB2) * 0x1A8;
                M2C_GFIELD(off12 + temp_a3_2 + monBase, s32, 0x1C) = (s32) M2C_GFIELD((((*D_8006AF80) * 0x79C) + w100Base), s16, 0x336);
                M2C_GFIELD((sub1_9F3D4(work->unk90) * 0xC) + temp_a3_2 + monBase, s32, 0x20) = (s32) M2C_GFIELD((((*D_8006AF80) * 0x79C) + w100Base), s16, 0x338);
                M2C_GFIELD((sub1_9F3D4(work->unk90) * 0xC) + temp_a3_2 + monBase, s32, 0x24) = 5;
                work->unk8C = 3;
                func_800CCF2C(1, work->unk90 - 1, 0);
                M2C_GFIELD((((*D_800F2CB2) * 0x1A8) + monBase), u16, 0x12) = (u16)work->unk90;
                func_800A0424();
                return 0;
            }
            goto block_60;
        }
        if (M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x40) {
            u8 *monBase;
            func_80034AB0(0x5D);
            temp_a1_4 = (s32) work->unk90 - 1;
            work->unk90 = temp_a1_4;
            func_800CCFA4(1, temp_a1_4, 0);
            func_800CC43C();
            monBase = D_80091618;
            temp_v1_4 = (*D_800F2CB2) * 0x1A8;
            temp_t0 = temp_v1_4 + monBase;
            M2C_GFIELD((((s32) work->unk90 * 2) + temp_t0), u16, 0x14) = 0xFFFF;
            M2C_GFIELD((((s32) work->unk90 * 0xC) + temp_v1_4 + monBase), s32, 0x1C) = -1;
            M2C_GFIELD((((s32) work->unk90 * 0xC) + temp_v1_4 + monBase), s32, 0x20) = -1;
            (*D_80078C22) = 0;
            M2C_GFIELD(temp_t0, u16, 0x12) = (u16)work->unk90;
            func_800A9738(0);
            (*D_800ED88C) = 1;
            func_800BBC28(1);
            work->unk8C = 0;
            (*D_800ED888) = 8;
            break;
        }
        if (!(M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x8000)) {
            if ((M2C_GFIELD(input, s32, 0xB0) != 0) && (temp_v0_6 = M2C_GFIELD((((*D_800EEA78) * 4) + (u8 *)D_8008ED68), s32, 0xA4), (temp_v0_6 != 7))) {
                if ((temp_v0_6 & 7) == 7) {
                    goto block_69;
                }
            }
        } else {
block_69:
            func_8009F1C4(0);
        }
        if (!(M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x2000)) {
            if ((M2C_GFIELD(input, s32, 0xA8) != 0) && (temp_v0_7 = M2C_GFIELD((((*D_800EEA7A) * 4) + (u8 *)D_8008ED68), s32, 0xA4), (temp_v0_7 != 7))) {
                if ((temp_v0_7 & 7) == 7) {
                    goto block_75;
                }
            }
        } else {
block_75:
            func_8009F1C4(1);
        }
        if (!(M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x1000)) {
            if ((M2C_GFIELD(input, s32, 0xA4) != 0) && (temp_v0_8 = M2C_GFIELD((((*D_800EEA7C) * 4) + (u8 *)D_8008ED68), s32, 0xA4), (temp_v0_8 != 7))) {
                if ((temp_v0_8 & 7) == 7) {
                    goto block_81;
                }
            }
        } else {
block_81:
            func_8009F1C4(2);
        }
        if (!(M2C_GFIELD(D_8008ED68, s32, 0x88) & 0x4000)) {
            if (M2C_GFIELD(input, s32, 0xAC) != 0) {
                temp_v0_9 = M2C_GFIELD((((*D_800EEA7E) * 4) + (u8 *)D_8008ED68), s32, 0xA4);
                if (temp_v0_9 != 7) {
                    if ((temp_v0_9 & 7) == 7) {
                        goto block_87;
                    }
                    return 0;
                }
            }
            break;
        }
block_87:
        func_8009F1C4(3);
        return 0;
    }
    case 3:
        (*D_800EFFE4) = 4;
        break;
    case 4:
        (*D_800EFFE4) = 5;
        func_80034AB0(0x69);
        return 0;
    case 5: {
        Work *work = (Work *)D_800EFF58;
        work->unk8C = 0;
        func_800A9738(0);
        if ((s32) work->unk90 == 3) {
            u8 *monBase = D_80091618;
            M2C_GFIELD((((*D_800F2CB2) * 0x1A8) + monBase), u16, 0x12) = (u16)work->unk90;
            func_800B7ED8(1);
            func_800B7F40(0);
            return -1;
        }
        (*D_800ED88C) = 1;
        func_800BBC28(1);
        break;
    }
    }
    return 0;
}

/* rand-u16: 0x8006AF80 1 0,1,2,3 */
extern u8 D_800EFF58[], D_80091618[];
extern void func_800A0540(s32), func_800A04F4(void), func_800A0780(s32);
extern s32 func_800A0618(s32);

s32 func_800A0014(s32 a0, s32 a1, s32 a2)
{
  u8 *f = D_800EFF58;
  s32 n = *((s32 *) (f + 0x114));
  u8 *new_var;
  s32 m;
  s32 k;
  if (a2 != 0)
  {
    m = *((s32 *) (f + 0x32C));
    if (n < m)
    {
      k = 0;
    }
    else
      if ((*((s32 *) (f + 0x330))) < n)
    {
      k = 1;
    }
    else
    {
      new_var = D_80091618;
      if ((*((u16 *) ((new_var + ((*D_8006AF80) * 0x1A8)) + 0x10))) != 0)
      {
        goto done;
      }
      if (m != 1)
      {
        goto done;
      }
      k = -1;
    }
    func_800A0540(k);
  }
  func_800A04F4();
  done:
  func_800A0780(a0);

  return func_800A0618(a0);
}

extern s16 D_80078C22[];
extern u8 D_80091618[], D_800EF364[], D_80100F38[];
extern s32 func_800A9658(s32);
s32 func_800A00E4(void)
{
  s16 i;
  s32 cnt;

  cnt = func_800A9658(*D_80078C22);
  for (i = 0; i < (s16) cnt;) {
    s32 d = *D_80078C22 + 1;
    register s16 q asm("a0") = i / d;
    register s16 r asm("a1") = i % d;
    s32 q1 = q + 1;
    s32 r1;
    u8 (*e)[] = &D_80091618;
    register u8 *base asm("a2") = D_800EF364;
    register u8 (*pp)[] asm("v1");
    u8 *p;
    register u8 *ptr asm("v1");
    base += *(u16 *) (*e + *D_8006AF80 * 0x1A8 + 0x10) * 64;
    pp = (u8 (*)[] )&D_80100F38;
    p = *pp + *D_8006AF80 * 0x79C;
    ptr = (u8 *)((s32)(*(s16 *) (p + 0x336) - q1) * 8 + (u32)base);
    r1 = r + 1;
    if (ptr[*(s16 *) (p + 0x338) - r1] == 0xFF) {
      return 0;
    }
    i++;
  }
  return 1;
}

void func_800A0214(void) {

}

INCLUDE_ASM("asm/raise/nonmatchings/raise_8009D2A8__8009E040", func_800A021C);

void func_800A0424(void)
{
    struct Ent {
        u8 _0[0x12];
        u16 f12;
        u8 _14[0x1A8 - 0x14];
    };
    extern s32 D_800EE5F0[];
    extern u8 D_800EFF58[];
    extern u8 D_80091618[];
    extern u16 D_8006AF80[];

    s32 *f = D_800EE5F0;
    u8 *w = D_800EFF58;
    struct Ent *arr = (struct Ent *)D_80091618;
    s32 t = f[3] + *(s32 *)(w + 0x318) + 3;
    u16 val = arr[*D_8006AF80].f12;
    s32 r = func_80019F30(D_800EE5F0[0] | 0x60000, t - val);
    *(s32 *)(*(s32 *)(w + 0x314) + 0x18) = r;
}

void func_800A04B8(void) {
    func_80025CEC(1, 7, 7, 1);
    func_80025E54(1, 7, 7);
}
