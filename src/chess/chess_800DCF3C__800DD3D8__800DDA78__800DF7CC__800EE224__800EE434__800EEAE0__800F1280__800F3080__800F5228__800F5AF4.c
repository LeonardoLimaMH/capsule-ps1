#include "ghidra.h"
#include "common.h"

#include "common.h"

typedef struct {
    s16 vx, vy, vz, pad;
    s16 dx, dx_pad;
    s16 dz, dz_pad;
    s16 sx, sy;
    s32 p;
    s32 flag;
} S_800EFCF4_Work;

typedef struct { u8 b[4]; } U4_800DD;

typedef struct {
    u8 pad0[0x10];
    u32 a;
    u32 b;
    u8 pad18[0x24];
} S_800DD_Tab;

typedef struct {
    u8 pad0[0x13];
    u8 f13;
    u8 pad14[0x28];
} S_800DD_Tab8;

typedef struct { s16 vx, vy, vz, pad; } F5_SVEC;
typedef struct { s16 vx, vy; } F5_DV;
typedef union { s32 l; F5_DV d; } F5_U;
extern u8 *D_8008ED68[];
extern u8 D_80119710[], D_800906A0[];
extern void func_8002CEC0();
extern s32 RotTransPers(), rcos(), rsin();
extern void SetPolyFT3(), SetPolyF3(), SetSemiTrans(), AddPrim();

#define F5_ALLOC(sz) { \
    u8 *base; \
    u8 *nx = 0; \
    prim = *(u8 **)(*g + 0x1090); \
    base = *g; \
    if (prim != 0 && prim + (sz) <= base + 0x4594) nx = prim + (sz); \
    *(u8 **)(base + 0x1090) = nx; \
}
#define F5_TRI() { \
    if (*(s16 *)(obj + 0x3E) != -1) { \
        F5_ALLOC(0x20); \
        SetPolyFT3(prim); \
        prim[4] = color[0]; \
        prim[5] = color[1]; \
        prim[6] = color[2]; \
        SetSemiTrans(prim, obj[0x43]); \
        *(s16 *)(prim + 0x8) = x; \
        *(s16 *)(prim + 0xA) = y; \
        *(s16 *)(prim + 0x10) = px; \
        *(s16 *)(prim + 0x12) = py; \
        *(s16 *)(prim + 0x18) = tx; \
        *(s16 *)(prim + 0x1A) = ty; \
        *(s16 *)(prim + 0x16) = *(u16 *)(obj + 0x3E); \
        poly = prim; \
        *(s16 *)(poly + 0xE) = *(u16 *)(obj + 0x40); \
        poly[0xC] = u; \
        poly[0xD] = v; \
        poly[0x14] = u + 0x40; \
        poly[0x15] = v; \
        poly[0x1C] = u; \
        poly[0x1D] = v + 0x40; \
        AddPrim(*g + 0x70 + depth * 4, poly); \
    } else { \
        F5_ALLOC(0x14); \
        SetPolyF3(prim); \
        prim[4] = color[0]; \
        prim[5] = color[1]; \
        prim[6] = color[2]; \
        SetSemiTrans(prim, obj[0x43]); \
        poly = prim; \
        *(s16 *)(poly + 0x8) = x; \
        *(s16 *)(poly + 0xA) = y; \
        *(s16 *)(poly + 0xC) = px; \
        *(s16 *)(poly + 0xE) = py; \
        *(s16 *)(poly + 0x10) = tx; \
        *(s16 *)(poly + 0x12) = ty; \
        AddPrim(*g + 0x70 + depth * 4, poly); \
    } \
}

void func_800F5AF4(u8 *arg0) {
    register u8 *obj asm("s1") = arg0;
    F5_SVEC vec;
    F5_U ring[32];
    s32 screen;
    s32 p, flag;
    s32 u, v, row, latitude, tx, ty;
    register u8 *color asm("s3");
    s32 rows, columns, b;
    s32 j;
    s32 angle;
    s32 depth;
    register s32 x asm("s5");
    register s32 y asm("s6");
    register s32 px asm("s2");
    register s32 py asm("s4");
    s32 a;
    register u8 *prim asm("s0");
    register u8 *poly asm("a1");
    u8 **g;

    color = obj + 0x30;
    u = (obj[0x42] & 1) << 6;
    v = (obj[0x42] >> 1) << 6;
    g = D_8008ED68;
    if (D_80119710[0x3D] == 0) {
        func_8002CEC0(D_800906A0);
        D_80119710[0x3D] = 1;
    }
    vec.vx = *(u16 *)(obj + 0x28);
    vec.vy = *(u16 *)(obj + 0x2A) - *(u16 *)(obj + 0x34);
    vec.vz = *(u16 *)(obj + 0x2C);
    RotTransPers(&vec, &screen, &p, &flag);
    tx = ((s16 *)&screen)[0];
    ty = ((s16 *)&screen)[1];
    rows = obj[0x36];
    row = 1;
    if (rows != 0) {
        do {
            latitude = 0x400 - (*(s16 *)(obj + 0x38) + (*(s16 *)(obj + 0x3A) - *(s16 *)(obj + 0x38)) * row / rows);
            columns = obj[0x37];
            for (j = 0; j <= columns; j++) {
                angle = *(s16 *)(obj + 0x3C) + ((j << 12) + (row << 11)) / columns;
                a = rcos(angle);
                b = rcos(latitude);
                vec.vx = *(u16 *)(obj + 0x28) + *(u16 *)(obj + 0x34) * a / 4096 * b / 4096;
                vec.vy = *(u16 *)(obj + 0x2A) - *(u16 *)(obj + 0x34) * rsin(latitude) / 4096;
                a = rsin(angle);
                b = rcos(latitude);
                vec.vz = *(u16 *)(obj + 0x2C) + *(u16 *)(obj + 0x34) * a / 4096 * b / 4096;
                depth = RotTransPers(&vec, &screen, &p, &flag);
                x = ((s16 *)&screen)[0];
                y = ((s16 *)&screen)[1];
                if (row == 1) {
                    if (j != 0 && *(s16 *)(obj + 0x38) == 0) {
                        px = ring[j - 1].d.vx;
                        py = ring[j - 1].d.vy;
                        F5_TRI();
                    }
                } else {
                    if (j != obj[0x37]) {
                        px = ring[j].d.vx;
                        py = ring[j].d.vy;
                        tx = ring[j + 1].d.vx;
                        ty = ring[j + 1].d.vy;
                        F5_TRI();
                    }
                    if (j != 0) {
                        px = ring[j].d.vx;
                        py = ring[j].d.vy;
                        tx = ring[j - 1].d.vx;
                        ty = ring[j - 1].d.vy;
                        F5_TRI();
                    }
                }
                ring[j].l = screen;
                columns = obj[0x37];
            }
            rows = obj[0x36];
        } while (++row <= rows);
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F6320);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F68C8);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F6E88);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F71B4);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F7484);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F77D4);

void func_800F7AB4(u8 *arg0) {
    extern u8 *D_8008ED68[];
    extern void SetPolyF4();
    extern void AddPrim();
    extern void func_80013920();

    u8 **g = D_8008ED68;
    u16 a0 = *(u16 *)(arg0 + 0x42);
    s32 s2 = *(s16 *)(arg0 + 0x2A);
    s32 s3 = *(s16 *)(arg0 + 0x2E);
    s32 s4;
    s32 s5;
    s32 tmp;
    register u8 *poly asm("s0");

    if (arg0[0x4D] < (a0 >> 1)) {
        tmp = arg0[0x4D] * 2;
        s4 = (*(u16 *)(arg0 + 0x40) * tmp) / a0 + 2;
    } else {
        tmp = (a0 - arg0[0x4D]) * 2;
        s4 = (*(u16 *)(arg0 + 0x40) * tmp) / a0 + 2;
    }
    s5 = 2;

    {
        u8 *next = 0;
        u8 *base;
        s32 off;
        poly = *(u8 **)(*g + 0x1090);
        base = *g;
        if (poly != 0 && poly + 0x18 <= base + 0x4594) {
            next = poly + 0x18;
        }
        *(u8 **)(base + 0x1090) = next;
        SetPolyF4(poly);
        poly[4] = arg0[0x44];
        poly[5] = arg0[0x45];
        poly[6] = arg0[0x46];
        *(s16 *)(poly + 0x8) = s2;
        *(s16 *)(poly + 0xA) = s3 - s4;
        *(s16 *)(poly + 0xC) = s5 + s2;
        *(s16 *)(poly + 0xE) = s3;
        *(s16 *)(poly + 0x10) = s2 - s5;
        *(s16 *)(poly + 0x12) = s3;
        *(s16 *)(poly + 0x14) = s2;
        *(s16 *)(poly + 0x16) = s4 + s3;
        off = *(s16 *)(arg0 + 0x32) * 4 + 0x70;
        AddPrim(*g + off, poly);
    }

    {
        u8 *next = 0;
        u8 *base;
        s32 off;
        poly = *(u8 **)(*g + 0x1090);
        base = *g;
        if (poly != 0 && poly + 0x18 <= base + 0x4594) {
            next = poly + 0x18;
        }
        *(u8 **)(base + 0x1090) = next;
        SetPolyF4(poly);
        poly[4] = arg0[0x44];
        poly[5] = arg0[0x45];
        poly[6] = arg0[0x46];
        *(s16 *)(poly + 0x8) = s2;
        *(s16 *)(poly + 0xA) = s3 - s5;
        *(s16 *)(poly + 0xC) = s4 + s2;
        *(s16 *)(poly + 0xE) = s3;
        *(s16 *)(poly + 0x10) = s2 - s4;
        *(s16 *)(poly + 0x12) = s3;
        *(s16 *)(poly + 0x14) = s2;
        *(s16 *)(poly + 0x16) = s5 + s3;
        off = *(s16 *)(arg0 + 0x32) * 4 + 0x70;
        AddPrim(*g + off, poly);
    }

    arg0[0x4D] += 1;
    if (arg0[0x4D] >= *(u16 *)(arg0 + 0x42)) {
        if (arg0[0x4C] != 0) {
            func_80013920(arg0);
        } else {
            arg0[0x4D] = arg0[0x4D] % *(u16 *)(arg0 + 0x42);
        }
    }
}

void func_800F7D1C(void *arg0) {
    typedef struct {
        u16 x50;
        u16 x52;
        s16 x54;
        s16 x56;
    } SubF7D1C;
    typedef struct {
        u8 pad0[0x28];
        u8 *ptr28;
        u8 count2C;
        u8 pad2D[0x50 - 0x2D];
        SubF7D1C sub[1];
    } ObjF7D1C;
    ObjF7D1C *obj = (ObjF7D1C *)arg0;
    u8 *s1 = obj->ptr28;
    s32 i;

    for (i = 0; i < obj->count2C; i++) {
        if (obj->sub[i].x56 == 0) {
            s16 tmp;
            *(u16 *)(s1 + 0x46) = obj->sub[i].x50;
            *(u16 *)(s1 + 0x4A) = obj->sub[i].x52;
            *(s16 *)(s1 + 0x4E) = obj->sub[i].x54;
            tmp = 0x78000 / (obj->sub[i].x54 - 0x96);
            *(s16 *)(s1 + 0x52) = tmp;
            *(s16 *)(s1 + 0x50) = tmp;
            *(s16 *)(s1 + 0x54) = func_800202A4(0x1000);
            func_800161C4(s1);
        }
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F7DE4);

void func_800F8374(u8 *arg0) {
    extern u8 *D_8008ED68[];
    extern u8 D_80119710[];
    extern u8 D_800906A0[];
    extern s32 rsin();
    extern s32 GetTPage();
    extern void func_8002CEC0();
    extern void ReadRotMatrix();
    extern void RotMatrix();
    extern void CompMatrix();
    extern void SetRotMatrix();
    extern void SetTransMatrix();
    extern s32 RotAverage3();
    extern void SetPolyG3();
    extern void SetSemiTrans();
    extern void AddPrim();
    extern void func_80018610();

    u8 *obj = arg0;
    s16 rot[4];
    s16 v0[4], v1[4], v2[4];
    s32 m0[8], m1[8], m2[8];
    union { u64 align; struct { s16 xy[3][2]; s32 p, flag; } v; } work;
    s32 product;
    s32 width;
    register s32 projected asm("v0");
    u16 tpage;
    s32 i;
    register s32 *rotation asm("s6");
    register s32 *composed asm("s5");
    u8 *q;
    u8 *poly;
    u8 **g;

    product = *(s16 *)(obj + 0x36) * rsin(*(s16 *)(obj + 0x38));
    if (product < 0) product += 0xFFF;
    tpage = GetTPage(0, 1, 0, 0);
    width = product >> 12;
    g = D_8008ED68;
    if (D_80119710[0x3D] == 0) {
        func_8002CEC0(D_800906A0);
        D_80119710[0x3D] = 1;
    }
    ReadRotMatrix(m0);
    v0[0] = 0;
    v0[1] = 0;
    v0[2] = 0;
    v1[0] = *(u16 *)(obj + (s32)0x36);
    v1[2] = width / 2;
    v1[1] = 0;
    v2[0] = *(u16 *)(obj + 0x36);
    v2[1] = 0;
    v2[2] = -width / 2;
    i = 0;
    if (obj[0x34] != 0) {
    rotation = m1;
    composed = m2;
    do {
        register u8 *base asm("v1");
        u8 *next;
        *(u16 *)(obj + i * 6 + 0x3A) += 0x14;
        *(u16 *)(obj + i * 6 + 0x3C) += 0x14;
        *(u16 *)(obj + i * 6 + 0x3E) += 0x14;
        rot[0] = *(u16 *)(obj + i * 6 + 0x3A);
        rot[1] = *(u16 *)(obj + i * 6 + 0x3C);
        rot[2] = *(u16 *)(obj + i * 6 + 0x3E);
        RotMatrix(rot, rotation);
        m1[5] = *(s16 *)(obj + 0x28);
        m1[6] = *(s16 *)(obj + 0x2A);
        m1[7] = *(s16 *)(obj + 0x2C);
        CompMatrix(m0, rotation, composed);
        SetRotMatrix(composed);
        SetTransMatrix(composed);
        projected = RotAverage3(v0, v1, v2, work.v.xy[0], work.v.xy[1], work.v.xy[2], &work.v.p, &work.v.flag);
        base = *g;
        next = 0;
        poly = *(u8 **)(base + 0x1090);
        width = projected;
        if (poly != 0 && (u32)(poly + 0x1C) <= (u32)(base + 0x4594)) {
            next = poly + 0x1C;
        }
        *(u8 **)(base + 0x1090) = next;
        SetPolyG3(poly);
        poly[4] = obj[0x30];
        poly[5] = obj[0x31];
        poly[6] = obj[0x32];
        poly[0xC] = 0;
        poly[0xD] = 0;
        poly[0xE] = 0;
        poly[0x14] = 0;
        poly[0x15] = 0;
        poly[0x16] = 0;
        SetSemiTrans(poly, 1);
        *(s16 *)(poly + 8) = work.v.xy[0][0];
        *(s16 *)(poly + 0xA) = work.v.xy[0][1];
        *(s16 *)(poly + 0x10) = work.v.xy[1][0];
        *(s16 *)(poly + 0x12) = work.v.xy[1][1];
        *(s16 *)(poly + 0x18) = work.v.xy[2][0];
        *(s16 *)(poly + 0x1A) = work.v.xy[2][1];
        AddPrim(*g + (width * 4 + 0x70), poly);
        func_80018610(tpage, width);
        i++;
    } while (i < obj[0x34]);
    }
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F865C);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F8B48);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F9154);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F97FC);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800F9E50);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FA548);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FAC74);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FB0A0);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FB368);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FB650);

#include "common.h"

#include "ghidra.h"
void func_800FBB90(undefined2 param_1)

{
    extern u8 D_80018600[];
    extern int func_800F52C4();
  int iVar1;

  iVar1 = func_80015B3C(D_80018600,func_800F52C4,1);
  *(undefined1 *)(iVar1 + 0x28) = 0xff;
  *(undefined1 *)(iVar1 + 0x29) = 0xff;
  *(undefined1 *)(iVar1 + 0x2a) = 0xff;
  *(undefined1 *)(iVar1 + 0x2c) = 0;
  *(undefined1 *)(iVar1 + 0x2d) = 0;
  *(undefined1 *)(iVar1 + 0x2e) = 0;
  *(undefined1 *)(iVar1 + 0x30) = 1;
  *(undefined2 *)(iVar1 + 0x32) = param_1;
  return;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FBBF4);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FBF40);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FC42C);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FCB5C);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800DCF3C__800DD3D8__800DDA78__800DF7CC__800EE224__800EE434__800EEAE0__800F1280__800F3080__800F5228__800F5AF4", func_800FDA08);
