#include "common.h"
#include "yuugi.h"

s32 func_80034C7C(s16 arg0) {
    extern u8 D_800922F0[];
    extern s32 func_80036DB0();
    struct { u8 c; u8 a; s16 s; s32 w4; s32 w8; s32 wC; } c, ab[2], *p;
    u8 *g = D_800922F0;

    if (arg0 != *(s16 *)(g + 0x1190)) {
        *(u16 *)g |= 2;
        p = ab;
        if (*(u16 *)g & 0x80) {
            ab[1].c = 0x45;
            p[1].w8 = -0x80;
            ab[1].a = 0;
            func_80036DB0(&ab[1]);
            p->c = 0x49;
            func_80036DB0(p);
        }
        p->c = 0x47;
        func_80036DB0(p);
        c.c = 0x2C;
        c.s = arg0;
        func_80036DB0(&c);
        c.c = 0x4A;
        c.s = arg0;
        func_80036DB0(&c);
        c.c = 0x11;
        func_80036DB0(&c);
    } else {
        c.c = 0x46;
        c.s = arg0;
        c.wC = 0x801F6800;
        func_80036DB0(&c);
    }
    return 0;
}

void func_80034DA0(s32 a0, s32 a1);

void func_80034D78(s16 arg0) {
    func_80034DA0(arg0, 0x80);
}

void func_80034DA0(s32 a0, s32 a1) {
    extern u8 D_800922F0[];
    extern s32 func_80036DB0();
    struct { u8 c; u8 a; s16 s; s32 w4; s32 w8; s32 wC; } d, ab[2], c, ab2[2], *p, *q;
    s32 s2 = a0;
    register s32 s4 asm("s4") = s2;
    register s32 arg1 asm("a1") = a1;
    s32 val = arg1;
    u8 *g;

    if ((s16)s2 >= 0x24) {
        return;
    }
    if ((s16)s2 < 0) {
        register s32 magnitude asm("v0") = (s16)arg1;
        if (magnitude > 0) {
            val = -magnitude;
        }
        p = ab;
        if (*(u16 *)D_800922F0 & 0x80) {
            ab[1].c = 0x45;
            ab[1].w8 = (s16)val;
            ab[1].a = 0;
            func_80036DB0(&ab[1]);
            p->c = 0x49;
            func_80036DB0(p);
        }
        p->c = 0x47;
        func_80036DB0(p);
        return;
    }

    g = D_800922F0;
    q = &c;
    if ((s16)s2 != *(s16 *)(g + 0x1190)) {
        *(u16 *)g |= 2;
        p = ab2;
        if (*(u16 *)g & 0x80) {
            ab2[1].c = 0x45;
            p[1].w8 = -0x80;
            ab2[1].a = 0;
            func_80036DB0(&ab2[1]);
            p->c = 0x49;
            func_80036DB0(p);
        }
        p->c = 0x47;
        func_80036DB0(p);
        c.c = 0x2C;
        c.s = s2;
        func_80036DB0(q);
        c.c = 0x4A;
        c.s = s2;
        func_80036DB0(q);
        c.c = 0x11;
        func_80036DB0(q);
    } else {
        c.c = 0x46;
        c.s = s2;
        q->wC = 0x801F6800;
        func_80036DB0(q);
    }
    d.c = 0x48;
    d.s = s4;
    func_80036DB0(&d);
    {
        struct { u8 c; u8 a; s16 s; s32 w4; s32 w8; s32 wC; } *cmd = ab;
        ab[0].c = 0x44;
        ab[0].w8 = (s16)val;
        cmd->a = 0xFF;
        func_80036DB0(cmd);
    }
}

INCLUDE_ASM("asm/yuugi/nonmatchings/main_80033C10__80034C7C", func_80034F74);

INCLUDE_ASM("asm/yuugi/nonmatchings/main_80033C10__80034C7C", func_80035304);

void func_80035680(u8 a0, void *a1) {
    extern u8 D_800922F0[];
    extern u8 D_80093710[];
    extern s32 DsPosToInt();
    extern void func_80037404(), func_800373A0();
    s32 pos;
    DsSyncCallback(0);
    if (a0 == 2) {
        u8 *g;
        u16 f;
        pos = DsPosToInt(a1);
        f = *(u16 *)D_800922F0;
        g = D_800922F0;
        *(s32 *)(g + 0x1178) = pos;
        if ((f & 4) && *(s32 *)(g + 0x1180) < pos) {
            if (g[0x1186] != 0) {
                func_80037404(*(u16 *)(g + 0x1174) | 0x8000, 1);
            } else {
                func_800373A0();
            }
        }
    } else {
        u8 *p = D_80093710;
        if (*(s16 *)(p + 0x28) != 0) {
            *(s16 *)(p + 0x28) = *(u16 *)(p + 0x28) - 1;
            DsSyncCallback(func_80035680);
            DsControlF(0x10, 0);
        } else {
            D_800922F0[0x112] = 0;
            D_800922F0[0x113] = 0;
        }
    }
}

void func_8003577C(u8 a0, u8 *a1) {
    extern u8 D_800922F0[];
    if (a0 == 2) {
        if (!(*a1 & 0x40)) {
            D_800922F0[0x112] = 0;
            D_800922F0[0x113] = 0;
            *(u16 *)(D_800922F0 + 0x1174) = *(u16 *)(D_800922F0 + 0x116);
            *(u16 *)D_800922F0 = (*(u16 *)D_800922F0 & 0xFFFE) | 4;
            DsSyncCallback(0);
        } else {
            DsSyncCallback(func_8003577C);
            DsControlF(1, 0);
        }
    } else {
        DsSyncCallback(func_8003577C);
    }
}

void func_80035810(u8 a0, u8 *a1) {
    extern u8 D_800922F0[];
    DsSyncCallback(0);
    if (a0 == 2) {
        if (!(*a1 & 0xE0)) {
            D_800922F0[0x112] = 0;
            D_800922F0[0x113] = 0;
            *(u16 *)D_800922F0 &= 0xFFF8;
        }
    } else {
        DsSyncCallback(func_80035810);
    }
}

void func_8003577C(u8 a0, u8 *a1);
void func_80035810(u8 a0, u8 *a1);
#define AUDIO_G D_800922F0
#define AUDIO_H D_80093710
#define AUDIO_FL (*(u16 *)AUDIO_G)
#define AUDIO_ST M2C_GFIELD(AUDIO_G, u8, 0x112)
#define AUDIO_SB M2C_GFIELD(AUDIO_G, u8, 0x113)
#define AUDIO_G16(o) M2C_GFIELD(AUDIO_G, u16, o)
#define AUDIO_GS16(o) M2C_GFIELD(AUDIO_G, s16, o)
#define AUDIO_G32(o) M2C_GFIELD(AUDIO_G, u32, o)
#define AUDIO_H16(o) M2C_GFIELD(AUDIO_H, u16, o)
#define AUDIO_H32(o) M2C_GFIELD(AUDIO_H, u32, o)
#define AUDIO_CNT AUDIO_H16(0x28)
#define AUDIO_SCNT M2C_GFIELD(AUDIO_H, s16, 0x28)
#define AUDIO_SYNCID M2C_GFIELD(AUDIO_H, s32, 0x2C)
#define AUDIO_RES (AUDIO_H + 0x10)
#define AUDIO_POS (AUDIO_H + 0x20)
#define AUDIO_TAB M2C_GFIELD(AUDIO_G, u8 *, 0x140)
#define AUDIO_VOL(v) ((s32)((v) * AUDIO_G16(6) << 7) >> 16)
#define ST_S D_80092402[0]
#define SB_S D_80092403[0]
#define SYNC_S D_8009373C[0]
#define T74 ((struct { u16 a; union { u8 b; u16 w; } u; u16 c, d; } *)D_80070714)

void func_80035894(void) {
extern u8 D_800922F0[];
extern u8 D_80093710[];
extern u8 D_80092402[], D_80092403[];
extern u16 D_80093738[];
extern s32 D_8009373C[];
extern s16 D_80092434[];
extern u8 D_80070714[];
extern u8 D_80078D51, D_80078D52, D_80078D53;
extern s32 DsIntToPos(s32, u8 *);
extern s32 DsControlF(s32, u8 *);
extern s32 DsControl(s32, u8 *, u8 *);
extern s32 DsSync(s32, u8 *);
extern void DsSyncCallback();
extern void DsReadyCallback();
extern s32 SpuIsTransferCompleted(s32);
extern void SpuSetKey(s32, u32);
extern u32 SpuSetTransferStartAddr(u32);
extern void func_8004749C(u8 *, u32, u32, s32);
extern s32 func_8004784C(u8 *);
extern void func_800371A4(s16);
extern void func_8003C950(s32, s32);
extern void func_8003CA90(s32);
extern s32 func_8003CC00(u32, s32);
extern void func_8003CCAC(s32, s32, s32);
extern void func_8003CD70(s32);
extern void func_8003CE14(s32);
extern void func_8003CEF8(s32, s32, s32);
extern void func_8003CF68(void);
extern s32 func_8003D518(s32);
extern void func_80035304(), func_80034F74();


    s32 r;
    u32 v, w;

    switch (ST_S) {
    case 0:
        AUDIO_SB = 0;
        AUDIO_ST = 0;
        break;
    case 1:
        if (AUDIO_G[0x114]) AUDIO_G[0x114]--;
        else AUDIO_ST = 0;
        break;

    case 32: {
        s32 r;
        u32 v, w;
        switch (AUDIO_SB) {
        case 0:
            DsIntToPos(AUDIO_G32(0x118), AUDIO_POS);
            v = AUDIO_G32(0x11C);
            w = AUDIO_G32(0x120);
            AUDIO_H32(0x78) = v;
            AUDIO_H32(0x74) = (v + 0x7FF) >> 11;
            func_8004749C(AUDIO_POS, (v + 0x7FF) >> 11, w, 0xA0);
            AUDIO_SB = 1;
            break;
        case 1:
            r = func_8004784C(AUDIO_RES);
            if (r != -1) {
                if (r != 0) break;
                AUDIO_SB = 0;
                AUDIO_ST = 0;
                break;
            }
            AUDIO_SB = 0;
            break;
        }
        break;

    }
    case 80: {
        s32 r;
        u32 v, w;
        switch (AUDIO_SB) {
        case 0:
            AUDIO_CNT = 0;
        case 1:
            SpuSetKey(0, 0xF00000);
            AUDIO_SB = 2;
            break;
        case 2:
            if (AUDIO_H[0x70] + AUDIO_H[0x71] + AUDIO_H[0x72] + AUDIO_H[0x73] == 0) {
                AUDIO_SB = 0;
                AUDIO_ST = 0;
                break;
            }
            v = AUDIO_CNT + 1;
            AUDIO_SB = 1;
            AUDIO_CNT = v;
            if ((u16)v >= 0x3D) {
                AUDIO_ST = 0;
                AUDIO_SB = 0;
            }
            break;
        }
        break;

    }
    case 82:
        switch (SB_S) { s32 r; u32 v;
        case 0: {
            u16 *p;
            u32 a, b;
            if (!SpuIsTransferCompleted(0)) break;
            {
                u8 *h = AUDIO_H;
                p = (u16 *)AUDIO_G32(0x120);
                *(u16 *)(h + 0x28) = 0;
            }
            AUDIO_H32(0x30) = (u32)p;
            v = *p;
            AUDIO_H32(0x40) = 0x5010;
            AUDIO_H32(0x44) = 0x5010;
            AUDIO_H16(0x34) = v;
            a = *(u32 *)(AUDIO_TAB + AUDIO_H16(0x34) * 16 + 8);
            AUDIO_H32(0x38) = a & 0xFFFFFF;
            b = *(u32 *)(AUDIO_TAB + AUDIO_H16(0x34) * 16 + 4);
            AUDIO_H16(0x48) = AUDIO_G16(0x116);
            AUDIO_H16(0x4A) = AUDIO_G16(0x116);
            AUDIO_H32(0x3C) = (b & 0xFFFFFF) + AUDIO_G32(0x138);
            SpuSetTransferStartAddr(0x5010);
            {
    u16 i = AUDIO_H16(0x34);
    *(u32 *)(AUDIO_TAB + i * 16 + 0xC) = AUDIO_H32(0x40);
    DsIntToPos(AUDIO_H32(0x3C), AUDIO_POS);
    AUDIO_FL |= 2;
    AUDIO_H[0x4C] = 0xA0;
    AUDIO_SYNCID = DsControlF(0xE, AUDIO_H + 0x4C);
    AUDIO_SB = 1;
}
            break;
        }
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                AUDIO_CNT = 0;
                SB_S = r;
                break;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        case 2:
            if (AUDIO_SCNT < 0) AUDIO_CNT = 0;
            AUDIO_CNT++;
            if (AUDIO_SCNT < 4) break;
            DsReadyCallback(func_80035304);
            DsControl(6, AUDIO_POS, AUDIO_RES);
            SB_S = 3;
            break;
        case 3:
            if (AUDIO_H16(0x48) == AUDIO_H16(0x4A)) {
                AUDIO_CNT++;
                if (AUDIO_SCNT >= 0x12D) SB_S = 5;
            } else {
                AUDIO_CNT = 0;
                AUDIO_H16(0x4A) = AUDIO_H16(0x48);
            }
            break;
        case 4:
            if (!SpuIsTransferCompleted(0)) break;
            AUDIO_SB = 0;
            AUDIO_ST = 0;
            break;
        case 5: {
            s32 addr;
            u32 a, b;
            if (!SpuIsTransferCompleted(0)) break;
            addr = AUDIO_H32(0x44);
            AUDIO_CNT = 0;
            AUDIO_H32(0x40) = addr;
            a = *(u32 *)(AUDIO_TAB + AUDIO_H16(0x34) * 16 + 8);
            AUDIO_H32(0x38) = a & 0xFFFFFF;
            b = *(u32 *)(AUDIO_TAB + AUDIO_H16(0x34) * 16 + 4);
            AUDIO_H16(0x4A) = AUDIO_H16(0x48);
            AUDIO_H32(0x3C) = (b & 0xFFFFFF) + AUDIO_G32(0x138);
            if (addr >= 0) SpuSetTransferStartAddr(addr);
            {
    u16 i = AUDIO_H16(0x34);
    *(u32 *)(AUDIO_TAB + i * 16 + 0xC) = AUDIO_H32(0x40);
    DsIntToPos(AUDIO_H32(0x3C), AUDIO_POS);
    AUDIO_FL |= 2;
    AUDIO_H[0x4C] = 0xA0;
    AUDIO_SYNCID = DsControlF(0xE, AUDIO_H + 0x4C);
    AUDIO_SB = 1;
}
            break;
        }
        }
        break;


    case 17:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            DsSyncCallback(func_80035810);
            DsControlF(1, 0);
            AUDIO_SB = 1;
            AUDIO_CNT = 0;
            break;
        case 1:
            AUDIO_CNT++;
            if (AUDIO_CNT < 0x1F) break;
            DsSyncCallback(0);
            AUDIO_SB = 0;
            if (AUDIO_FL & 0xF) { AUDIO_ST = 0x26; AUDIO_SB = 0; }
            else { AUDIO_ST = 0; AUDIO_SB = 0; }
            break;
        }
        break;

    case 33:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            DsIntToPos(AUDIO_G32(0x11C), AUDIO_POS);
            AUDIO_SYNCID = DsControlF(0x15, AUDIO_POS);
            *(volatile u16 *)(AUDIO_H + 0x28) = 0;
            v = AUDIO_FL;
            AUDIO_SB = 1;
            AUDIO_FL = v | 1;
            break;
        case 1:
            switch (DsSync(AUDIO_SYNCID, AUDIO_RES)) {
            case 2:
                AUDIO_ST = 0;
                AUDIO_FL &= 0xFFFE;
                break;
            case 5:
                AUDIO_CNT++;
                if (AUDIO_SCNT < 0x1E) { AUDIO_SB = 0; break; }
                AUDIO_ST = 0;
                AUDIO_FL &= 0xFFFE;
                break;
            default:
                AUDIO_CNT++;
                if (AUDIO_SCNT < 0x259) break;
                AUDIO_ST = 0;
                AUDIO_FL &= 0xFFFE;
                break;
            }
            break;
        }
        break;

    case 39:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            SYNC_S = DsControlF(0xE, AUDIO_G + 0x114);
            AUDIO_SB = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                AUDIO_ST = 0;
                goto reset_subestado;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        }
        break;

    case 37:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            SYNC_S = DsControlF(0xC, 0);
            AUDIO_SB = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                AUDIO_ST = 0;
                AUDIO_FL &= 0xFFFB;
                goto reset_subestado;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        }
        break;

    case 38:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            AUDIO_G16(0x144) = 0;
            func_800371A4(0);
            *(s32 *)(AUDIO_H + 0x2C) = DsControlF(1, 0);
            AUDIO_SB = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                if (!(AUDIO_H[0x10] & 0xE0)) { AUDIO_ST = 0; AUDIO_SB = 0; AUDIO_FL &= 0xFFF8; break; }
                AUDIO_SYNCID = DsControlF(9, 0);
                AUDIO_SB = r;
                AUDIO_CNT = 0;
                break;
            case 5:
                AUDIO_SB = 0;
                break;
            }
            break;
        case 2:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            if (r == 2) { AUDIO_SB = 0; break; }
            AUDIO_CNT++;
            if (AUDIO_SCNT >= 0x12D) AUDIO_SB = 0;
            break;
        default:
            SB_S = 0;
            break;
        }
        break;

    case 44:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            AUDIO_G16(0x144) = 0;
            func_800371A4(0);
            *(s32 *)(AUDIO_H + 0x2C) = DsControlF(1, 0);
            AUDIO_SB = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                if (!(AUDIO_H[0x10] & 0xE0)) { AUDIO_ST = 0; AUDIO_SB = 0; break; }
                AUDIO_SYNCID = DsControlF(9, 0);
                AUDIO_SB = r;
                AUDIO_CNT = 0;
                break;
            case 5:
                AUDIO_SB = 0;
                break;
            }
            break;
        case 2:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            if (r == 2) { AUDIO_SB = 0; break; }
            AUDIO_CNT++;
            if (AUDIO_SCNT >= 0x12D) AUDIO_SB = 0;
            break;
        default:
            SB_S = 0;
            break;
        }
        break;

    case 36:
        switch (SB_S) { s32 r; u32 v;
        case 0:
            SYNC_S = DsControlF(1, 0);
            SB_S = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                if (!(AUDIO_H[0x10] & 0xE0)) { SB_S = 3; break; }
                AUDIO_G16(0x144) = 0;
                func_800371A4(0);
                AUDIO_SYNCID = DsControlF(9, 0);
                AUDIO_SB = r;
                AUDIO_CNT = 0;
                break;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        case 2:
            if (DsSync(AUDIO_SYNCID, AUDIO_RES) == 2) { SB_S = 0; break; }
            AUDIO_CNT++;
            if (AUDIO_SCNT >= 0x12D) SB_S = 0;
            break;
        case 3:
            SYNC_S = DsControlF(0xF, 0);
            SB_S = 4;
            break;
        case 4:
            switch (DsSync(AUDIO_SYNCID, AUDIO_RES)) {
            case 2:
                if (AUDIO_H[0x11] == 0xCA) { SB_S = 9; break; }
                AUDIO_SB = 5;
                AUDIO_G[0x114] = 0xCA;
                AUDIO_SYNCID = DsControlF(0xE, AUDIO_G + 0x114);
                break;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        case 5:
            switch (DsSync(AUDIO_SYNCID, AUDIO_RES)) {
            case 2:
                SB_S = 6;
                break;
            case 5:
                SB_S = 0;
                break;
            }
            break;
        case 6: case 7: case 8:
            AUDIO_SB++;
            break;
        case 9: {
            u8 *e = (u8 *)(AUDIO_G16(0x116) * 8 + AUDIO_G32(0x1170));
            u32 base = AUDIO_G32(0x1188);
            u32 t1 = *(u32 *)e, a3 = *(u32 *)(e + 4);
            u8 b1 = (t1 & 0x1F000000) >> 24, b2 = (a3 & 0x1F000000) >> 24;
            AUDIO_G32(0x117C) = (t1 & 0xFFFFFF) + base;
            AUDIO_G32(0x1180) = (a3 & 0xFFFFFF) + base + 0x20;
            AUDIO_G[0x1185] = b1;
            AUDIO_G[0x1184] = b2;
            AUDIO_G[0x1186] = a3 >> 31;
            AUDIO_G[0x1187] = t1 >> 29;
            AUDIO_H[0x25] = b2;
            AUDIO_H[0x24] = b1;
            AUDIO_SYNCID = DsControlF(0xD, AUDIO_H + 0x24);
            AUDIO_SB = 10;
            break;
        }
        case 10:
            switch (DsSync(AUDIO_SYNCID, AUDIO_RES)) {
            case 2:
                func_800371A4(0xFF);
                DsIntToPos(AUDIO_G32(0x117C), AUDIO_POS);
                AUDIO_SB = 11;
                AUDIO_SYNCID = DsControlF(0x1B, AUDIO_POS);
                break;
            case 5:
                SB_S = 9;
                break;
            }
            break;
        case 11:
            switch (DsSync(AUDIO_SYNCID, AUDIO_RES)) {
            case 2:
                AUDIO_CNT = 0;
                SB_S = 12;
                DsSyncCallback(func_8003577C);
                DsControlF(1, 0);
                break;
            case 5:
                AUDIO_SYNCID = DsControlF(0x1B, AUDIO_POS);
                break;
            }
            break;
        case 12: {
            u16 t;
            if (AUDIO_SCNT < 0) AUDIO_CNT = 0;
            AUDIO_CNT++;
            if (AUDIO_SCNT < 0x259) break;
            t = AUDIO_G16(0x116);
            v = AUDIO_FL;
            AUDIO_CNT = 0;
            AUDIO_ST = 0;
            AUDIO_SB = 0;
            AUDIO_G16(0x1174) = t;
            AUDIO_FL = (v & 0xFFFE) | 4;
            DsSyncCallback(0);
            break;
        }
        }
        break;

    case 41:
    case 42:
        if (AUDIO_GS16(0x146) == 0) { AUDIO_ST = 0; break; }
        AUDIO_G16(0x144) += AUDIO_G16(0x146);
        if (AUDIO_GS16(0x144) < AUDIO_G[8] && AUDIO_ST == 0x2A) {
            AUDIO_G16(0x146) = 0;
            AUDIO_ST = 0;
            AUDIO_G16(0x144) = AUDIO_G[8];
        }
        if (AUDIO_GS16(0x144) > AUDIO_G[8] && AUDIO_ST == 0x29) {
            AUDIO_G16(0x146) = 0;
            AUDIO_ST = 0;
            AUDIO_G16(0x144) = AUDIO_G[8];
        }
        func_800371A4(AUDIO_GS16(0x144));
        break;

    case 70:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            if (AUDIO_GS16(0x118E) != -1) {
                if (AUDIO_GS16(0x1192) != -1) {
                    if ((s16)func_8003D518(AUDIO_GS16(0x1192)) == 1) func_8003CD70(AUDIO_GS16(0x1192));
                    AUDIO_SB = 1;
                } else {
                    AUDIO_SB = 2;
                }
                break;
            }
            AUDIO_GS16(0x1192) = -1;
            AUDIO_GS16(0x1190) = -1;
            AUDIO_ST = 0;
            AUDIO_SB = 0;
            break;
        case 1:
            if ((s16)func_8003D518(AUDIO_GS16(0x1192)) == 1) break;
            func_8003CE14(AUDIO_GS16(0x1192));
            AUDIO_SB = 2;
            AUDIO_GS16(0x1192) = -1;
            break;
        case 2: {
            s32 h = func_8003CC00(AUDIO_G32(0x120), AUDIO_GS16(0x118E));
            u16 t = AUDIO_G16(0x116);
            AUDIO_G16(0x1192) = h;
            AUDIO_SB = 3;
            AUDIO_G16(0x1190) = t;
            break;
        }
        case 3:
            AUDIO_ST = 0;
            AUDIO_SB = 0;
            break;
        }
        break;

    case 74:
        switch (SB_S) { s32 r; u32 v;
        case 0:
            if (!SpuIsTransferCompleted(0)) break;
            if (AUDIO_GS16(0x118E) == 0) {
                u8 *table = D_80070714;
                u8 *e = table + AUDIO_G16(0x116) * 8;
                if (e[2] == AUDIO_GS16(0x118C)) {
                    u8 *f;
                    u32 len = *(u16 *)(e + 6);
                    u32 q, a, b;
                    u32 base;
                    AUDIO_H32(0x38) = len;
                    f = table + AUDIO_G16(0x116) * 8;
                    q = (*(u16 *)(f + 4) << 4) + 0x7EF;
                    a = *(u16 *)f;
                    b = *(u16 *)(f + 2);
                    base = AUDIO_G32(0x1198);
                    AUDIO_H32(0x3C) = a + ((u32)((b & 0xFF00) + 0xA1F) >> 11) + q / 0x7F0 + base;
                    D_80078D53 = 5;
                    AUDIO_H32(0x40) = 0x801F6800;
                    AUDIO_H32(0x74) = (len + 0x7FF) >> 11;
                    goto go74;
                }
                func_8003CA90(0);
                AUDIO_GS16(0x118C) = -1;
                AUDIO_GS16(0x118E) = -1;
            }
            {
                u32 hi;
                u8 *h = AUDIO_H;
                M2C_GFIELD(AUDIO_G, volatile u16, 0x118C) = T74[M2C_GFIELD(AUDIO_G, volatile u16, 0x116)].u.b;
                hi = T74[M2C_GFIELD(AUDIO_G, volatile u16, 0x116)].u.w & 0xFF00;
                M2C_GFIELD(h, u32, 0x38) = hi + 0x220;
                v = T74[M2C_GFIELD(AUDIO_G, volatile u16, 0x116)].a;
                D_80078D53 = 3;
                M2C_GFIELD(h, u32, 0x40) = 0x801F1800;
                M2C_GFIELD(h, u32, 0x74) = (hi + 0xA1F) >> 11;
                M2C_GFIELD(h, u32, 0x3C) = v + AUDIO_G32(0x1198);
            }
        go74:
            AUDIO_FL = 2;
            AUDIO_H[0x4C] = 0xA0;
            AUDIO_SYNCID = DsControlF(0xE, AUDIO_H + 0x4C);
            AUDIO_SB = 1;
            break;
        case 1:
            r = DsSync(AUDIO_SYNCID, AUDIO_RES);
            switch (r) {
            case 2:
                AUDIO_CNT = 0;
                SB_S = r;
                break;
            case 5:
            reset_subestado:
                SB_S = 0;
                break;
            }
            break;
        case 2:
            AUDIO_CNT++;
            if (AUDIO_SCNT < 4) break;
            AUDIO_CNT = 0;
            DsIntToPos(AUDIO_H32(0x3C), AUDIO_POS);
            DsSyncCallback(0);
            DsReadyCallback(func_80034F74);
            DsControl(6, AUDIO_POS, AUDIO_RES);
            {
                u8 t = D_80078D53;
                D_80078D52 = 1;
                D_80078D51 = 0;
                SB_S = t;
            }
            break;
        case 6: {
            u16 t = AUDIO_FL;
            AUDIO_SB = 0;
            AUDIO_ST = 0;
            AUDIO_FL = t & 0xFFFD;
            break;
        }
        case 7:
            AUDIO_CNT = 0;
            AUDIO_SB = 8;
            break;
        case 8:
            AUDIO_CNT++;
            if (AUDIO_SCNT < 6) break;
            if (AUDIO_GS16(0x118E) == 0) func_8003CA90(0);
            AUDIO_GS16(0x118C) = -1;
            AUDIO_GS16(0x118E) = -1;
            AUDIO_SB = 0;
            AUDIO_CNT = 0;
            D_80078D51 = 0;
            break;
        }
        break;
    case 72:
        switch (AUDIO_SB) { s32 r; u32 v;
        case 0:
            func_8003C950(0x7F, 0x7F);
            if (AUDIO_GS16(0x1192) != -1)
                func_8003CEF8(AUDIO_GS16(0x1192), AUDIO_VOL(AUDIO_GS16(0x1194)), AUDIO_VOL(AUDIO_GS16(0x1194)));
            AUDIO_SB = 1;
            break;
        case 1:
            if (AUDIO_GS16(0x1192) != -1) {
                func_8003CF68();
                func_8003CCAC(AUDIO_GS16(0x1192), 1, 1);
                AUDIO_G16(0x1190) = AUDIO_G16(0x116);
            }
            v = AUDIO_FL;
            AUDIO_ST = 0;
            AUDIO_SB = 0;
            AUDIO_FL = v | 0x80;
            break;
        }
        break;

    case 73:
        if (AUDIO_GS16(0x1192) != -1) func_8003CD70(AUDIO_GS16(0x1192));
        v = AUDIO_FL;
        AUDIO_ST = 0;
        AUDIO_SB = 0;
        AUDIO_FL = v & 0xFF7F;
        break;

    case 71: {
        register u8 *audio asm("s1") = AUDIO_G;
        switch (audio[0x113]) { s32 r; u32 v;
        case 0: {
            s16 sem_sequencia = -1;
            if ((*(s16 *)(audio + 0x1192)) != sem_sequencia) {
                func_8003CD70((*(s16 *)(audio + 0x1192)));
                func_8003CE14((*(s16 *)(audio + 0x1192)));
                (*(s16 *)(audio + 0x1192)) = sem_sequencia;
            }
            v = AUDIO_FL;
            audio[0x113] = 1;
            AUDIO_FL = v & 0xFF7F;
            break;
        }
        case 1: {
            s32 sum = AUDIO_H[0x5C] + AUDIO_H[0x5D] + AUDIO_H[0x5E] + AUDIO_H[0x5F] + AUDIO_H[0x60] + AUDIO_H[0x61] + AUDIO_H[0x62] + AUDIO_H[0x63] + AUDIO_H[0x64] + AUDIO_H[0x65] + AUDIO_H[0x66] + AUDIO_H[0x67] + AUDIO_H[0x68] + AUDIO_H[0x69] + AUDIO_H[0x6A] + AUDIO_H[0x6B] + AUDIO_H[0x6C] + AUDIO_H[0x6D] + AUDIO_H[0x6E] + AUDIO_H[0x6F];
            if (sum) SpuSetKey(0, 0xFFFFF);
            audio[0x113] = 0;
            audio[0x112] = 0;
            break;
        }
        }
        break;
    }

    case 68:
    case 69:
        if (AUDIO_GS16(0x1196) != 0) {
            AUDIO_G16(0x1194) += AUDIO_G16(0x1196);
            if (AUDIO_GS16(0x1194) < AUDIO_G[9] && AUDIO_ST == 0x45) {
                AUDIO_G16(0x1196) = 0;
                AUDIO_ST = 0;
                AUDIO_G16(0x1194) = AUDIO_G[9];
            }
            if (AUDIO_GS16(0x1194) > AUDIO_G[9] && AUDIO_ST == 0x44) {
                AUDIO_G16(0x1196) = 0;
                AUDIO_ST = 0;
                AUDIO_G16(0x1194) = AUDIO_G[9];
            }
            if (AUDIO_GS16(0x1192) != -1)
                func_8003CEF8(AUDIO_GS16(0x1192), AUDIO_VOL(AUDIO_GS16(0x1194)), AUDIO_VOL(AUDIO_GS16(0x1194)));
        } else {
            AUDIO_ST = 0;
        }
        break;

    }
}

extern u8 D_800922F0[];

/* fila de comandos de 16 bytes; o índice é relido a cada campo, como no original */
#define SLOT (D_800922F0 + M2C_GFIELD(D_800922F0, s16, 0x110) * 16)

s32 func_80036DB0(u8 *s)
{
  long new_var;
  u8 *new_var2;
  if (((struct 
  {
    u8 _p[0x110];
    s16 v;
  } *) D_800922F0)->v >= 16)
  {
    return 0;
  }
  new_var2 = D_800922F0;
  if (s)
  {
    (new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16))[0x10] = s[0];
    (new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16))[0x11] = s[1];
    *((u16 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x12)) = *((u16 *) (s + 2));
    new_var = ((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v;
    *((s32 *) ((new_var2 + (new_var * 16)) + 0x14)) = *((s32 *) (s + 4));
    *((s32 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x18)) = *((s32 *) (s + 8));
    *((s32 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x1C)) = *((s32 *) (s + 0xC));
    ((struct 
    {
      u8 _p[0x110];
      u16 v;
    } *) new_var2)->v++;
    return 1;
  }
  else
  {
    (new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16))[0x10] = s[0];
    (new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16))[0x11] = s[1];
    *((u16 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x12)) = *((u16 *) (s + 2));
    *((s32 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x14)) = *((s32 *) (s + 4));
    *((s32 *) ((new_var2 + (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 16)) + 0x18)) = *((s32 *) (s + 8));
    *((s32 *) ((new_var2 + (8 * (((struct 
    {
      u8 _p[0x110];
      s16 v;
    } *) new_var2)->v * 2))) + 0x1C)) = *((s32 *) (s + 0xC));
    ((struct 
    {
      u8 _p[0x110];
      u16 v;
    } *) new_var2)->v++;
    return 1;
  }
}

typedef struct {
    u32 code : 8;
    u32 arg : 8;
    u32 unk02 : 16;
    u32 unk04;
    u32 unk08;
    u32 unk0C;
} S_AudioCmd;

/* fila de comandos de 16 bytes; o índice é relido a cada campo, como no original */
#define SLOT (D_800922F0 + M2C_GFIELD(D_800922F0, s16, 0x110) * 16)

extern u8 D_800922F0[], D_8009376C[];
extern s16 D_80093738[];
extern u8 D_80078D51, D_80078D50;
extern void SpuGetAllKeysStatus(), SpuSetKey(), func_8003CD70(), func_80035894();
extern void DsSyncCallback(), DsControlF(), func_80035680();
extern s32 func_8003D518();
void func_80036E5C(void) {
    u8 *g;
    register u8 *s0 asm("s0");
    u8 *d;
    register s32 i asm("a0");
    register s32 mask asm("a1");
    register s32 c asm("v1");
    u8 a1;

    register u8 *status asm("s0") = D_8009376C;
    SpuGetAllKeysStatus(status);
    mask = 0;
    i = 0;
    status -= 0x5C;
    for (; i < 4; i++) {
        if (status[i + 0x70] == 3) {
            mask |= 1 << (i + 0x14);
        }
    }
    if (mask != 0) {
        SpuSetKey(0, mask);
    }
    if (*(u16 *)D_800922F0 & 0x80) {
        u8 *p = D_800922F0;
        if (*(s16 *)(p + 0x1192) != -1 && (s16)func_8003D518(*(s16 *)(p + 0x1192)) != 1) {
            func_8003CD70(*(s16 *)(p + 0x1192));
            *(u16 *)D_800922F0 &= 0xFF7F;
        }
    }
    g = D_800922F0;
    if (g[0x112] != 0) {
        func_80035894();
        return;
    }
    s0 = g + 0x10;
    if (*(s16 *)(g + 0x110) != 0) {
        register u8 head asm("v0") = g[0x10];
        g[0x112] = head;
        c = ((S_AudioCmd *)s0)->code;
        g[0x113] = 0;
        *(u16 *)(g + 0x116) = *(u16 *)(s0 + 2);
        *(s32 *)(g + 0x118) = *(s32 *)(s0 + 4);
        *(s32 *)(g + 0x11C) = *(s32 *)(s0 + 8);
        *(s32 *)(g + 0x120) = *(s32 *)(s0 + 0xC);
        a1 = s0[1];
        g[0x114] = a1;
        if (c == 0x44) goto comando_alto;
        if (c < 0x45) {
            if (c == 0x29) goto comando_baixo;
            if (c == 0x2A) goto comando_baixo;
            goto comando_fim;
        }
        if (c != 0x45) goto comando_fim;
comando_alto:
        if (*(s16 *)(g + 0x1196) == 0) {
            u16 value = *(u16 *)(s0 + 8);
            g[9] = a1;
            *(u16 *)(g + 0x1196) = value;
        }
        goto comando_fim;
comando_baixo:
        if (*(s16 *)(g + 0x146) == 0) {
            u16 value = *(u16 *)(s0 + 8);
            g[8] = a1;
            *(u16 *)(g + 0x146) = value;
        }
comando_fim:
        D_80093738[0] = 8;
        D_80078D51 = 0;
        D_80078D50 = 0;
        func_80035894();
        s0 += 0x10;
        {
            register u8 *queue asm("v1") = D_800922F0;
            *(u16 *)(queue + 0x110) -= 1;
        }
    }
    d = D_800922F0;
    i = 0;
    if (*(s16 *)(d + 0x110) > 0) {
        register u8 *end asm("a1") = s0 + 0xC;
        register u8 *dest asm("v1") = d;
        register u8 *count asm("a2") = d;
        do {
            dest[0x10] = s0[0];
            dest[0x11] = end[-0xB];
            *(u16 *)(dest + 0x12) = *(u16 *)(end - 0xA);
            *(s32 *)(dest + 0x14) = *(s32 *)(end - 8);
            i++;
            *(s32 *)(dest + 0x18) = *(s32 *)(end - 4);
            s0 += 0x10;
            *(s32 *)(dest + 0x1C) = *(s32 *)end;
            end += 0x10;
            dest += 0x10;
        } while (i < *(s16 *)(count + 0x110));
    }
    if (*(u16 *)D_800922F0 & 4) {
        register u8 *tail asm("v1") = D_800922F0;
        register u32 step asm("a0") = tail[0x124];
        if (step & 2) {
            tail[0x124] = 0;
            DsSyncCallback(func_80035680);
            DsControlF(0x10, 0);
        } else {
            register u32 next asm("v0") = step + 1;
            tail[0x124] = next;
        }
    }
}

void func_80037138(s32 a)
{
  struct 
  {
    u8 _p[0x1188];
    s32 v;
  } *new_var;
  new_var = (struct 
  {
    u8 _p[0x1188];
    s32 v;
  } *) D_800922F0;
  func_800371A4(0);
  *((u8 **) (D_800922F0 + 0x114C)) = D_800922F0 + 0x14C;
  *((u8 **) (D_800922F0 + 0x1150)) = D_800922F0 + 0x34C;
  *((u8 **) (D_800922F0 + 0x1154)) = D_800922F0 + 0x54C;
  ((struct 
  {
    u8 _p[0x146];
    s16 v;
  } *) D_800922F0)->v = 0;
  *((u8 **) (D_800922F0 + 0x1158)) = D_800922F0 + 0x74C;
  ((struct 
  {
    u8 _p[0x1170];
    s32 v;
  } *) D_800922F0)->v = 0x801EF990;
  new_var->v = a;
  *((s16 *) D_800922F0) = 0;
}

void func_800371A4(s16 arg0) {
    typedef struct { u8 _0; u8 _1; u8 f2; u8 _3; u16 f4; u8 _p[0x1187 - 6]; u8 f1187; } G;
    extern s16 D_80092434[];
    extern void DsMix();
    u8 buf[4];
    register s32 f4 asm("a1");
    register s32 p asm("a3");
    register s32 t asm("v0");
    u16 v;
    t = arg0;
    f4 = ((G *)D_800922F0)->f4;
    p = t * f4;
    t = p >> 8;
    v = ((G *)D_800922F0)->f1187;
    v *= t;
    v >>= 3;
    buf[3] = 0;
    buf[0] = v;
    if (((G *)D_800922F0)->f2 == 0) {
        buf[1] = 0;
        buf[2] = v;
    } else {
        buf[1] = v;
        buf[2] = 0;
    }
    DsMix(buf);
    *D_80092434 = arg0;
}

s16 func_80037234(void) {
    extern s16 D_80092434[];
    return (*D_80092434);
}
