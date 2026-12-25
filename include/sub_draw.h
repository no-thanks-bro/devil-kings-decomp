#ifndef SUB_DRAW_H
#define SUB_DRAW_H

#include "vec.h"

/* Returns 1 if the two angles differ by at most range. */
int Muki_ck_y(f32 a, f32 b, f32 range);
/* Turns the angle now around the y axis towards the direction from pos to target, by at most range. */
f32 Muki_plus_y(f32 *pos, f32 *target, f32 now, f32 range);
/* The same around the x and y axes. */
void Muki_plus_xy(VEC &pos, f32 nowY, f32 nowX, VEC &target, f32 rangeY, f32 rangeX, f32 *outY, f32 *outX);

/* Rotates a direction. */
void My_rot_dir(f32 *angle, f32 *dir, f32 *out);
/* Rounds towards 0 to a multiple of 10. */
void Vec_round_off(f32 *out, f32 *v);
f32 Keep_round_pi(f32 angle);

/* Simple debug shapes. A colour is 0xAABBGGRR; what lies behind the camera or outside the GS coordinates is not drawn. */
void Draw_Line(u16 x0, u16 y0, u16 x1, u16 y1, u32 color);
/* Draws num lines through num + 1 points in the world. */
void Draw_Line2(f32 (*pos)[4], u32 num, u32 color);
/* The same with a fixed depth; negative z: the depth of the points is used. */
void Draw_Line3(f32 (*pos)[4], u32 num, u32 color, int z);
/* A quad: in one colour, with a colour for each vertex, or with a texture (st in texels). */
void Draw_Poly(f32 (*pos)[4], u32 color);
void Draw_GPoly(f32 (*pos)[4], u32 *color);
void Draw_TexPoly(f32 (*pos)[4], u32 color, f32 (*st)[4]);
/* The same in screen coordinates. */
void Draw_Poly_2d(f32 (*pos)[4], u32 color);
int Screen_Check(f32 *pos);

/* Draws the edges of a box above four corners. */
void Area_Write(f32 (*pos)[4], int height, u32 color, int z);
void Cylinder_write(f32 *pos, f32 radius, f32 height, u32 color);
/* Draws a transparent box. */
void Alpha_Box_Display(f32 (*pos)[4], u32 height, u32 color);
/* Draws a cross with a scale; frame also draws the lines between its ends. */
void Cross_cursor_disp(f32 *pos, u32 color, f32 size, u32 frame, int z);
void Cross_disp(const f32 *pos, f32 size);
/* Draws the axes of a matrix. */
void Cross_disp(f32 (*m)[4], f32 size);
void Disp_sphere(f32 *pos, f32 *color, f32 radius);
void Floor_line_disp(const f32 *pos, f32 size);

#endif
