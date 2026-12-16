#include "common.h"
#include "yuugi.h"

void func_8001DBF4(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4, M2C_UNK arg5) {
    func_8001DC44(arg0, arg1, arg2, arg3, arg4, &arg5, 0);
}

void func_8001DC44(s16 x, s16 y, s16 line, s16 attr, u8 *arg_fmt, s32 *arg_args, s32 flag) {
    extern u8 D_8008ED68[];
    extern void *func_8001DF7C(s32, s8 *, s32);
    extern void *func_8001E044(u32, s8 *, s32);
    u8 *D = D_8008ED68;
    u8 *font = *(u8 **)(D + line * 4 + 0x518);
    u8 *fmt = arg_fmt;
    u16 *o;
    s32 *args;
    u8 *out;
    u8 *str;
    s32 v, w, pad;
    u8 c, c2;

    if (font == 0) {
        return;
    }
    o = *(u16 **)(D + 0x938);
    args = arg_args;
    o[0] = line;
    o[1] = x;
    o[2] = y;
    o[3] = (attr & ~0xFF) + ((attr & 0xFF) << 4);
    out = (u8 *)(o + 4);
    if ((c = *fmt) != 0) {
        do {
            if (c == '%') {
                fmt++;
                c2 = *fmt;
                switch (c2) {
                case 'x':
                    out = func_8001DF7C(*args, (s8 *)out, 0);
                    args++;
                    break;
                case 'y':
                    v = *args;
                    if (v < 0) {
                        v = -v;
                        *out++ = '-';
                    }
                    out = func_8001DF7C(v, (s8 *)out, 0);
                    args++;
                    break;
                case 'd':
                    out = func_8001E044(*args, (s8 *)out, 0);
                    args++;
                    break;
                case 'e':
                    v = *args;
                    if (v < 0) {
                        v = -v;
                        *out++ = '-';
                    }
                    out = func_8001E044(v, (s8 *)out, 0);
                    args++;
                    break;
                case 's':
                    str = (u8 *)*args;
                    while (*str != 0) {
                        *out++ = *str++;
                    }
                    args++;
                    break;
                case '.':
                    fmt++;
                    w = *fmt & 0xF;
                    fmt++;
                    switch (*fmt) {
                    case 'x':
                        out = func_8001DF7C(*args++, (s8 *)out, w);
                        break;
                    case 'd':
                        out = func_8001E044(*args++, (s8 *)out, w);
                        break;
                    }
                    break;
                default:
                    break;
                }
            } else if (c == '\n') {
                if (flag == 1) {
                    (*(s32 *)(D + 0x93C))++;
                }
                if (fmt[1] == 0) {
                    break;
                }
                *out++ = 0xFF;
                for (pad = 4 - ((u32)out & 3); pad != 0; pad--) {
                    *out++ = 0xFF;
                }
                *(u16 *)out = line;
                *(u16 *)(out + 2) = x;
                y += *(u16 *)(font + 0x26);
                *(u16 *)(out + 6) = (attr & ~0xFF) + ((attr & 0xFF) << 4);
                *(u16 *)(out + 4) = y;
                out += 8;
            } else {
                *out++ = c;
            }
            fmt++;
        } while ((c = *fmt) != 0);
    }
    *out++ = 0xFF;
    for (pad = 4 - ((u32)out & 3); pad != 0; pad--) {
        *out++ = 0xFF;
    }
    *(u8 **)(D + 0x938) = out;
}
