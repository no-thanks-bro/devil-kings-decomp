/* Rotations as quaternions. */
#include "quaternion.h"
#include "caplib.h"
#include "libc.h"
#include <new>

static VEC originPos = { 0.0f, 0.0f, 0.0f, 1.0f };
static VEC zeroQuaternion = { 0.0f, 0.0f, 0.0f, 0.0f };

cQUATERNION::cQUATERNION()
{
    copyVec(q, zeroQuaternion);
}

/* A rotation by an angle around an axis. */
void cQUATERNION::quaternion_set(f32 *axis, f32 angle)
{
    f32 half = angle * 0.5f;

    sceVu0ScaleVector(q, axis, sinf(half));
    q[3] = cosf(half);
}

/* The turn that brings one direction to another; both have the length 1. */
void cQUATERNION::quaternion_v_set(f32 *from, f32 *to)
{
    VEC cross;
    cross[0] = from[1] * to[2] - from[2] * to[1];
    cross[1] = from[2] * to[0] - from[0] * to[2];
    cross[2] = from[0] * to[1] - from[1] * to[0];
    f32 dot = from[0] * to[0] + from[1] * to[1] + from[2] * to[2];
    f32 s = sqrtf((dot + 1.0f) * 2.0f);
    q[0] = cross[0] / s;
    q[1] = cross[1] / s;
    q[2] = cross[2] / s;
    q[3] = s * 0.5f;
}

/* From a matrix */
void cQUATERNION::m2q(f32 (*m)[4])
{
    f32 trace = m[0][0] + m[1][1] + m[2][2] + m[3][3];
    f32 s;

    if (trace >= 1.0f) {
        s = 0.5f / sqrtf(trace);
        q[0] = (m[1][2] - m[2][1]) * s;
        q[1] = (m[2][0] - m[0][2]) * s;
        q[2] = (m[0][1] - m[1][0]) * s;
        q[3] = 0.25f / s;
    } else {
        /* the largest element of the diagonal decides */
        u32 i = m[0][0] > m[1][1] ? 0 : 1;
        if (m[i][i] < m[2][2])
            i = 2;
        u32 j = (i + 1) % 3;
        u32 k = (j + 1) % 3;
        s = capVu0Sqrt(m[i][i] - m[j][j] - m[k][k] + 1.0f) * 2.0f;

        q[i] = s * 0.25f;
        q[j] = (m[j][i] + m[i][j]) / s;
        q[k] = (m[k][i] + m[i][k]) / s;
        q[3] = (m[j][k] - m[k][j]) / s;
    }
}

/* To a matrix, for the opposite rotation of m2q(); its position becomes the origin. */
void cQUATERNION::q2m(f32 (*m)[4])
{
    f32 xx = q[0] * q[0];
    f32 yy = q[1] * q[1];
    f32 zz = q[2] * q[2];
    f32 xy = q[0] * q[1];
    f32 xz = q[0] * q[2];
    f32 yz = q[1] * q[2];
    f32 xw = q[0] * q[3];
    f32 yw = q[1] * q[3];
    f32 zw = q[2] * q[3];
    m[0][0] = 1.0f - (yy + zz) * 2.0f;
    m[0][1] = (xy - zw) * 2.0f;
    m[0][2] = (yw + xz) * 2.0f;
    m[0][3] = 0.0f;
    m[1][0] = (xy + zw) * 2.0f;
    m[1][1] = 1.0f - (xx + zz) * 2.0f;
    m[1][2] = (yz - xw) * 2.0f;
    m[1][3] = 0.0f;
    m[2][0] = (xz - yw) * 2.0f;
    m[2][1] = (yz + xw) * 2.0f;
    m[2][2] = 1.0f - (xx + yy) * 2.0f;
    m[2][3] = 0.0f;
    copyVec(m[3], originPos);
}

/* The angle of a rotation around axis, taken from the y components: the y of axis must not be 0. */
f32 cQUATERNION::q2r(f32 *axis)
{
    return asinf(q[1] / axis[1]) * 2.0f;
}

void cQUATERNION::normalize()
{
    f32 length = capVu0Sqrt(q[0] * q[0] + q[1] * q[1] + q[2] * q[2] + q[3] * q[3]);

    if (length > 0.0f)
        sceVu0DivVector(q, q, length);
}

/* The matrix between two others: rate 0 = from, 1 = to. */
void cQUATERNION::Slerp_m(f32 (*out)[4], f32 (*from)[4], f32 (*to)[4], f32 rate)
{
    MTX fromRot;
    MTX rot;
    MTX inverse;
    VEC work;
    VEC fromPos;
    VEC toPos;

    copyVec(fromPos, from[3]);
    copyVec(toPos, to[3]);

    copyMtx(fromRot, from);
    fromRot[3][0] = 0.0f;
    fromRot[3][1] = 0.0f;
    fromRot[3][2] = 0.0f;
    sceVu0TransposeMatrix(inverse, fromRot);

    copyMtx(rot, to);
    rot[3][0] = 0.0f;
    rot[3][1] = 0.0f;
    rot[3][2] = 0.0f;
    capVu0MulMatrix2(rot, rot, inverse);

    work[0] = rot[2][1] - rot[1][2];
    work[1] = rot[0][2] - rot[2][0];
    work[2] = rot[1][0] - rot[0][1];
    sceVu0Normalize(work, work);
    work[3] = acosf(sqrtf(rot[0][0] + rot[1][1] + rot[2][2] + 1.0f) * 0.5f) * 2.0f;
    quaternion_set(work, work[3] * rate);
    q2m(rot);
    capVu0MulMatrix2(out, rot, fromRot);

    sceVu0InterVector(work, toPos, fromPos, rate);
    sceVu0TransMatrix(out, out, work);
}

/* The turn between two others: rate 0 = from, 1 = to. */
void cQUATERNION::Slerp_q(cQUATERNION from, cQUATERNION to, f32 rate)
{
    bool isNear = false;
    cQUATERNION b;
    cQUATERNION a;
    f32 rateA;
    f32 rateB;

    f32 c = to.q[0] * from.q[0] + to.q[1] * from.q[1] + to.q[2] * from.q[2] + to.q[3] * from.q[3];
    copyVec(a.q, from.q);
    copyVec(b.q, to.q);
    if (c < 0.0f) {
        c = -c;
        a.q[0] = -a.q[0];
        a.q[1] = -a.q[1];
        a.q[2] = -a.q[2];
        a.q[3] = -a.q[3];
    }

    if (c + 1.0f > 0.05f) {
        if (1.0f - c < 0.05f) {
            rateA = 1.0f - rate;
            rateB = rate;
            isNear = true;
        } else {
            f32 angle = acosf(c);
            f32 s = sinf(angle);
            rateA = sinf(angle * (1.0f - rate)) / s;
            rateB = sinf(angle * rate) / s;
        }
    } else {
        b.q[0] = -a.q[1];
        b.q[1] = a.q[0];
        b.q[2] = -a.q[3];
        b.q[3] = a.q[2];
        rateA = sinf((0.5f - rate) * PI);
        rateB = sinf(rate * PI);
    }

    q[0] = rateA * a.q[0] + rateB * b.q[0];
    q[1] = rateA * a.q[1] + rateB * b.q[1];
    q[2] = rateA * a.q[2] + rateB * b.q[2];
    q[3] = rateA * a.q[3] + rateB * b.q[3];
    if (isNear)
        normalize();
}
