#include "common.h"
#include "ghidra.h"

#include "matching.h"


void func_8009CC8C(void *arg0) {
    extern u8 D_80085428[];
    extern u16 D_8008EE4C[];
    extern void func_800185F8(void *);
    register u8 *dados asm("v0") = D_80085428;
    register u8 *base asm("a2");
    u32 ativo;
    s32 estado;
    u32 flags;

    base = dados + 0x5D0;
    ativo = base[0x624];
    if (ativo == 0) {
        func_800185F8(arg0);
        return;
    }

    estado = M2C_FIELD(arg0, u16 *, 0x7A);
    switch (estado) {
    case 0:
        if (ativo < 0xFE) {
            register u32 mascara asm("v1") = ~1U;
            flags = M2C_FIELD(arg0, u32 *, 0x38) & mascara;
        } else {
            flags = M2C_FIELD(arg0, u32 *, 0x38) | 1;
        }
        M2C_FIELD(arg0, u32 *, 0x38) = flags;
        estado = *D_8008EE4C;
        if (estado != 1) {
            return;
        }
        if ((s32)(M2C_FIELD(arg0, u32 *, 0x34) & 0x7F) != (s8)base[0x626]) {
            goto limpar;
        }
        M2C_FIELD(arg0, u16 *, 0x66) = estado;
        return;
    case 1:
        if (*D_8008EE4C != 2) {
            M2C_FIELD(arg0, u32 *, 0x38) |= 1;
            return;
        }
        M2C_FIELD(arg0, u32 *, 0x38) &= ~1U;
        if ((s32)(M2C_FIELD(arg0, u32 *, 0x34) & 0x7F) != (s8)base[0x627]) {
        limpar:
            M2C_FIELD(arg0, u16 *, 0x66) = 0;
        } else {
            M2C_FIELD(arg0, u16 *, 0x66) = estado;
        }
        break;
    }
}
