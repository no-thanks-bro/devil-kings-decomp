#include "em_sub.h"
#include "cEnemy.h"
#include "caplib.h"
#include "libc.h"

f32 Get_theta_AB(f32 a, f32 b)
{
    f32 theta = a - b;

    if (theta > 3.1415927f)
        return theta - 6.2831855f;
    if (theta < -3.1415927f)
        return theta + 6.2831855f;
    return theta;
}

f32 Rot_theta_AB(f32 a, f32 b, f32 step)
{
    f32 theta = a - b;

    if (theta > 3.1415927f)
        theta -= 6.2831855f;
    if (theta < -3.1415927f)
        theta += 6.2831855f;
    if (theta > 0.0f) {
        if (theta > step)
            return Adjust_theta(b + step);
    } else {
        if (theta < -step)
            return Adjust_theta(b - step);
    }
    return a;
}

#define ABS(x) ((x) > 0.0f ? (x) : -(x))
#define MIN(a, b) ((a) < (b) ? (a) : (b))

int Dest_ck(VEC &from, f32 angle, VEC &to, f32 range)
{
    VEC dir;
    f32 theta;

    capVu0SubVectorXYZ(dir, to, from);
    theta = atan2f(dir[0], dir[2]) - angle;
    if (theta > 3.1415927f)
        theta -= 6.2831855f;
    if (theta < -3.1415927f)
        theta += 6.2831855f;
    theta = MIN(range, ABS(theta));
    if (theta != range)
        return 1;
    return 0;
}

f32 GetPosYStEdAttr(f32 *start, f32 *end, u32 kind, u32 &attr)
{
    VEC to;
    VEC from;
    u32 hit;
    u32 *poly;
    f32 y;

    copyVec(to, end);
    copyVec(from, start);
    poly = cAD.HitCheck(hit, from, to, kind, 0, 0, NULL, NULL);
    if (hit == 0) {
        y = POS_Y_NONE;
    } else {
        cAD.getKoten(poly, 0, from);
        cAD.getFlag(poly, 0, attr);
        y = from[1];
    }
    return y;
}

f32 GetPosYAttr(f32 *pos, u32 kind, u32 &attr)
{
    VEC to;
    VEC from;
    u32 hit;
    u32 *poly;
    f32 y;

    copyVec(to, pos);
    copyVec(from, pos);
    from[1] = 5000.0f;
    to[1] = -1000.0f;
    poly = cAD.HitCheck(hit, from, to, kind, 0, 0, NULL, NULL);
    if (hit == 0) {
        y = POS_Y_NONE;
    } else {
        cAD.getKoten(poly, 0, from);
        cAD.getFlag(poly, 0, attr);
        y = from[1];
    }
    return y;
}

f32 GetPosY(f32 *pos, u32 kind)
{
    VEC to;
    VEC from;
    u32 hit;
    u32 *poly;
    f32 y;

    copyVec(to, pos);
    copyVec(from, pos);
    from[1] = 5000.0f;
    to[1] = -1000.0f;
    poly = cAD.HitCheck(hit, from, to, kind, 0, 0, NULL, NULL);
    if (hit == 0) {
        y = POS_Y_NONE;
    } else {
        cAD.getKoten(poly, 0, from);
        y = from[1];
    }
    return y;
}

f32 BalltoLine_at_ck(f32 *start, f32 *end, f32 *center, f32 radius)
{
    VEC dir;
    capVu0LengthAB(start, end);
    capVu0SubVectorXYZ(dir, end, start);
    sceVu0Normalize(dir, dir);
    f32 x = start[0];
    f32 y = start[1];
    f32 z = start[2];
    x -= center[0];
    y -= center[1];
    z -= center[2];
    f32 a = dir[0] * dir[0] + dir[1] * dir[1] + dir[2] * dir[2];
    f32 b = 2.0f * (dir[0] * x + dir[1] * y + dir[2] * z);
    f32 c = x * x + y * y + z * z - radius * radius;
    return b * b - 4.0f * a * c;
}
