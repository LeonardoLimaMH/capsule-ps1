#include "common.h"

extern u8 D_80085428[];
extern u16 D_8008EE44[];
extern void (*D_800B2C2C[])(u8 *);
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
void func_800A4964();

void func_8009EBD8(void *arg0)
{
  extern u16 D_8008EE48[];
  extern s16 D_800B3B64[];
  M2C_UNK var_a0;
  s32 var_a1;
  s32 var_s0;
  s32 var_v0;
  u8 temp_a0;
  var_s0 = 0;
  var_v0 = 0 < 3;
  do
  {
    var_v0 = var_s0 < 3;
    if (var_v0 != 0)
    {
      var_a0 = 0x20013;
      var_a1 = var_s0 + 0x10;
    }
    else
    {
      var_a0 = 0x20014;
      var_a1 = var_s0 + 0x18;
    }
    var_s0 += 1;
    func_80012A20(func_80019F30(var_a0, var_a1), 1, 0, 0);
  }
  while (var_s0 < 8);
  func_80012A20(func_80019F30(0x50014, 5), 1, 0, 0);
  if ((*D_8008EE48) == 0)
  {
    temp_a0 = *((u8 *) (((s8 *) arg0) + 0x5D0));
    if ((temp_a0 == 2) || ((*((u8 *) (((s8 *) arg0) + 0x5DA))) == 1))
    {
      func_80012544(0x12);
      goto block_11;
    }
    if (temp_a0 == 1)
    {
      func_80012544(0x11);
      if ((*D_800B3B64) == 0)
      {
        block_11:
        func_800125AC(2);

      }
    }
    else
    {
      goto block_12;
    }
  }
  else
  {
    block_12:
    func_80012544(0xC);

  }
}

void func_8009ECF4(u8 *arg0)
{
    extern u8 D_8008ED68[];
    extern u32 D_8008EDF0[];
    extern s16 D_800B3B38[];
    extern s16 D_800B3B40[];
    extern u8 D_80078C6C[], D_80078C6D[], D_80078C6F[];
    extern char D_800B28A0[];
    register u8 *p asm("s7") = arg0;
    s32 i = 0;
    short attr = 0x401;
    s32 one = 1;
    char *text = D_800B28A0;
    s32 row0 = -0x158, row1 = -0x160, rowpos = -0xD8;
    s32 middle = -0x60;
    s32 left = -0x68;
    s32 pos = i;
    s32 x;
    register s32 top asm("s2");
    u8 *q;
    u32 pad;
    u16 e;

    for (; i < 8; text += 8, middle += 0x50, left += 0x50, row0 += 0x48, pos += 0x50, row1 += 0x48, i++, rowpos += 0x48) {
        u8 f = p[0x5D6];
        if (!(f & D_80078C6C[i])) continue;
        if (f & 0x80) {
            x = (i & 3) * 72 - 0x88;
            if (i == one || i == 3) x = (i & 3) * 72 - 0x80;
            func_80020844((s16)((i & 3) * 72 - 0x8C), (top = i < 4) ? -0x4C : 0x14, 0x40, 0x54, 0, 0, 0, 0, attr);
            func_8001F1A8((s16)x, top ? -8 : 0x58, D_800B3B38[4] == i ? 3 : 0, 1, 0, text, one, 4, 5);
        } else if (i < 3) {
            if (i == one) x = middle;
            else x = left;
            func_80020844((s16)(pos - 0x6C), -0x4C, 0x40, 0x54, 0, 0, 0, 0, attr);
            func_8001F1A8((s16)x, -8, D_800B3B38[4] == i ? 3 : 0, 1, 0, text, one, 4, 5);
        } else {
            x = (u16)row1;
            if (i == 3) x = (u16)row0;
            func_80020844((s16)(rowpos - 0x8C), 0x14, 0x40, 0x54, 0, 0, 0, 0, attr);
            func_8001F1A8((s16)x, 0x58, D_800B3B38[4] == i ? 3 : 0, 1, 0, text, one, 4, 5);
        }
    }
    i = 7;
    q = D_8008ED68;
    e = *(u16 *)(q + 0xE0);
    if (e == 0) goto input;
    if (e == 1) goto transition;
    return;
input:
    {
        pad = *(u32 *)(q + 0x88);
        if (pad & 0x1000) {
            switch (D_800B3B38[4]) {
            case 3:
                if (!(p[0x5D6] & 0x80)) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] = 0;
                }
                break;
            case 4:
                func_80034AB0(0x84);
                if (p[0x5D6] & 0x80) D_800B3B38[4] = 0;
                else D_800B3B38[4] = 1;
                break;
            case 5: case 6: case 7:
                func_80034AB0(0x84);
                D_800B3B38[4] -= 4;
                break;
            }
        } else if (pad & 0x4000) {
            switch (D_800B3B38[4]) {
            case 0: case 1: case 2:
                if (p[0x5D6] & 0x80) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] += 4;
                } else if (p[0x5D6] & D_80078C6F[D_800B3B38[4]]) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] += 3;
                }
                break;
            case 3:
                if (p[0x5D6] & 0x80) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] = i;
                }
                break;
            }
        } else if (pad & 0x8000) {
            switch (D_800B3B38[4]) {
            case 0:
                break;
            case 3:
                if (p[0x5D6] & 0x80) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] -= 1;
                }
                break;
            case 4:
                if (!(p[0x5D6] & 0x80)) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] -= 1;
                }
                break;
            default:
                func_80034AB0(0x84);
                D_800B3B38[4] -= 1;
                break;
            }
        } else if (pad & 0x2000) {
            switch (D_800B3B38[4]) {
            case 2:
                if (p[0x5D6] & 0x80) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] += 1;
                }
                break;
            case 3:
                if (!(p[0x5D6] & 0x80)) {
                    func_80034AB0(0x84);
                    D_800B3B38[4] += 1;
                }
                break;
            case 7:
                break;
            default:
                if (p[0x5D6] & D_80078C6D[D_800B3B38[4]]) {
                    func_80034AB0(0x84);
                    *(D_800B3B38 + 4) += 1;
                }
                break;
            }
        }
        pad = *D_8008EDF0;
        if (pad & 0x830) {
            func_80034AB0(0x48);
            p[0x5E5] = D_800B3B38[4];
            if (D_800B3B38[22] == 1) {
                func_800220B8(p);
                *(s32 *)(p + 0x14) = func_8001F8B0(p[0x5E5] + 8, 0);
                func_80012578();
            } else {
                D_800B3B38[4] = 0;
                func_800A2588(0);
                func_80012508();
            }
        } else if (pad & 0xC0) {
            func_80034AB0(0x5D);
            *D_800B3B40 = 0;
            func_80012544(7);
        }
    }
    return;
transition:
    {
        if (func_800220D4(p, 1, 1, 1)) {
            *D_800B3B40 = 0;
            func_800A2588(0);
            func_80012508();
        }
    }
}

extern void (*D_800B2C2C[])(u8 *);
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
void func_800A4964();

void func_8009F384(u8 *p)
{
    extern u8 D_8008ED68[];
    extern u16 D_8008EE48[];
    extern s16 D_800B3B38[];
    extern s16 D_800B3B40[];
    extern s32 D_800B3C08[];
    extern s16 D_800B2B9C[];
    extern char *D_800B2BE0[];
    extern s32 D_800B2BB4[];
    extern u8 D_800B2B94[];
    extern char D_800B2988[], D_800B2970[], D_800B2978[], D_800B2980[];
    u8 *s = p + 0x5D0;
    u8 f = s[6];
    u8 m = p[0x5D0];
    u8 g = p[6];
    u8 *q;
    u32 pad;
    s16 v;
    s32 c;

    if (m == 2) {
        f |= s[7];
        g |= p[7];
    }
    if (m != 0 || *D_8008EE48 == 0) {
        func_80020844(-0xA0, 0x30, 0x140, 0x30, 0, 0, 0, 0, 3);
        func_8001F1A8(-0x98, 0x38, 0, 0, 0, D_800B2988, 1, 8, 2);
        func_8001F35C(-0x48, 0x38, 0, 0, 0, D_800B3B38[4] + 1, 2, 2);
        func_8001F1A8(D_800B2B9C[D_800B3B38[4]], 0x3C, 0, 0, 0, D_800B2BE0[D_800B3B38[4]], 1, D_800B2BB4[D_800B3B38[4]], 2);
    }
    if (s[0] != 0) {
        func_8001F1A8(-0x60, 0x60, 0, 1, 0, D_800B2970, 1, 4, 2);
        func_8001F1A8(-0x10, 0x60, 0, 1, 0, D_800B2978, 1, 3, 2);
        func_8001F1A8(0x30, 0x60, 0, 1, 0, D_800B2980, 1, 3, 2);
        q = D_8008ED68;
        pad = *(u32 *)(q + 0x88);
        if (s[0] == 2) pad |= *(u32 *)(q + 0x98);
        if (pad & 0x2000) {
            func_80034AB0(0x84);
            v = D_800B3B38[4] + 1;
            D_800B3B38[4] = v;
            if (f & 0x80) {
                if (g & 8) D_800B3B38[4] = v % 11;
                else D_800B3B38[4] = v % 10;
            } else if (f & 0x40) D_800B3B38[4] = v % 9;
            else if (f & 0x20) D_800B3B38[4] = v % 8;
            else if (f & 0x10) D_800B3B38[4] = v % 7;
            else D_800B3B38[4] = v % 6;
            func_800A2588(*D_800B3B40);
        } else if (pad & 0x8000) {
            func_80034AB0(0x84);
            if (--D_800B3B38[4] < 0) {
                if (f & 0x80) {
                    if (g & 8) D_800B3B38[4] = 10;
                    else D_800B3B38[4] = 9;
                } else if (f & 0x40) D_800B3B38[4] = 8;
                else if (f & 0x20) D_800B3B38[4] = 7;
                else if (f & 0x10) D_800B3B38[4] = 6;
                else D_800B3B38[4] = 5;
            }
            func_800A2588(*D_800B3B40);
        } else if (pad & 0x20) {
            func_80034AB0(0x48);
            p[0x5D9] = D_800B3B38[4];
            D_800B3B38[4] = 0;
            c = s[0];
            if (c == 1) {
                func_80012508();
                if (D_800B3B38[22] == 0) func_800125AC(2);
            } else if (c == 2) {
                D_800B3B38[2] = 0;
                func_80012544(0x14);
            }
        } else if (pad & 0x40) {
            func_80034AB0(0x5D);
            *D_800B3B40 = 0;
            func_800A2588(0);
            c = s[0];
            if (c == 1) func_80012544(0xF);
            else if (c == 2) func_80012544(7);
        }
    } else {
        switch (*D_8008EE48) {
        case 0:
            if (++*D_800B3C08 < 0x2D) break;
            func_80034AB0(0x48);
            func_80012578();
            break;
        case 1:
            func_800220B8(p);
            *(s32 *)(p + 0x14) = func_8001F8B0(p[0x5E5] + 8, 7);
            p[0x5DA] = D_800B2B94[p[0x5E5]];
            func_80012578();
            break;
        case 2:
            if (func_800220D4(p, 1, 1, 1) == 0) break;
            p[0x5D9] = D_800B3B38[4];
            *D_800B3C08 = 0;
            D_800B3B38[4] = 0;
            func_80012544(0x12);
            func_800125AC(0);
            break;
        }
    }
}

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

#define FF08_TEXT(x, y, mode, text, len, rows) \
    func_8001F1A8(x, y, mode, 1, 0, text, 1, len, rows)

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

void func_8009F9DC(u8 *arg0) {
    typedef struct {
        u8 pad0[8];
        s16 unk8;
        u8 padA[0x22];
        s16 unk2C;
    } StructB3B38;
    extern u8 D_8008ED68[];
    extern s32 D_8008EDF0[];
    extern StructB3B38 D_800B3B38[];
    extern s16 D_800B3B40[];
    extern s32 D_800B3C08[];
    extern void func_800220B8(u8 *);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern s32 func_8001F8B0(s32, s32);
    extern void func_80034AB0(s32);
    extern void func_80012578(void);
    extern void func_80012508(void);
    extern void func_80012544(s32);
    extern void func_800125AC(s32);

    u8 *ed = D_8008ED68;
    StructB3B38 *b38;

    switch (*(u16 *)(ed + 0xE0)) {
    case 0:
        func_800220B8(arg0);
        *(s32 *)(arg0 + 0x14) = func_8001F8B0(arg0[0x5E5] + 8, 6);
        func_80012578();
        break;
    case 1:
        if (func_800220D4(arg0, 1, 1, 1) != 0) {
            func_80012578();
        }
        break;
    case 2:
        if (*(s32 *)(ed + 0x88) & 0x8000) {
            func_80034AB0(0x84);
            *D_800B3B40 = 0;
        } else if (*(s32 *)(ed + 0x88) & 0x2000) {
            func_80034AB0(0x84);
            *D_800B3B40 = 1;
        }
        if (*D_8008EDF0 & 0x830) {
            func_80034AB0(0x48);
            b38 = D_800B3B38;
            arg0[0x5DA] = b38->unk8;
            *D_800B3C08 = 0;
            if (arg0[0x5DA] == 0) {
                b38->unk8 = 0;
                func_80012508();
                func_800125AC(arg0[0x5E1] == 1 ? 1 : 2);
                break;
            }
            if (b38->unk2C == 1) {
                func_800220B8(arg0);
                *(s32 *)(arg0 + 0x14) = func_8001F8B0(arg0[0x5E5] + 8, 3);
                func_80012578();
                break;
            }
            b38->unk8 = 0;
            func_80012508();
            func_800125AC(2);
        } else if (*D_8008EDF0 & 0x40) {
            func_80034AB0(0x5D);
            *D_800B3B40 = arg0[0x5D9];
            func_80012544(0x10);
        }
        break;
    case 3:
        if (func_800220D4(arg0, 1, 1, 1) != 0) {
            *D_800B3B40 = 0;
            func_80012508();
            func_800125AC(2);
        }
        break;
    }
}

extern void (*D_800B2C2C[])(u8 *);
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
extern void (*D_800B2C2C[])(u8 *);
void func_800A4964();
void func_800A4964();

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

void func_8009FBDC(u8 *arg0) {
    extern s32 D_8008EDF0[];
    extern s32 D_8008EE00[];
    extern u16 D_8008EE48[];
    extern s16 D_800B3B38[];
    extern s16 D_800B3B40[];
    extern s16 D_800B3B64[];
    extern s32 D_800B3C08[];
    extern void func_800220B8(u8 *);
    extern s32 func_800220D4(u8 *, s32, s32, s32);
    extern s32 func_8001F8B0(s32, s32);
    extern void func_80034AB0(s32);
    extern void func_80012544(s32);
    extern void func_800125AC(s32);
    extern void func_800A2B64(u8 *, s32);
    extern void func_800A2CC8(s32, s32);
    s32 buttons;

    switch (*D_8008EE48) {
    case 0:
        func_800220B8(arg0);
        if (arg0[0x5DA] == 0) {
            *(s32 *)(arg0 + 0x14) = func_8001F8B0(arg0[0x5E5] + 8, 4);
            func_800125AC(3);
        } else {
            *(s32 *)(arg0 + 0x14) = func_8001F8B0(arg0[0x5E5] + 8, 5);
            func_800125AC(5);
        }
        break;
    case 1:
        if (++*D_800B3C08 >= 0x2D) {
            func_80034AB0(0x13);
            if (arg0[0x5D9] == 0xA) {
                arg0[0x5DE] = 1;
                arg0[0x5DF] = 2;
            }
            if (arg0[0x5DF] == 2) {
                *D_800B3B40 = 1;
            }
            if (arg0[0x5D0] == 0 || *D_800B3B64 == 1) {
                func_800220B8(arg0);
                *(s32 *)(arg0 + 0x14) = func_8001F8B0(arg0[0x5E5] + 8, 2);
                func_800125AC(4);
            } else {
                *D_800B3C08 = 0x3C;
                func_800125AC(6);
            }
        }
        break;
    case 2:
        if (arg0[0x5DA] == 0) {
            buttons = *D_8008EE00;
        } else {
            buttons = *D_8008EDF0;
        }
        if (buttons & 0xF000) {
            s16 *b38;
            func_80034AB0(0x84);
            b38 = D_800B3B38;
            b38[4] ^= 1;
        }
        if (buttons & 0x830) {
            s16 *b38;
            func_80034AB0(0x13);
            b38 = D_800B3B38;
            func_800A2B64(arg0, b38[4]);
            func_800A2CC8(0, 2);
            b38[0] = 0;
            b38[6] = 0;
            b38[4] = 0;
            goto menu;
        } else if (buttons & 0xC0) {
            s16 *b38;
            func_80034AB0(0x5D);
            b38 = D_800B3B38;
            b38[4] = 0;
            if (arg0[0x5D0] == 2) {
                b38[2] = 0;
                func_80012544(0x14);
            } else if (arg0[0x5D0] == 1) {
                func_80012544(0x11);
                func_800125AC(2);
            } else {
                func_80012544(0x16);
                func_800125AC(1);
            }
        }
        break;
    case 3:
        if (func_800220D4(arg0, 1, 1, 1) != 0) {
            func_800125AC(1);
        }
        break;
    case 4:
        if (func_800220D4(arg0, 1, 1, 1) == 0) {
            break;
        }
        goto cleanup;
    case 5:
        if (func_800220D4(arg0, 1, 1, 1) != 0) {
            func_800125AC(2);
        }
        break;
    case 6:
        if (--*D_800B3C08 >= 0) {
            break;
        }
cleanup:
        {
            s16 *b38;
            func_800A2CC8(0, 2);
            b38 = D_800B3B38;
            b38[6] = 0;
            b38[4] = 0;
            b38[0] = 0;
menu:
            func_80012544(arg0[0x5D0] == 0 ? 0x16 : 0x17);
        }
        break;
    }
}

#define FF08_TEXT(x, y, mode, text, len, rows) \
    func_8001F1A8(x, y, mode, 1, 0, text, 1, len, rows)

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

void func_8009FF08(u8 *arg0)
{
  typedef struct 
  {
    s32 buttons;
    u8 unk4[0xC];
  } MenuPad;
  typedef struct 
  {
    u8 unk0[0x88];
    MenuPad pad[2];
    u8 unkA8[0x38];
    u16 unkE0;
    u8 unkE2[0x93E];
    s32 unkA20;
  } MenuInput;
  typedef struct 
  {
    u8 unk0[8];
    s16 ready[2];
  } MenuReady;
  extern MenuInput D_8008ED68[];
  extern s32 D_8008F788[];
  extern u8 D_800B2970[];
  extern u8 D_800B2978[];
  extern u8 D_800B2980[];
  extern u8 D_800B29FC[];
  extern u8 D_800B2A20[];
  extern u8 D_800B2A40[];
  extern u8 D_800B2A4C[];
  extern u8 D_800B2A70[];
  extern u8 D_800B2A90[];
  extern u8 D_800B2AA8[];
  extern MenuReady D_800B3B38[];
  extern u8 D_800B3B88[];
  extern u8 D_800B3B89[];
  extern void func_8001F1A8(s32, s32, s32, s32, s32, void *, s32, s32, s32);
  extern void func_80020844(s32, s32, s32, s32, s32, s32, s32, s32, s32);
  extern void func_8002E714(void);
  extern void func_8002E708(void);
  extern void func_80034AB0(s32);
  extern void func_8001D850(void);
  extern void func_80012544(s32);
  extern void func_80012578(void);
  extern void func_800125AC(s32);
  MenuInput *ed;
  s32 buttons;
  s32 i;
  u8 state;
  state = arg0[0x5CB];
  if (state != 4)
  {
    func_8002E714();
    return;
  }
  ed = D_8008ED68;
  switch (ed->unkE0)
  {
    case 0:
      func_80020844(-0x80, -0x48, 0x100, 0xA0, 0, 0, 0, 0, 5);
      func_8001F1A8(-0x7C, -0x3C, 0, 1, 0, D_800B29FC, 1, 0x11, state);
      func_8001F1A8(-0x6E, -0x2E, 0, 1, 0, D_800B2A20, 1, 0x10, state);
      func_8001F1A8(-0x6E, -0x20, 0, 1, 0, D_800B2A40, 1, 6, state);
      func_8001F1A8(-0x7C, -0xC, 0, 1, 0, D_800B2A4C, 1, 0x11, state);
      func_8001F1A8(-0x6E, 2, 0, 1, 0, D_800B2A70, 1, 0x10, state);
      func_8001F1A8(-0x6E, 0x10, 0, 1, 0, D_800B2A90, 1, 0xC, state);
      func_8001F1A8(-0x6E, 0x28, 1, 1, 0, D_800B2AA8, 1, 0xF, state);
      func_8001F1A8(-0x60, 0x60, 0, 1, 0, D_800B2970, 1, state, 2);
      func_8001F1A8(-0x10, 0x60, 0, 1, 0, D_800B2978, 1, 3, 2);
      func_8001F1A8(0x30, 0x60, 0, 1, 0, D_800B2980, 1, 3, 2);
      for (i = 0; i < 2; i++)
    {
      if ((D_800B3B38->ready[i] == 0) && (ed->pad[i].buttons & 0xF000))
      {
        func_80034AB0(0x84);
        D_800B3B88[i] ^= 1;
      }
      else
      {
        buttons = ed->pad[i].buttons;
        if (buttons & 0x20)
        {
          if (D_800B3B38->ready[i] == 0)
          {
            func_80034AB0(0x48);
            D_800B3B38->ready[i] = 1;
          }
        }
        else
          if (buttons & 0x40)
        {
          func_80034AB0(0x5D);
          if (D_800B3B38->ready[i] != 0)
          {
            D_800B3B38->ready[i] = 0;
          }
          else
          {
            D_800B3B38->ready[1] = 0;
            D_800B3B38->ready[0] = 0;
            D_800B3B88[1] = 0;
            D_800B3B88[0] = 0;
            func_8001D850();
            func_80012544(6);
          }
        }
      }
    }

      if ((D_800B3B38->ready[0] != 0) && (D_800B3B38->ready[1] != 0))
    {
      D_800B3B38->ready[1] = 0;
      D_800B3B38->ready[0] = 0;
      if (D_800B3B88[0] == 0)
      {
        *D_8008F788 = 3;
        goto advance;
      }
      if (D_800B3B88[1] == 0)
      {
        *D_8008F788 = 4;
        func_8002E708();
        arg0[0x5CB] = 0;
        func_800125AC(2);
        return;
      }
      goto reset_menu;
    }
      break;

    case 1:
      if (ed->unkA20 == 0)
    {
      if ((*D_800B3B89) == 0)
      {
        ed->unkA20 = state;
        advance:
        func_8002E708();

        arg0[0x5CB] = 0;
        func_80012578();
        return;
      }
      goto reset;
    }
      goto back;

    case 2:
 do { if (0 != ed->unkA20) { back: ed->unkA20 = 0; D_800B3B88[1] = 0; D_800B3B88[0] = 0; func_800125AC(0); return; } reset: ed->unkA20 = 0; reset_menu: func_80012544(7); break; } while (0);

  }

}

extern void (*D_800B2C2C[])(u8 *);

void func_800A4964();

void func_800A03D4(u8 *arg0) {
    extern u8 D_8008ED68[];
    extern u8 D_800B2998[];
    extern u8 D_800B29B0[];
    extern s16 D_800B3B38[];
    extern s16 D_800B3B3C[];
    extern s16 D_800B3B40[];
    extern s32 D_800B3C08[];
    extern void func_8001F1A8(s32, s32, s32, s32, s32, void *, s32, s32, s32);
    extern void func_80034AB0(s32);
    extern void func_80012578(void);
    extern void func_80012544(s32);
    extern void func_800125AC(s32);
    extern s32 rand(void);

    u8 *ed = D_8008ED68;
    s16 *b38;

    switch (*(u16 *)(ed + 0xE0)) {
    case 0:
        func_8001F1A8(-0x50, 0x50, 0, 1, 0, D_800B2998, 1, 0xB, 2);
        if ((*(s32 *)(ed + 0x88) & 0x20) || (*(s32 *)(ed + 0x98) & 0x20)) {
            func_80034AB0(0x48);
            func_80012578();
        } else if ((*(s32 *)(ed + 0x88) & 0x40) || (*(s32 *)(ed + 0x98) & 0x40)) {
            func_80034AB0(0x5D);
            *D_800B3B40 = arg0[0x5D9];
            func_80012544(0x10);
        }
        break;
    case 1:
        func_8001F1A8(-0x50, 0x50, 1, 1, 0, D_800B29B0, 1, 0xB, 2);
        func_80034AB0(0x57);
        b38 = D_800B3B38;
        b38[2] += 1;
        if (b38[2] >= 4) {
            b38[2] = 0;
        }
        if ((*(s32 *)(ed + 0x88) & 0x20) || (*(s32 *)(ed + 0x98) & 0x20)) {
            b38[2] += rand() % 3;
            b38[2] %= 4;
            func_80012578();
        }
        break;
    case 2:
        arg0[0x5DA] = *D_800B3B3C % 2;
        *D_800B3C08 = 0x3C;
        func_80034AB0(0x13);
        func_80012578();
        break;
    case 3:
        if (--(*D_800B3C08) < 0) {
            D_800B3B38[2] = 0;
            D_800B3B38[4] = 0;
            func_80012544(0x12);
            func_800125AC(2);
        }
        break;
    }
}

void func_800A0668(void) {
    extern u16 D_8008EE48[];
    s32 var_s0;

    var_s0 = 0;
    do {
        func_80012A20(func_80019F30(0x20010, var_s0 + 0xB), 1, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 0x18);
    func_80012A20(func_80019F30(0x50010, 1), 1, 0, 0);
    if ((*D_8008EE48) != 0) {
        func_80012508();
        func_800125AC(1);
        return;
    }
    func_80012508();
}

void func_800A0718(void) {
    extern u16 D_8008EE48[];
    func_80012A20(func_80019F30(0x20014, 7), 1, 0, 0);
    func_80012A20(func_80019F30(0x50014, 3), 1, 0, 0);
    if ((*D_8008EE48) != 0) {
        func_80012544(0x15);
        func_800125AC(1);
        return;
    }
    func_80012508();
}
