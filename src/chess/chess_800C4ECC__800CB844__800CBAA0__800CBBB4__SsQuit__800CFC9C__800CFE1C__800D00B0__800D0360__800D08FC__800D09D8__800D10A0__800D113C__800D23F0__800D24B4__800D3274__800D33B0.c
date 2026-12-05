#include "common.h"

typedef struct { u32 unk0; u32 unk4; u32 unk8; u8 pad[0x30]; } D63940_t;

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0", func_800D33B0);

void func_800D3408(s32 arg0) {
    extern u8 D_80118C25[];
    u8 temp_a0;
    register s32 step __asm__("$4");
    void *temp_s0;
    void *temp_s1;

    temp_s1 = ((arg0 & 0xFF) * 0xB4) + D_80118C25;
    func_8001A998(temp_s1, 0xB4);
    temp_s0 = D_80118C25 - 0xD;
    temp_a0 = M2C_FIELD(temp_s0, u8 *, 0xC);
    if ((temp_a0 != 0) && (M2C_FIELD(temp_s0, u8 *, 0xA) == 0)) {
        step = (temp_a0 & 0x7F) - 1;

        M2C_FIELD(temp_s1, s8 *, 5) = 5;
        M2C_FIELD(temp_s1, s8 *, 6) = (s8) (((step & 0xFF) + 1) % 6);
        return;
    }
    M2C_FIELD(temp_s1, s8 *, 6) = func_800202A4(6);
}

s32 func_800D34D4(u8 *board, u8 *mv, s32 x, s32 y)
{
    extern u32 *D_80118C18[];
    s32 nx, ny;
    u32 row, col;
    u32 *table;
    u8 c;
    s32 a, b, d;

    register s32 startColumn asm("t4") = y;

    if (mv[10] < 4) {
        short startColumnOffset = (u8)startColumn * sizeof(u32);

        do {
            switch (mv[10]) {
            case 0:
                nx = x - 1;
                ny = startColumn;
                break;
            case 1:
                nx = x;
                ny = startColumn + 1;
                break;
            case 2:
                nx = x + 1;
                ny = startColumn;
                break;
            case 3:
                nx = x;
                ny = startColumn - 1;
                break;
            default:
                ny = nx = 0;
                break;
            }
            row = (u8)nx;
            col = (u8)ny;
            if (row < 13 && col < 13) {
                long close;
                c = *(board + row * 13 + col + 100);
                table = D_80118C18[0];
                a = (*(u32 *)(col * sizeof(u32) + (u32)&((u32 (*)[13])table)[row]) >> 19) & 7;
                b = (*(u32 *)(startColumnOffset + (u32)&((u32 (*)[13])table)[(u8)x]) >> 19) & 7;
                d = a - b;
                close = d < 0 ? b - a < 3 : d < 3;
                if (close && c != 0 && (c >> 7) != board[8]) {
                    register u8 id asm("a1") = board[9];
                    u8 count, next;
                    mv[3] = ny + (u8)nx * 13;
                    count = mv[4];
                    next = mv[10];
                    mv[1] = 2;
                    mv[2] = y + (u8)x * 13;
                    mv[0] = id;
                    mv[4] = count + 1;
                    mv[10] = next + 1;
                    return 1;
                }
            }
        } while (++mv[10] < 4);
    }
    return 0;
}

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0", func_800D3698);

INCLUDE_ASM("asm/chess/nonmatchings/chess_800C4ECC__800CB844__800CBAA0__800CBBB4__SsQuit__800CFC9C__800CFE1C__800D00B0__800D0360__800D08FC__800D09D8__800D10A0__800D113C__800D23F0__800D24B4__800D3274__800D33B0", func_800D3A2C);

u8 func_800D3D2C(void *arg0, u8 arg1, u8 *arg2, u8 arg3)
{
    typedef struct {
        u8 species;
        u8 pad[0x7B];
    } BattleUnit_D3D2C;
    typedef struct {
        u8 pad0[0x5DE];
        u8 color[2];
        u8 pad5E0[8];
        BattleUnit_D3D2C units[2][6];
    } Table_D3D2C;
    typedef struct {
        u8 pad0[9];
        u8 unk9;
        u8 padA[0x3C - 0xA];
    } D63940_D3D2C;
    extern Table_D3D2C D_80085428[];
    extern u32 *D_80118C18[];
    extern D63940_D3D2C D_80063940[];
    register u8 *p asm("v1");
    s32 index;
    s32 side;
    u8 x;
    u8 y;
    s32 count;
    s32 height;
    s32 type;
    u32 w;
    s32 terrain;
    u8 piece;

    side = (u8)arg1 >> 7;
    p = ((u8 (*)[6][7])((u8 *)arg0 + 0x10))[side][(arg1 & 0x7F) - 1];
    index = (arg1 & 0x7F) - 1;
    y = p[1];
    x = p[0];
    count = p[5];
    height = ((u32 (*)[13])D_80118C18[0])[x][y] >> 19;
    height &= 7;
    type = D_80063940[D_80085428->units[side][index].species].unk9 & 0xF;
    if (type >= 4 || type == 0) {
        return 0;
    }
    if (D_80085428->color[side] == 1) {
        y++;
    } else {
        y--;
    }
    if (x >= 13 || y >= 13) {
        return 0;
    }
    w = ((u32 (*)[13])D_80118C18[0])[x][y];
    terrain = (w >> 6) & 0x1FFF;
    if (terrain == 0 || terrain >= 3) {
        return 0;
    }
    if ((s32)(w & 0x3F) < 2) {
        return 0;
    }
    piece = ((u8 (*)[13])((u8 *)arg0 + 0x64))[x][y];
    if (piece != 0) {
        if ((piece >> 7) != ((u8)arg1 >> 7)) {
            return 0;
        }
        if ((piece & 0x7F) - 1 == 5) {
            return 0;
        }
    }
    w = ((u32 (*)[13])D_80118C18[0])[x][y];
    if (((w >> 6) & 0x1FFF) == 2) {
        return 0;
    }
    height = ((w >> 19) & 7) - height;
    if (height > 0) {
        count -= height;
    }
    if (count <= 0) {
        return 0;
    }
    if (arg3 == 0) {
        arg2[x * 13 + y] = 1;
    } else {
        *arg2 = y + x * 13;
    }
    return 1;
}

extern u8 D_80085428[];
extern u32 *D_80118C18[];
s32 func_800D3274(u8 arg0, u8 *arg1, u8 *arg2);
typedef struct {
    u8 pad0[0x10];
    u8 unk10[2][6][7];
    u8 unk64[13][13];
} ChessState_D3F7C;
typedef struct {
    u8 pad0[0x5DE];
    u8 unk5DE[2];
} D_80085428_t;
u8 func_800D3F7C(ChessState_D3F7C *arg0, u8 arg1, u8 *arg2, u8 arg3)
{
    u8 *p;
    u8 count;
    s32 i;
    s32 side;
    u8 color;
    u8 x;
    u8 y;
    u32 w;

    side = arg1 >> 7;
    p = arg0->unk10[side][(arg1 & 0x7F) - 1];
    count = 0;
    color = ((D_80085428_t *)D_80085428)->unk5DE[side];
    for (i = 0; i < 8; i++) {
        x = p[0];
        y = p[1];
        if (func_800D3274(i, &x, &y) == 0) {
            if (arg0->unk64[x][y] == 0) {
                w = ((u32 (*)[13])D_80118C18[0])[x][y];
                if (((w >> 6) & 0x1FFF) != 2 && (s32)(w & 0x3F) >= 2 && ((w >> 22) & 3) == color) {
                    if (arg3 == 0) {
                        arg2[x * 13 + y] = 1;
                    } else {
                        arg2[count] = y + x * 13;
                    }
                    count++;
                }
            }
        }
    }
    return count;
}

u8 func_800D4100(void *arg0, u8 arg1, u8 *arg2, u8 arg3)
{
    typedef struct {
        u8 pad0[9];
        u8 unk9;
        u8 padA[0x3C - 0xA];
    } D63940_D4100;
    extern D63940_t D_80063940[];
    extern s32 func_800D3A2C(u32, u8, u8 *, u8 *);

    u8 x;
    u8 y;
    u8 startX;
    u8 startY;
    u8 type;
    u32 startRow;
    u32 startColumnOffset;
    u8 *p;
    u8 range;
    register s32 result asm("s7");
    s32 i;
    register u8 count asm("s2");
    u8 distance;
    u32 w;
    s32 terrain;
    u32 piece;
    u32 nextHeight;
    register s32 delta asm("v1");
    u8 *base;
    D63940_D4100 *tbl;
    u8 *q;
    u32 id;
    u32 side;
    s32 height;

    result = 0;
    /* asm vazio: o srl sai em v0 (temporário próprio) e só depois vai para o slot de side, como no original */
    { u32 t = arg1 >> 7; __asm__ ("" : "+r"(t)); side = t; }
    p = ((ChessState_D3F7C *)arg0)->unk10[(u8)side][(arg1 & 0x7F) - 1];
    tbl = (D63940_D4100 *)D_80063940;
    base = D_80085428;
    q = (((arg1 & 0x7F) - 1) * 0x7C + (u8)side * 0x2E8) + base;
    startX = p[0];
    startY = p[1];
    startRow = startX;
    startColumnOffset = startY * sizeof(u32);
    type = tbl[q[0x5E8]].unk9 & 0xF;
    range = p[5];
    count = func_800D3D2C(arg0, arg1, arg2, arg3);
    id = arg1;

    for (i = 0; i < 8; i++) {
        if (result == 1) {
            break;
        }
        height = (*(u32 *)(startColumnOffset + (u32)&((u32 (*)[13])D_80118C18[0])[startRow]) >> 19) & 7;
        distance = 0;
        x = startX;
        y = startY;
        if ((u32)distance < range) {
            s32 terrainTwo = 2;
            u32 sideReg = (u8)side;
            u8 typeReg = type;

            do {
                u32 piece8;
                result = func_800D3A2C(id, i, &x, &y);
                if (result != 0) {
                    break;
                }
                w = ((u32 (*)[13])D_80118C18[0])[x][y];
                terrain = (w >> 6) & 0x1FFF;
                if (terrain == 0 || terrain >= 3 || (s32)(w & 0x3F) < 2) {
                    break;
                }
                piece = ((ChessState_D3F7C *)arg0)->unk64[x][y];
                piece8 = (u8)piece;
                if (piece8 != 0 && ((piece8 >> 7) != sideReg || (piece & 0x7F) - 1 == 5)) {
                    break;
                }
                if (typeReg == 8 && distance == 0) {
                    if (piece8 != 0) {
                        break;
                    }
                    goto next_dist;
                }
                if (typeReg == 8 || typeReg == 1) {
                    if (terrain == terrainTwo && piece8 == 0) {
                        goto next_dist;
                    }
                } else {
                    if (terrain == terrainTwo && typeReg != 0) {
                        break;
                    }
                    nextHeight = (w >> 19) & 7;
                    delta = nextHeight - height;
                    if ((s8)delta > 0) {
                        height = nextHeight;
                        distance += delta;
                        if (distance >= range) {
                            break;
                        }
                    } else {
                        height = nextHeight;
                    }
                }
                if (arg3 == 0) {
                    arg2[x * 13 + y] = distance + 1;
                } else {
                    arg2[count] = y + x * 13;
                }
                count++;
                if (piece != 0) {
                    break;
                }
            next_dist:
                distance++;
            } while (distance < range);
        }
    }
    return count;
}

u8 func_800D449C(void *arg0, u8 arg1, u8 *arg2, u8 arg3)
{
    extern s32 func_800D3A2C(s32, u8, u8 *, u8 *);
    s32 id;
    u8 *p;
    u8 count;
    short side;
    register s32 result asm("t0");
    s32 i;
    s32 j;
    register u8 x;
    u8 y;
    u8 startX;
    u8 startY;
    unsigned long type;
    s32 shortMove;
    u32 w;
    s32 terrain;
    u32 piece;

    count = 0;
    result = 0;
    side = arg1 >> 7;
    id = arg1;
    p = ((ChessState_D3F7C *)arg0)->unk10[side][(arg1 & 0x7F) - 1];
    startX = p[0];
    startY = p[1];
    type = p[5];
    for (i = 0; i < 8; i++) {
        if (result == 1) {
            break;
        }
        shortMove = type < 4;
        x = startX;
        y = startY;
        for (j = 0; j < 2; j++) {
            result = func_800D3A2C(id, i + j * 8, &x, &y);
            if (result != 0) {
                break;
            }
            {
                register u32 column asm("a3") = y;
                w = ((u32 (*)[13])D_80118C18[0])[x][column];
            }
            terrain = (w >> 6) & 0x1FFF;
            if (terrain == 0 || terrain == 2 || terrain >= 3 || (s32)(w & (unsigned short)0x3F) < 2) {
                break;
            }
            piece = ((ChessState_D3F7C *)arg0)->unk64[x][y];
            if ((u8)piece != 0 && (((u8)piece >> 7) != side || (piece & 0x7F) - 1 == 5)) {
                break;
            }
            if (arg3 == 0) {
                if (!j) {
                    arg2[x * 13 + y] = 3;
                } else {
                    arg2[x * 13 + y] = 4;
                }
            } else {
                arg2[count] = y + x * 13;
            }
            count++;
            if (j == 1 || shortMove || piece != 0) {
                break;
            }
        }
    }
    return count;
}

extern u32 *D_80118C18[];

s32 func_800D3274(u8 arg0, u8 *arg1, u8 *arg2);

typedef struct {
    u8 pad0[0x10];
    u8 unk10[2][6][7];
    u8 unk64[13][13];
} ChessState_X46D0;

typedef struct {
    u8 *buffer;
    u8 x;
    u8 y;
    u8 direction;
    u8 distance;
} ChessMove_X46D0;

void func_800D46D0(ChessState_X46D0 *arg0, u32 arg1, ChessMove_X46D0 *arg2);

static inline void chess_search_byte_D46D0(ChessState_X46D0 *arg0, u8 arg1, ChessMove_X46D0 *arg2)
{
    ChessMove_X46D0 next;
    u8 x;
    u8 y;
    u8 *p;
    u8 id;
    s32 side;
    u32 w;
    s32 terrain;
    u32 piece;
    s32 delta;
    u8 *q;
    u8 i;

    id = arg1 & 0xFF;
    side = id >> 7;
    p = (u8 *)arg0 + (side * 0x2A + 0x10) + ((arg1 & 0x7F) * 7 - 7);
    x = arg2->x;
    y = arg2->y;
    if ((u8)func_800D3A2C(id, arg2->direction, &x, &y) != 0) {
        return;
    }
    w = ((u32 (*)[13])D_80118C18[0])[x][y];
    terrain = (w >> 6) & 0x1FFF;
    if (terrain == 0 || terrain == 2 || terrain >= 3 || (s32)(w & 0x3F) < 2) {
        return;
    }
    piece = arg0->unk64[x][y];
    if ((u8)piece != 0) {
        if ((u8)piece == id || ((u8)piece >> 7) != side || (piece & 0x7F) - 1 == 5) {
            return;
        }
    }
    delta = ((w >> 19) & 7) - ((((u32 (*)[13])D_80118C18[0])[arg2->x][arg2->y] >> 19) & 7);
    if ((s8)delta > 0) {
        arg2->distance += delta;
        if (arg2->distance >= p[5]) {
            return;
        }
    }
    arg2->distance++;
    q = &arg2->buffer[x * 13 + y];
    if (*q != 0 && arg2->distance >= *q) {
        return;
    }
    *q = arg2->distance;
    if (piece != 0 || arg2->distance >= p[5]) {
        return;
    }
    i = 0;
    do {
        next.buffer = arg2->buffer;
        next.x = x;
        next.y = y;
        next.distance = arg2->distance;
        next.direction = (arg2->direction + i + 3) % 4;
        func_800D46D0(arg0, arg1 & 0xFF, &next);
        i++;
    } while (i < 3);
}

void func_800D46D0(ChessState_X46D0 *arg0, u32 arg1, ChessMove_X46D0 *arg2)
{
    chess_search_byte_D46D0(arg0, arg1, arg2);
}

u8 func_800D4100(void *arg0, u8 arg1, u8 *arg2, u8 arg3);

static inline u8 chess_move_dfs_D497C(ChessState_D3F7C *board, u8 id, u8 *dst, u8 mode)
{
    ChessMove_X46D0 move;
    u8 buf[169];
    u8 *p;
    u8 count;
    u8 dir;
    s32 i;

    count = 0;
    p = board->unk10[id >> 7][(id & 0x7F) - 1];
    func_8001A998(buf, 0xA9);
    move.buffer = buf;
    func_800D3D2C(board, id, buf, 0);
    dir = 0;
    do {
        move.x = p[0];
        move.y = p[1];
        move.direction = dir;
        move.distance = 0;
        func_800D46D0((ChessState_X46D0 *)board, id, &move);
        dir++;
    } while (dir < 4);
    for (i = 0; i < 169; i++) {
        if (buf[i] != 0) {
            if (mode == 0) dst[i] = buf[i];
            else dst[count] = i;
            count++;
        }
    }
    return count;
}

u16 func_800D497C(arg0, arg1)
u8 arg0;
u8 *arg1;
{
    extern D63940_t D_80063940[];
    extern void func_8001A998(void *, s32);
    extern u8 func_800D4100(void *, u8, u8 *, u8);
    extern u8 func_800D449C(void *, u8, u8 *, u8);
    typedef struct {
        u8 x, y, unk2, unk3, unk4, unk5, unk6;
    } ChessUnit_D497C;
    typedef struct {
        s16 unk0[4];
        u8 unk8[8];
        ChessUnit_D497C units[2][6];
        u8 grid[13][13];
    } ChessState_D497C;
    typedef struct {
        u32 *board;
        u8 pad4[6];
        u8 depth;
        u8 padB[0x392 - 0xB];
        ChessState_D497C states[5];
    } ChessGlobal_D497C;
    typedef struct {
        u8 species;
        u8 pad[0x7B];
    } BattleUnit_D497C;
    typedef struct {
        u8 pad0[0x5E8];
        BattleUnit_D497C units[2][6];
    } BattleGlobal_D497C;

    ChessState_D497C *board;
    u8 *p;
    u16 count;
    s32 side;

    count = 0;
    board = &((ChessGlobal_D497C *)D_80118C18)->states[((ChessGlobal_D497C *)D_80118C18)->depth];
    side = arg0 >> 7;
    p = (u8 *)&board->units[side][(arg0 & 0x7F) - 1];
    func_8001A998(arg1, 0xA9);
    if (arg0 != 0) {
        s32 index = (arg0 & 0x7F) - 1;
        if (index == 5) {
            count = func_800D3F7C((ChessState_D3F7C *)board, arg0, arg1, 0);
        } else if (p[5] != 0) {
            switch ((D_80063940[((BattleGlobal_D497C *)D_80085428)->units[side][index].species].unk8 >> 8) & 0xF) {
            case 0:
            case 1:
            case 2:
            case 4:
            case 6:
            case 7:
            case 8:
                count = func_800D4100(board, arg0, arg1, 0);
                break;
            case 5:
                count = func_800D449C(board, arg0, arg1, 0);
                break;
            case 3:
            case 9:
                count = chess_move_dfs_D497C((ChessState_D3F7C *)board, arg0, arg1, 0);
                break;
            }
        }
    }
    return count;
}
