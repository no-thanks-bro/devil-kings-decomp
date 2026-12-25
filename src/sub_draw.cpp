/* Turning by angles, and lines, polygons and simple bodies that are drawn for tests. */
#include "sub_draw.h"
#include "vector.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "caplib.h"
#include "global.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"
#include "main.h"

/* Anything nearer to the camera than this is not drawn. */
#define NEAR_W 2.0f
/* The coordinates of the GS go from 0 up to here. */
#define GS_COORD_MAX 4095.9f

enum
{
    PRIM_LINE_F2 = PACKET_CODE(PACKET_KIND_LINE_F2, 3, 0x241),
    PRIM_LINE_FN = PACKET_CODE(PACKET_KIND_LINE_FN, 0, 0x202),
    PRIM_POLY_F4 = PACKET_CODE(PACKET_KIND_POLY_F4, 4, 0x244),
    PRIM_POLY_G4 = PACKET_CODE(PACKET_KIND_POLY_G4, 6, 0x24C),
    PRIM_POLY_FT4_UV = PACKET_CODE(PACKET_KIND_POLY_FT4_UV, 7, 0x354),
    POLY_TEX_NO = 21, /* GUESS: an entry of Vinfo that is kept for tests */
    LINE_SKIP = 0x80 /* no line leads to this point */
};

static VEC front = { 0.0f, 0.0f, 1.0f, 1.0f };
static f32 circleStart = -3.14f;
static f32 circleEnd = 3.14f;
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

/* Turns now towards angle by no more than range. */
static inline f32 turnAngle(f32 angle, f32 now, f32 range)
{
    f32 diff = angle - now;
    if (diff > PI)
        diff -= 2.0f * PI;
    if (diff < -PI)
        diff += 2.0f * PI;
    f32 way = diff > 0.0f ? 1.0f : -1.0f;
    diff = MIN(range, FABS(diff));
    diff *= way;
    diff += now;
    return Adjust_theta(diff);
}

f32 Muki_plus_y(f32 *pos, f32 *target, f32 now, f32 range)
{
    VEC dir;

    capVu0SubVectorXYZ(dir, target, pos);
    return turnAngle(atan2f(dir[0], dir[2]), now, range);
}

void Muki_plus_xy(VEC &pos, f32 nowY, f32 nowX, VEC &target, f32 rangeY, f32 rangeX, f32 *outY, f32 *outX)
{
    VEC dir;

    capVu0SubVectorXYZ(dir, target, pos);
    f32 posY = pos[1];
    f32 targetY = target[1];
    pos[1] = 0.0f;
    target[1] = 0.0f;
    f32 dist = capVu0LengthAB(pos, target);
    pos[1] = posY;
    target[1] = targetY;
    *outY = turnAngle(atan2f(dir[0], dir[2]), nowY, rangeY);
    f32 angle = atan2f(fabsf(dir[1]), dist);
    if (target[1] > pos[1])
        angle = -angle;
    *outX = turnAngle(angle, nowX, rangeX);
}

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

static inline int roundOff(int value, int unit)
{
    return value - value % unit;
}

/* Rounds each part down to a multiple of 10. Nothing calls it. */
void Vec_round_off(f32 *out, f32 *v)
{
    out[0] = roundOff((int)v[0], 10);
    out[1] = roundOff((int)v[1], 10);
    out[2] = roundOff((int)v[2], 10);
    out[3] = 1.0f;
}

/* Nothing calls it. A slip: the lower limit is -PI / 2, not -PI. */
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
    RGBA_WORD(p->rgba) = color;
    p->pos[0].xy = (u16)((x0 + SCREEN_LEFT) << 4) | (y0 + SCREEN_TOP) << 4 << 16;
    p->pos[1].xy = (u16)((x1 + SCREEN_LEFT) << 4) | (y1 + SCREEN_TOP) << 4 << 16;
    p->pos[0].z = 0xFFFE;
    p->pos[1].z = 0xFFFE;
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

void Draw_Line2(f32 (*pos)[4], u32 num, u32 color)
{
    VEC v;
    IVEC point;

    if (!Flg_ck(Sys.debugFlag, DBG_NO_DEBUG_DISP)) {
        PACKET_LINE_FN *p = (PACKET_LINE_FN *)Mem.packetNow;
        u32 *out;
        u32 skipOld;
        u32 i;

        num++;
        p->tag = OT_IS_PACKET;
        p->code = (num + 3) << 11 | PRIM_LINE_FN;
        RGBA_WORD(p->rgba) = color;
        p->pos = (u32 *)(p + 1);
        out = p->pos;
        skipOld = 0;
        f32 (*worldScreen)[4] = CamWork.worldScreen;
        for (i = 0; i < num; i++) {
            u32 skip = 0;
            sceVu0ApplyMatrix(v, worldScreen[0], pos[i]);
            if (v[3] < NEAR_W)
                skip = LINE_SKIP;
            sceVu0DivVector(v, v, v[3]);
            if (v[0] < 0.0f || v[0] > GS_COORD_MAX || v[1] < 0.0f || v[1] > GS_COORD_MAX)
                skip = LINE_SKIP;
            sceVu0FTOI4Vector(point, v);
            *out++ = point[0] | point[1] << 16;
            *out++ = (u32)point[2] >> 4 | (skip | skipOld) << 24;
            skipOld = skip;
        }
        Mem.packetNow = out;
        AddPrim(Sys.ot, &p->tag);
    }
}

void Draw_Line3(f32 (*pos)[4], u32 num, u32 color, int z)
{
    VEC v;
    IVEC point;

    if (!Flg_ck(Sys.debugFlag, DBG_NO_DEBUG_DISP)) {
        PACKET_LINE_FN *p = (PACKET_LINE_FN *)Mem.packetNow;
        u32 *out;
        u32 skipOld;
        u32 i;

        num++;
        p->tag = OT_IS_PACKET;
        p->code = (num + 3) << 11 | PRIM_LINE_FN;
        RGBA_WORD(p->rgba) = color;
        p->pos = (u32 *)(p + 1);
        out = p->pos;
        skipOld = 0;
        f32 (*worldScreen)[4] = CamWork.worldScreen;
        for (i = 0; i < num; i++) {
            u32 skip = 0;
            sceVu0ApplyMatrix(v, worldScreen[0], pos[i]);
            if (v[3] < NEAR_W)
                skip = LINE_SKIP;
            sceVu0DivVector(v, v, v[3]);
            if (v[0] < 0.0f || v[0] > GS_COORD_MAX || v[1] < 0.0f || v[1] > GS_COORD_MAX)
                skip = LINE_SKIP;
            sceVu0FTOI4Vector(point, v);
            *out++ = point[0] | point[1] << 16;
            if (z < 0)
                *out++ = (u32)point[2] >> 4 | (skip | skipOld) << 24;
            else
                *out++ = z | (skip | skipOld) << 24;
            skipOld = skip;
        }
        Mem.packetNow = out;
        AddPrim(Sys.ot, &p->tag);
    }
}

/* The position on the screen of a point of the world. Ends the function if it is outside or behind the camera. */
#define WORLD_TO_SCREEN(point, v, m, pos)                                              \
    sceVu0ApplyMatrix(v, (m)[0], pos);                                                 \
    if (v[3] < NEAR_W)                                                                 \
        return;                                                                        \
    sceVu0DivVector(v, v, v[3]);                                                       \
    if (v[0] < 0.0f || v[0] > GS_COORD_MAX || v[1] < 0.0f || v[1] > GS_COORD_MAX)      \
        return;                                                                        \
    sceVu0FTOI4Vector(point, v)

static inline void setVertex(GS_VERTEX *vtx, int *point)
{
    vtx->xy = (u16)point[0] | point[1] << 16;
    vtx->z = point[2] >> 4;
}

void Draw_Poly(f32 (*pos)[4], u32 color)
{
    VEC v;
    IVEC point;
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    PACKET_POLY_F4 *p = (PACKET_POLY_F4 *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_POLY_F4;
    RGBA_WORD(p->rgba) = color;
    WORLD_TO_SCREEN(point, v, worldScreen, pos[0]);
    setVertex(&p->pos[0], point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[1]);
    setVertex(&p->pos[1], point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[2]);
    setVertex(&p->pos[2], point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[3]);
    setVertex(&p->pos[3], point);
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

/* Nothing calls it, nor Draw_TexPoly(). */
void Draw_GPoly(f32 (*pos)[4], u32 *color)
{
    VEC v;
    IVEC point;
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    PACKET_POLY_G4 *p = (PACKET_POLY_G4 *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_POLY_G4;
    RGBA_WORD(p->vtx[0].rgba) = color[0];
    RGBA_WORD(p->vtx[1].rgba) = color[1];
    RGBA_WORD(p->vtx[2].rgba) = color[2];
    RGBA_WORD(p->vtx[3].rgba) = color[3];
    WORLD_TO_SCREEN(point, v, worldScreen, pos[0]);
    setVertex(&p->vtx[0].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[1]);
    setVertex(&p->vtx[1].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[2]);
    setVertex(&p->vtx[2].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[3]);
    setVertex(&p->vtx[3].pos, point);
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

void Draw_TexPoly(f32 (*pos)[4], u32 color, f32 (*st)[4])
{
    VEC v;
    IVEC point;
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    PACKET_POLY_FT4_UV *p = (PACKET_POLY_FT4_UV *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_POLY_FT4_UV;
    RGBA_WORD(p->rgba) = color;
    p->vtx[0].uv = (u32)st[0][0] << 4 | (u32)st[0][1] << 4 << 16;
    p->vtx[1].uv = (u32)st[1][0] << 4 | (u32)st[1][1] << 4 << 16;
    p->vtx[2].uv = (u32)st[2][0] << 4 | (u32)st[2][1] << 4 << 16;
    p->vtx[3].uv = (u32)st[3][0] << 4 | (u32)st[3][1] << 4 << 16;
    p->tex = &Vinfo[POLY_TEX_NO];
    WORLD_TO_SCREEN(point, v, worldScreen, pos[0]);
    setVertex(&p->vtx[0].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[1]);
    setVertex(&p->vtx[1].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[2]);
    setVertex(&p->vtx[2].pos, point);
    WORLD_TO_SCREEN(point, v, worldScreen, pos[3]);
    setVertex(&p->vtx[3].pos, point);
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

void Draw_Poly_2d(f32 (*pos)[4], u32 color)
{
    VEC v;
    IVEC point;
    PACKET_POLY_F4 *p = (PACKET_POLY_F4 *)Mem.packetNow;

    p->tag = OT_IS_PACKET;
    p->code = PRIM_POLY_F4;
    RGBA_WORD(p->rgba) = color;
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

/* Nothing calls it. */
int Screen_Check(f32 *pos)
{
    return 1;
}

/* Nothing calls it. */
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

/* Nothing calls it. */
void Cylinder_write(f32 *pos, f32 radius, f32 height, u32 color)
{
    VEC side[4];
    VEC first[2];
    MTX m;
    int isNext = 0;
    f32 angle = -PI;

    for (u32 i = 0; i < 16; i++) {
        side[0][0] = 0.0f;
        side[0][1] = 0.0f;
        side[0][2] = radius;
        side[0][3] = 1.0f;
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixY(m, m, angle);
        sceVu0ApplyMatrix(side[0], m[0], side[0]);
        sceVu0AddVector(side[0], pos, side[0]);
        copyVec(side[1], side[0]);
        side[0][3] = 1.0f;
        side[1][3] = 1.0f;
        side[1][1] += height;
        Draw_Line3(side, 1, color, -1);
        if (isNext) {
            Draw_Poly(side, color);
        } else {
            copyVec(first[0], side[0]);
            copyVec(first[1], side[1]);
        }
        copyVec(side[2], side[0]);
        copyVec(side[3], side[1]);
        isNext = 1;
        angle += PI / 8.0f;
    }
    copyVec(side[0], first[0]);
    copyVec(side[1], first[1]);
    Draw_Poly(side, color);
}

/* Nothing calls it. pos: the four corners of the bottom.
   The packets are drawn in the opposite order of the calls of AddPrim(): the
   settings at the end hold for the box (blended, without writing its depth), and the one at the start switches the alpha
   test off again. */
void Alpha_Box_Display(f32 (*pos)[4], u32 height, u32 color)
{
    VEC low[5];
    VEC high[5];
    VEC side[4];
    PACKET_REG *p;
    u32 i;

    p = (PACKET_REG *)ALIGN(Mem.packetNow, 8);
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GEQUAL, 0x80, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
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

    p = (PACKET_REG *)ALIGN(Mem.packetNow, 8);
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
    p->data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0x80);
    AddPrim(Sys.ot, &p->tag);
    p++;
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_NEVER, 0x80, 1, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    AddPrim(Sys.ot, &p->tag);
    p++;
    Mem.packetNow = p;
}

/* Draws three lines through pos, along x, y and z, size long to each side. Each is made of ten parts, because a part
   that comes too near to the camera is left out. frame: also connects the ends of the lines. Nothing
   calls it. */
void Cross_cursor_disp(f32 *pos, u32 color, f32 size, u32 frame, int z)
{
    VEC line[11];
    f32 w = pos[3];
    f32 end;

    pos[3] = 1.0f;
    copyVec(line[0], pos);
    copyVec(line[1], pos);
    copyVec(line[2], pos);
    copyVec(line[3], pos);
    copyVec(line[4], pos);
    copyVec(line[5], pos);
    copyVec(line[6], pos);
    copyVec(line[7], pos);
    copyVec(line[8], pos);
    copyVec(line[9], pos);
    copyVec(line[10], pos);
    end = line[0][0] + size;
    line[0][0] = end;
    line[1][0] = end - size * 1.0f * 2.0f / 10.0f;
    line[2][0] = end - size * 2.0f * 2.0f / 10.0f;
    line[3][0] = end - size * 3.0f * 2.0f / 10.0f;
    line[4][0] = end - size * 4.0f * 2.0f / 10.0f;
    line[5][0] = end - size * 5.0f * 2.0f / 10.0f;
    line[6][0] = end - size * 6.0f * 2.0f / 10.0f;
    line[7][0] = end - size * 7.0f * 2.0f / 10.0f;
    line[8][0] = end - size * 8.0f * 2.0f / 10.0f;
    line[9][0] = end - size * 9.0f * 2.0f / 10.0f;
    line[10][0] = end - size * 10.0f * 2.0f / 10.0f;
    Draw_Line3(line, 10, color, z);
    copyVec(line[0], pos);
    copyVec(line[1], pos);
    copyVec(line[2], pos);
    copyVec(line[3], pos);
    copyVec(line[4], pos);
    copyVec(line[5], pos);
    copyVec(line[6], pos);
    copyVec(line[7], pos);
    copyVec(line[8], pos);
    copyVec(line[9], pos);
    copyVec(line[10], pos);
    end = line[0][1] + size;
    line[0][1] = end;
    line[1][1] = end - size * 1.0f * 2.0f / 10.0f;
    line[2][1] = end - size * 2.0f * 2.0f / 10.0f;
    line[3][1] = end - size * 3.0f * 2.0f / 10.0f;
    line[4][1] = end - size * 4.0f * 2.0f / 10.0f;
    line[5][1] = end - size * 5.0f * 2.0f / 10.0f;
    line[6][1] = end - size * 6.0f * 2.0f / 10.0f;
    line[7][1] = end - size * 7.0f * 2.0f / 10.0f;
    line[8][1] = end - size * 8.0f * 2.0f / 10.0f;
    line[9][1] = end - size * 9.0f * 2.0f / 10.0f;
    line[10][1] = end - size * 10.0f * 2.0f / 10.0f;
    Draw_Line3(line, 10, color, z);
    copyVec(line[0], pos);
    copyVec(line[1], pos);
    copyVec(line[2], pos);
    copyVec(line[3], pos);
    copyVec(line[4], pos);
    copyVec(line[5], pos);
    copyVec(line[6], pos);
    copyVec(line[7], pos);
    copyVec(line[8], pos);
    copyVec(line[9], pos);
    copyVec(line[10], pos);
    end = line[0][2] + size;
    line[0][2] = end;
    line[1][2] = end - size * 1.0f * 2.0f / 10.0f;
    line[2][2] = end - size * 2.0f * 2.0f / 10.0f;
    line[3][2] = end - size * 3.0f * 2.0f / 10.0f;
    line[4][2] = end - size * 4.0f * 2.0f / 10.0f;
    line[5][2] = end - size * 5.0f * 2.0f / 10.0f;
    line[6][2] = end - size * 6.0f * 2.0f / 10.0f;
    line[7][2] = end - size * 7.0f * 2.0f / 10.0f;
    line[8][2] = end - size * 8.0f * 2.0f / 10.0f;
    line[9][2] = end - size * 9.0f * 2.0f / 10.0f;
    line[10][2] = end - size * 10.0f * 2.0f / 10.0f;
    Draw_Line3(line, 10, color, z);
    if (frame) {
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] += size;
        line[1][1] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] += size;
        line[1][1] -= size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] -= size;
        line[1][1] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] -= size;
        line[1][1] -= size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] += size;
        line[1][2] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] += size;
        line[1][2] -= size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] -= size;
        line[1][2] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][0] -= size;
        line[1][2] -= size; /* a slip: Draw_Line3() is missing, this line is never drawn */
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][1] += size;
        line[1][2] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][1] += size;
        line[1][2] -= size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][1] -= size;
        line[1][2] += size;
        Draw_Line3(line, 1, color, z);
        copyVec(line[0], pos);
        copyVec(line[1], pos);
        line[0][1] -= size;
        line[1][2] -= size;
        Draw_Line3(line, 1, color, z);
    }
    pos[3] = w;
}

/* Nothing calls it, nor the next one. */
void Cross_disp(const f32 *pos, f32 size)
{
    VEC line[6];

    copyVec(line[0], pos);
    copyVec(line[1], pos);
    copyVec(line[2], pos);
    copyVec(line[3], pos);
    copyVec(line[4], pos);
    copyVec(line[5], pos);
    line[0][1] += size;
    line[1][1] -= size;
    line[2][0] += size;
    line[3][0] -= size;
    line[4][2] += size;
    line[5][2] -= size;
    Draw_Line2(&line[0], 1, 0x80000080);
    Draw_Line2(&line[2], 1, 0x80008000);
    Draw_Line2(&line[4], 1, 0x80800000);
}

/* Draws the axes of m at its position: x red, y green, z blue. The line of z is longer on its positive side. */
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

/* Draws a sphere as three circles of 16 points, and its axes from the centre: x red, y green, z blue. color: red, green
   and blue from 0 to 255. Nothing calls it. */
void Disp_sphere(f32 *pos, f32 *color, f32 radius)
{
    VEC center;
    VEC zero = { 0.0f, 0.0f, 0.0f, 1.0f };
    MTX unit;
    MTX m;
    int i;

    memset(unit, 0, sizeof(unit));
    unit[0][0] = 1.0f;
    unit[1][1] = 1.0f;
    unit[2][2] = 1.0f;
    memset(m, 0, sizeof(m));
    m[0][0] = 1.0f;
    m[1][1] = 1.0f;
    m[2][2] = 1.0f;

    copyVec(center, pos);
    center[3] = 1.0f;
    u32 rgba = 0x80000000 | (int)color[2] << 16 | (int)color[1] << 8 | (int)color[0];
    for (i = 23; i >= 0; i--)
        copyVec(axis[i], zero);
    for (i = 0; i < 16; i++) {
        copyVec(circleX[i], zero);
        copyVec(circleY[i], zero);
        copyVec(circleZ[i], zero);
    }
    for (i = 0; i < 16; i++) {
        circleX[i][0] += radius;
        circleY[i][1] += radius;
        circleZ[i][2] += radius;
    }
    f32 step = (circleEnd - circleStart) / 15.0f;
    f32 angle = circleStart;
    for (i = 0; i < 16; i++) {
        sceVu0RotMatrixY(m, unit, angle);
        sceVu0ApplyMatrix(circleX[i], m[0], circleX[i]);
        sceVu0RotMatrixZ(m, unit, angle);
        sceVu0ApplyMatrix(circleY[i], m[0], circleY[i]);
        sceVu0RotMatrixX(m, unit, angle);
        sceVu0ApplyMatrix(circleZ[i], m[0], circleZ[i]);
        angle += step;
    }
    for (i = 0; i < 16; i++) {
        sceVu0AddVector(circleX[i], circleX[i], center);
        sceVu0AddVector(circleY[i], circleY[i], center);
        sceVu0AddVector(circleZ[i], circleZ[i], center);
        circleX[i][3] = 1.0f;
        circleY[i][3] = 1.0f;
        circleZ[i][3] = 1.0f;
    }
    /* one line too many: the last ones go to a 17th point, which is always 0, 0, 0 */
    for (i = 0; i < 16; i++) {
        Draw_Line2(&circleX[i], 1, rgba);
        Draw_Line2(&circleY[i], 1, rgba);
        Draw_Line2(&circleZ[i], 1, rgba);
    }
    /* the three axes, eight points each */
    for (i = 1; i < 8; i++) {
        axis[i][0] += radius / 7.0f * i;
        axis[8 + i][1] += radius / 7.0f * i;
        axis[16 + i][2] += radius / 7.0f * i;
    }
    for (i = 0; i < 24; i++) {
        sceVu0AddVector(axis[i], axis[i], center);
        axis[i][3] = 1.0f;
    }
    for (i = 0; i < 7; i++) {
        Draw_Line2(&axis[i], 1, 0x800000FF);
        Draw_Line2(&axis[8 + i], 1, 0x8000FF00);
        Draw_Line2(&axis[16 + i], 1, 0x80FF0000);
    }
}

/* Draws a grid on the ground. Nothing calls it. */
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
