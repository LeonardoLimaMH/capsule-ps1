#include "ghidra.h"
#include "matching.h"
#include "common.h"

extern s32 D_80069AD4[];

typedef struct {
    u8 unk_0x00[0x34];
    u32 unk_0x34 : 7;
    u32 : 25;
    u32 unk_0x38_0 : 1;
    u32 : 3;
    u32 unk_0x38_4 : 2;
    u32 unk_0x38_6 : 1;
    u32 : 25;
} Unk8009D0ACFlags;

void func_8009CD9C(void *arg0) {
    extern M2C_UNK D_8006388C[];
    extern M2C_UNK D_80063890[];
    extern M2C_UNK D_80085428[];
    extern M2C_UNK D_80100CE0[];
    M2C_UNK var_a2;
    M2C_UNK var_a2_2;

    if (M2C_GFIELD(D_80085428, s8, 0xBF7) == -1) {
        func_800185F8();
        return;
    }
    if (M2C_FIELD(arg0, s32 *, 0x34) & 0x7F) {
        func_80020844(-0x48, -0x28, 0x90, 0x30, 0, 0, 0, 0, 4);
        func_8001F1A8(-0x3E, -0x20, 0, 1, 0, D_80100CE0, 1, 9, 3);
        var_a2 = 0;
        if (M2C_GFIELD(D_80085428, s8, 0xBF7) == 0) {
            var_a2 = 3;
        }
        func_8001F1A8(-0x28, -0xC, var_a2, 1, 0, D_8006388C, 0, 2, 3);
        var_a2_2 = 0;
        if (M2C_GFIELD(D_80085428, s8, 0xBF7) != 0) {
            var_a2_2 = 3;
        }
        func_8001F1A8(0, -0xC, var_a2_2, 1, 0, D_80063890, 0, 3, 3);
    }
}

s32 func_8009CEE8(void *arg0) {
    typedef struct {
        u8 unk_0x00[0x34];
        u32 unk_0x34 : 7;
        u32 : 25;
        u32 unk_0x38_0 : 1;
        u32 : 31;
        u32 unk_0x3C;
        u8 unk_0x40[6];
        s16 unk_0x46;
        u8 unk_0x48[2];
        s16 unk_0x4A;
        u8 unk_0x4C[0x2E];
        u16 unk_0x7A;
        s32 unk_0x7C;
        s32 unk_0x80;
        s32 unk_0x84;
        s32 unk_0x88;
    } Obj8009CEE8;
    extern u8 D_80085428[];
    extern u8 D_8008619F[];
    extern void func_800A9A78(void *, s32, s32, s32, s32);
    extern void func_800AAB8C(void *, s32, s32, s32);
    Obj8009CEE8 *o = (Obj8009CEE8 *)arg0;
    s32 state;

    if (*D_8008619F == 1 && o->unk_0x7A < 2) {
        o->unk_0x3C = 0;
        o->unk_0x7A = 2;
    }
    state = o->unk_0x7A;
    switch (state) {
    case 0:
        if (!o->unk_0x34 || ++o->unk_0x3C >= (u32)(o->unk_0x84 * 4)) {
            o->unk_0x38_0 = 0;
            o->unk_0x7A++;
        }
        break;
    case 1:
        break;
    case 2:
        if (!o->unk_0x34) {
            if (++o->unk_0x3C >= 0x14U) {
                func_800185F8(o);
                *D_8008619F = state;
                return;
            }
        } else {
            if (++o->unk_0x3C >= (u32)((5 - o->unk_0x84) * 4)) {
                func_800185F8(o);
                return;
            }
        }
        break;
    }
    if (o->unk_0x34 && !o->unk_0x38_0) {
        if (o->unk_0x88 == 0) {
            func_800A9A78(D_80085428, o->unk_0x7C, o->unk_0x80, o->unk_0x46, o->unk_0x4A);
        } else {
            func_800AAB8C(D_80085428, o->unk_0x7C, o->unk_0x46, o->unk_0x4A);
        }
    }
}

static inline void set_flags_0x38_0_and_0x34(Unk8009D0ACFlags *p, s32 v34) {
    p->unk_0x38_0 = 1;
    p->unk_0x34 = v34;
}
void func_8009D0AC(s32 arg0) {
    extern int func_800161C4();
    extern int func_8009CEE8();
    s32 temp_v0_3;
    register u32 flags38 asm("v0");
    register u32 flags34 asm("v1");
    s32 var_a1;
    s32 var_s1;
    register s32 var_s2 asm("s2");
    s32 var_s3;
    void *temp_v0;
    void *temp_v0_2;

    var_s2 = 0;
    do {
        temp_v0 = func_80015B3C(&func_8009CEE8, &func_800161C4, 5);
        func_80015EF8(temp_v0);
        M2C_FIELD(temp_v0, s32 *, 0x7C) = var_s2;
        ((Unk8009D0ACFlags *)temp_v0)->unk_0x38_0 = 1;
        ((Unk8009D0ACFlags *)temp_v0)->unk_0x34 = 0;
        if (var_s2 == 0) {
            M2C_FIELD(temp_v0, s16 *, 0x46) = -0x80;
        } else {
            M2C_FIELD(temp_v0, s16 *, 0x46) = 8;
        }
        M2C_FIELD(temp_v0, s16 *, 0x4A) = -0x60;
        M2C_FIELD(temp_v0, s16 *, 0x4E) = 5;
        var_a1 = 0x1A;
        if (M2C_FIELD((arg0 + var_s2), u8 *, 0x10) == 0) {
            var_a1 = var_s2 + 0x18;
        }
        M2C_FIELD(temp_v0, s32 *, 0x18) = (temp_v0_3 = func_80019F30(0x60012, var_a1));
        var_s2 += 1;
    } while (var_s2 < 2);
    var_s2 = 0;
    do {
        var_s3 = 0;
        var_s1 = var_s3;
loop_9:
        if (func_800A8E34(arg0, var_s2, var_s1) == 0) {
            temp_v0_2 = func_80015B3C(&func_8009CEE8, &func_800161C4, 5);
            func_80015EF8(temp_v0_2);
            M2C_FIELD(temp_v0_2, s32 *, 0x7C) = var_s2;
            M2C_FIELD(temp_v0_2, s32 *, 0x80) = var_s1;
            M2C_FIELD(temp_v0_2, s32 *, 0x84) = var_s3;
            flags34 = M2C_FIELD(temp_v0_2, u32 *, 0x34);
            flags38 = M2C_FIELD(temp_v0_2, u32 *, 0x38);
            flags34 &= ~0x7F;
            flags38 |= 1;
            flags34 |= 1;
            *(volatile u32 *)((u8 *)temp_v0_2 + 0x38) = flags38;
            flags38 |= 0x40;
            M2C_FIELD(temp_v0_2, u32 *, 0x34) = flags34;
            {
                register s32 mask asm("v1") = ~0x30;
                flags38 &= mask;
            }
            M2C_FIELD(temp_v0_2, u32 *, 0x38) = flags38;
            if (var_s2 == 0) {
                M2C_FIELD(temp_v0_2, s16 *, 0x46) = -0x80;
            } else {
                M2C_FIELD(temp_v0_2, s16 *, 0x46) = 8;
            }
            M2C_FIELD(temp_v0_2, s16 *, 0x4A) = (s16)((var_s3 << 5) - 0x60);
            M2C_FIELD(temp_v0_2, s16 *, 0x4E) = 5;
            if (var_s1 != 5) {
                M2C_FIELD(temp_v0_2, s32 *, 0x18) = func_80019F30(0x60012, 0x24);
                M2C_FIELD(temp_v0_2, s32 *, 0x88) = 0;
            } else {
                M2C_FIELD(temp_v0_2, s32 *, 0x18) = func_80019F30(0x60012, 0x25);
                M2C_FIELD(temp_v0_2, s32 *, 0x88) = 1;
            }
            var_s3 += 1;
        }
        var_s1 += 1;
        if (var_s1 < 6) {
            goto loop_9;
        }
        var_s2 += 1;
    } while (var_s2 < 2);
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__8009CD9C", func_8009D2AC);

typedef struct {
    u8 pad0[0x15];
    u8 unk_15;
    u8 unk_16;
    u8 pad17[0x5D];
    s32 unk_74;
    u8 pad78[4];
} Unk8009D750Mon;
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 pad4[2];
} Unk8009D750Slot;
typedef struct {
    u8 pad0[9];
    u8 unk_09;
    u8 padA[0xE];
    Unk8009D750Mon mon[2][6];
    u8 pad5E8[4];
    Unk8009D750Slot slot[2];
    u8 pad5F8[2];
    u8 unk_5FA;
} Unk8009D750Arg1;
void func_8009D750(s32 arg0, u8 *arg1) {
    extern u8 D_80018600[];
    extern struct {
        u8 pad0[0x30];
        u16 unk_30;
        u8 pad32[2];
    } D_801010B0[];
    extern s32 func_800CA474();
    extern u8 *func_80015B3C();
    extern void func_80015EF8();
    extern s32 func_80019F30();
    extern int func_800161C4();
    extern int func_8009D2AC();
    extern int func_8009F820();

    u32 side;
    s32 val;
    u8 *obj;
    u8 *slot;
    u8 *mon;
    s16 step;

    side = arg1[0x5FA];
    val = func_800CA474();
    obj = func_80015B3C(func_8009F820, func_800161C4, 2);
    func_80015EF8(obj);
    ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
    ((Unk8009D0ACFlags *)obj)->unk_0x34 = 0;
    *(s32 *)(obj + 0x18) = func_80019F30(0x60013, 5);
    *(s16 *)(obj + 0x46) = -0xC2;
    *(s16 *)(obj + 0x4A) = -0xA2;
    *(s16 *)(obj + 0x6A) = 2;
    *(s16 *)(obj + 0x6E) = 2;
    *(s16 *)(obj + 0x4E) = 4;

    slot = arg1 + side * 6;
    if (slot[0x5ED] != 0) {
        obj = func_80015B3C(func_8009D2AC, func_800161C4, 4);
        func_80015EF8(obj);
        ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
        ((Unk8009D0ACFlags *)obj)->unk_0x34 = 1;
        *(s32 *)(obj + 0x18) = func_80019F30(0x60012, 1);
        *(s16 *)(obj + 0x46) = -0x8E;
        *(s16 *)(obj + 0x4A) = 0x41;
        *(s16 *)(obj + 0x4E) = 5;
        {
            u8 *mon0 = arg1 + (slot[0x5EC] * 0x7C + side * 0x2E8);
            *(s32 *)(obj + 0x7C) = *(s32 *)(mon0 + 0x8C);
        }
        mon = arg1 + (slot[0x5EC] * 0x7C + side * 0x2E8);
        if (slot[0x5EE] != mon[0x2D] || slot[0x5EF] != mon[0x2E]) {
            obj = func_80015B3C(func_8009D2AC, D_80018600, 4);
            func_80015EF8(obj);
            ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
            ((Unk8009D0ACFlags *)obj)->unk_0x34 = 2;
            obj = func_80015B3C(func_8009D2AC, func_800161C4, 4);
            func_80015EF8(obj);
            ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
            ((Unk8009D0ACFlags *)obj)->unk_0x34 = 3;
        }
        {
            u8 *slot2 = arg1 + side * 6;
            if (slot2[0x5ED] == 2) {
                obj = func_80015B3C(func_8009D2AC, func_800161C4, 4);
                func_80015EF8(obj);
                *(s32 *)(obj + 0x7C) = val;
                ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
                ((Unk8009D0ACFlags *)obj)->unk_0x34 = 4;
                step = 0xC00000 / D_801010B0[arg1[9]].unk_30;
                *(s16 *)(obj + 0x52) = step;
                *(s16 *)(obj + 0x50) = step;
                obj = func_80015B3C(func_8009D2AC, func_800161C4, 4);
                func_80015EF8(obj);
                *(s32 *)(obj + 0x7C) = val;
                ((Unk8009D0ACFlags *)obj)->unk_0x38_0 = 1;
                ((Unk8009D0ACFlags *)obj)->unk_0x34 = 5;
            }
        }
    }
}

u8 func_8009DA94(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    extern s32 func_800A8E34(s32, s32, s32);
    u8 current = arg2;
    if (arg3 == 0) current = 0xFF;
    do {
        switch (arg3) {
        case 1:
            if (current == 0) return arg2;
            current--;
            break;
        case 2:
            if (current >= 5) return arg2;
            current++;
            break;
        case 0:
            current++;
            break;
        }
    } while (func_800A8E34(arg0, arg1, current) != 0);
    return current;
}

s32 func_8009DB7C(u8 *arg0, s32 arg1) {
    extern u32 *D_801010B0[][13];
    extern u16 D_80100D14[][2];
    extern s32 rcos(s32);
    extern s32 rsin(s32);
    u32 (*grid)[13];
    s32 index;
    u16 angle;
    u8 *entry;
    u32 x;
    u32 y;
    u32 height;
    s32 c;
    s32 s;
    s32 s2;
    s32 c2;

    grid = (u32 (*)[13])D_801010B0[arg0[9]][0];
    index = (arg0 + arg0[0x5FA])[0x605];
    arg0[0x62A] = 1;
    angle = index << 9;
    entry = arg0 + ((s8)arg0[0x628] * 0x7C + arg1 * 0x2E8);
    x = entry[0x2D];
    y = entry[0x2E];
    *(s32 *)(arg0 + 0x77C) = (6 - x) * 100;
    height = grid[x][y];
    *(s32 *)(arg0 + 0x784) = (6 - y) * 100;
    *(s32 *)(arg0 + 0x780) = ((height >> 19) & 7) * 50;
    c = rcos(angle);
    s = rsin(angle);
    *(s32 *)(arg0 + 0x77C) += (c * D_80100D14[index][0] + s * D_80100D14[index][1]) / 4096;
    s2 = rsin(angle);
    c2 = rcos(angle);
    *(s32 *)(arg0 + 0x784) += (s2 * D_80100D14[index][0] - c2 * D_80100D14[index][1]) / 4096;
    return *(s32 *)(arg0 + 0x784);
}

s32 func_8009DD64(u8 *arg0) {
    s32 stack[3];
    register s32 ret asm("t2");
    s32 max_diff;
    register s32 i asm("t1");
    register s32 *p_stack asm("a3");
    register u8 *p_a asm("a2");
    u8 *p_g;
    register s32 diff asm("v0");
    register s32 abs_diff asm("v1");

    u8 *g;
    register s32 *p_s2 asm("t1");
    register s32 *end asm("t3");

    ret = 1;
    max_diff = 0;
    i = max_diff;
    p_stack = stack;
    p_a = arg0;
    p_g = (u8 *)D_80069AD4;

    do {
        diff = *(s32 *)(p_g + 0x44);
        abs_diff = *(s32 *)(p_a + 0x77C);
        diff -= abs_diff;
        abs_diff = diff;
        if (diff < 0) abs_diff = -abs_diff;
        *p_stack = abs_diff;
        if (max_diff < abs_diff) {
            max_diff = abs_diff;
        }
        p_stack++;
        p_a += 4;
        i++;
        p_g += 4;
    } while (i < 3);

    max_diff = max_diff / 15;
    g = (u8 *)D_80069AD4;
    p_s2 = stack;
    end = stack + 3;

second_loop:
    {
        s32 g_val = *(s32 *)(g + 0x44);
        s32 a_val = *(s32 *)(arg0 + 0x77C);
        s32 *dest = (s32 *)(g + 0x44);
        s32 val;
        s32 a_val2;
        if (a_val < g_val) {
            ret = 0;
            if (max_diff < *p_s2) {
                val = g_val - *p_s2 / max_diff;
            } else {
                val = g_val - 1;
            }
            *dest = val;
            val = *(volatile s32 *)(g + 0x44);
            a_val2 = *(s32 *)(arg0 + 0x77C);
            if (val < a_val2) {
                *(s32 *)(g + 0x44) = a_val2;
            }
        } else if (g_val < a_val) {
            ret = 0;
            if (max_diff < *p_s2) {
                val = g_val + *p_s2 / max_diff;
            } else {
                val = g_val + 1;
            }
            *dest = val;
            val = *(volatile s32 *)(g + 0x44);
            a_val2 = *(s32 *)(arg0 + 0x77C);
            if (a_val2 < val) {
                ret = 1;
                *(s32 *)(g + 0x44) = a_val2;
            }
        }
        arg0 += 4;
        p_s2++;
        g += 4;
    }
    if ((s32)p_s2 < (s32)end) goto second_loop;

    return ret;
}

s32 func_8009DED8(u8 *p, s32 arg1, s32 arg2) {
    extern u8 D_8008ED68[];
    extern s32 func_80034AB0();
    extern s32 func_800A8E34(u8 *, s32, s32);
    register u8 *base asm("v0") = D_8008ED68;
    u8 *entry = base + arg1 * 16;
    u32 flags = *(u32 *)(entry + 0x80);
    register u8 initial asm("s3") = p[0x628];
    register u8 pos asm("s0");
    register s32 next asm("s1");
    register u8 fallback asm("s5");
    register s32 result asm("a2");

    if (flags & 0x1000) {
        fallback = initial;
        pos = initial;
        do {
            if (pos == 0) {
                goto limit;
            }
            --pos;
            {
                register u8 *state asm("a0") = p;
                register s32 side asm("a1") = arg2;

                next = pos;
                if (func_800A8E34(state, side, next) == 0) {
                    break;
                }
            }
        } while (1);
        result = next;
        goto store;
    limit:
        result = fallback;
        goto store;
    } else if (flags & 0x4000) {
        fallback = initial;
        pos = initial;
        do {
            if (pos >= 5) {
                goto limit;
            }
            ++pos;
            {
                register u8 *state asm("a0") = p;
                register s32 side asm("a1") = arg2;

                next = pos;
                if (func_800A8E34(state, side, next) == 0) {
                    break;
                }
            }
        } while (1);
        result = next;
    store:
        p[0x628] = result;
    } else if (*(u32 *)(entry + 0x88) & 0x40) {
        func_80034AB0(0x5D);
        return 1;
    }

    {
        register s32 current asm("v1") = *(s8 *)(p + 0x628);
        register s32 previous asm("v0") = (s8)initial;

        if (current == previous) {
            return 0;
        }
    }
    {
        func_80034AB0(0x84);
        func_8009DB7C(p, p[0x624] - 5);
    }
    return 0;
}

void func_8009E024(u8 *arg0, u8 *arg1, s32 arg2)
{
  u8 *new_var;
  typedef struct 
  {
    u8 pad[0x108];
    s32 unk_108;
    s32 unk_10C;
  } Unk8008ED68;
  extern Unk8008ED68 D_8008ED68[];
  extern u8 *D_80069FB4[];
  extern u8 D_80100D34[];
  extern u8 D_80118710[][13];
  extern u8 func_800C9CA8(u8, u8, u8, u8);
  extern s32 func_80019F30(s32, s32);
  u32 side = arg0[0x5FA];
  u8 *pts = new_var = *D_80069FB4;
  u8 *slot = arg0 + (side * 6);
  u8 a = slot[0x5EE];
  u8 b = slot[0x5EF];
  u8 c = slot[0x5F0];
  u8 d = slot[0x5F1];
  u8 s0 = arg0[(int) (0x605 + side)];
  u8 s2 = D_80118710[a][b];
  u8 s3 = D_80118710[c][d];
  u8 ret = func_800C9CA8(side = a, b, c, d);
  if (ret != 0)
  {
    s16 *p0;
    s16 *p1;
    *((s32 *) (arg1 + 0x18)) = func_80019F30(arg2 | 0x60000, D_80100D34[((s0 + ret) + 7) % 8] + 0xC);
    p0 = (s16 *) ((s2 * 8) + ((u32) pts));
    p1 = (s16 *) ((s3 * 8) + ((u32) pts));
    *((s16 *) (arg1 + 0x46)) = ((p0[0] + p1[0]) / 2) - (D_8008ED68[0].unk_108 / 2);
    *((s16 *) (arg1 + 0x4A)) = ((p0[1] + p1[1]) / 2) - (D_8008ED68[0].unk_10C / 2);
    *((s16 *) (arg1 + 0x4E)) = 6;
  }
}

void func_8009E1BC(u8 *arg0) {
    extern u8 D_8008ED68[];
    extern void func_80034AB0(s32);
    extern s32 func_800C9414(void);
    extern s32 func_800CAE6C(void *);
    extern s32 func_8009EB3C(u8 *, s32, s32);
    extern void func_8009EC40(u8 *);
    extern void func_8009ECF8(void *);
    extern s32 func_8009ED2C(u8 *);
    u8 *p = arg0 + 0x5D0;
    u8 side = p[0x5FA];
    u8 state;
    s32 next;
    register s32 direction asm("a1");
    unsigned short mode;
    u8 *base;
    register u8 *flags_base asm("v0");
    register u8 *selection asm("a0");

    if (p[0x61A] != 0) {
        return;
    }
    base = D_8008ED68;
    if (*(u16 *)(base + 0xE0) == 0xD) {
        return;
    }
    if ((*(s32 *)(side * 0x10 + (u32)base + 0x88) & 0x10)
        && p[0x62A] == 0 && func_800CAE6C(p) == 0) {
        func_80034AB0(0x48);
        p[0x624] = 1;
        func_800125AC(0xD);
    }

    flags_base = D_8008ED68;
    if ((*(s32 *)(side * 0x10 + (u32)flags_base + 0x88) & 1)
        && p[0x62A] == 0) {
        state = p[0x624];
        next = 5;
        if (state == next) {
            goto check_other;
        }
        selection = p;
        if (state == 6) {
            goto change_first;
        }
        if (func_800C9414() != 0) {
            p[0x624] = 3;
            goto update;
        }
        selection = p;
        direction = 0;
        mode = 1;
        goto select;
change_first:
        direction = 0;
        goto change_side;
    }

check_other:
    flags_base = D_8008ED68;
    if ((*(s32 *)(side * 0x10 + (u32)flags_base + 0x88) & 2)
        && p[0x62A] == 0) {
        next = 6;
        state = p[0x624];
        if (state == next) {
            goto update;
        }
        selection = p;
        if (state == 5) {
            goto change_second;
        }
        if (func_800C9414() != 0) {
            p[0x624] = 4;
            goto update;
        }
        selection = p;
        direction = 1;
        mode = direction;
        goto select;

change_second:
        direction = 1;
change_side:
        mode = 2;
select:
        func_8009EB3C(selection, direction, mode);
        p[0x624] = next;
    }

update:
    if (func_800CAE6C(p) == 0) {
        return;
    }
    state = p[0x624];
    if (state == 7) {
        if (func_8009ED2C(p) != 0) {
            p[0x624] = 0;
        }
        return;
    }
    if (state == 3) {
        if (func_800C9414() == 0) {
            func_8009EB3C(p, 0, 1);
            p[0x624] = 5;
        }
        return;
    }
    if (state == 4) {
        if (func_800C9414() == 0) {
            direction = 1;
            func_8009EB3C(p, direction, direction);
            p[0x624] = 6;
        }
        return;
    }
    flags_base = D_8008ED68;
    if ((*(s32 *)(side * 0x10 + (u32)flags_base + 0x88) & 0x40)
        && p[0x62A] == 0) {
        func_8009ECF8(p);
        return;
    }
    func_8009EC40(p);
}

void func_8009E448(void *arg0) {
    extern int func_800161C4();
    extern int func_8009CC8C();
    s32 var_s1;
    s32 var_s1_2;
    register s32 var_v1 asm("v1");
    void *temp_s3;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v0_4;
    void *temp_v1;
    void *var_v0;

    temp_s3 = arg0 + 0x5D0;
    if (func_800C9414() == 0) {
        var_s1 = 0;
        do {
            temp_v0 = func_80015B3C(&func_8009CC8C, &func_800161C4, 5);
            func_80015EF8(temp_v0);
            if (var_s1 == 1 && M2C_FIELD(temp_s3, u16 *, 0x10) != 0) {
                M2C_FIELD(temp_v0, s32 *, 0x18) = func_80019F30(0x60012, 0x31);
            } else {
                M2C_FIELD(temp_v0, s32 *, 0x18) = func_80019F30(0x60012, var_s1 + 0x2E);
            }
            M2C_FIELD(temp_v0, s16 *, 0x7A) = 1;
            M2C_FIELD(temp_v0, s16 *, 0x46) = -0x70;
            M2C_FIELD(temp_v0, s16 *, 0x4A) = -0x58;
            M2C_FIELD(temp_v0, s16 *, 0x4E) = 4;
            M2C_FIELD(temp_v0, s32 *, 0x34) = (s32) ((M2C_FIELD(temp_v0, s32 *, 0x34) & ~0x7F) | (var_s1 & 0x7F));
            if (M2C_FIELD(arg0, u8 *, 0xBCA) != 0) {
                M2C_FIELD(temp_v0, s16 *, 0x46) += 0x80;
            }
            var_s1 += 1;
        } while (var_s1 < 3);
        temp_v0_2 = func_80015B3C(&func_8009CC8C, &func_800161C4, 5);
        func_80015EF8(temp_v0_2);
        M2C_FIELD(temp_v0_2, s32 *, 0x18) = func_80019F30(0x60012, 0x2D);
        M2C_FIELD(temp_v0_2, s16 *, 0x7A) = 1;
        M2C_FIELD(temp_v0_2, s16 *, 0x46) = -0x70;
        M2C_FIELD(temp_v0_2, s16 *, 0x4A) = -0x58;
        M2C_FIELD(temp_v0_2, s16 *, 0x4E) = 4;
        M2C_FIELD(temp_v0_2, s32 *, 0x34) = (s32) ((M2C_FIELD(temp_v0_2, s32 *, 0x34) & ~0x7F) | 0xA);
        if (M2C_FIELD(arg0, u8 *, 0xBCA) != 0) {
            M2C_FIELD(temp_v0_2, s16 *, 0x46) += 0x80;
        }
        var_s1_2 = 0;
        do {
            temp_v0_3 = func_80015B3C(&func_8009CC8C, &func_800161C4, 5);
            func_80015EF8(temp_v0_3);
            M2C_FIELD(temp_v0_3, s32 *, 0x18) = func_80019F30(0x60012, var_s1_2 + 0x27);
            M2C_FIELD(temp_v0_3, s16 *, 0x46) = -0x90;
            M2C_FIELD(temp_v0_3, s16 *, 0x4A) = -0x68;
            M2C_FIELD(temp_v0_3, s16 *, 0x4E) = 4;
            M2C_FIELD(temp_v0_3, s32 *, 0x34) = (s32) ((M2C_FIELD(temp_v0_3, s32 *, 0x34) & ~0x7F) | (var_s1_2 & 0x7F));
            if (M2C_FIELD(arg0, u8 *, 0xBCA) != 0) {
                M2C_FIELD(temp_v0_3, u16 *, 0x46) = (u16) (M2C_FIELD(temp_v0_3, u16 *, 0x46) + 0xD0);
            }
            temp_v1 = arg0 + 0x5D0;
            if (var_s1_2 == 1) {
                if (M2C_FIELD((temp_v1 + M2C_FIELD(temp_v1, u8 *, 0x5FA)), u8 *, 0x16) != 0) {
                    goto enabled;
                }
                var_v1 = 0;
                goto test_enabled;
            } else {
                var_v1 = 1;
                if (var_s1_2 == 3) {
                    s32 result = func_800C9C9C(arg0);
                    var_v1 = 0;
                    if (result == 0) goto test_enabled;
enabled:
                    var_v1 = 1;
                }
            }
test_enabled:
            if (var_v1 == 0) {
                M2C_FIELD(temp_v0_3, s8 *, 0x5A) = 0x40;
                M2C_FIELD(temp_v0_3, s8 *, 0x59) = 0x40;
                M2C_FIELD(temp_v0_3, s8 *, 0x58) = 0x40;
            }
            var_s1_2 += 1;
        } while (var_s1_2 < 6);
        temp_v0_4 = func_80015B3C(&func_8009CC8C, &func_800161C4, 5);
        func_80015EF8(temp_v0_4);
        M2C_FIELD(temp_v0_4, s32 *, 0x18) = func_80019F30(0x60012, 0x26);
        M2C_FIELD(temp_v0_4, s16 *, 0x46) = -0x90;
        M2C_FIELD(temp_v0_4, s16 *, 0x4A) = -0x68;
        M2C_FIELD(temp_v0_4, s16 *, 0x4E) = 4;
        M2C_FIELD(temp_v0_4, s32 *, 0x34) = (s32) ((M2C_FIELD(temp_v0_4, s32 *, 0x34) & ~0x7F) | 0xA);
        var_s1 = 1;
        if (M2C_FIELD(arg0, u8 *, 0xBCA) != 0) {
            M2C_FIELD(temp_v0_4, u16 *, 0x46) = (u16) (M2C_FIELD(temp_v0_4, u16 *, 0x46) + 0xD0);
        }
        var_v0 = temp_s3 + 4;
        M2C_FIELD(temp_s3, s8 *, 0x619) = 0;
        M2C_FIELD(temp_s3, s8 *, 0x610) = 0;
        M2C_FIELD(temp_s3, s8 *, 0x626) = 0;
        M2C_FIELD(temp_s3, s8 *, 0x62A) = 0;
        do {
            M2C_FIELD(var_v0, s32 *, 0x77C) = 0;
            var_s1 -= 1;
            var_v0 -= 4;
        } while (var_s1 >= 0);
        func_800125D8();
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess__8009CD9C", func_8009E798);

extern u8 D_8008ED68[];
extern void func_80034AB0(s32);
extern void func_80012604(s32);
extern s32 func_8009EB3C(u8 *, s32, s32);
void func_8009EA04(u8 *arg0) {
    register u8 *base asm("v0") = D_8008ED68;
    s32 temp_v1;
    s8 temp_v1_2;
    s8 var_v0;

    temp_v1 = *(s32 *)(base + *(u8 *)(arg0 + 0x5FA) * 0x10 + 0x88);
    if (temp_v1 & 0x20) {
        func_80034AB0(0x48);
        temp_v1_2 = *(s8 *)(arg0 + 0x627);
        if (temp_v1_2 == 0) {
            *(s8 *)(arg0 + 0x624) = 5;
            func_8009EB3C(arg0, 0, 0);
            func_80012604(3);
            return;
        }
        if (temp_v1_2 == 1) {
            *(s8 *)(arg0 + 0x624) = 6;
            func_8009EB3C(arg0, 1, 0);
            func_80012604(3);
            return;
        }
        *(s8 *)(arg0 + 0x624) = 8;
        func_80012604(5);
        return;
    }
    if (temp_v1 & 0x40) {
        func_80034AB0(0x5D);
        *(s8 *)(arg0 + 0x624) = 1;
        func_80012604(1);
        return;
    }
    if (temp_v1 & 0x1000) {
        func_80034AB0(0x84);
        if (*(s8 *)(arg0 + 0x627) != 0) {
            var_v0 = *(u8 *)(arg0 + 0x627) - 1;
        } else {
            var_v0 = 2;
        }
        goto block_15;
    }
    if (temp_v1 & 0x4000) {
        func_80034AB0(0x84);
        if (*(s8 *)(arg0 + 0x627) < 2) {
            var_v0 = *(u8 *)(arg0 + 0x627) + 1;
        } else {
            var_v0 = 0;
        }
block_15:
        *(s8 *)(arg0 + 0x627) = var_v0;
    }
}

extern u8 D_80085428[];
extern s32 func_800A8E34(u8 *, s32, s32);
extern void func_800CA730(u8 *, u8, s32 *, s32 *);
extern s32 func_8009DB7C(u8 *, s32);
s32 func_8009EB3C(u8 *arg0, s32 arg1, s32 arg2) {
    struct UnkChess_80069AD4 {
        u8 pad[0x44];
        s32 vals[3];
    };
    struct UnkArg0 {
        u8 pad[0x798];
        s32 vals[3];
    };
    s32 sp10;
    s32 sp14;
    register s32 s1 asm("s1");
    register s32 s0 asm("s0");
    s32 i;

    s1 = 0xFF;
    do {
        s1++;
        s0 = s1 & 0xFF;
    } while (func_800A8E34(arg0, arg1, s0) != 0);
    *(u8 *)(arg0 + 0x628) = s0;

    if (arg2 == 1) {
        func_800CA730(D_80085428, *(u8 *)(arg0 + 0x5FA), &sp10, &sp14);
        if (sp14 != -1 && arg1 == sp10) {
            *(u8 *)(arg0 + 0x628) = sp14;
        }
    }

    if (arg2 < 2) {
        for (i = 0; i < 3; i++) {
            ((struct UnkArg0 *)arg0)->vals[i] = ((struct UnkChess_80069AD4 *)D_80069AD4)->vals[i];
        }
    }

    return func_8009DB7C(arg0, arg1);
}

void func_8009EC40(u8 *arg0) {
    extern u8 D_8008ED68[];
    extern s32 func_8009ECF8();
    extern void func_80012604(s32);
    extern s32 func_8002CC74();
    extern s32 func_8002CD50();
    u8 *base = D_8008ED68;
    s32 row;
    u8 side;
    side = arg0[0x5FA];
    row = arg0[0x624] - 5;
    if (arg0[0x62A] != 0) {
        if (func_8009DD64(arg0) != 0) {
            arg0[0x62A] = 0;
        }
        if (arg0[0x62A] != 0) goto finish;
    }
    if (func_8009DED8(arg0, side, row) != 0) {
        func_8009ECF8(arg0);
        func_80012604(4);
    }
finish:
    base[0xA66] = 1;
    func_8002CC74();
    func_8002CD50();
}
