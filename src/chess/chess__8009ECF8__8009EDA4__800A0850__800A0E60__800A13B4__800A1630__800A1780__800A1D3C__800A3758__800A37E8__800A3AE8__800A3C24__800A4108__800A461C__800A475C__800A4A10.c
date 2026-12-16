#include "ghidra.h"
#include "matching.h"
#include "common.h"

static inline void montar_A4A10(int param_1, int param_2, int param_3, int param_4, short *param_5, int iVar3)
{
    extern u8 D_80118AC8[];
    register short *src asm("v1");
    int iVar4;
    int sVar5;
    int sVar6;
    int iVar7;

    iVar4 = sVar5 = sVar6 = 0;
    iVar7 = (*(u8 *)(param_1 + param_2 + 0x5de) - 1) * 0x40;
    do {
        if (iVar4 < 2) {
            register short *src asm("v0");
            src = (short *)(D_80118AC8 + ((iVar3 % param_4) * 8 + iVar7));
            param_5[0] = src[0];
            param_5[1] = src[1];
            param_5[2] = src[2];
        } else {
            switch (param_3) {
            case 0:
                sVar6 = 8;
                break;
            case 1:
                sVar5 = -8;
                break;
            case 2:
            case 4:
                sVar6 = -8;
                break;
            case 3:
            case 5:
                sVar5 = 8;
                break;
            }
            src = (short *)(D_80118AC8 + (((iVar3 - 2) % param_4) * 8 + iVar7));
            param_5[0] = src[0] + sVar6;
            param_5[1] = src[1];
            param_5[2] = src[2] + sVar5;
        }
        param_5 += 4;
        iVar4++;
        iVar3++;
    } while (iVar4 < 4);
}
void func_800A4A10(int param_1, int param_2, int param_3, int param_4, short *param_5)
{
    extern u8 D_80118AC8[];
    register short *src asm("v1");
    int iVar4;
    int sVar5;
    int sVar6;
    int iVar7;

    iVar4 = sVar5 = sVar6 = 0;
    iVar7 = (*(u8 *)(param_1 + param_2 + 0x5de) - 1) * 0x40;
    do {
        if (iVar4 < 2) {
            register short *src asm("v0");
            src = (short *)(D_80118AC8 + (((param_3 + iVar4) % param_4) * 8 + iVar7));
            param_5[0] = src[0];
            param_5[1] = src[1];
            param_5[2] = src[2];
        } else {
            switch (param_3) {
            case 0:
                sVar6 = 8;
                break;
            case 1:
                sVar5 = -8;
                break;
            case 2:
            case 4:
                sVar6 = -8;
                break;
            case 3:
            case 5:
                sVar5 = 8;
                break;
            }
            src = (short *)(D_80118AC8 + (((param_3 + iVar4 - 2) % param_4) * 8 + iVar7));
            param_5[0] = src[0] + sVar6;
            param_5[1] = src[1];
            param_5[2] = src[2] + sVar5;
        }
        param_5 += 4;
        iVar4++;
    } while (iVar4 < 4);
}

void func_800A4B34(void *arg0) {
    extern int func_800161C4();
    extern int func_800A5BAC();
    void *temp_v0;
    void *temp_v0_2;

    temp_v0 = arg0 + 0x5D0;
    M2C_FIELD(temp_v0, s8 *, 0x610) = 1;
    M2C_FIELD(temp_v0, s8 *, 0x619) = 1;
    M2C_FIELD(temp_v0, s8 *, 0x61B) = 1;
    M2C_FIELD(temp_v0, s8 *, 0x615) = 1;
    M2C_FIELD(temp_v0, u8 *, 0x616) = 0xFF;
    if (M2C_FIELD((temp_v0 + M2C_FIELD(temp_v0, u8 *, 0x5FA)), u8 *, 0x16) != 7) {
        temp_v0_2 = func_80015B3C(&func_800A5BAC, &func_800161C4, 5);
        func_80015EF8(temp_v0_2);
        M2C_FIELD(temp_v0_2, s32 *, 0x18) = func_80019F30(0x60012, 0x39);
        M2C_FIELD(temp_v0_2, s16 *, 0x46) = -0x98;
        M2C_FIELD(temp_v0_2, s16 *, 0x4A) = -0x6C;
        M2C_FIELD(temp_v0_2, s16 *, 0x4E) = 4;
        M2C_FIELD(temp_v0_2, s32 *, 0x38) = (s32) (M2C_FIELD(temp_v0_2, s32 *, 0x38) | 0x40);
        M2C_FIELD(temp_v0_2, s32 *, 0x7C) = (s32) M2C_FIELD(arg0, u8 *, 0xBCA);
        M2C_FIELD(temp_v0_2, s32 *, 0x80) = (s32) M2C_FIELD((arg0 + M2C_FIELD(arg0, u8 *, 0xBCA)), u8 *, 0x5E6);
        if (M2C_FIELD(arg0, u8 *, 0xBCA) == 0) {
            M2C_FIELD(temp_v0_2, u16 *, 0x46) = (u16) (M2C_FIELD(temp_v0_2, u16 *, 0x46) + 0xD8);
        }
    }
    func_800125D8();
}

void func_800A4C3C(void *arg0) {
    void *temp_s0;

    temp_s0 = arg0 + 0x5D0;
    if (func_800C9414() == 0) {
        M2C_FIELD(arg0, s16 *, 0xC) = 0;
        if (M2C_FIELD((temp_s0 + M2C_FIELD(temp_s0, u8 *, 0x5FA)), u8 *, 0x10) == 0) {
            func_800CFE1C();
            func_800125D8();
        }
        func_800125D8();
    }
}

void func_800A4CB0(u8 *arg0, s32 arg1) {
    extern u8 D_8008ED68[];
    extern u16 D_8008EE54[];
    extern void func_800A5C3C(void);
    extern void func_800161C4(void);
    extern void func_800A8548(u8 *, u8 *, s32);
    extern u8 *func_80015B3C(void *, void *, s32);
    extern void func_80015EF8(u8 *);
    extern s32 func_80019F30(s32, s32);
    extern void func_80012628(void);
    extern s32 func_800B03B8(u8 *, u8 *, s32);
    extern s32 func_800CFB1C(void);
    extern s32 func_800CFC9C(s32);
    extern s32 func_80020304(s32);
    extern void func_80012604(s32);
    extern void func_800125AC(s32);
    extern void func_800125D8(void);

    struct S0 {
        u8 pad[0x5ED];
        struct {
            u8 val;
            u8 pad[5];
        } unk[2];
    };

    u8 *ed = D_8008ED68;
    u8 *base = arg0 + 0x5D0;
    s32 idx = base[0x5FA];
    u8 *obj;
    s32 s4;
    s32 v;
    u16 prev;
    u16 cnt;

    switch (*(u16 *)(ed + 0xE8)) {
    case 0:
        ed[0x102] = 2;
        func_800A8548(arg0, base, idx);
        obj = func_80015B3C(func_800A5C3C, func_800161C4, 5);
        func_80015EF8(obj);
        *(s32 *)(obj + 0x18) = func_80019F30(0x60013, 8);
        *(s16 *)(obj + 0x4A) = -0x10;
        *(s16 *)(obj + 0x4E) = 3;
        *(s16 *)(obj + 0x46) = 0;
        obj[0x5B] = 1;
        *(s16 *)(obj + 0x5C) = 0;
        *(s16 *)(obj + 0x5E) = 0;
        *(s16 *)(obj + 0x60) = 0;
        *(s16 *)(obj + 0x62) = 0xF0;
        base[0x7A7] = 0;
        base[0x7A8] = 0;
        func_80012628();
        break;
    case 1:
        s4 = func_800B03B8(arg0, base, idx);
        if (arg1 == 0) {
            v = func_800CFB1C() & 0xFF;
        } else {
            v = func_800CFC9C(((idx << 7) | ((base + idx)[0x5FB] + 1)) & 0xFF) & 0xFF;
        }
        if (v == 0) {
            func_80012628();
            break;
        }
        prev = *(u16 *)(arg0 + 0xC);
        if (ed[0x103] >= 2) {
            cnt = prev + ed[0x103];
        } else {
            cnt = prev + 1;
        }
        *(u16 *)(arg0 + 0xC) = cnt;
        if (s4 != 0 && cnt >= 0x4B1) {
            if (func_80020304(3) == 0) {
                ed[0x102] = 0;
                *(s32 *)(ed + 0x99C) = *D_8008EE54;
                func_80012604(6);
            } else {
                *(u16 *)(arg0 + 0xC) = 0;
            }
        }
        break;
    case 2:
        if (func_800B03B8(arg0, base, idx) != 0) {
            base[0x7A8] = 1;
            func_80012628();
        }
        break;
    case 3:
        if (base[0x7A7] != 0) {
            ed[0x102] = 0;
            if (arg1 == 0 && ((struct S0 *)base)->unk[idx].val == 0) {
                base[0x624] = 1;
                func_800125AC(0xD);
            } else {
                func_800125D8();
            }
        }
        break;
    }
}

static inline void cria_marcadores_A4F2C(u8 *arg0, s32 arg1, void *arg3) {
    extern void func_800A431C(void);
    extern s32 func_800A44E8(void *, s32, s32);
    extern void *func_800A4678(void *);
    extern void func_800A4900(void *, void *, s32, s32);

    s32 first = 0;
    s32 i = 0;
    s32 s8 = arg1;
    register s32 dobro asm("v0");
    u8 *s4;
    u8 *s3;
    u8 *s7;

    dobro = arg1;
    dobro += arg1;
    s4 = arg0 + dobro;
    s3 = arg0;

    do {
        s32 j = 0;
        s7 = s3 + 0xC00;
        do {
            if (s7[j] != 0) {
                u8 *temp_v0 = (u8 *)func_800A4678(arg3);
                register void *fn asm("v0");
                *(s32 *)(temp_v0 + 0x5C) = s8;
                *(s32 *)(temp_v0 + 0x60) = i;
                *(s32 *)(temp_v0 + 0x64) = j;
                *(s32 *)(temp_v0 + 0x68) = s4[0xBD1];
                *(s32 *)(temp_v0 + 0x6C) = s4[0xBD2];
                *(s32 *)(temp_v0 + 0x50) = ((*(s32 *)(temp_v0 + 0x50) & ~1) | 0x40) & ~0x30;
                func_800A4900(arg0, temp_v0 + 0x18, i, j);
                fn = (void *)func_800A431C;
                if (fn == arg3) {
                    *(s32 *)(temp_v0 + 0x70) = func_800A44E8(arg0, i, j) & 0xFF;
                }
                *(u8 *)(temp_v0 + 0x58) = first;
                first = 1;
            }
            j++;
        } while (j < 13);
        i++;
        s3 += 13;
    } while (i < 13);
}

void func_800A4F2C(u8 *p) {
    extern u8 D_8008ED68[];
    extern u8 D_80018600[];
    extern void func_80012604(s32);
    extern u8 *func_80015B3C(void *, void *, s32);
    extern void func_8001602C(u8 *);
    extern void func_80034AB0(s32);
    extern void func_800A3E20(void);
    extern void func_800A5B00(u8 *);
    extern void func_800A8548(u8 *, u8 *, s32);
    extern void func_800A87C8(u8 *, s32, s32, s32);
    extern void func_800AE35C(u8 *, u8 *, s32);
    extern void func_800C8EF0(u8 *, s32, u8 *);
    extern void func_800CA730(u8 *, s32, u32 *, s32 *);
    extern s32 func_800CAE6C(void *);
    extern s32 func_800D4EEC(u8 *);
    struct {
        u32 equipeAlvo;
        s32 indiceAlvo;
    } locais;
    u8 *base = p + 0x5d0;
    u8 *ed = D_8008ED68;
    s32 equipe = base[0x5fa];
    u8 *entrada = ed + equipe * 0x10;
    s32 modo;
    u8 *objeto;

    if (*(u32 *)(entrada + 0x88) != 0) {
        *(u16 *)(p + 0xc) = 0;
    }
    if (func_800CAE6C(base) != 0) {
        return;
    }
    modo = base[0x61a];
    if (modo != 0) {
        if (modo != 5) {
            return;
        }
        func_800C8EF0(p, equipe, base + (equipe * 2 + 0x601));
        if (base[0x7a7] != 0 || (*(u32 *)(entrada + 0x88) & 0x20) == 0) {
            return;
        }
        func_800CA730(p, equipe, &locais.equipeAlvo, &locais.indiceAlvo);
        if (locais.equipeAlvo == equipe || locais.indiceAlvo == -1) {
            return;
        }
        func_80034AB0(0x48);
        if (func_800D4EEC(p + 0xc00) != 0) {
            cria_marcadores_A4F2C(p, equipe, (void *)func_800A3E20);
            goto marca_estado;
        }
    } else {
        s32 par;
        u16 tempo;
        register s32 novoTempo asm("v0");
        register u8 *edAtual asm("v1");
        u8 *entradaAtual;

        if ((base + equipe)[0x10] != 0) {
            func_800AE35C(p, base, equipe);
        }
        if (base[0x624] != 0) {
            return;
        }
        tempo = *(u16 *)(p + 0xc);
        if (ed[0x103] >= 2) {
            novoTempo = tempo + *(volatile u8 *)(ed + 0x103);
        } else {
            novoTempo = tempo + 1;
        }
        *(volatile u16 *)(p + 0xc) = novoTempo;
        if ((u16)novoTempo > 8000) {
            s32 alvo = (p + equipe)[0x5e4];
            u8 *outro;
            if (alvo != 0xff) {
                goto encerra_tempo;
            }
            do {
                outro = p + 0x5e5;
            } while (0);
            if (*(outro - equipe) != alvo) {
            encerra_tempo:
                func_80012604(6);
            }
            *(u16 *)(p + 0xc) = 0;
        }
        par = equipe * 2;
        func_800C8EF0(p, equipe, base + (par + 0x601));
        func_800A8548(p, base, equipe);
        do {
            edAtual = D_8008ED68;
        } while (0);
        entradaAtual = equipe * 0x10 + edAtual;
        if ((*(u32 *)(entradaAtual + 0x88) & 0x20) == 0) {
            return;
        }
        func_800CA730(p, equipe, &locais.equipeAlvo, &locais.indiceAlvo);
        {
            register s32 indice asm("a2") = locais.indiceAlvo;
            if (indice == -1) {
                return;
            }
            if (locais.equipeAlvo != equipe) {
                goto outra_equipe;
            }
            {
            u8 *coord;
            u8 *unidade;
            s32 offset;

            func_800A87C8(p, equipe, indice, 0);
            (base + equipe)[0x5fb] = *(u8 *)&locais.indiceAlvo;
            base[0x61b] = 0;
            if ((base + equipe)[0x10] == 0) {
                s32 deslocamento = (par + equipe) * 2;
                u8 *destino = base + deslocamento;
                destino[0x5ec] = *(u8 *)&locais.indiceAlvo;
            }
            coord = base + par;
            base[0x6e0] = coord[0x601];
            base[0x6e1] = coord[0x602];
            offset = locais.indiceAlvo * 0x7c;
            offset += locais.equipeAlvo * 0x2e8;
            unidade = base + offset;
            if (unidade[0x40] == 0) {
                func_80012604(7);
            } else {
                func_80012604(5);
            }
            return;
            }
        }
    outra_equipe:
        if (p[0xd77] != 0) {
            return;
        }
        if (func_800D4EEC(base + 0x630) != 0) {
            cria_marcadores_A4F2C(p, equipe, (void *)func_800A3E20);
            goto marca_estado;
        }
    }

    objeto = func_80015B3C(func_800A5B00, D_80018600, 3);
    func_8001602C(objeto);
    {
        register s32 lado asm("v0");
        u8 *coord;

        do {
            lado = equipe;
        } while (0);
        lado = (u8)lado;
        *(u32 *)(objeto + 0x5c) = lado;
        coord = p + lado * 2;
        *(u32 *)(objeto + 0x68) = coord[0xbd1];
        *(u32 *)(objeto + 0x6c) = coord[0xbd2];
    }

marca_estado:
    base[0x7a7] = 1;
    base[0x610] = 2;
}

void func_800A549C(u8 *arg0) {
    extern u16 D_8008EE50[];
    extern void func_800220B8(u8 *);
    extern void func_8009FD2C(u8 *, u8 *);
    extern void func_80012628(void);
    extern s32 func_800212AC(u8 *, s32, s32, s32);
    extern void func_800125AC(s32);
    u8 *base = arg0 + 0x5D0;
    u8 index = base[0x5FA];
    u8 *selection = base + index;
    u8 *object = base + (index * 0x2E8 + 0x18) + selection[0x5FB] * 0x7C;
    s32 state = *D_8008EE50;

    switch (state) {
    case 0:
        func_800220B8(arg0);
        func_8009FD2C(arg0, object);
        func_80012628();
        /* fallthrough */
    case 1:
        if (func_800212AC(arg0, 1, 0, 0) != 0) {
            func_80012628();
            return;
        }
        break;
    case 2:
        base[0x610] = state;
        func_800125AC(3);
        break;
    }
}
