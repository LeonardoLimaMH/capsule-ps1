#include "common.h"

/* tabuleiros 13x13 por partida (0x34 bytes cada) */
extern struct {
    u32 (*b)[13];
    u8 _pad[0x2C];
    u16 unk30;
    u16 unk32;
} D_801010B0[];

s32 func_800AFFA4(u8 *arg0) {
    extern u8 D_80069AD4[];
    extern s16 D_80069C1E[];
    extern u8 D_8008ED68[];

    register u8 *base asm("a3") = arg0 + 0x5D0;
    s32 state = base[0x61A];
    register s32 angle asm("v0");
    s32 player = base[0x5FA];
    s32 board = base[9];
    u8 *camera;
    register u8 *selection asm("a0");
    u32 buttons;

    switch (state) {
    case 0:
    case 5:
        break;
    case 1:
        camera = D_80069AD4;
        if (*(s16 *)(camera + 0xEA) == *(s16 *)(camera + 0x14A)) {
            base[0x61A] = 0;
        } else {
            register u16 yaw asm("a1") = *(u16 *)(camera + 0xEA);
            angle = yaw + 0x40;
            *(s16 *)(camera + 0xEA) = angle;
        }
        break;
    case 2:
        camera = D_80069AD4;
        if (*(s16 *)(camera + 0xEA) == *(s16 *)(camera + 0x14A)) {
            base[0x61A] = 0;
        } else {
            register u16 yaw asm("a1") = *(u16 *)(camera + 0xEA);
            angle = yaw + 0xFC0;
            *(s16 *)(camera + 0xEA) = angle;
        }
        break;
    case 3:
        camera = D_80069AD4;
        if (*(s16 *)(camera + 0xE8) == *(s16 *)(camera + 0x148)) {
            base[0x61A] = 5;
        } else {
            register u16 yaw asm("a1") = *(u16 *)(camera + 0xE8);
            angle = yaw + 0x90;
            *(s16 *)(camera + 0xE8) = angle;
            *(s32 *)(camera + 0xE0) += (D_801010B0[board].unk30 - 0x660) / 4;
        }
        break;
    case 4: {
        u8 *camera4 = D_80069AD4;
        if (*(s16 *)(camera4 + 0xE8) == *(s16 *)(camera4 + 0x148)) {
            base[0x61A] = 0;
        } else {
            s32 height;
            s32 pos;

            *(s16 *)(camera4 + 0xE8) += 0xF70;
            height = D_801010B0[board].unk30;
            pos = *(s32 *)(camera4 + 0xE0) + 0x1000;
            *(s32 *)(camera4 + 0xE0) = pos - (height - 0x660) / 4;
        }
        break;
    }
    case 6:
        camera = D_80069AD4;
        if (*(s16 *)(camera + 0xEA) == *(s16 *)(camera + 0x14A)) {
            base[0x61A] = 5;
        } else {
            register u16 yaw asm("a1") = *(u16 *)(camera + 0xEA);
            angle = yaw + 0x40;
            *(s16 *)(camera + 0xEA) = angle;
        }
        break;
    case 7:
        camera = D_80069AD4;
        if (*(s16 *)(camera + 0xEA) == *(s16 *)(camera + 0x14A)) {
            base[0x61A] = 5;
        } else {
            register u16 yaw asm("a1") = *(u16 *)(camera + 0xEA);
            angle = yaw + 0xFC0;
            *(s16 *)(camera + 0xEA) = angle;
        }
        break;
    }

    camera = D_80069AD4;
    *(s16 *)(camera + 0xE8) %= 0x1000;
    {
        register s32 yawMod asm("a1") = *(s16 *)(camera + 0xEA);
        s32 rem = yawMod;
        register s32 out asm("v0");
        if (yawMod < 0) {
            rem = yawMod + 0xFFF;
        }
        out = yawMod - ((rem >> 12) << 12);
        *(s16 *)(camera + 0xEA) = out;
    }
    *(s32 *)(camera + 0xE0) %= 0x1000;

    state = base[0x61A];

    if (state == 5) {
        register u8 *input asm("v0") = D_8008ED68;
        register u8 *port asm("v1");

        port = (player << 4) + input;
        buttons = *(u32 *)(port + 0x88);
        if (buttons & 0x80) {
            base[0x61A] = 4;
            *(s16 *)(camera + 0x148) = 0x1C0;
            *(s32 *)(camera + 0x140) = 0x660;
        } else if (buttons & 8) {
            selection = base + player;
            selection[0x605]++;
            if (selection[0x605] == 8) {
                selection[0x605] = 0;
            }
            base[0x61A] = 6;
            angle = selection[0x605] << 9;
            goto setRaisedAngle;
        } else if (buttons & 4) {
            register u8 *previous asm("v1") = base + player;
            if (previous[0x605] == 0) {
                previous[0x605] = 8;
            }
            previous[0x605]--;
            base[0x61A] = 7;
            angle = previous[0x605] << 9;
        setRaisedAngle:
            *(s16 *)(camera + 0x14A) = angle;
        }
    } else {
        register u8 *input asm("v0") = D_8008ED68;
        register u8 *port asm("v1");

        if (state != 0) {
            goto retornar;
        }
        port = (player << 4) + input;
        if ((*(u32 *)(port + 0x88) & 0x80) && arg0[0xBE9] == 1) {
            base[0x61A] = 3;
            *(s16 *)(camera + 0x148) = 0x400;
            *(s32 *)(camera + 0x140) = D_801010B0[board].unk30;
        } else {
            register u8 *inputRepetido asm("v0") = D_8008ED68;
            register u8 *portRepetida asm("v1");

            portRepetida = (player << 4) + inputRepetido;
            buttons = *(u32 *)(portRepetida + 0x88);
            if (buttons & 8) {
                selection = base + player;
                selection[0x605]++;
                if (selection[0x605] == 8) {
                    selection[0x605] = 0;
                }
                base[0x61A] = 1;
                angle = selection[0x605];
                goto setAngle;
            } else if (buttons & 4) {
                register u8 *previous asm("v1") = base + player;
                if (previous[0x605] == 0) {
                    previous[0x605] = 8;
                }
                previous[0x605]--;
                base[0x61A] = 2;
                angle = previous[0x605];
            setAngle:
                *D_80069C1E = angle << 9;
            }
        }
    }

retornar:
    {
        register s32 stateFinal asm("v1") = base[0x61A];
        register s32 result asm("v0") = 5;

        if (stateFinal == result) {
            return 0;
        }
        return stateFinal;
    }
}
