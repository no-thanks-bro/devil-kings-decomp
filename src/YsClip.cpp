/* Is a point on the screen, and directions around the y axis. */
#include "YsClip.h"
#include "cCamera.h"
#include "caplib.h"
#include "include_asm.h"
#include "libc.h"

/* The part of the GS's drawing area that is on the screen: 512 x 224 around 2048, 2048. */
#define SCREEN_LEFT 1792.0f
#define SCREEN_RIGHT 2304.0f
#define SCREEN_TOP 1936.0f
#define SCREEN_BOTTOM 2160.0f

int YsClipCkPoint(const f32 *pos)
{
    cCamera *camera = &CamWork;
    VEC v;
    sceVu0ApplyMatrix(v, camera->worldScreen[0], (f32 *)pos);
    if (v[3] <= 1.0f || v[3] > 65535.0f)
        return 0;
    sceVu0DivVector(v, v, v[3]);
    if (v[0] <= SCREEN_LEFT || v[0] >= SCREEN_RIGHT || v[1] <= SCREEN_TOP || v[1] >= SCREEN_BOTTOM)
        return 0;
    return 1;
}

f32 getWorldDirY(f32 *dir)
{
    return atan2f(dir[0], dir[2]);
}

f32 getWorldDirY2(f32 *from, f32 *to)
{
    VEC dir;
    capVu0SubVectorXYZ(dir, to, from);
    return getWorldDirY(dir);
}
