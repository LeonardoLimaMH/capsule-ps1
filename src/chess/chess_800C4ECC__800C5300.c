#include "common.h"

/* objeto de func_80015B3C: flags em bitfields nos words 0x34/0x38 */
struct Obj_800C523C {
    u8 pad[0x34];
    u32 f34_0 : 7;
    u32 f34_7 : 25;
    u32 f38_0 : 1;
    u32 f38_1 : 3;
    u32 f38_4 : 2;
    u32 f38_6 : 1;
    u32 f38_7 : 25;
    u8 *f3C;
    u8 *f40;
};

void func_800C63AC();
void func_800161C4();
s32 func_800202A4(s32);
void func_800C4FC4();
void func_800AADE0();
void *func_80015B3C();

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800C5300", func_800C5300);

void *func_800C553C(u8 *arg0, void *arg1, s32 arg2, s32 arg3) {
    typedef struct {
        u8 r, g, b, pad;
    } Color_C553C;
    typedef struct {
        u8 pad0[0x20];
        u8 rgb0[3];
        u8 rgb1[3];
        u8 rgb2[3];
        u8 rgb3[3];
    } Draw_C553C;
    typedef struct {
        u8 pad0[0x18];
        Draw_C553C draw;
        u8 pad44[0xC];
        u32 unk50;
        u8 pad54[4];
        u8 unk58;
        u8 pad59[3];
        s32 unk5C;
        u8 *unk60;
        s32 unk64;
        s32 unk68;
        s32 unk6C;
    } Obj_C553C;
    extern Color_C553C D_80101030[];
    extern void func_800C5300();
    extern void func_800CC99C();
    extern void func_8001602C();
    extern s32 func_800A46B8(u8 *, u32, u32, s16 *);
    Obj_C553C *obj;
    s32 i = 0;
    u8 *piece;
    Color_C553C *palette;
    s16 pos[3];

    piece = arg0 + (arg2 * 0x2E8 + 0x5E8) + arg3 * 0x7C;
    func_800A46B8(arg0, piece[0x15], piece[0x16], pos);
    do {
        palette = D_80101030;
    } while (0);
    do {
        register s32 j asm("s3") = 0;
        register s32 next asm("s2") = i + 1;
        do {
            register Draw_C553C *draw asm("a0");
            register volatile Color_C553C *color asm("v0");
            register s32 index asm("v0");
            s32 corrected;
            s32 x;
            s32 y;
            s32 z;
            u32 flags;
            obj = func_80015B3C(func_800C5300, func_800CC99C, 3);
            func_8001602C(obj);
            do {
                draw = (Draw_C553C *)((u8 *)obj + 0x18);
            } while (0);
            if (i != 0) {
                obj->unk58 = 1;
            }
            index = i % 8 - 4;
            if (index < 0) {
                index = -index;
            }
            color = (volatile Color_C553C *)((u8)index * sizeof(*color));
            color = (volatile Color_C553C *)((volatile u8 *)color + (u32)palette);
            draw->rgb0[0] = color->r;
            draw->rgb0[1] = color->g;
            draw->rgb0[2] = color->b;
            draw->rgb2[0] = color->r;
            draw->rgb2[1] = color->g;
            draw->rgb2[2] = color->b;
            corrected = next;
            if (next < 0) {
                corrected = i + 8;
            }
            index = next - ((corrected >> 3) * 8) - 4;
            if (index < 0) {
                index = -index;
            }
            color = (volatile Color_C553C *)((u8)index * sizeof(*color));
            color = (volatile Color_C553C *)((u8 *)color + (u32)palette);
            draw->rgb1[0] = color->r;
            draw->rgb1[1] = color->g;
            draw->rgb1[2] = color->b;
            draw->rgb3[0] = color->r;
            draw->rgb3[1] = color->g;
            draw->rgb3[2] = color->b;
            do {
                obj->unk5C = i;
                obj->unk60 = piece;
            } while (0);
            do {
                x = pos[0];
                j++;
                obj->unk64 = x;
            } while (0);
            flags = obj->unk50;
            y = pos[1];
            flags |= 0x40;
            obj->unk68 = y;
            z = pos[2];
            obj->unk50 = flags & ~0x30U;
            obj->unk6C = z;
        } while (j < 1);
        i++;
    } while (i < 16);
    return obj;
}
