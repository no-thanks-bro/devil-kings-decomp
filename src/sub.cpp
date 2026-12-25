/* Matrix functions for the main processor, and the test whether a point is in a box or a cylinder. */
#include "sub.h"
#include "caplib.h"
#include "eprintf.h"
#include "libc.h"
#include "vector.h"

static MTX unit = {
    { 1.0f, 0.0f, 0.0f, 0.0f },
    { 0.0f, 1.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 0.0f, 1.0f }
};

CAMERA_POINTS camera;
CAMERA_POINTS rcamera;
VIEW_INFO Vi;
VIEW_INFO ViD;
VIEW_INFO ViS;

void TransposeMatrix(MATRIX *m, MATRIX *out)
{
    out->m[0][0] = m->m[0][0];
    out->m[0][1] = m->m[1][0];
    out->m[0][2] = m->m[2][0];
    out->m[1][0] = m->m[0][1];
    out->m[1][1] = m->m[1][1];
    out->m[1][2] = m->m[2][1];
    out->m[2][0] = m->m[0][2];
    out->m[2][1] = m->m[1][2];
    out->m[2][2] = m->m[2][2];
}

void RotMatrixX(f32 angle, MATRIX *m)
{
    MATRIX rot;
    MATRIX old;
    VEC sc; /* sine and cosine */

    capVu0SinCos(sc, angle);
    rot.m[0][0] = 1.0f;
    rot.m[0][1] = 0.0f;
    rot.m[0][2] = 0.0f;
    rot.m[1][0] = 0.0f;
    rot.m[1][1] = sc[1];
    rot.m[1][2] = -sc[0];
    rot.m[2][0] = 0.0f;
    rot.m[2][1] = sc[0];
    rot.m[2][2] = sc[1];
    old.m[0][0] = m->m[0][0];
    old.m[0][1] = m->m[0][1];
    old.m[0][2] = m->m[0][2];
    old.m[1][0] = m->m[1][0];
    old.m[1][1] = m->m[1][1];
    old.m[1][2] = m->m[1][2];
    old.m[2][0] = m->m[2][0];
    old.m[2][1] = m->m[2][1];
    old.m[2][2] = m->m[2][2];
    MulMatrix(&rot, &old, m);
}

void RotMatrixY(f32 angle, MATRIX *m)
{
    MATRIX rot;
    MATRIX old;
    VEC sc; /* sine and cosine */

    capVu0SinCos(sc, angle);
    rot.m[0][0] = sc[1];
    rot.m[0][1] = 0.0f;
    rot.m[0][2] = sc[0];
    rot.m[1][0] = 0.0f;
    rot.m[1][1] = 1.0f;
    rot.m[1][2] = 0.0f;
    rot.m[2][0] = -sc[0];
    rot.m[2][1] = 0.0f;
    rot.m[2][2] = sc[1];
    old.m[0][0] = m->m[0][0];
    old.m[0][1] = m->m[0][1];
    old.m[0][2] = m->m[0][2];
    old.m[1][0] = m->m[1][0];
    old.m[1][1] = m->m[1][1];
    old.m[1][2] = m->m[1][2];
    old.m[2][0] = m->m[2][0];
    old.m[2][1] = m->m[2][1];
    old.m[2][2] = m->m[2][2];
    MulMatrix(&rot, &old, m);
}

void RotMatrixZ(f32 angle, MATRIX *m)
{
    MATRIX rot;
    MATRIX old;
    VEC sc; /* sine and cosine */

    capVu0SinCos(sc, angle);
    rot.m[0][0] = sc[1];
    rot.m[0][1] = -sc[0];
    rot.m[0][2] = 0.0f;
    rot.m[1][0] = sc[0];
    rot.m[1][1] = sc[1];
    rot.m[1][2] = 0.0f;
    rot.m[2][0] = 0.0f;
    rot.m[2][1] = 0.0f;
    rot.m[2][2] = 1.0f;
    old.m[0][0] = m->m[0][0];
    old.m[0][1] = m->m[0][1];
    old.m[0][2] = m->m[0][2];
    old.m[1][0] = m->m[1][0];
    old.m[1][1] = m->m[1][1];
    old.m[1][2] = m->m[1][2];
    old.m[2][0] = m->m[2][0];
    old.m[2][1] = m->m[2][1];
    old.m[2][2] = m->m[2][2];
    MulMatrix(&rot, &old, m);
}

void RotMatrix(VECTOR *angle, MATRIX *out)
{
    VEC sc[3];

    capVu0SinCos(sc[0], angle->x);
    capVu0SinCos(sc[1], angle->y);
    capVu0SinCos(sc[2], angle->z);
    /* The game takes sc for three sines and three cosines, but it holds one of each per axis. */
    f32 sx = sc[0][0];
    f32 sy = sc[0][1];
    f32 sz = sc[0][2];
    f32 cx = sc[1][0];
    f32 cy = sc[1][1];
    f32 cz = sc[1][2];
    out->m[0][0] = cy * cz;
    out->m[0][1] = -cy * sz;
    out->m[0][2] = sy;
    out->m[1][0] = cz * sx * sy + cx * sz;
    out->m[1][1] = cx * cz - sx * sy * sz;
    out->m[1][2] = -cy * sx;
    out->m[2][0] = -cx * cz * sy + sx * sz;
    out->m[2][1] = cz * sx + cx * sy * sz;
    out->m[2][2] = cx * cy;
}

void MulMatrix(MATRIX *a, MATRIX *b, MATRIX *out)
{
    f32 m[3][3];
    int i, j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j];
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++)
            out->m[i][j] = m[i][j];
    }
}

void ApplyMatrix(MATRIX *m, VECTOR *v, VECTOR *out)
{
    out->x = m->m[0][0] * v->x + m->m[0][1] * v->y + m->m[0][2] * v->z;
    out->y = m->m[1][0] * v->x + m->m[1][1] * v->y + m->m[1][2] * v->z;
    out->z = m->m[2][0] * v->x + m->m[2][1] * v->y + m->m[2][2] * v->z;
}

void Matrix_Normal(MATRIX *m)
{
    MATRIX t = *m;
    f32 scale;

    scale = 1.0f / capVu0Sqrt(t.m[0][0] * t.m[0][0] + t.m[1][0] * t.m[1][0] + t.m[2][0] * t.m[2][0]);
    t.m[0][0] *= scale;
    t.m[1][0] *= scale;
    t.m[2][0] *= scale;
    scale = 1.0f / capVu0Sqrt(t.m[0][1] * t.m[0][1] + t.m[1][1] * t.m[1][1] + t.m[2][1] * t.m[2][1]);
    t.m[0][1] *= scale;
    t.m[1][1] *= scale;
    t.m[2][1] *= scale;
    t.m[2][0] = t.m[0][1] * t.m[1][2] - t.m[0][2] * t.m[1][1];
    t.m[2][1] = t.m[0][2] * t.m[1][0] - t.m[0][0] * t.m[1][2];
    t.m[2][2] = t.m[0][0] * t.m[1][1] - t.m[0][1] * t.m[1][0];
    *m = t;
}

void sceVu0FMATRIX_Normal(f32 (*m)[4])
{
    f32 scale;

    scale = 1.0f / capVu0Sqrt(m[0][0] * m[0][0] + m[1][0] * m[1][0] + m[2][0] * m[2][0]);
    m[0][0] *= scale;
    m[1][0] *= scale;
    m[2][0] *= scale;
    scale = 1.0f / capVu0Sqrt(m[0][1] * m[0][1] + m[1][1] * m[1][1] + m[2][1] * m[2][1]);
    m[0][1] *= scale;
    m[1][1] *= scale;
    m[2][1] *= scale;
    m[2][0] = m[0][1] * m[1][2] - m[0][2] * m[1][1];
    m[2][1] = m[0][2] * m[1][0] - m[0][0] * m[1][2];
    m[2][2] = m[0][0] * m[1][1] - m[0][1] * m[1][0];
}

void sceVu0FMATRIX_Normal_Super(f32 (*m)[4])
{
    f32 scale;

    scale = 1.0f / capVu0Sqrt(m[0][0] * m[0][0] + m[0][1] * m[0][1] + m[0][2] * m[0][2]);
    m[0][0] *= scale;
    m[0][1] *= scale;
    m[0][2] *= scale;
    scale = 1.0f / capVu0Sqrt(m[1][0] * m[1][0] + m[1][1] * m[1][1] + m[1][2] * m[1][2]);
    m[1][0] *= scale;
    m[1][1] *= scale;
    m[1][2] *= scale;
    sceVu0OuterProduct(m[2], m[0], m[1]);
}

void GetXYZAngle(f32 *from, f32 *to, f32 *angle)
{
    VEC dir;

    dir[0] = to[0] - from[0];
    dir[1] = from[1] - to[1];
    dir[2] = to[2] - from[2];
    angle[0] = capVu0Atan2(dir[1], capVu0Sqrt(dir[0] * dir[0] + dir[2] * dir[2]));
    angle[1] = capVu0Atan2(dir[0], dir[2]);
    angle[2] = 0.0f;
    angle[0] = Adjust_theta(angle[0]);
    angle[1] = Adjust_theta(angle[1]);
}

void Make_RotMat(f32 (*out)[4], f32 *axis, f32 *pos, f32 angle)
{
    VEC move;
    MTX rot;
    MTX inv;
    f32 turn;

    if (axis[0] == 0.0f && axis[2] == 0.0f) {
        turn = atan2f(axis[1], 0.0f);
        sceVu0RotMatrixZ(rot, unit, -turn);
    } else {
        turn = atan2f(axis[2], axis[0]);
        sceVu0RotMatrixY(rot, unit, turn);
        turn = atan2f(axis[1], capVu0Sqrt(axis[0] * axis[0] + axis[2] * axis[2]));
        sceVu0RotMatrixZ(rot, rot, -turn);
    }
    sceVu0TransposeMatrix(inv, rot);
    sceVu0RotMatrixX(rot, rot, angle);
    capVu0MulMatrix2(out, inv, rot);
    sceVu0ApplyMatrix(move, out[0], pos);
    sceVu0SubVector(out[3], pos, move);
    out[3][3] = 1.0f;
}

void Make_RotMat2(f32 (*out)[4], f32 *target, f32 *pos, f32 angle)
{
    VEC axis;

    sceVu0SubVector(axis, target, pos);
    axis[3] = 1.0f;
    Make_RotMat(out, axis, pos, angle);
}

int Hit_ck_polyhedron(f32 (*pos)[4], HEXAHEDRON_NOR *body)
{
    VEC dir;

    sceVu0SubVector(dir, *pos, body->pos[0]);
    if (sceVu0InnerProduct(dir, body->normal[0]) <= 0.0f)
        return 0;
    if (sceVu0InnerProduct(dir, body->normal[1]) <= 0.0f)
        return 0;
    if (sceVu0InnerProduct(dir, body->normal[2]) <= 0.0f)
        return 0;
    sceVu0SubVector(dir, *pos, body->pos[1]);
    if (sceVu0InnerProduct(dir, body->normal[3]) <= 0.0f)
        return 0;
    if (sceVu0InnerProduct(dir, body->normal[4]) <= 0.0f)
        return 0;
    if (sceVu0InnerProduct(dir, body->normal[5]) <= 0.0f)
        return 0;
    return 1;
}

int Hit_ck_cylinder(f32 *pos, f32 *center, f32 radius, f32 height)
{
    VEC dir;

    if (pos[1] > center[1] && pos[1] < center[1] + height) {
        copyVec(dir, pos);
        sceVu0SubVector(dir, center, dir);
        if (capVu0Sqrt(dir[0] * dir[0] + dir[2] * dir[2]) < radius)
            return 1;
    }
    return 0;
}

/* A corner is the point where three sides meet; dist is how far each of them is from the origin. */
void solve_vertex_hexahedron(HEXAHEDRON_VER *out, HEXAHEDRON_NOR *body)
{
    VEC keep;
    MTX m;
    MTX inv;
    VEC dist;

    sceVu0UnitMatrix(m);
    copyVec(out->pos[0], body->pos[0]);
    copyVec(out->pos[6], body->pos[1]);
    dist[0] = keep[0] = sceVu0InnerProduct(body->normal[0], out->pos[0]);
    dist[1] = sceVu0InnerProduct(body->normal[2], out->pos[0]);
    dist[2] = keep[1] = sceVu0InnerProduct(body->normal[4], out->pos[6]);
    copyVec(m[0], body->normal[0]);
    copyVec(m[1], body->normal[2]);
    copyVec(m[2], body->normal[4]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[1], inv[0], dist);
    sceVu0TransposeMatrix(m, m);

    dist[0] = sceVu0InnerProduct(body->normal[5], out->pos[6]);
    copyVec(m[0], body->normal[5]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[2], inv[0], dist);
    sceVu0TransposeMatrix(m, m);

    dist[2] = sceVu0InnerProduct(body->normal[1], out->pos[0]);
    copyVec(m[2], body->normal[1]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[3], inv[0], dist);
    sceVu0TransposeMatrix(m, m);

    dist[1] = sceVu0InnerProduct(body->normal[3], out->pos[6]);
    copyVec(m[1], body->normal[3]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[7], inv[0], dist);
    sceVu0TransposeMatrix(m, m);

    dist[0] = keep[0];
    copyVec(m[0], body->normal[0]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[4], inv[0], dist);
    sceVu0TransposeMatrix(m, m);

    dist[2] = keep[1];
    copyVec(m[2], body->normal[4]);
    sceVu0TransposeMatrix(m, m);
    sceVu0UnitMatrix(inv);
    InverseMatrix(3, inv, m);
    sceVu0ApplyMatrix(out->pos[5], inv[0], dist);

    Vector_error_modification(out->pos[1], out->pos[1]);
    Vector_error_modification(out->pos[2], out->pos[2]);
    Vector_error_modification(out->pos[3], out->pos[3]);
    Vector_error_modification(out->pos[4], out->pos[4]);
    Vector_error_modification(out->pos[5], out->pos[5]);
    Vector_error_modification(out->pos[7], out->pos[7]);
}

void Vector_error_modification(f32 *out, f32 *v)
{
    IVEC whole;

    if (v[0] < 0.0f)
        v[0] = v[0] - 0.5f;
    else
        v[0] = v[0] + 0.5f;
    if (v[1] < 0.0f)
        v[1] = v[1] - 0.5f;
    else
        v[1] = v[1] + 0.5f;
    if (v[2] < 0.0f)
        v[2] = v[2] - 0.5f;
    else
        v[2] = v[2] + 0.5f;
    sceVu0FTOI0Vector(whole, v);
    sceVu0ITOF0Vector(out, whole);
    out[3] = 1.0f;
}

void solve_normal_hexahedron(HEXAHEDRON_NOR *out, HEXAHEDRON_VER *body)
{
    VEC a;
    VEC b;
    VEC c;

    sceVu0SubVector(a, body->pos[1], body->pos[0]);
    sceVu0SubVector(b, body->pos[2], body->pos[1]);
    sceVu0OuterProduct(c, b, a);
    if (c[1] < 0.0f) {
        /* the corners run the other way round */
        copyVec(a, body->pos[1]);
        copyVec(body->pos[1], body->pos[3]);
        copyVec(body->pos[3], a);
        copyVec(a, body->pos[5]);
        copyVec(body->pos[5], body->pos[7]);
        copyVec(body->pos[7], a);
    }
    copyVec(out->pos[0], body->pos[0]);
    copyVec(out->pos[1], body->pos[6]);
    sceVu0SubVector(a, body->pos[1], body->pos[0]);
    sceVu0SubVector(b, body->pos[4], body->pos[0]);
    sceVu0SubVector(c, body->pos[3], body->pos[0]);
    sceVu0OuterProduct(out->normal[0], a, b);
    sceVu0OuterProduct(out->normal[1], b, c);
    sceVu0OuterProduct(out->normal[2], c, a);
    sceVu0SubVector(a, body->pos[7], body->pos[6]);
    sceVu0SubVector(b, body->pos[5], body->pos[6]);
    sceVu0SubVector(c, body->pos[2], body->pos[6]);
    sceVu0OuterProduct(out->normal[3], a, b);
    sceVu0OuterProduct(out->normal[4], b, c);
    sceVu0OuterProduct(out->normal[5], c, a);
    sceVu0Normalize(out->normal[0], out->normal[0]);
    sceVu0Normalize(out->normal[1], out->normal[1]);
    sceVu0Normalize(out->normal[2], out->normal[2]);
    sceVu0Normalize(out->normal[3], out->normal[3]);
    sceVu0Normalize(out->normal[4], out->normal[4]);
    sceVu0Normalize(out->normal[5], out->normal[5]);
}

f32 LUDecomposition(u32 num, f32 (*m)[4], int *row)
{
    u32 i, j, k;
    u32 pivot = 0;
    f32 det, max, v;

    for (i = 0; i < num; i++)
        row[i] = i;
    det = 1.0f;
    for (k = 0; k < num; k++) {
        max = -1.0f;
        for (i = k; i < num; i++) {
            v = fabs(m[k][row[i]]);
            if (v > max) {
                max = v;
                pivot = i;
            }
        }
        if (pivot != k) {
            j = row[pivot];
            row[pivot] = row[k];
            row[k] = j;
            det = -det;
        }
        max = m[k][row[k]];
        det *= max;
        if (max == 0.0f) {
            Disp_err_mess("InverseMatrix Error!!", 0);
            return 0.0f;
        }
        for (i = k + 1; i < num; i++) {
            v = m[k][row[i]] /= max;
            for (j = k + 1; j < num; j++)
                m[j][row[i]] -= v * m[j][row[k]];
        }
    }
    return det;
}

f32 InverseMatrix(u32 num, f32 (*out)[4], f32 (*m)[4])
{
    int row[4];
    MTX lu;
    int i, j, k;
    int n = num;
    int r;
    f32 det, v;

    copyMtx(lu, m);
    det = LUDecomposition(n, lu, row);
    if (det != 0.0f) {
        for (i = 0; i < n; i++) {
            for (j = 0; j < n; j++) {
                v = 0.0f;
                r = row[j];
                if (r == i)
                    v = 1.0f;
                for (k = 0; k < j; k++)
                    v -= lu[k][r] * out[i][k];
                out[i][j] = v;
            }
            for (j = n - 1; j >= 0; j--) {
                v = out[i][j];
                r = row[j];
                for (k = j + 1; k < n; k++)
                    v -= lu[k][r] * out[i][k];
                out[i][j] = v / lu[j][r];
            }
        }
    }
    return det;
}

/* out is not set: the rotation is applied to m itself. */
void RotMatrixI16(f32 (*out)[4], f32 (*m)[4], s16 *angle)
{
    VEC v;

    v[0] = angle[0];
    v[1] = angle[1];
    v[2] = angle[2];
    v[3] = 1.0f;
    sceVu0RotMatrix(m, m, v);
}

void CopyVectorI16toF(f32 *out, s16 *v)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = 1.0f;
}
