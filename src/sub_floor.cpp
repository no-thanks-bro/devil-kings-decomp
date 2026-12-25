/* Lines and quads for tests, on the ground and on the screen. */
#include "sub_floor.h"
#include "vector.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "eeregs.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "sub_draw.h"

/* A tag for a series of vertices: PRIM is in the tag, regs is the number of registers for each. */
#define GIF_PRIM_TAG(loops, prim, regs) (((loops) | 1 << 15) | ((u64)(regs) << 60 | (u64)(prim) << 47 | (u64)1 << 46))
#define CHANNEL_GIF ((sceDmaChan *)D2_CHCR)

/* the screen and 200 pixels around it: only lines with both ends inside are drawn */
#define CLIP_LEFT 1592.0f
#define CLIP_RIGHT 2504.0f
#define CLIP_TOP 1736.0f
#define CLIP_BOTTOM 2360.0f

enum
{
    TILE_NUM = 100,
    PRIM_LINE = 0x201,
    PRIM_LINE_2D = 0x209,
    PRIM_TRIANGLE = 0x203,
    PRIM_TILE = 0x244,
    XYZ_NO_DRAW = 0x8000
};

void DBG_floor_disp(f32)
{
}

void DBG_shadow_disp(f32 *, f32, f32)
{
}

/* Draws a grid on the ground around pos, size to each side, with a line every 10 units, directly from the scratchpad. A
   line with an end too far outside the screen is left out. Nothing calls it. */
void DBG_floor_line_disp(const f32 *pos, f32 size, f32 *color)
{
    VEC line[2];
    f32 x, z;
    QWORD *spad = (QWORD *)SCRATCHPAD;
    u32 num = 0;
    QWORD *out = &spad[5];
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;

    sceDmaSync(CHANNEL_GIF, 0, 0);
    for (x = -size; x <= size; x += 10.0f) {
        f32 w;

        line[0][0] = pos[0] + x;
        line[0][1] = pos[1] + 0.0f;
        line[0][2] = pos[2] - size;
        line[0][3] = 1.0f;
        line[1][0] = pos[0] + x;
        line[1][1] = pos[1] + 0.0f;
        line[1][2] = pos[2] + size;
        line[1][3] = 1.0f;
        sceVu0ApplyMatrix(line[0], worldScreen[0], line[0]);
        w = line[0][3];
        if (w <= 1.0f || w > 65535.0f)
            continue;
        line[0][3] = fov;
        sceVu0DivVector(line[0], line[0], w);
        if (line[0][0] <= CLIP_LEFT || line[0][0] >= CLIP_RIGHT || line[0][1] <= CLIP_TOP || line[0][1] >= CLIP_BOTTOM)
            continue;
        sceVu0ApplyMatrix(line[1], worldScreen[0], line[1]);
        w = line[1][3];
        if (w <= 1.0f || w > 65535.0f)
            continue;
        line[1][3] = fov;
        sceVu0DivVector(line[1], line[1], w);
        if (line[1][0] <= CLIP_LEFT || line[1][0] >= CLIP_RIGHT || line[1][1] <= CLIP_TOP || line[1][1] >= CLIP_BOTTOM)
            continue;
        sceVu0FTOI0Vector((int *)out, color);
        out++;
        sceVu0FTOI4Vector((int *)out, line[0]);
        out++;
        sceVu0FTOI0Vector((int *)out, color);
        out++;
        sceVu0FTOI4Vector((int *)out, line[1]);
        out++;
        num++;
    }
    for (z = -size; z <= size; z += 10.0f) {
        f32 w;

        line[0][0] = pos[0] - size;
        line[0][1] = pos[1] + 0.0f;
        line[0][2] = pos[2] + z;
        line[0][3] = 1.0f;
        line[1][0] = pos[0] + size;
        line[1][1] = pos[1] + 0.0f;
        line[1][2] = pos[2] + z;
        line[1][3] = 1.0f;
        sceVu0ApplyMatrix(line[0], worldScreen[0], line[0]);
        w = line[0][3];
        if (w <= 1.0f || w > 65535.0f)
            continue;
        line[0][3] = fov;
        sceVu0DivVector(line[0], line[0], w);
        if (line[0][0] <= CLIP_LEFT || line[0][0] >= CLIP_RIGHT || line[0][1] <= CLIP_TOP || line[0][1] >= CLIP_BOTTOM)
            continue;
        sceVu0ApplyMatrix(line[1], worldScreen[0], line[1]);
        w = line[1][3];
        if (w <= 1.0f || w > 65535.0f)
            continue;
        line[1][3] = fov;
        sceVu0DivVector(line[1], line[1], w);
        if (line[1][0] <= CLIP_LEFT || line[1][0] >= CLIP_RIGHT || line[1][1] <= CLIP_TOP || line[1][1] >= CLIP_BOTTOM)
            continue;
        sceVu0FTOI0Vector((int *)out, color);
        out++;
        sceVu0FTOI4Vector((int *)out, line[0]);
        out++;
        sceVu0FTOI0Vector((int *)out, color);
        out++;
        sceVu0FTOI4Vector((int *)out, line[1]);
        out++;
        num++;
    }
    out = (QWORD *)SCRATCHPAD;
    out->d[0] = (num * 4 + 4) | DMATAG_END;
    spad[0].d[1] = 0;
    spad[1].d[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2);
    spad[1].d[1] = GIF_REGS_AD2;
    spad[2].d[0] = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GEQUAL, 128, 0, 0, 0, 1, SCE_GS_DEPTH_GREATER);
    spad[2].d[1] = SCE_GS_TEST_2;
    spad[3].d[0] = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    spad[3].d[1] = SCE_GS_ALPHA_2;
    spad[4].d[0] = GIF_PRIM_TAG(num * 2, PRIM_LINE, 2);
    spad[4].d[1] = GIF_REGS_F1;
    sceDmaSend(CHANNEL_GIF, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
    sceDmaSync(CHANNEL_GIF, 0, 0);
}

/* Draws a floor of 10 x 10 quads around the origin, 10 units wide each, in two shades like a chessboard. skip: a corner
   too far outside the screen stops the drawing of the rest of its quad. Nothing calls it. */
void DBG_floor_tile_disp()
{
    VEC pos[4];
    VEC color;
    QWORD *out = (QWORD *)SCRATCHPAD;
    u32 row = 0;
    u32 dark;
    u32 skip, i;
    f32 x, z;

    sceDmaSync(CHANNEL_GIF, 0, 0);
    out[0].d[0] = (TILE_NUM * 9 + 1) | DMATAG_END;
    out[0].d[1] = 0;
    out[1].d[0] = GIF_PRIM_TAG(TILE_NUM, PRIM_TRIANGLE, 9);
    out[1].d[1] = (u64)GIF_REGS_F4 << 4; /* PRIM (0), then four corners */
    out += 2;
    color[3] = 60.0f;
    for (z = -50.0f; z < 50.0f; z += 10.0f) {
        dark = row;
        row = dark ^ 1;
        for (x = -50.0f; x < 50.0f; x += 10.0f) {
            color[0] = color[1] = color[2] = dark ? 128.0f : 112.0f;
            out->d[0] = PRIM_TILE;
            out->d[1] = 0;
            out++;
            pos[0][0] = x;
            pos[0][1] = 0.0f;
            pos[0][2] = z;
            pos[0][3] = 1.0f;
            pos[1][0] = x + 10.0f;
            pos[1][1] = 0.0f;
            pos[1][2] = z;
            pos[1][3] = 1.0f;
            pos[2][0] = x;
            pos[2][1] = 0.0f;
            pos[2][2] = z + 10.0f;
            pos[2][3] = 1.0f;
            pos[3][0] = x + 10.0f;
            pos[3][1] = 0.0f;
            pos[3][2] = z + 10.0f;
            pos[3][3] = 1.0f;
            skip = 0;
            for (i = 0; i < 4; i++) {
                sceVu0ApplyMatrix(pos[i], CamWork.worldScreen[0], pos[i]);
                sceVu0FTOI0Vector((int *)out, color);
                out++;
                if (pos[i][3] < 0.0f)
                    skip = 1;
                sceVu0DivVector(pos[i], pos[i], pos[i][3]);
                if (pos[i][0] < 1400.0f || pos[i][0] > 2700.0f)
                    skip = 1;
                if (pos[i][1] < 1500.0f || pos[i][1] > 2600.0f)
                    skip = 1;
                sceVu0FTOI4Vector((int *)out, pos[i]);
                if (skip)
                    out->w[3] |= XYZ_NO_DRAW;
                out++;
            }
            dark = dark ^ 1;
        }
    }
    sceDmaSend(CHANNEL_GIF, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
    sceDmaSync(CHANNEL_GIF, 0, 0);
}

void DBG_draw_2d_line(f32 *from, f32 *to, u32 color)
{
    VEC rgba;
    QWORD *spad = (QWORD *)SCRATCHPAD;

    rgba[0] = color & 0xFF;
    rgba[1] = color >> 8 & 0xFF;
    rgba[2] = color >> 16 & 0xFF;
    rgba[3] = color >> 24 & 0xFF;
    sceDmaSync(CHANNEL_GIF, 0, 0);
    spad[0].d[0] = 8 | DMATAG_END;
    spad[0].d[1] = 0;
    spad[1].d[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 2);
    spad[1].d[1] = GIF_REGS_AD2;
    spad[2].d[0] = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, SCE_GS_DEPTH_GREATER);
    spad[2].d[1] = SCE_GS_TEST_2;
    spad[3].d[0] = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    spad[3].d[1] = SCE_GS_ALPHA_2;
    spad[4].d[0] = GIF_PRIM_TAG(1, PRIM_LINE_2D, 4);
    spad[4].d[1] = GIF_REGS_F2;
    sceVu0FTOI0Vector((int *)&spad[5], rgba);
    sceVu0FTOI4Vector((int *)&spad[6], from);
    sceVu0FTOI0Vector((int *)&spad[7], rgba);
    sceVu0FTOI4Vector((int *)&spad[8], to);
    sceDmaSend(CHANNEL_GIF, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
}

void DBG_draw_2d_square_line(s16 x, s16 y, s16 h, s16 w, s16 z, u32 color)
{
    VEC pos[4];

    pos[0][0] = (f32)x + SCREEN_LEFT;
    pos[0][1] = (f32)y + SCREEN_TOP;
    pos[0][2] = z;
    pos[0][3] = 1.0f;
    pos[1][0] = (f32)(x + w) + SCREEN_LEFT;
    pos[1][1] = (f32)y + SCREEN_TOP;
    pos[1][2] = z;
    pos[1][3] = 1.0f;
    pos[2][0] = (f32)x + SCREEN_LEFT;
    pos[2][1] = (f32)(y + h) + SCREEN_TOP;
    pos[2][2] = z;
    pos[2][3] = 1.0f;
    pos[3][0] = (f32)(x + w) + SCREEN_LEFT;
    pos[3][1] = (f32)(y + h) + SCREEN_TOP;
    pos[3][2] = z;
    pos[3][3] = 1.0f;
    DBG_draw_2d_line(pos[0], pos[1], color);
    DBG_draw_2d_line(pos[3], pos[1], color);
    DBG_draw_2d_line(pos[0], pos[2], color);
    DBG_draw_2d_line(pos[3], pos[2], color);
}

void DBG_draw_2d_square_tile(s16 x, s16 y, s16 h, s16 w, s16 z, u32 color)
{
    VEC pos[4];

    pos[0][0] = (f32)x + SCREEN_LEFT;
    pos[0][1] = (f32)y + SCREEN_TOP;
    pos[0][2] = z;
    pos[0][3] = 1.0f;
    pos[1][0] = (f32)(x + w) + SCREEN_LEFT;
    pos[1][1] = (f32)y + SCREEN_TOP;
    pos[1][2] = z;
    pos[1][3] = 1.0f;
    pos[2][0] = (f32)x + SCREEN_LEFT;
    pos[2][1] = (f32)(y + h) + SCREEN_TOP;
    pos[2][2] = z;
    pos[2][3] = 1.0f;
    pos[3][0] = (f32)(x + w) + SCREEN_LEFT;
    pos[3][1] = (f32)(y + h) + SCREEN_TOP;
    pos[3][2] = z;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, color);
}
