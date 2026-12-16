#include "common.h"
#include "yuugi.h"

void func_80024990(u8 *o, s32 a1, s32 a2, s32 a3) {
    typedef struct { u32 words[4]; } Blk10;
    typedef struct { u8 bytes[8]; } Blk8;
    typedef struct {
        u8 unk_0x00[0xD8];
        Blk10 fd8;
        Blk8 fe8;
        u8 unk_0xF0[0x88];
        s32 f178;
    } S69AD4;
    typedef struct {
        u8 unk_0x00[0x38];
        Blk10 f38;
        Blk8 f48;
        s32 f50;
    } S69E4C;
    extern S69AD4 D_80069AD4;
    extern S69E4C D_80069E4C;
    extern s32 D_8006AF30[];
    extern s16 D_80078C28, D_80078C2A, D_80078C2C;
    extern u8 *func_800254A0(void);
    S69AD4 *p;
    S69E4C *q;
    func_800254A0();
    *(s32 *)(o + 0x54) = 0;
    *(s32 *)(o + 0x50) |= 8;
    p = &D_80069AD4;
    p->f178 = a1 == 2 ? 4 : 5;
    q = &D_80069E4C;
    D_80078C28 = a1;
    D_80078C2A = a2;
    D_80078C2C = a3;
    {
        register s32 *table asm("v1") = D_8006AF30;

        q->f50 = table[a3];
    }
    q->f38 = D_80069AD4.fd8;
    q->f48 = D_80069AD4.fe8;
}

void func_80024A7C(u8 *o)
{
    typedef struct {
        u8 unk_0x00[0x14];
        u8 coords[8];
        u8 unk_0x1C[4];
        s32 delta[3];
        u8 unk_0x2C[4];
        s16 angle[3];
        u8 unk_0x36[0x1A];
        u16 *cursor;
    } EstadoRoteiro;
    typedef struct {
        u8 unk_0x00[0xE8];
        u16 angle[3];
    } EstadoCena;
    extern EstadoRoteiro D_80069E4C;
    extern EstadoCena D_80069AD4;
    extern u16 *D_80069E9C[];
    extern s16 D_80078C28, D_80078C2C, D_80078C2A, D_80078C24;
    extern s16 D_8006B004[], D_8006B002[];
    extern s32 D_80069B18[], D_8006AF70[];
    extern u8 D_80085428[];
    extern void func_80025514(u8 *);
    extern void func_80025050(u8 *);
    extern void func_800D827C(void), func_800D8558(void);
    extern u8 *func_800254A0(void);
    extern void func_80025764(s32, s32, s32, s32, s32, s32, s32, s32, s32 *, s32);
    extern void func_80025DA8(s32), func_80025000(void *);
    extern s32 func_800D4258(s32);
    extern s32 func_800D8440(void), func_800D865C(void), func_800B8BCC(void);
    extern u16 func_800B1260(s32);
    u16 valor;
    s16 comando;
    s32 modo;
    s32 pronto;
    register u16 opcode asm("v1");
    register s32 indice asm("v0");

    modo = D_80078C28;
    if (modo == 0) {
        return;
    }
    if (*(s32 *)(o + 0x54) != 0) {
        *(s32 *)(o + 0x54) -= 1;
        if (modo == 1) {
            func_80025514(o);
        } else {
            func_80025050(o);
        }
        return;
    }
    opcode = *(volatile u16 *)*D_80069E9C;
    indice = opcode + 4;
    switch ((s16)indice) {
    case 21:
        if (D_80078C2C == 0xE) {
            *D_8006B004 = 0;
        } else if (D_80078C2C == 0xF) {
            *D_8006B002 = 0;
        }
        goto avanca;
    case 17:
        func_800D827C();
        goto avanca;
    case 18:
        pronto = func_800D8440();
        goto aguarda;
    case 19:
        func_800D8558();
        goto avanca;
    case 20:
        pronto = func_800D865C();
    aguarda:
        if (pronto == 0) {
            return;
        }
    case 22:
    avanca:
        D_80069E4C.cursor++;
        return;
    case 16: {
        EstadoRoteiro *estado = &D_80069E4C;
        u16 *cursor = estado->cursor;
        D_80078C24 = 1;
        estado->cursor = cursor + 1;
        return;
    }
    case 15: {
        EstadoRoteiro *estado = &D_80069E4C;
        u16 *cursor = estado->cursor;
        D_80078C24 = 0;
        estado->cursor = cursor + 1;
        valor = cursor[1];
        estado->cursor = cursor + 2;
        *D_80069B18 = (s16)valor;
        return;
    }
    case 11: {
        EstadoRoteiro *estado = &D_80069E4C;
        EstadoCena *cena = &D_80069AD4;
        u16 *cursor = estado->cursor;
        u16 angulo;

        estado->cursor = cursor + 1;
        valor = cursor[1];
        angulo = cena->angle[0];
        cursor += 2;
        estado->cursor = cursor;
        cena->angle[0] = angulo + valor;
        return;
    }
    case 12: {
        EstadoRoteiro *estado = &D_80069E4C;
        EstadoCena *cena = &D_80069AD4;
        u16 *cursor = estado->cursor;
        u16 angulo;

        estado->cursor = cursor + 1;
        valor = cursor[1];
        angulo = cena->angle[1];
        cursor += 2;
        estado->cursor = cursor;
        cena->angle[1] = angulo + valor;
        return;
    }
    case 13: {
        EstadoRoteiro *estado = &D_80069E4C;
        EstadoCena *cena = &D_80069AD4;
        u16 *cursor = estado->cursor;
        u16 angulo;

        estado->cursor = cursor + 1;
        valor = cursor[1];
        angulo = cena->angle[2];
        cursor += 2;
        estado->cursor = cursor;
        cena->angle[2] = angulo + valor;
        return;
    }
    case 3: {
        EstadoRoteiro *inicio;
        s32 delta;
        s32 fase;

        func_800254A0();
        inicio = &D_80069E4C;
        {
            u16 *p = inicio->cursor;
            inicio->cursor = p + 1;
            comando = p[1];
            inicio->cursor = p + 2;
        }
        fase = (s32)((u32)(u16)comando << 16);
        if ((fase >> 16) != -2) {
            EstadoRoteiro *estado = inicio;
            s32 *deslocamento = inicio->delta;

        proximo:
            {
                u16 *cursor = estado->cursor;
                valor = *cursor;
                estado->cursor = cursor + 1;
            }
            switch (fase >> 16) {
            case 4:
                estado->angle[0] = (s16)valor >> 6;
                break;
            case 5:
                estado->angle[1] = (s16)valor >> 6;
                break;
            case 6:
                estado->angle[2] = (s16)valor >> 6;
                break;
            case 0:
                estado->delta[0] = (s16)valor >> 6;
                break;
            case 1:
                estado->delta[1] = (s16)valor >> 6;
                break;
            case 2:
                estado->delta[2] = (s16)valor >> 6;
                break;
            case 10:
                if (*D_80085428 == 0) {
                    delta = ((s16)valor - *D_80069B18) / D_80078C2A;
                    estado->delta[1] = 0;
                    estado->delta[2] = 0;
                    estado->delta[0] = delta;
                }
                break;
            case 3:
                switch (*D_80085428) {
                case 0:
                    switch ((s16)func_800B8BCC()) {
                    case 2:
                        estado->delta[0] = 0x320 / D_80078C2A;
                        break;
                    case 1:
                        estado->delta[0] = 0x190 / D_80078C2A;
                        break;
                    case -1:
                        estado->delta[0] = -0x190 / D_80078C2A;
                        break;
                    case -2:
                        estado->delta[0] = -0x320 / D_80078C2A;
                        break;
                    }
                    estado->delta[1] = 0;
                    estado->delta[2] = 0;
                    break;
                case 1:
                    func_80025764(estado->coords[2] - 1, estado->coords[3] - 1,
                                  estado->coords[4], estado->coords[5] - 1,
                                  estado->coords[6] - 1, estado->coords[7],
                                  estado->coords[0] - 1, estado->coords[1] - 1,
                                  deslocamento, D_80078C2A);
                    break;
                }
                break;
            }
            {
                u16 *cursor = estado->cursor;
                comando = *cursor;
                estado->cursor = cursor + 1;
            }
            fase = (s32)((u32)(u16)comando << 16);
            if ((fase >> 16) != -2) {
                goto proximo;
            }
        }
    }
    case 2: {
        u32 flags = *(u32 *)(o + 0x50);
        s32 tempo = D_80078C2A;
        s32 cenaAtual = D_80078C2C;

        *(u32 *)(o + 0x50) = flags | 8;
        *(s32 *)(o + 0x54) = tempo;
        if (cenaAtual == 0 && *D_80085428 == 1 &&
            (D_8006AF70[0] != 0 || D_8006AF70[2] != 0)) {
            *(s32 *)(o + 0x54) = tempo + 1;
        }
        return;
    }
    case 1: {
        register s32 i asm("s0");
        s32 ativo;
        register s32 um asm("v0");

        do {
            D_80069E4C.cursor++;
        } while (0);
        ativo = D_80078C28;
        um = 1;
        i = um;
        if (ativo == um) {
            do {
                func_80025DA8(i);
            } while (--i >= 0);
        }
        func_80025000(o);
        ativo = D_80078C24;
        um = 1;
        i = um;
        if (ativo == um) {
            register u32 invalido asm("s1") = 0xFFFF;
            do {
                if (func_800B1260(i) != invalido) {
                    func_800D4258(i);
                }
            } while (--i >= 0);
        }
        return;
    }
    case 0:
    default:
        return;
    }
}
