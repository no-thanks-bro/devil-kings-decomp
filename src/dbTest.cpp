#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "dbTest.h"
#include "sub_draw.h"
#include "sub_floor.h"
#include "vec.h"

/* The left upper corner of the picture, as the drawing hardware counts. */
#define SCREEN_LEFT 1792.0f
#define SCREEN_TOP 1936.0f
/* The depths, 24 bits: the lines in front of everything, the area behind them. */
#define Z_LINE 16777215.0f
#define Z_POLY 16777199.0f

void dbTest::db_back_poly(int x, int y, int h, int w, u32 color)
{
    MTX pos;

    f32 left = SCREEN_LEFT + x;
    f32 top = SCREEN_TOP + (y - 1);
    pos[0][0] = left - 2.0f;
    pos[0][1] = top;
    pos[0][2] = Z_POLY;
    pos[0][3] = 1.0f;
    pos[1][0] = left + 2.0f + w;
    pos[1][1] = top;
    pos[1][2] = Z_POLY;
    pos[1][3] = 1.0f;
    pos[2][0] = left - 2.0f;
    pos[2][1] = top + h;
    pos[2][2] = Z_POLY;
    pos[2][3] = 1.0f;
    pos[3][0] = left + 2.0f + w;
    pos[3][1] = top + h;
    pos[3][2] = Z_POLY;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, color);
}

void dbTest::db_back_line(int x, int y, int h, int w, u32 color)
{
    MTX pos;

    f32 left = SCREEN_LEFT + x;
    f32 top = SCREEN_TOP + (y - 1);
    pos[0][0] = left - 2.0f;
    pos[0][1] = top;
    pos[0][2] = Z_LINE;
    pos[0][3] = 1.0f;
    pos[1][0] = left + 2.0f + w;
    pos[1][1] = top;
    pos[1][2] = Z_LINE;
    pos[1][3] = 1.0f;
    pos[2][0] = left - 2.0f;
    pos[2][1] = top + h;
    pos[2][2] = Z_LINE;
    pos[2][3] = 1.0f;
    pos[3][0] = left + 2.0f + w;
    pos[3][1] = top + h;
    pos[3][2] = Z_LINE;
    pos[3][3] = 1.0f;
    DBG_draw_2d_line(pos[0], pos[1], color);
    DBG_draw_2d_line(pos[3], pos[1], color);
    DBG_draw_2d_line(pos[0], pos[2], color);
    DBG_draw_2d_line(pos[3], pos[2], color);
}
