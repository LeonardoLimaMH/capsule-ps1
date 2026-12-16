#include "common.h"
#include "yuugi.h"

typedef struct {
    s16 x;
    s16 y;
    s32 f_4;
    u8 f_8[0x10];
} S_800637AC;
extern S_800637AC D_800637AC[];

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
extern u32 D_80078BE0;
typedef struct {
    u8 pad00[0xC];
    u32 unk0C;
    u8 pad10[0x2C];
} S_80063940;
extern S_80063940 D_80063940[];
extern s8 D_80085429[];
typedef struct {
    s16 x, y, w, h;
} Rect;
extern Rect D_80078BE8[];
extern u8 D_8001033C[];
extern s32 DsControlB();
extern u16 D_8008EE44[];
extern s32 func_80012508(), _96_remove();
extern void ResetCallback(), ClearImage();
extern void DsDataCallback(), DsReadyCallback(), StopRCnt(), PadStop();
extern void StopCallback(), func_8004FDEC(), func_8004FDDC();
extern void func_8002E4D0();
extern u16 D_8005089C[];
extern s32 func_80033E5C();
extern u8 *func_80015B3C();
extern void func_80018600();
extern u8 D_80085428[];
extern void func_80015EF8(), func_800227D4(), func_800161C4();
extern s32 func_80019F30();
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern u8 D_8008ED68[];
s32 rand(void);
s32 rand(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);
extern s32 (*D_80069AA4[])(void);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_8001A1DC__8001F918__80021870__8002243C", func_8002243C);

void func_80022700(u8 *o) {
    u16 v;

    if (M2C_GFIELD(D_80085428, s32, 0x14) == 0) {
        func_800185F8(o);
        return;
    }
    if (D_80085428[0x12] != 0) {
        *(s32 *)(o + 0x38) &= ~1;
        v = M2C_GFIELD(D_80085428, u16, 0x1C);
        *(s16 *)(o + 0x4A) = v + 0x26;
        if (M2C_GFIELD(D_80085428, s32, 0x18) != 0) {
            func_8001F1A8(0x3F, (s16)(v + 0x5D), 1, 0, 0, M2C_GFIELD(D_80085428, s32, 0x18), 0, 8,
                          *(s16 *)(o + 0x4E) - 1);
        }
    } else {
        *(s32 *)(o + 0x38) |= 1;
    }
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main_8001A1DC__8001F918__80021870__8002243C", func_800227D4);

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))

void func_80022C34(s32 f, s32 a1, s32 a2)
{
  u8 *obj;
  u32 new_var;
  u32 t;
  obj = func_80015B3C(func_800227D4, func_800161C4, 4);
  func_80015EF8(obj);
  *((u32 *) (obj + 0x18)) = (f != 0) ? (func_80019F30(0x60013, 0xD7)) : (func_80019F30(0x6000E, 0x2B7));
  *((s16 *) (obj + 0x46)) = -0x58;
  *((s16 *) (obj + 0x4A)) = -0x1E8;
  *((s16 *) (obj + 0x6E)) = 6;
  *((s16 *) (obj + 0x4E)) = 4;
  *((u32 *) (obj + 0x34)) = ((*((u32 *) (obj + 0x34))) & (~0x7F)) | 1;
  obj = func_80015B3C(func_800227D4, func_800161C4, 4);
  func_80015EF8(obj);
  *((u32 *) (obj + 0x18)) = (f != 0) ? (func_80019F30(0x60013, 0xD8)) : (func_80019F30(0x6000E, 0x2B8));
  *((s16 *) (obj + 0x46)) = -0x1D8;
  new_var = *((u32 *) (obj + 0x34));
  *((s16 *) (obj + 0x6A)) = 6;
  *((s16 *) (obj + 0x4A)) = -0x30;
  t = new_var;
  *((s16 *) (obj + 0x4E)) = 4;
  *((u32 *) (obj + 0x7C)) = a2;
  *((u32 *) (obj + 0x34)) = (t & (~0x7F)) | 2;
  obj = func_80015B3C(func_800227D4, func_800161C4, 4);
  func_80015EF8(obj);
  t = *((u32 *) (obj + 0x34));
  *((s16 *) (obj + 0x46)) = 0x1C0;
  *((s16 *) (obj + 0x6A)) = -6;
  *((s16 *) (obj + 0x4A)) = 8;
  *((s16 *) (obj + 0x4E)) = 4;
  *((u32 *) (obj + 0x7C)) = a2;
  *((u32 *) (obj + 0x34)) = t & (~0x7F);
  obj = func_80015B3C(func_800227D4, func_800161C4, 4);
  func_80015EF8(obj);
  *((u32 *) (obj + 0x18)) = (f != 0) ? (func_80019F30(0x60013, 0xD9)) : (func_80019F30(0x6000E, 0x2B9));
  *((s16 *) (obj + 0x46)) = 0x1A0;
  *((s16 *) (obj + 0x6A)) = -6;
  *((s16 *) (obj + 0x4A)) = -0x30;
  *((s16 *) (obj + 0x4E)) = 4;
  *((u32 *) (obj + 0x34)) = ((*((u32 *) (obj + 0x34))) & (~0x7F)) | 3;
}

void func_80022E64(u16 *dst, s32 b, s32 off, s32 mode) {
    extern u16 D_80065164[][6];
    extern u16 D_800638E4[], D_80063900[], D_80063928[];
    register s32 orig asm("t1") = off;
    register s32 done asm("t0") = 0;
    u16 *src = D_80065164[0];
    s32 k;
    register s32 base asm("a2");
    u16 v;
    off = done;
    b = (s32)src + b * 12;
    do {
        v = ((u16 *)b)[off];
        if (v == 0x219) done = 1;
        if (done) break;
        dst[orig + off] = v;
        off++;
    } while (off < 5);
    if (mode == 0) {
        k = 0;
        base = orig + off;
        do { dst[base + k] = D_800638E4[k]; k++; } while (k < 13);
    } else if (mode == 1) {
        k = 0;
        base = orig + off;
        do { dst[base + k] = D_80063900[k]; k++; } while (k < 20);
    } else {
        k = 0;
        base = orig + off;
        do { dst[base + k] = D_80063928[k]; k++; } while (k < 11);
    }
}

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))

void func_80022F80(u8 *o, s32 b) {
    extern u16 D_80065164[][6];
    extern u16 D_80065264[];
    extern u16 D_80063900[];
    extern s32 func_8001F8B0();
    u16 *dst = D_80065264;
    s32 done = 0;
    s32 i = 0;
    u16 *src = D_80065164[0];
    s32 next;
    s32 k;
    u16 v;
    b = (s32)src + b * 12;
    do {
        v = ((u16 *)b)[i];
        if (v == 0x219) done = 1;
        if (done) break;
        next = i + 1;
        dst[next] = v;
        i = next;
    } while (i < 5);
    k = 0;
    i++;
    do {
        dst[i + k] = D_80063900[k];
        k++;
    } while (k < 20);
    *(s32 *)(o + 0x14) = func_8001F8B0(0x1B, 1);
}

extern s32 (*D_80069AA4[])(void);

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))

void func_80023050(u8 *o, s32 b) {
    extern u16 D_80065164[][6];
    extern u16 D_80065298[];
    extern u16 D_80063928[];
    extern s32 func_8001F8B0();
    u16 *dst = D_80065298;
    s32 done = 0;
    s32 i = 0;
    u16 *src = D_80065164[0];
    s32 next;
    s32 k;
    u16 v;
    b = (s32)src + b * 12;
    do {
        v = ((u16 *)b)[i];
        if (v == 0x219) done = 1;
        if (done) break;
        next = i + 1;
        dst[next] = v;
        i = next;
    } while (i < 5);
    k = 0;
    i++;
    do {
        dst[i + k] = D_80063928[k];
        k++;
    } while (k < 11);
    *(s32 *)(o + 0x14) = func_8001F8B0(0x1B, 2);
}

extern s32 (*D_80069AA4[])(void);

#define H(o) (*(s16 *)(obj + (o)))
#define W(o) (*(u32 *)(obj + (o)))

s32 func_80023120(s32 n) {
    extern u8 D_8008ED68[];
    u8 *p = D_8008ED68;
    u32 f = *(u32 *)(p + n * 16 + 0x88);
    s32 ret = 0;
    if (f & 0x20) {
        ret = *(s32 *)(p + 0x99C) + 1;
    } else if (f & 0x40) {
        ret = -1;
    } else if (f & 0x4000) {
        *(u32 *)(p + 0x99C) = (*(u32 *)(p + 0x99C) + 1) % 3;
    } else if (f & 0x1000) {
        *(u32 *)(p + 0x99C) = (*(u32 *)(p + 0x99C) + 2) % 3;
    }
    return ret;
}

extern s32 (*D_80069AA4[])(void);

s32 func_800231C4(u8 *o, s32 a1, s32 idx) {
    extern u16 D_8008EE54[];
    extern u8 D_8006AF90[];
    extern s32 func_8001F8B0();
    extern s32 func_800212AC();
    s32 r = 0;

    switch (D_8008EE54[0]) {
    case 0:
        if (*(s16 *)(D_8006AF90 + idx * 30) >= 4) {
            func_80012668();
            o[0xBE0] = 0;
        } else {
            r = 1;
        }
        break;
    case 1:
        func_800220B8(o);
        *(s32 *)(o + 0x14) = func_8001F8B0(0x1B, 0);
        func_80012668();
        break;
    case 2:
        r = func_800212AC(o, a1, 2, 1);
        if (r == 2) {
            (*(u16 *)(D_8006AF90 + idx * 30))--;
        }
        break;
    }
    return r;
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main_8001A1DC__8001F918__80021870__8002243C", func_800232F4);

static inline s32 helper_8002367C(u8 *o, s32 a1, s32 idx, u8 *g) {
    extern u8 D_8006AF90[];
    extern void func_80012668();
    extern s32 func_8001F8B0(), func_800212AC();
    u16 st = *(u16 *)(g + 0xEC);
    s32 r = 0;

    switch (st) {
    case 0:
        if (*(s16 *)(D_8006AF90 + idx * 30) >= 4) {
            func_80012668();
            o[0xBE0] = 0;
        } else {
            r = 1;
        }
        break;
    case 1:
        func_800220B8(o);
        *(s32 *)(o + 0x14) = func_8001F8B0(0x1B, 0);
        func_80012668();
        break;
    case 2:
        r = func_800212AC(o, a1, 2, 1);
        if (r == st) {
            (*(u16 *)(D_8006AF90 + idx * 30))--;
        }
        break;
    }
    return r;
}

s32 func_8002367C(u8 *o, s32 a1, s32 a2, s32 a3) {
    extern u8 D_8008ED68[];
    extern void func_80012628(), func_8001264C();
    extern s32 func_800212AC(), func_800232F4();
    s32 ret = 0;
    s32 idx = 0;
    u8 *g;
    s32 v;

    if (o[0] != 0) {
        idx = o[0xBCA];
    }
    g = D_8008ED68;
    switch (*(u16 *)(g + 0xE8)) {
    case 0:
        v = helper_8002367C(o, o[0], idx, g);
        if (v == 2) {
            func_80012628();
        } else if (v != 0) {
            func_8001264C(3);
        }
        break;
    case 1:
        func_800220B8(o);
        func_80023050(o, a1);
        func_80012628();
        break;
    case 2:
        if (func_800212AC(o, o[0], 2, 1) != 0) {
            ret = 1;
        }
        break;
    case 3:
        v = func_800232F4(o, o[0], (s16)a1, (s16)a2, (s16)a3, idx);
        if (v > 0) {
            ret = 1;
        } else if (v < 0) {
            func_8001264C(0);
        }
        break;
    }
    return ret;
}

void func_800238DC(void) {
    func_80020094();
}

extern s32 (*D_80069AA4[])(void);

s32 func_800238FC(void) {
    return D_80069AA4[(*D_8008EE44)]();
}
