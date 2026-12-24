//@ getBlockNo__7cEmCtrlPf q2r__11cQUATERNIONPf Keep_round_pi__Ff Rnd__Fv
#include "sample.h"

class cEmCtrl
{
public:
    enum
    {
        BLOCK_LINE = 60
    };
    int getBlockNo(f32 *pos);
};

int cEmCtrl::getBlockNo(f32 *pos)
{
    int x = (int)(pos[0] / 200.0f);
    int z = (int)(pos[2] / 200.0f);
    return z * BLOCK_LINE + x;
}

extern "C" f32 asinf(f32 x);

class cQUATERNION
{
public:
    f32 q2r(f32 *axis);

    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    f32 w; /* 0x0C */
};

f32 cQUATERNION::q2r(f32 *axis)
{
    f32 half = asinf(y / axis[1]);
    return half + half;
}

f32 Keep_round_pi(f32 angle)
{
    angle -= (f32)(int)(angle / 6.28318548f) * 6.28318548f;
    if (angle < -1.57079637f)
        angle += 6.28318548f;
    return angle;
}

union RND_WORK
{
    u32 value;
    u16 low;
    u8 byte[4];
};
extern RND_WORK Rnd_base;

int Rnd()
{
    u32 next = Rnd_base.low * 5;
    Rnd_base.value = ((next & 0xFF) << 8) + ((next & 0xFF00) >> 8);
    return Rnd_base.byte[0];
}
