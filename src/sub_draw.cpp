#include "sub_draw.h"
#include "vector.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "caplib.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"
#include "main.h"

#define ABS(a) ((a) > 0.0f ? (a) : -(a))
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define PACKET_CODE(kind, size, prim) ((kind) << 26 | (size) << 11 | (prim))
#define PACKET_REG_CODE(reg) PACKET_CODE(1, 2, reg)

enum
{
    PRIM_LINE_F2 = PACKET_CODE(17, 3, 0x241),
    PRIM_LINE_FN = PACKET_CODE(19, 0, 0x202),
    PRIM_POLY_F4 = PACKET_CODE(27, 4, 0x244),
    PRIM_POLY_G4 = PACKET_CODE(31, 6, 0x24C),
    PRIM_POLY_FT4_UV = PACKET_CODE(34, 7, 0x354),
    POLY_TEX_NO = 21, /* GUESS: an entry of Vinfo that is kept for tests */
    DISPLAY_X = 1792,
    DISPLAY_Y = 1936,
    LINE_SKIP = 0x80 /* no line leads to this point */
};

static VEC front = { 0.0f, 0.0f, 1.0f, 1.0f };
static f32 circle[2] = { -3.14f, 3.14f };
static VEC circleX[32];
static VEC circleY[32];
static VEC circleZ[32];
static VEC axis[64];

int Muki_ck_y(f32 a, f32 b, f32 range)
{
    MTX m;
    VEC dirA;
    VEC dirB;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, a);
    sceVu0ApplyMatrix(dirA, m[0], front);
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixY(m, m, b);
    sceVu0ApplyMatrix(dirB, m[0], front);
    dirA[1] = 0.0f;
    if (sceVu0InnerProduct(dirA, dirB) < cosf(range))
        return 0;
    return 1;
}

/* Turns now towards angle, by no more than range. */
static inline f32 turnAngle(f32 angle, f32 now, f32 range)
{
    f32 diff = angle - now;
    if (diff > PI)
        diff -= 2.0f * PI;
    if (diff < -PI)
        diff += 2.0f * PI;
    f32 way = diff > 0.0f ? 1.0f : -1.0f;
    f32 step = MIN(range, ABS(diff));
    return Adjust_theta(step * way + now);
}

INCLUDE_ASM(Muki_plus_y__FPfT0ff);

INCLUDE_ASM(Muki_plus_xy__FRA3_fffT0ffPfT6);

void My_rot_dir(f32 *angle, f32 *dir, f32 *out)
{
    MTX m;

    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, angle[0]);
    sceVu0RotMatrixY(m, m, angle[1]);
    sceVu0RotMatrixZ(m, m, angle[2]);
    sceVu0ApplyMatrix(out, m[0], dir);
    out[3] = 1.0f;
}

INCLUDE_ASM(Vec_round_off__FPfT0);

f32 Keep_round_pi(f32 angle)
{
    angle -= (int)(angle / (2.0f * PI)) * (2.0f * PI);
    if (angle < -PI / 2.0f)
        angle += 2.0f * PI;
    return angle;
}

void Draw_Line(u16 x0, u16 y0, u16 x1, u16 y1, u32 color)
{
    PACKET_LINE_F2 *p = (PACKET_LINE_F2 *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_LINE_F2;
    p->rgba = color;
    p->pos[0].xy = (u16)((x0 + DISPLAY_X) << 4) | (y0 + DISPLAY_Y) << 4 << 16;
    p->pos[1].xy = (u16)((x1 + DISPLAY_X) << 4) | (y1 + DISPLAY_Y) << 4 << 16;
    p->pos[0].z = 0xFFFE;
    p->pos[1].z = 0xFFFE;
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

INCLUDE_ASM(Draw_Line2__FPA3_fUiUi);

INCLUDE_ASM(Draw_Line3__FPA3_fUiUii);

/* The place of a point of the world on the screen. 0 if it is outside or behind the camera. */
static inline int worldToScreen(int *point, f32 *pos)
{
    VEC v;

    sceVu0ApplyMatrix(v, CamWork.worldScreen[0], pos);
    if (v[3] < 2.0f)
        return 0;
    sceVu0DivVector(v, v, v[3]);
    if (v[0] < 0.0f || v[0] > 4095.9f || v[1] < 0.0f || v[1] > 4095.9f)
        return 0;
    sceVu0FTOI4Vector(point, v);
    return 1;
}

static inline void setVertex(GS_VERTEX *vtx, int *point)
{
    vtx->xy = (u16)point[0] | point[1] << 16;
    vtx->z = point[2] >> 4;
}

INCLUDE_ASM(Draw_Poly__FPA3_fUi);

INCLUDE_ASM(Draw_GPoly__FPA3_fPUi);

INCLUDE_ASM(Draw_TexPoly__FPA3_fUiT0);

void Draw_Poly_2d(f32 (*pos)[4], u32 color)
{
    VEC v;
    IVEC point;
    PACKET_POLY_F4 *p = (PACKET_POLY_F4 *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_POLY_F4;
    p->rgba = color;
    copyVec(v, pos[0]);
    sceVu0FTOI4Vector(point, v);
    setVertex(&p->pos[0], point);
    copyVec(v, pos[1]);
    sceVu0FTOI4Vector(point, v);
    setVertex(&p->pos[1], point);
    copyVec(v, pos[2]);
    sceVu0FTOI4Vector(point, v);
    setVertex(&p->pos[2], point);
    copyVec(v, pos[3]);
    sceVu0FTOI4Vector(point, v);
    setVertex(&p->pos[3], point);
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

int Screen_Check(f32 *pos)
{
    return 1;
}

void Area_Write(f32 (*pos)[4], int height, u32 color, int z)
{
    VEC low[5];
    VEC high[5];
    VEC line[2];

    copyVec(low[0], pos[0]);
    copyVec(low[1], pos[1]);
    copyVec(low[2], pos[2]);
    copyVec(low[3], pos[3]);
    copyVec(low[4], pos[0]);
    low[0][3] = 1.0f;
    low[1][3] = 1.0f;
    low[2][3] = 1.0f;
    low[3][3] = 1.0f;
    low[4][3] = 1.0f;
    copyVec(high[0], low[0]);
    copyVec(high[1], low[1]);
    copyVec(high[2], low[2]);
    copyVec(high[3], low[3]);
    copyVec(high[4], low[4]);
    high[0][1] += height;
    high[1][1] += height;
    high[2][1] += height;
    high[3][1] += height;
    high[4][1] += height;
    Draw_Line3(low, 4, color, z);
    Draw_Line3(high, 4, color, z);
    copyVec(line[0], low[0]);
    copyVec(line[1], high[0]);
    Draw_Line3(line, 1, color, z);
    copyVec(line[0], low[1]);
    copyVec(line[1], high[1]);
    Draw_Line3(line, 1, color, z);
    copyVec(line[0], low[2]);
    copyVec(line[1], high[2]);
    Draw_Line3(line, 1, color, z);
    copyVec(line[0], low[3]);
    copyVec(line[1], high[3]);
    Draw_Line3(line, 1, color, z);
}

INCLUDE_ASM(Cylinder_write__FPfffUi);

void Alpha_Box_Display(f32 (*pos)[4], u32 height, u32 color)
{
    VEC low[5];
    VEC high[5];
    VEC side[4];
    PACKET_REG *p;
    u32 i;

    p = (PACKET_REG *)(((u32)Mem.packetNow + 7) & ~7);
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = 0x5080A;
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;

    for (i = 0; i < 4; i++)
        copyVec(low[i], pos[i]);
    copyVec(low[4], low[0]);
    low[0][3] = 1.0f;
    low[1][3] = 1.0f;
    low[2][3] = 1.0f;
    low[3][3] = 1.0f;
    low[4][3] = 1.0f;
    copyVec(high[0], low[0]);
    copyVec(high[1], low[1]);
    copyVec(high[2], low[2]);
    copyVec(high[3], low[3]);
    copyVec(high[4], low[4]);
    high[0][1] += height;
    high[1][1] += height;
    high[2][1] += height;
    high[3][1] += height;
    high[4][1] += height;
    for (i = 0; i < 4; i++) {
        copyVec(side[0], low[i]);
        copyVec(side[1], high[i]);
        copyVec(side[2], low[i + 1]);
        copyVec(side[3], high[i + 1]);
        Draw_Poly(side, color);
    }
    copyVec(side[0], low[0]);
    copyVec(side[1], low[1]);
    copyVec(side[2], low[3]);
    copyVec(side[3], low[2]);
    Draw_Poly(side, color);
    copyVec(side[0], high[0]);
    copyVec(side[1], high[1]);
    copyVec(side[2], high[3]);
    copyVec(side[3], high[2]);
    Draw_Poly(side, color);

    p = (PACKET_REG *)(((u32)Mem.packetNow + 7) & ~7);
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
    p->data = (u64)0x80 << 32 | 0x48;
    AddPrim(Sys.ot, &p->tag);
    p++;
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = 0x51801;
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

INCLUDE_ASM(Cross_cursor_disp__FPfUifUii);

INCLUDE_ASM(Cross_disp__FPCff);

void Cross_disp(f32 (*m)[4], f32 size)
{
    VEC line[6];

    line[0][0] = size;
    line[0][1] = 0.0f;
    line[0][2] = 0.0f;
    line[0][3] = 1.0f;
    line[1][0] = -size;
    line[1][1] = 0.0f;
    line[1][2] = 0.0f;
    line[1][3] = 1.0f;
    line[2][0] = 0.0f;
    line[2][1] = size;
    line[2][2] = 0.0f;
    line[2][3] = 1.0f;
    line[3][0] = 0.0f;
    line[3][1] = -size;
    line[3][2] = 0.0f;
    line[3][3] = 1.0f;
    line[4][0] = 0.0f;
    line[4][1] = 0.0f;
    line[4][2] = size + size * 0.5f;
    line[4][3] = 1.0f;
    line[5][0] = 0.0f;
    line[5][1] = 0.0f;
    line[5][2] = -size;
    line[5][3] = 1.0f;
    capVu0ApplyMatrixXYZ(line[0], m, line[0]);
    capVu0ApplyMatrixXYZ(line[1], m, line[1]);
    capVu0ApplyMatrixXYZ(line[2], m, line[2]);
    capVu0ApplyMatrixXYZ(line[3], m, line[3]);
    capVu0ApplyMatrixXYZ(line[4], m, line[4]);
    capVu0ApplyMatrixXYZ(line[5], m, line[5]);
    line[0][3] = 1.0f;
    line[1][3] = 1.0f;
    line[2][3] = 1.0f;
    line[3][3] = 1.0f;
    line[4][3] = 1.0f;
    line[5][3] = 1.0f;
    capVu0AddVectorXYZ(line[0], line[0], m[3]);
    capVu0AddVectorXYZ(line[1], line[1], m[3]);
    capVu0AddVectorXYZ(line[2], line[2], m[3]);
    capVu0AddVectorXYZ(line[3], line[3], m[3]);
    capVu0AddVectorXYZ(line[4], line[4], m[3]);
    capVu0AddVectorXYZ(line[5], line[5], m[3]);
    Draw_Line2(&line[0], 1, 0x80000080);
    Draw_Line2(&line[2], 1, 0x80008000);
    Draw_Line2(&line[4], 1, 0x80800000);
}

INCLUDE_ASM(Disp_sphere__FPfT0f);

void Floor_line_disp(const f32 *pos, f32 size)
{
    VEC color = { 32.0f, 96.0f, 32.0f, 128.0f }; /* not used */
    VEC line[2];
    f32 x, z;

    for (x = -size; x <= size; x += 10.0f) {
        line[0][0] = pos[0] + x;
        line[0][1] = pos[1] + 0.0f;
        line[0][2] = pos[2] - size;
        line[0][3] = 1.0f;
        line[1][0] = pos[0] + x;
        line[1][1] = pos[1] + 0.0f;
        line[1][2] = pos[2] + size;
        line[1][3] = 1.0f;
        Draw_Line2(line, 1, 0x80800000);
    }
    for (z = -size; z <= size; z += 10.0f) {
        line[0][0] = pos[0] - size;
        line[0][1] = pos[1] + 0.0f;
        line[0][2] = pos[2] + z;
        line[0][3] = 1.0f;
        line[1][0] = pos[0] + size;
        line[1][1] = pos[1] + 0.0f;
        line[1][2] = pos[2] + z;
        line[1][3] = 1.0f;
        Draw_Line2(line, 1, 0x80800000);
    }
}
