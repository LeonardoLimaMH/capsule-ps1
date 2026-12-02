#include "common.h"

#include "ghidra.h"
void func_800AA7DC(void *arg0) {
    extern M2C_UNK D_80078C6C[];
    extern struct {
        u8 unk0[0xDC];
        u16 unkDC;
        u8 unkDE[0x93E];
        s32 unkA1C;
        s32 unkA20;
        s32 unkA24;
    } D_8008ED68[];
    extern u16 D_8008EE48[];
    extern s32 D_8008F78C[];
    extern M2C_UNK D_800B39CC[];
    extern M2C_UNK D_800B39D8[];
    extern M2C_UNK D_800B39EC[];
    extern M2C_UNK D_800B39FC[];
    extern M2C_UNK D_800B3A00[];
    extern M2C_UNK D_800B3A34[];
    extern M2C_UNK D_800B3A4C[];
    extern M2C_UNK D_800B3A68[];
    extern M2C_UNK D_800B3A84[];
    extern u8 D_800B3D20[];
    extern u8 D_800B3D24[];
    extern s32 D_800B3D30[];
    extern s32 D_800B3D34[];
    extern u8 D_800B3D44[];
    extern u8 D_800B3D45[];
    extern s32 D_800B3D4C[];
    M2C_UNK var_a0;
    M2C_UNK var_a0_2;
    M2C_UNK var_a0_3;
    M2C_UNK var_a0_4;
    M2C_UNK var_a0_5;
    M2C_UNK var_a2;
    M2C_UNK var_a2_2;
    u32 temp_v0;
    s32 temp_v0_3;
    u8 temp_a0;
    u8 temp_v0_2;
    u8 selected;

    switch ((*D_8008EE48)) {
    case 0:
        temp_v0 = (*D_800B3D30) - 1;
        (*D_800B3D30) = temp_v0;
        if (temp_v0 == 0) {
            func_80012578();
            return;
        }
    default:
        return;
    case 1:
        if ((*D_800B3D20) != 0) {
            { func_80012578(); return; }
        }
        break;
    case 2:
        if (((*D_800B3D20) != 0) && (func_800AB78C(), (((*D_800B3D34) & 0x8F0) != 0))) {
            (*D_800B3D4C) = 0;
            (*D_800B3D20) = 0;
            temp_v0_2 = M2C_FIELD(arg0, u8 *, 0x5D0);
            if (temp_v0_2 == 1) {
                D_8008ED68[0].unkA1C = 0;
                D_8008ED68[0].unkA24 = 2;
                { func_80012544(7); return; }
            }
            if (temp_v0_2 == 0) {
                if ((*D_800B3D24) == 0) {
                    if (D_8008ED68[0].unkA24 != 1) {
                        D_8008ED68[0].unkA24 = 1;
                        M2C_FIELD(arg0, u8 *, 0x5D4) = (u8) (M2C_FIELD(arg0, u8 *, 0x5D4) + 1);
                        M2C_FIELD(arg0, u8 *, 0x5D6) = (u8) (M2C_FIELD(arg0, u8 *, 0x5D6) | *(u8 *)(M2C_FIELD(arg0, u8 *, 0x5D4) + (u8 *)D_80078C6C));
                        temp_a0 = M2C_FIELD(arg0, u8 *, 0x5D4);
                        if (temp_a0 >= 8U) {
                            D_8008ED68[0].unkA1C = 2;
                            M2C_FIELD(arg0, u8 *, 0x5D8) = (u8) (M2C_FIELD(arg0, u8 *, 0x5D8) + 1);
                            M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) | 8);
                        } else if (temp_a0 == 7) {
                            D_8008ED68[0].unkA1C = 3;
                            M2C_FIELD(arg0, u8 *, 6) = (u8) (M2C_FIELD(arg0, u8 *, 6) | 0x10);
                        }
                    }
                    if (M2C_FIELD(arg0, u8 *, 0x5DC) != 0) {
                        if ((*D_800B3D45) != 0) {
                            func_80012578();
                        } else {
                            func_80012544(7);
                        }
                        return;
                    }
                    goto block_23;
                }
                D_8008ED68[0].unkA24 = 1;
                D_8008ED68[0].unkA1C = 1;
                { func_80012544(7); return; }
            }
            (*D_8008F78C) = 3;
            if ((M2C_FIELD(arg0, u8 *, 0x5DC) == 0) || (M2C_FIELD(arg0, u8 *, 0x5DD) == 0)) {
block_23:
                func_800125AC(5);
                return;
            }
            if ((*D_800B3D24) == 0) {
                if ((*D_800B3D45) == 0) {
                    func_80012544(7);
                } else {
                    func_80012578();
                }
                return;
            }
            if ((*D_800B3D44) == 0) {
                func_80012544(7);
            } else {
                func_80012578();
            }
            return;
        }
        break;
    case 3:
        if ((*D_800B3D20) != 0) {
            if (M2C_FIELD(arg0, u8 *, 0x5D0) == 2) {
                selected = *D_800B3D24;
                var_a0 = -0x88;
                if (selected != 0) {
                    var_a0 = 0x10;
                }
                func_8001F35C(var_a0, -0x10, 0, 1, 0, selected != 0 ? 1 : 2, 1, 2);
                var_a0_2 = -0x7C;
                if ((*D_800B3D24) != 0) {
                    var_a0_2 = 0x1C;
                }
                func_8001F1A8(var_a0_2, -0x10, 0, 1, 0, D_800B39CC, 1, 5, 2);
            } else {
                var_a0_2 = -0x88;
                if ((*D_800B3D24) != 0) {
                    var_a0_2 = 0x10;
                }
                func_8001F1A8(var_a0_2, -0x10, 0, 1, 0, D_800B39EC, 1, 8, 2);
            }
            var_a0_3 = -0x88;
            if ((*D_800B3D24) != 0) {
                var_a0_3 = 0x10;
            }
            func_8001F1A8(var_a0_3, 0, 0, 1, 0, D_800B39D8, 1, 9, 2);
            var_a0_4 = -0x78;
            if ((*D_800B3D24) != 0) {
                var_a0_4 = 0x20;
            }
            var_a2 = 0;
            if ((*D_800B3D4C) == 0) {
                var_a2 = 3;
            }
            func_8001F1A8(var_a0_4, 0x18, var_a2, 1, 0, D_800B39FC, 1, 2, 2);
            var_a0_5 = -0x48;
            if ((*D_800B3D24) != 0) {
                var_a0_5 = 0x50;
            }
            var_a2_2 = 0;
            if ((*D_800B3D4C) != 0) {
                var_a2_2 = 3;
            }
            func_8001F1A8(var_a0_5, 0x18, var_a2_2, 1, 0, D_800B3A00, 1, 3, 2);
            func_800AB78C();
            if ((*D_800B3D34) & 0xA000) {
                func_80034AB0(0x84);
                (*D_800B3D4C) ^= 1;
            }
            if ((*D_800B3D34) & 0x20) {
                func_80034AB0(0x48);
                if ((*D_800B3D4C) == 0) {
                    (*D_800B3D20) = 0;
                    (*D_800B3D30) = 0x50;
                    { func_80012578(); return; }
                }
                { func_80012544(7); return; }
            }
            if ((*D_800B3D34) & 0x40) {
                (*D_800B3D20) = 0;
                func_800125AC(2);
                return;
            }
        }
        break;
    case 4:
        if ((*D_800B3D20) == 0) {
            (*D_800B3D20) = 1;
            return;
        }
        temp_v0_3 = (*D_800B3D30) - 1;
        (*D_800B3D30) = temp_v0_3;
        if (temp_v0_3 < 0) {
            (*D_800B3D20) = 0;
            (*D_800B3D30) = 0x4A;
            func_80012508();
            return;
        }
        break;
    case 5:
        if ((*D_800B3D20) != 0) {
            func_8001F1A8(-0x5A, -0x28, 1, 1, 0, D_800B3A34, 1, 0xC, 2);
            func_8001F1A8(-0x5A, -0x18, 1, 1, 0, D_800B3A4C, 1, 0xD, 2);
            func_8001F1A8(-0x5A, 4, 0, 1, 0, D_800B3A68, 1, 0xD, 2);
            func_8001F1A8(-0x5A, 0x14, 0, 1, 0, D_800B3A84, 1, 0xD, 2);
            func_800AB78C();
            if ((*D_800B3D34) & 0x20) {
                func_80034AB0(0x48);
                (*D_800B3D20) = 0;
                { func_80012578(); return; }
            }
        }
        break;
    case 6:
        if ((*D_800B3D20) != 0) {
            func_80012544(7);
        }
        break;
    }
}

INCLUDE_ASM("asm/etc/nonmatchings/etc__800AA238__800AA7DC", func_800AAE64);
