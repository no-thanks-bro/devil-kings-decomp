#ifndef SUB_H
#define SUB_H

#include "vec.h"

/* A direction and a 3x3 matrix for the main processor, older than the functions for the vector unit. */
struct VECTOR
{
    f32 x, y, z;
};

struct MATRIX
{
    f32 m[3][3];
    f32 trans[3]; /* 0x24: GUESS: the name; not used */
};

/* Not used by the game: only the names and sizes of the variables are known. */
struct CAMERA_POINTS
{
    VEC point[3]; /* GUESS: position, target and up vector */
};

struct VIEW_INFO
{
    MTX field_0x00[3]; /* 0x00: not used */
    VEC field_0xc0[2]; /* 0xC0: not used */
};

extern CAMERA_POINTS camera;
extern CAMERA_POINTS rcamera;
extern VIEW_INFO Vi;
extern VIEW_INFO ViD;
extern VIEW_INFO ViS;

/* A hexahedron: two opposite corners, and the normals of the three faces that meet at each of them. */
struct HEXAHEDRON_NOR
{
    VEC pos[2];
    VEC normal[6]; /* 0x20: the first three belong to pos[0] */
};

/* The same as its eight corners; 0 and 6 are the two corners of HEXAHEDRON_NOR. */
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

/* Normalises the first two columns, then sets the third row to the cross product of the first two rows. */
void Matrix_Normal(MATRIX *m);
void sceVu0FMATRIX_Normal(f32 (*m)[4]);
void sceVu0FMATRIX_Normal_Super(f32 (*m)[4]);

/* Calculates the angles of the direction from one point to the other; wrong, because capVu0Atan2() does not work. */
void GetXYZAngle(f32 *from, f32 *to, f32 *angle);
/* Creates a rotation by angle around an axis through pos. */
void Make_RotMat(f32 (*out)[4], f32 *axis, f32 *pos, f32 angle);
/* The same with the axis from pos to target. */
void Make_RotMat2(f32 (*out)[4], f32 *target, f32 *pos, f32 angle);

/* Returns 1 if the point is inside. */
int Hit_ck_polyhedron(f32 (*pos)[4], HEXAHEDRON_NOR *body);
int Hit_ck_cylinder(f32 *pos, f32 *center, f32 radius, f32 height);
/* Converts between the two forms of a hexahedron. */
void solve_vertex_hexahedron(HEXAHEDRON_VER *out, HEXAHEDRON_NOR *body);
void solve_normal_hexahedron(HEXAHEDRON_NOR *out, HEXAHEDRON_VER *body);
/* Rounds x, y and z to integers; out and v can be the same, otherwise v is changed too. */
void Vector_error_modification(f32 *out, f32 *v);

/* LU decomposition in place; row receives the order of the rows. Returns the determinant. */
f32 LUDecomposition(u32 num, f32 (*m)[4], int *row);
/* Inverts the first num rows and columns. Returns the determinant, 0 = the matrix cannot be inverted. */
f32 InverseMatrix(u32 num, f32 (*out)[4], f32 (*m)[4]);

void RotMatrixI16(f32 (*out)[4], f32 (*m)[4], s16 *angle);
void CopyVectorI16toF(f32 *out, s16 *v);

#endif
