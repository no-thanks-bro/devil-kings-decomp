#ifndef QUATERNION_H
#define QUATERNION_H

#include "vec.h"

/* A rotation as four numbers: the axis times the sine of half the angle, and its cosine. */
class cQUATERNION
{
public:
    cQUATERNION();
    virtual ~cQUATERNION() {}
    void quaternion_set(f32 *axis, f32 angle);
    void quaternion_v_set(f32 *from, f32 *to);
    void m2q(f32 (*m)[4]);
    void q2m(f32 (*m)[4]);
    f32 q2r(f32 *axis);
    void normalize();
    void Slerp_m(f32 (*out)[4], f32 (*from)[4], f32 (*to)[4], f32 rate);
    void Slerp_q(cQUATERNION from, cQUATERNION to, f32 rate);

    VEC q; /* 0x00: x, y, z, w */
    /* 0x10: virtual table */
}; /* size 0x20 */

#endif
