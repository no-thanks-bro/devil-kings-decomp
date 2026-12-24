#ifndef SUB_H
#define SUB_H

#include "vec.h"

/* A direction and a matrix of three rows for the main processor, from the time before the vector unit's functions. */
struct VECTOR
{
    f32 x, y, z;
};

struct MATRIX
{
    f32 m[3][3];
    f32 trans[3]; /* 0x24: GUESS, nothing uses it */
};

/* Nothing in the game uses these: only the names of the variables and their sizes are known. */
struct CAMERA_POINTS
{
    VEC point[3]; /* GUESS: where it stands, where it looks to, what is up */
};

struct VIEW_INFO
{
    MTX field_0x00[3];
    VEC field_0xc0[2]; /* 0xC0 */
};

extern CAMERA_POINTS camera;
extern CAMERA_POINTS rcamera;
extern VIEW_INFO Vi;
extern VIEW_INFO ViD;
extern VIEW_INFO ViS;

/* A body with six sides: two opposite corners, and the normals of the three sides that meet in each. */
struct HEXAHEDRON_NOR
{
    VEC pos[2];
    VEC normal[6]; /* 0x20: the first three belong to pos[0] */
};

/* The same as its eight corners; 0 and 6 are the two of HEXAHEDRON_NOR. */
struct HEXAHEDRON_VER
{
    VEC pos[8];
};

void TransposeMatrix(MATRIX *m, MATRIX *out);
void RotMatrixX(f32 angle, MATRIX *m);
void RotMatrixY(f32 angle, MATRIX *m);
void RotMatrixZ(f32 angle, MATRIX *m);
void RotMatrix(VECTOR *angle, MATRIX *out);
void MulMatrix(MATRIX *a, MATRIX *b, MATRIX *out);
void ApplyMatrix(MATRIX *m, VECTOR *v, VECTOR *out);

/* The first two directions get the length 1, the third stands upright on them. */
void Matrix_Normal(MATRIX *m);
void sceVu0FMATRIX_Normal(f32 (*m)[4]);
void sceVu0FMATRIX_Normal_Super(f32 (*m)[4]);

/* The angles of the direction between two points. */
void GetXYZAngle(f32 *from, f32 *to, f32 *angle);
/* The matrix that turns by angle around an axis through pos. */
void Make_RotMat(f32 (*out)[4], f32 *axis, f32 *pos, f32 angle);
/* The same, the axis goes from pos to target. */
void Make_RotMat2(f32 (*out)[4], f32 *target, f32 *pos, f32 angle);

/* 1 if the point is inside. */
int Hit_ck_polyhedron(f32 (*pos)[4], HEXAHEDRON_NOR *body);
int Hit_ck_cylinder(f32 *pos, f32 *center, f32 radius, f32 height);
/* From one form of the body to the other. */
void solve_vertex_hexahedron(HEXAHEDRON_VER *out, HEXAHEDRON_NOR *body);
void solve_normal_hexahedron(HEXAHEDRON_NOR *out, HEXAHEDRON_VER *body);
/* Rounds to whole numbers, in place too. */
void Vector_error_modification(f32 *out, f32 *v);

/* Takes the matrix apart into two triangles, in place; row is the order of the rows. Returns the determinant. */
f32 LUDecomposition(u32 num, f32 (*m)[4], int *row);
/* Of the first num rows and columns. Returns the determinant, 0 = there is no inverse matrix. */
f32 InverseMatrix(u32 num, f32 (*out)[4], f32 (*m)[4]);

void RotMatrixI16(f32 (*out)[4], f32 (*m)[4], s16 *angle);
void CopyVectorI16toF(f32 *out, s16 *v);

/* Random numbers for the course of the game, from 0 to 1 and from -1 to 1. */
f32 GameRand_set_sp0_1();
f32 GameRand_set_sp1_1();

#endif
