#ifndef SUB_DRAW_H
#define SUB_DRAW_H

#include "vec.h"

/* 1 if the two angles differ by no more than range. */
int Muki_ck_y(f32 a, f32 b, f32 range);
/* The angle from pos to target around the y axis; now is the angle until now, range the largest step. */
f32 Muki_plus_y(f32 *pos, f32 *target, f32 now, f32 range);
/* The same around both axes. */
void Muki_plus_xy(VEC &pos, f32 nowY, f32 nowX, VEC &target, f32 rangeY, f32 rangeX, f32 *outY, f32 *outX);

/* Turns a direction. */
void My_rot_dir(f32 *angle, f32 *dir, f32 *out);
/* Down to a multiple of 10. */
void Vec_round_off(f32 *out, f32 *v);
f32 Keep_round_pi(f32 angle);

/* Simple shapes for the developers. A colour is 0xAABBGGRR; what is not in the picture as a whole is left out. */
void Draw_Line(u16 x0, u16 y0, u16 x1, u16 y1, u32 color);
/* num lines through num + 1 points of the world. */
void Draw_Line2(f32 (*pos)[4], u32 num, u32 color);
/* The same with a fixed depth; below 0: the depth of the points. */
void Draw_Line3(f32 (*pos)[4], u32 num, u32 color, int z);
/* An area with four corners: of one colour, of one for each corner, with a texture (st in points of it). */
void Draw_Poly(f32 (*pos)[4], u32 color);
void Draw_GPoly(f32 (*pos)[4], u32 *color);
void Draw_TexPoly(f32 (*pos)[4], u32 color, f32 (*st)[4]);
/* In coordinates of the screen. */
void Draw_Poly_2d(f32 (*pos)[4], u32 color);
int Screen_Check(f32 *pos);

/* The edges of a box above four corners. */
void Area_Write(f32 (*pos)[4], int height, u32 color, int z);
void Cylinder_write(f32 *pos, f32 radius, f32 height, u32 color);
/* A box that one can look through. */
void Alpha_Box_Display(f32 (*pos)[4], u32 height, u32 color);
/* A cross with a scale; frame draws the lines between its ends too. */
void Cross_cursor_disp(f32 *pos, u32 color, f32 size, u32 frame, int z);
void Cross_disp(const f32 *pos, f32 size);
/* The axes of a matrix. */
void Cross_disp(f32 (*m)[4], f32 size);
void Disp_sphere(f32 *pos, f32 *color, f32 radius);
void Floor_line_disp(const f32 *pos, f32 size);

#endif
