#include "common.h"
#include "yuugi.h"

extern u8 D_800922FA[];
extern u8 D_800922F0[];
extern void func_80036DB0();

struct VoiceE {
    u8 _p0[0xC];
    u16 l;
    u16 r;
    u8 _p1[0x2E];
    s16 cur;
    u8 _p2[6];
    s16 last;
    u8 _p3[0x4E - 0x48];
};

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3[0x11];
    u16 f14;
    u8 pad16[6];
    s16 f1c;
    s16 f1e;
    s16 f20;
    u8 pad22[4];
    s16 f26;
    s16 f28;
    s16 f2a;
    u16 f2c;
    u16 f2e;
} OscObj;

extern u16 D_8007082C[][128];
extern u8 D_80093790[];
extern s32 D_8007142C[];
extern u16 D_80078D54, D_80078D56;
extern void SpuSetVoiceAttr();
extern u8 D_80078CC8[];
extern u16 D_80078C7C;
extern u16 D_80078D54;
extern u16 D_80078D56;
extern s32 D_80078C78;
extern struct VoiceE D_80093D68[];
extern u8 D_80093D10[];
extern s32 D_8007142C[], D_80078C78;
extern void func_8003860C(s32);
extern void func_80038A60(s32);
extern s32 SpuSetKey(s32, s32);
extern s32 SpuGetKeyStatus(s32);

extern u8 D_800937D0[], D_800944B8[], D_800947E8[];

extern s16 func_80038ABC(s32, s32, s32);

extern void func_80037A7C(void *, void *);

extern u16 func_800375C0(s32, s32, s32, s32);

extern s32 SpuSetKeyOnWithAttr();

extern void SpuSetReverbVoice();

extern s32 SpuGetReverbVoice();

#define B8(q, o) (*(u8 *)((q) + (o)))

#define U16(q, o) (*(u16 *)((q) + (o)))

#define S16(q, o) (*(s16 *)((q) + (o)))

#define W(q, o) (*(s32 *)((q) + (o)))

#define VOICE(v) ((u8 *)&D_80093D68[v])

#define MASK(v) D_8007142C[v]

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; } ProgE;

typedef struct { u8 pad[0x288]; s16 prog; u8 pad2[0x2AC - 0x28A]; } SeqE;

#define PROGT ((ProgE *)D_800947E8)

#define ATTR_W(o) M2C_GFIELD(D_80093790, s32, o)

#define ATTR_S16(o) M2C_GFIELD(D_80093790, s16, o)

#define ATTR_U16(o) M2C_GFIELD(D_80093790, u16, o)

#define VOICE_OFF_NEW(v) \
    do { \
        ATTR_W(4) = 0x60100; \
        ATTR_W(0) = MASK(v); \
        ATTR_S16(0x3A) = 0; \
        ATTR_S16(0x3C) = 0; \
        ATTR_W(0x24) = 5; \
        SpuSetVoiceAttr(D_80093790); \
        do { \
            SpuSetKey(0, MASK(v)); \
            r = SpuGetKeyStatus(MASK(v)); \
        } while (r != 2 && r != 0); \
    } while (0)

static inline s32 func_80038CA8_pan2(u8 *p, u32 a) {
    s32 r;
    if (a < 0x40U) {
        register u32 diff asm("v0");
        if (p[0x1D] == 0) {
            goto zero;
        }
        diff = 0x40 - a;
        r = -((((volatile u8 *)p)[0x1D] << 1) * diff);
    } else if (a == 0x40) {
        goto zero;
    } else {
        u32 d = a - 0x3F;
        if (p[0x1C] == 0) {
        zero:
            r = 0;
        } else {
            r = (((volatile u8 *)p)[0x1C] << 1) * d;
        }
    }
    return r;
}

void func_80038CA8(u8 ch, s32 raw, u8 vel) {
    u16 j;
    s32 base;
    u16 tone;
    u8 *bank, *bank0, *hdr;
    s32 prog, keyed, channel;
    register u8 *t asm("s1");
    s32 i, r, sum;
    register s32 n asm("a0");
    u32 s7;
    u8 *a;
    u32 note;
    u8 *v;
    s16 s3;
    s32 new_var;

    new_var = raw;
    {
        register s32 channelOffset asm("v0") = ch * 84;
        t = channelOffset + D_800937D0;
    }
    prog = ((SeqE *)D_800944B8)[ch >> 4].prog;
    bank0 = (u8 *)PROGT[prog].f4;
    tone = t[0];
    base = 0;
    bank = bank0;
    for (i = 0; i < tone; i++) {
        if (bank[0x20 + i * 16] != 0) {
            base++;
        }
    }
    hdr = bank + (tone * 16 + 0x20);
    s7 = (u8)new_var;
    for (j = 0; j < hdr[0]; j++) {
        channel = ch;
        note = (u32)new_var & 0xFF;
        a = bank + ((base * 16 + j) * 32 + 0x820);
        keyed = 0;
        if (note < a[6] || a[7] < note) {
            continue;
        }
        s3 = -1;
        if (t[0x12] != 0) {
            s32 totalVozes;
            s3 = 0;
            totalVozes = D_80078C78;
        procurar_voz:
            if (channel != D_80093D68[s3]._p0[3]) {
                s3++;
                if (s3 < totalVozes) {
                    goto procurar_voz;
                }
                s3 = -1;
            }
            if (s3 != -1) {
                if (M2C_GFIELD(&D_80093D68[s3], u16, 0x16) == 0) {
                    VOICE_OFF_NEW(s3);
                } else {
                    keyed = 1;
                }
            } else {
                s3 = func_80038ABC(channel, (u8)new_var, 1);
            }
            if (S16(t, 0x26) != 0) {
                register s32 prev asm("v0");
                prev = t[0x13] & 0x7F;
                s7 = (u8)prev;
                U16(t, 0x28) = 0;
                if (t[0x13] < note) {
                    S16(t, 0x2C) = ((u8)new_var - t[0x13]) << 7;
                    S16(t, 0x2E) = 1;
                    S16(t, 0x2A) = (U16(t, 0x2C) << 2) / S16(t, 0x26);
                } else if (t[0x13] == note) {
                    S16(t, 0x2A) = 0;
                    s7 = (u8)new_var;
                } else {
                    S16(t, 0x2C) = (t[0x13] - (u8)new_var) << 7;
                    S16(t, 0x2E) = 0;
                    S16(t, 0x2A) = (U16(t, 0x2C) << 2) / S16(t, 0x26);
                }
            } else {
                U16(t, 0x28) = 0;
            }
        } else {
            if (S16(t, 0x26) != 0) {
                register s32 prev asm("v0");
                prev = t[0x13] & 0x7F;
                s7 = (u8)prev;
                U16(t, 0x28) = 0;
                if (t[0x13] < note) {
                    S16(t, 0x2C) = ((u8)new_var - t[0x13]) << 7;
                    S16(t, 0x2E) = 1;
                    S16(t, 0x2A) = (U16(t, 0x2C) << 2) / S16(t, 0x26);
                } else if (t[0x13] == note) {
                    S16(t, 0x2A) = 0;
                    s7 = (u8)new_var;
                } else {
                    S16(t, 0x2C) = (t[0x13] - (u8)new_var) << 7;
                    S16(t, 0x2E) = 0;
                    S16(t, 0x2A) = (U16(t, 0x2C) << 2) / S16(t, 0x26);
                }
            } else {
                U16(t, 0x28) = 0;
            }
        }
        if (s3 == -1) {
            s3 = func_80038ABC(ch, (u8)new_var, 0);
            if (s3 == -1) {
                continue;
            }
        }
        v = VOICE(s3);
        if (t[0x12] == 0) {
            VOICE_OFF_NEW(s3);
        }
        i = 0;
        sum = 0;
        n = S16(a, 0x16);
        {
            u16 *tbl = (u16 *)(PROGT[prog].f4 + (U16(bank0, 0x12) << 9) + 0x820);
            for (; i < n; i++) {
                sum += *tbl++;
            }
        }
        ATTR_W(4) = 0x6019F;
        ATTR_S16(0xC) = 0;
        ATTR_S16(0xE) = 0;
        ATTR_W(0) = MASK(s3);
        sum <<= 3;
        ATTR_W(0x1C) = PROGT[prog].f10 + sum;
        U16(v, 0x40) = ATTR_U16(0x3A) = U16(a, 0x10);
        U16(v, 0x42) = ATTR_U16(0x3C) = U16(a, 0x12);
        if (U16(a, 0x10) & 0x80) {
            ATTR_W(0x24) = 5;
        } else {
            ATTR_W(0x24) = 1;
        }
        U16(v, 0x44) = ATTR_U16(0x24);
        t[0x13] = new_var;
        t[4] = vel;
        v[0x1E] = a[4];
        v[0x1F] = a[5];
        v[0x1D] = a[0xC];
        {
            u8 panR = a[0xD];
            v[0] = s3;
            v[2] = tone;
            U16(v, 4) = j;
            U16(v, 6) = s7 & 0x7F;
            U16(v, 8) = s7 & 0x7F;
            v[3] = ch;
            U16(v, 0x16) = 1;
            v[0x1C] = panR;
        }
        U16(t, 0x1E) = 0;
        v[0x10] = hdr[1];
        v[0x12] = hdr[4];
        v[0x11] = a[2];
        {
            u8 f3 = a[3];
            v[0x1A] = vel;
            v[0x13] = f3;
        }
        if (U16(t, 0x3C) != 0) {
            v[0x23] = 0;
            v[0x22] = 0;
            v[0x28] = 0;
            v[0x29] = t[0x37];
            v[0x2B] = t[0x39];
            U16(v, 0x2C) = U16(t, 0x3E);
            U16(v, 0x26) = U16(t, 0x3C);
            v[0x2A] = t[0x38];
            v[0x20] = t[0x32];
            U16(v, 0x24) = 0;
            U16(v, 0x2E) = 0;
        }
        if (U16(t, 0x48) != 0) {
            v[0x33] = 0;
            v[0x32] = 0;
            v[0x38] = 0;
            v[0x39] = t[0x4F];
            v[0x3B] = t[0x51];
            U16(v, 0x3C) = U16(t, 0x4A);
            U16(v, 0x36) = U16(t, 0x48);
            v[0x3A] = t[0x50];
            v[0x30] = t[0x42];
            U16(v, 0x34) = 0;
            U16(v, 0x3E) = 0;
        }
        func_80037A7C(VOICE(s3), D_800937D0 + channel * 84);
        ATTR_S16(8) = (U16(v, 0xC) * D_80078D54) >> 7;
        ATTR_S16(0xA) = (U16(v, 0xE) * D_80078D56) >> 7;
        v[0x1B] = t[6];
        U16(v, 6) = new_var & 0x7F;
        U16(v, 0x4A) = t[7];
        U16(v, 0x48) = 0xFFFF;
        if (t[0x10] < 0x40) {
            s32 base2 = U16(v, 0x2E) + (U16(t, 0x1E) + U16(t, 0x28));
            s32 d = func_80038CA8_pan2(v, t[7]);
            s32 p = base2 + ((U16(v, 8) << 7) + d);
            ATTR_S16(0x14) = func_800375C0((s16)p >> 7, p & 0x7F, a[4], a[5]);
        } else {
            t[7] = 0x40;
            ATTR_S16(0x14) = func_800375C0(s7, 0, a[4], a[5]);
        }
        if (!keyed) {
            do {
                SpuSetKeyOnWithAttr(D_80093790);
            } while (SpuGetKeyStatus(MASK(s3) == 1) == 0);
        }
        if (t[0x22] == 0) {
            if (a[1] & 4) {
                do {
                    SpuSetReverbVoice(1, MASK(s3));
                } while (!(SpuGetReverbVoice() & MASK(s3)));
            } else {
                do {
                    SpuSetReverbVoice(0, MASK(s3));
                } while (SpuGetReverbVoice() & MASK(s3));
            }
        } else if (t[0x22] != 1) {
            do {
                SpuSetReverbVoice(1, MASK(s3));
            } while (!(SpuGetReverbVoice() & MASK(s3)));
        } else {
            do {
                SpuSetReverbVoice(0, MASK(s3));
            } while (SpuGetReverbVoice() & MASK(s3));
        }
    }
}

void func_80039724(u8 ch, u16 note) {
    struct Voice9724 {
        u8 pad0[3];
        u8 ch;
        u8 pad4[2];
        u16 note;
        u8 pad8[0xE];
        s16 unk16;
        u8 pad18[2];
        u8 unk1A;
        u8 unk1B;
        u8 pad1C[0x24];
        u16 unk40;
        u16 unk42;
        u16 unk44;
        u8 pad46[8];
    };
    s32 i;
    s32 mask = 0;
    s32 status;

    for (i = 0; i < D_80078C78; i++) {
        if (ch == ((struct Voice9724 *)D_80093D68)[i].ch && (note & 0xFF) == ((struct Voice9724 *)D_80093D68)[i].note) {
            if (((struct Voice9724 *)D_80093D68)[i].unk1B == 0) {
                M2C_GFIELD(D_80093790, s32, 4) = 0x60100;
                M2C_GFIELD(D_80093790, s32, 0) = D_8007142C[i];
                M2C_GFIELD(D_80093790, u16, 0x3A) = ((struct Voice9724 *)D_80093D68)[i].unk40;
                M2C_GFIELD(D_80093790, u16, 0x3C) = ((struct Voice9724 *)D_80093D68)[i].unk42;
                M2C_GFIELD(D_80093790, s32, 0x24) = ((struct Voice9724 *)D_80093D68)[i].unk44;
                SpuSetVoiceAttr(D_80093790);
                mask |= D_8007142C[i];
                do {
                    SpuSetKey(0, D_8007142C[i]);
                    status = SpuGetKeyStatus(D_8007142C[i]);
                    if (status == 2) {
                        break;
                    }
                } while (status != 0);
                ((struct Voice9724 *)D_80093D68)[i].unk16 = 0;
            } else {
                ((struct Voice9724 *)D_80093D68)[i].unk1A |= 0x80;
            }
        }
    }

    if (mask != 0) {
        do {
            SpuSetKey(0, mask);
            status = SpuGetKeyStatus(mask);
            if (status == 2) {
                break;
            }
        } while (status != 0);
    }
}

void func_800398B4(void) {

}

s32 func_800398BC(u8 *p, u16 sub, u8 prog) {
    extern u8 D_800944B8[], D_800947E8[];
    register u8 *bank asm("t0") = D_800947E8;
    register u8 *seq asm("a3") = D_800944B8;
    register s32 k asm("v0");
    s32 data, offset;
    k = *(s16 *)(seq + (prog >> 4) * 0x2AC + 0x288);
    data = *(s32 *)(bank + k * 0x1C + 4);
    offset = (p[0] * 16 + sub) * 32 + 0x820;
    return data + offset;
}

extern u8 D_800947E8[], D_800944B8[];
extern s32 D_80078CCC;
extern s32 SpuGetReverb();
extern void SpuSetReverb(), SpuSetReverbModeParam();
#define H10 (*(u16 *)(e + 0x10))
#define H12 (*(u16 *)(e + 0x12))
static inline u8 *entry_8003992C(u8 *p, u16 sub, u8 prog) {
    u8 *bank = D_800947E8;
    u8 *seq = D_800944B8;
    s32 k;
    s32 data, offset;
    k = *(s16 *)(seq + (prog >> 4) * 0x2AC + 0x288);
    data = *(s32 *)(bank + k * 0x1C + 4);
    offset = (p[0] * 16 + sub) * 32 + 0x820;
    return (u8 *)(data + offset);
}
void func_8003992C(u8 *p, u8 prog) {
    s32 attr[6];
    u8 *e;
    s32 i;

    if (p[0x24] == 0x10 && p[0x23] < 0xE) {
        for (i = 0; i < 0x10; i++) {
            e = entry_8003992C(p, i, prog);
            switch (p[0x23]) {
            case 0:
                break;
            case 1:
                e[1] = p[0x25];
                break;
            case 2:
                e[6] = p[0x25];
                break;
            case 3:
                e[7] = p[0x25];
                break;
            case 4:
                H10 = e[0x10] | ((0x7F - p[0x25]) << 8);
                break;
            case 5:
                H10 = e[0x10] | ((0x7F - p[0x25]) << 8) | 0x8000;
                break;
            case 6:
                H10 = (H10 & 0xFF0F) | ((p[0x25] << 1) & 0xF0);
                break;
            case 7:
                H10 = (p[0x25] >> 3) | (H10 & 0xFFF0);
                break;
            case 8:
                H12 = (H12 & 0x603F) | ((0x7F - p[0x25]) << 6);
                break;
            case 9:
                H12 = (H12 & 0x603F) | ((0x7F - p[0x25]) << 6) | 0x8000;
                break;
            case 10:
                H12 = (H12 & 0xFFC0) | ((0x7F - p[0x25]) >> 3);
                break;
            case 11:
                H12 = (H12 & 0xFFC0) | ((0x7F - p[0x25]) >> 3) | 0x20;
                break;
            case 12:
                if (p[0x25] < 0x41) {
                    H12 |= 0x4000;
                } else {
                    H12 &= 0xBFFF;
                }
                break;
            case 13:
                H10 = 0x80FF;
                H12 = 0x1FC0;
                break;
            }
        }
    } else {
        e = entry_8003992C(p, p[0x24] & 0xF, prog);
        switch (p[0x23]) {
        case 0:
            break;
        case 1:
            e[1] = p[0x25];
            break;
        case 2:
            e[6] = p[0x25];
            break;
        case 3:
            e[7] = p[0x25];
            break;
        case 4:
            H10 = e[0x10] | ((0x7F - p[0x25]) << 8);
            break;
        case 5:
            H10 = e[0x10] | ((0x7F - p[0x25]) << 8) | 0x8000;
            break;
        case 6:
            H10 = (H10 & 0xFF0F) | ((p[0x25] << 1) & 0xF0);
            break;
        case 7:
            H10 = (p[0x25] >> 3) | (H10 & 0xFFF0);
            break;
        case 8:
            H12 = (H12 & 0x603F) | ((0x7F - p[0x25]) << 6);
            break;
        case 9:
            H12 = (H12 & 0x603F) | ((0x7F - p[0x25]) << 6) | 0x8000;
            break;
        case 10:
            H12 = (H12 & 0xFFC0) | ((0x7F - p[0x25]) >> 3);
            break;
        case 11:
            H12 = (H12 & 0xFFC0) | ((0x7F - p[0x25]) >> 3) | 0x20;
            break;
        case 12:
            if (p[0x25] < 0x41) {
                H12 |= 0x4000;
            } else {
                H12 &= 0xBFFF;
            }
            break;
        case 13:
            H10 = 0x80FF;
            H12 = 0x1FC0;
            break;
        case 15:
            if (SpuGetReverb() == 1) {
                SpuSetReverb(0);
            }
            if (p[0x25] != 0) {
                attr[0] = 1;
                attr[1] = p[0x25];
                D_80078CCC = p[0x25];
                SpuSetReverbModeParam(attr);
                SpuSetReverb(1);
            }
            break;
        case 16:
            attr[0] = 6;
            ((s16 *)attr)[4] = p[0x25] << 8;
            ((s16 *)attr)[5] = p[0x25] << 8;
            SpuSetReverbModeParam(attr);
            SpuSetReverb(1);
            break;
        case 17:
            attr[0] = 0x10;
            attr[4] = p[0x25];
            SpuSetReverbModeParam(attr);
            break;
        case 18:
        case 19:
            attr[0] = 8;
            attr[3] = p[0x25];
            SpuSetReverbModeParam(attr);
            break;
        case 23:
            p[0x13] = p[0x25];
            break;
        }
    }
}
