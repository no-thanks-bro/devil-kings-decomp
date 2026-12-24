//@ SetFogCol__11cWorldLightUcUcUci LightCutSet__11cWorldLighti
#include "sample.h"

void Set_bg_mode(u32 mode, u8 r, u8 g, u8 b);

struct LIGHT_CUT
{
    u8 field_0x00[0xC];
    u8 bgR; /* 0x0C */
    u8 bgG; /* 0x0D */
    u8 bgB; /* 0x0E */
    u8 field_0x0F[0x31];
    u8 light[1]; /* 0x40 */
};

struct LIGHT_HEADER
{
    u8 field_0x00[0x10];
    s32 cutOffset[1]; /* 0x10 */
};

class cWorldLight
{
public:
    void SetFogCol(u8 r, u8 g, u8 b, int time);
    void LightCutSet(int cutNo);
    void ResetToInitAmb();
    void ResetToInitFog();

    LIGHT_HEADER *header; /* 0x000 */
    LIGHT_CUT *cut;       /* 0x004 */
    void *light;          /* 0x008 */
    u8 field_0x00C[0xF0];
    s32 fogTime;     /* 0x0FC */
    s32 fogOn;       /* 0x100 */
    s32 fogCount;    /* 0x104 */
    u8 fogColEnd[4]; /* 0x108 */
    u8 fogColOld[4]; /* 0x10C */
    u8 fogCol[4];    /* 0x110 */
};

void cWorldLight::SetFogCol(u8 r, u8 g, u8 b, int time)
{
    if (time) {
        fogTime = time;
        fogOn = 1;
        fogCount = 0;
    }
    fogColOld[0] = fogCol[0];
    fogColOld[1] = fogCol[1];
    fogColOld[2] = fogCol[2];
    fogColEnd[0] = r;
    fogColEnd[1] = g;
    fogColEnd[2] = b;
}

void cWorldLight::LightCutSet(int cutNo)
{
    LIGHT_CUT *data = (LIGHT_CUT *)((u8 *)header + header->cutOffset[cutNo]);
    cut = data;
    light = data->light;
    if (!Flg_ck(Sys.flag, 9))
        Set_bg_mode(1, data->bgR, data->bgG, data->bgB);
    ResetToInitAmb();
    ResetToInitFog();
}
