#include "common.h"
#include "yuugi.h"

INCLUDE_ASM("asm/yuugi/nonmatchings/main_8001A1DC__8001DF7C__8001E180", func_8001E180);

void func_8001E1E4(void) {
    extern s32 D_8008F6D0[];
    (*D_8008F6D0) = 0;
    func_8001F160();
}

#include "ghidra.h"
void func_8001E208(undefined4 param_1)

{
  func_8001A998(param_1,0x18);
  return;
}

void func_8001E228(void) {
    extern u8 D_800861B0[];
    u32 i = 0;

    do {
        register u8 *base asm("a0") = D_800861B0;
        base = i * 0x18 + base;
        func_8001A998(base, 0x18);
        i++;
    } while (i < 5);
}

s32 *func_8001E284(void) {
    typedef struct {
        s32 f0;
        u8 pad[0x14];
    } Entry;
    extern u8 D_800861B0[];
    Entry *p = (Entry *)D_800861B0;
    s32 i;

    for (i = 0; i < 5; i++, p++) {
        if (p->f0 == 0) {
            return (s32 *)p;
        }
    }
    return NULL;
}

void func_8001E2BC(void *arg0, s32 arg1, s32 arg2, s32 arg3, volatile s32 arg4, volatile s32 arg5) {
    extern u8 D_8008ED68[];
    u8 *b = D_8008ED68;
    s32 a, c, h;
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s16 *, 0x14) = arg2 + *(s32 *)(b + 0x108) / 2;
    a = arg4;
    c = arg5;
    h = *(s32 *)(b + 0x10C);
    M2C_FIELD(arg0, s8 *, 8) = a;
    arg3 += h / 2;
    M2C_FIELD(arg0, s8 *, 0xD) = c;
    M2C_FIELD(arg0, s16 *, 0x16) = arg3;
}

typedef struct {
    u8 data[0x18];
} Unk_800861B0;
void func_8001E310(void) {
    extern u8 D_8008ED68[];
    extern u8 D_800861B0[];
    u8 *b = D_8008ED68;
    u32 i;

    *(s32 *)(b + 0x968) = 0;
    func_8001F160();
    i = 0;
    do {
        register u8 *base asm("a0") = D_800861B0;
        base = i * 0x18 + base;
        func_8001A998(base, 0x18);
        i++;
    } while (i < 5);
    *(s32 *)(b + 0x990) = 0;
}

void func_8001E388(void) {
    extern u8 D_8008ED68[];
    extern u8 D_800861B0[];
    u8 *b = D_8008ED68;
    u32 i;

    *(s32 *)(b + 0x968) = 0;
    func_8001F160();
    i = 0;
    do {
        register u8 *base asm("a0") = D_800861B0;
        base = i * 0x18 + base;
        func_8001A998(base, 0x18);
        i++;
    } while (i < 5);
    *(s32 *)(b + 0x990) = 1;
}

s32 func_8001E404(void) {
    extern s32 D_8008F6F8[];
    return (*D_8008F6F8);
}

void func_8001E414(void) {
    extern u8 D_8008ED68[], D_800861B0[];
    u8 *b = D_8008ED68;
    s32 i;
    u8 *p;
    switch (*(u32 *)(b + 0x990)) {
    case 0: break;
    case 1: *(s32 *)(b + 0x990) = 2; break;
    case 2: *(s32 *)(b + 0x990) = 3; break;
    case 3:
        p = D_800861B0;
        for (i = 0; i < 5; i++) {
            func_8001E4A4(p);
            p += 0x18;
        }
        break;
    }
}

void func_8001E4A4(void *arg0) {
    extern u8 D_8008ED68[];
    extern s16 func_800337EC(void);
    extern void func_80034AB0(s32);
    extern void func_8003422C(s32);
    extern void func_8001EA24(s32, s32, s32, u32, s32, s32);
    u16 *inicio;
    u16 *texto;
    u16 *proximo;
    s32 i, x, y;
    register s32 limite asm("s6");
    u8 *b = D_8008ED68;
    s32 paleta;
    s32 codigo;
    s32 contador;

#define CAMPO(tipo, off) M2C_FIELD(arg0, tipo *, off)
#define GLOBAL(tipo, off) (*(tipo *)(b + (off)))
#define AVANCA_PARAMETRO() \
    proximo++;              \
    texto++;                \
    i++

    inicio = CAMPO(u16 *, 0);
    if (inicio == NULL) {
        return;
    }
    texto = inicio;

    if (CAMPO(u8, 0x12) != 2) {
        if (CAMPO(u8, 0xD) == 0) {
            limite = 0;
            if (*texto != 0xFFEE) {
                do {
                    texto++;
                    limite++;
                } while (*texto != 0xFFEE);
            }
            CAMPO(u8, 6) = limite;
            CAMPO(u8, 0x12) = 2;
            goto imprimir;
        }
        if ((u32)CAMPO(u8, 7) % (u32)CAMPO(u8, 0xD) == 0) {
            CAMPO(u8, 6)++;
        }
        limite = 0;
        if (*texto != 0xFFEE) {
            do {
                texto++;
                limite++;
            } while (*texto != 0xFFEE);
        }
        if (limite < CAMPO(u8, 6)) {
            CAMPO(u8, 6) = limite;
            CAMPO(u8, 0x12) = 2;
        }
    }
    limite = CAMPO(u8, 6);
imprimir:
    texto = CAMPO(u16 *, 0);
    x = CAMPO(u16, 0x14);
    y = CAMPO(u16, 0x16);
    paleta = CAMPO(u8, 8);
    i = 0;
    if (limite > 0) {
        proximo = texto + 1;
ler_codigo:
        {
            codigo = *texto;
            if (codigo == 0xFFEE) {
                goto atualizar;
            }
            switch (codigo) {
            case 0xFFEF:
                x += 7;
                goto avanca;
            case 0xFFE0:
                AVANCA_PARAMETRO();
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                CAMPO(u8, 0x11) = 0;
                goto avanca;
            case 0xFFE1:
                if ((func_800337EC() & 1) && CAMPO(u8, 0x11) < 0xB5) {
                    goto espera;
                }
                func_80034AB0(proximo[-2]);
                CAMPO(u8, 0x11) = 0;
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFF5: {
                register s32 estado asm("t0");
                if (func_800337EC() & 4) {
                    goto espera;
                }
                estado = 1;
                if (CAMPO(u8, 0x11) < 0xB5) {
                    goto retoma;
                }
espera: {
                    register s32 tempo asm("v0") = CAMPO(u8, 6);
                    register s32 atraso asm("v1") = CAMPO(u8, 0x11);
                    tempo--;
                    CAMPO(u8, 6) = tempo;
                    do {
                        tempo = CAMPO(u8, 7);
                    } while (0);
                    atraso++;
                    CAMPO(u8, 0x11) = atraso;
                    do {
                        tempo--;
                    } while (0);
                    CAMPO(u8, 7) = tempo;
                    goto avanca;
                }
retoma: {
                    s32 quadro = CAMPO(u8, 7);
                    s32 intervalo = CAMPO(u8, 0xD);
                    CAMPO(u8, 0x12) = estado;
                    do {
                        quadro += 0xFF;
                    } while (0);
                    CAMPO(u8, 7) = intervalo + quadro;
                    goto avanca;
                }
            }
            case 0xFFF6:
                if (CAMPO(u8, 0x10) == 0) {
                    CAMPO(u8, 6)--;
                    CAMPO(u8, 7)--;
                    goto avanca;
                }
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFED:
                CAMPO(u8, 0xE) = 0;
                CAMPO(u8, 0xF) = 0;
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFF9:
                CAMPO(u8, 0xE) = 1;
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFEB:
                CAMPO(u8, 0xE) = 0;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u16 *, 0) = proximo;
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFE9:
                CAMPO(u8, 0xF) = 1;
                goto avanca;
            case 0xFFE8:
                CAMPO(u8, 7)--;
                if (CAMPO(u8, 0xE) >= 3) {
                    func_8003422C(0x8000);
                    i++;
                    goto proximo_codigo;
                }
                {
                    register s32 n asm("v1") = CAMPO(u8, 6);
                    CAMPO(u8, 0xE) = 2;
                    CAMPO(u8, 6) = n - 1;
                }
                goto avanca;
            case 0xFFF0:
                x = CAMPO(u16, 0x14);
                y += 0x10;
                goto avanca;
            case 0xFFF1: {
                u8 valor;
                AVANCA_PARAMETRO();
                valor = *(u8 *)texto;
                CAMPO(u16 *, 0) = proximo;
                CAMPO(u8, 5) = valor;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            }
            case 0xFFF3:
                AVANCA_PARAMETRO();
                CAMPO(u8, 5) = *(u8 *)texto;
                goto avanca;
            case 0xFFE4: {
                u32 valor;
                AVANCA_PARAMETRO();
                valor = *(u8 *)texto;
                CAMPO(u16 *, 0) = proximo;
                paleta = valor & 0xFF;
                CAMPO(u8, 8) = valor;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            }
            case 0xFFF7:
            case 0xFFF8:
                CAMPO(u16 *, 0) = proximo;
                if (CAMPO(u8, 0xD) != 0) {
                    CAMPO(u8, 6) = 0;
                }
                CAMPO(u8, 7) = 0;
                goto avanca;
            case 0xFFF2:
                AVANCA_PARAMETRO();
                y += *texto;
                goto avanca;
            case 0xFFE2: {
                register s32 valor asm("v0");
                proximo++;
                texto++;
                valor = *(volatile u16 *)texto;
                i++;
                do {
                    x = valor;
                } while (0);
                CAMPO(u16, 0x14) = x;
                goto avanca;
            }
            case 0xFFE3: {
                register s32 valor asm("v0");
                proximo++;
                texto++;
                valor = *(volatile u16 *)texto;
                i++;
                do {
                    y = valor;
                } while (0);
                CAMPO(u16, 0x16) = y;
                goto avanca;
            }
            default: {
                register s32 telaX asm("a0");
                register s32 telaY asm("a1");
                register s32 cor asm("a2");
                register s32 ordem asm("v0");
                register s32 modo asm("v0") = CAMPO(u8, 4);
                register s32 fixo asm("t0") = 1;
                if (modo != fixo) {
                    register s32 deslocX asm("v0") = GLOBAL(u16, 0x98A);
                    register s32 deslocY asm("v1") = GLOBAL(u16, 0x98E);
                    telaX = x + deslocX;
                    telaY = y + deslocY;
                    if ((u16)(telaY + 0xD) >= 0x10D) {
                        goto avanca_x;
                    }
                    telaX = (s32)((u32)telaX << 16);
                    telaX >>= 16;
                    telaY = (s32)((u32)telaY << 16);
                } else {
                    telaX = (s32)((u32)x << 16);
                    telaX >>= 16;
                    telaY = (s32)((u32)y << 16);
                }
                do {
                    telaY >>= 16;
                    cor = paleta;
                } while (0);
                ordem = 3;
                func_8001EA24(telaX, telaY, cor, codigo, 0, ordem);
            }
            case 0xFFFF:
avanca_x:
                x += 0xE;
            case 0xFFF4:
avanca:
                i++;
            }
proximo_codigo:
            proximo++;
            texto++;
            if (i < limite) {
                goto ler_codigo;
            }
        }
    }

atualizar:
    if (GLOBAL(u8, 0x99A) != 1) {
        s32 anterior = CAMPO(u8, 7);
        if (GLOBAL(u8, 0x103) >= 2) {
            contador = anterior + GLOBAL(u8, 0x103);
        } else {
            contador = anterior + 1;
        }
        CAMPO(u8, 7) = contador;
    }
    if (GLOBAL(u16, 0x994) == 1) {
        if (GLOBAL(u16, 0x998) == 0) {
            GLOBAL(u16, 0x996)++;
            if (GLOBAL(s16, 0x996) >= 0x81) {
                GLOBAL(u16, 0x996) = 0x80;
            }
        }
        if (GLOBAL(u16, 0x998) == 1) {
            GLOBAL(u16, 0x996)--;
            if (GLOBAL(s16, 0x996) < 0) {
                GLOBAL(u16, 0x996) = 0;
            }
        }
    }

#undef AVANCA_PARAMETRO
#undef GLOBAL
#undef CAMPO
}
