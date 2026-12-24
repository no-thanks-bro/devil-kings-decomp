typedef unsigned int u32; typedef float f32;
extern "C" float asinf(float);
class cEmCtrl { public: int getBlockNo(f32 *); };
int cEmCtrl::getBlockNo(f32 *p)
{
    int x = (int)(p[0] / 200.0f);
    int z = (int)(p[2] / 200.0f);
    return z * 60 + x;
}
class cSetEff { public: int getBlockNo_pos(f32, f32); };
class cQUATERNION { public: f32 x, y, z, w; f32 q2r(f32 *); };
f32 cQUATERNION::q2r(f32 *b)
{
    f32 r = asinf(y / b[1]);
    return r + r;
}
f32 Keep_round_pi(f32 a)
{
    a -= (f32)(int)(a / 6.28318548f) * 6.28318548f;
    if (a < -1.57079637f)
        a += 6.28318548f;
    return a;
}
class cPl { public: f32 p[1]; f32 getHpRate(); };
