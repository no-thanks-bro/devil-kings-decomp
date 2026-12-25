/* The light and the fog of a room, and the point lights of effects. */
#include "cWorldLight.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "global.h"
#include "libc.h"
#include "main_sub.h"

cWorldLight WorldLight;

/* x and z on a circle with a radius of 50, in 128 steps. The light of an item stands on a tenth of it. */
f32 pos_tbl[128][2] = {
    { -50.0f, -0.08f }, { -49.936f, -2.532f }, { -49.752f, -4.978f }, { -49.448f, -7.412f },
    { -49.025f, -9.828f }, { -48.484f, -12.22f }, { -47.826f, -14.583f }, { -47.053f, -16.911f },
    { -46.167f, -19.199f }, { -45.17f, -21.44f }, { -44.064f, -23.629f }, { -42.852f, -25.762f },
    { -41.538f, -27.832f }, { -40.123f, -29.836f }, { -38.611f, -31.768f }, { -37.007f, -33.623f },
    { -35.313f, -35.398f }, { -33.535f, -37.087f }, { -31.675f, -38.687f }, { -29.74f, -40.194f },
    { -27.733f, -41.604f }, { -25.659f, -42.914f }, { -23.524f, -44.121f }, { -21.332f, -45.221f },
    { -19.088f, -46.213f }, { -16.799f, -47.094f }, { -14.469f, -47.861f }, { -12.104f, -48.513f },
    { -9.711f, -49.048f }, { -7.293f, -49.465f }, { -4.859f, -49.763f }, { -2.412f, -49.942f },
    { 0.04f, -50.0f }, { 2.492f, -49.938f }, { 4.938f, -49.756f }, { 7.372f, -49.454f },
    { 9.789f, -49.032f }, { 12.182f, -48.493f }, { 14.545f, -47.838f }, { 16.874f, -47.067f },
    { 19.162f, -46.183f }, { 21.404f, -45.187f }, { 23.594f, -44.083f }, { 25.728f, -42.873f },
    { 27.799f, -41.56f }, { 29.804f, -40.146f }, { 31.737f, -38.636f }, { 33.594f, -37.033f },
    { 35.369f, -35.341f }, { 37.06f, -33.564f }, { 38.662f, -31.706f }, { 40.17f, -29.772f },
    { 41.582f, -27.766f }, { 42.893f, -25.693f }, { 44.102f, -23.559f }, { 45.204f, -21.368f },
    { 46.198f, -19.125f }, { 47.08f, -16.836f }, { 47.849f, -14.507f }, { 48.503f, -12.143f },
    { 49.04f, -9.75f }, { 49.459f, -7.333f }, { 49.759f, -4.898f }, { 49.94f, -2.452f },
    { 50.0f, -0.0f }, { 49.94f, 2.452f }, { 49.759f, 4.898f }, { 49.459f, 7.333f },
    { 49.04f, 9.75f }, { 48.503f, 12.143f }, { 47.849f, 14.507f }, { 47.08f, 16.836f },
    { 46.198f, 19.125f }, { 45.204f, 21.368f }, { 44.102f, 23.559f }, { 42.893f, 25.693f },
    { 41.582f, 27.766f }, { 40.17f, 29.772f }, { 38.662f, 31.706f }, { 37.06f, 33.564f },
    { 35.369f, 35.341f }, { 33.594f, 37.033f }, { 31.737f, 38.636f }, { 29.804f, 40.146f },
    { 27.799f, 41.56f }, { 25.728f, 42.873f }, { 23.594f, 44.083f }, { 21.404f, 45.187f },
    { 19.162f, 46.183f }, { 16.874f, 47.067f }, { 14.545f, 47.838f }, { 12.182f, 48.493f },
    { 9.789f, 49.032f }, { 7.372f, 49.454f }, { 4.938f, 49.756f }, { 2.492f, 49.938f },
    { 0.04f, 50.0f }, { -2.412f, 49.942f }, { -4.859f, 49.763f }, { -7.293f, 49.465f },
    { -9.711f, 49.048f }, { -12.104f, 48.513f }, { -14.469f, 47.861f }, { -16.799f, 47.094f },
    { -19.088f, 46.213f }, { -21.332f, 45.221f }, { -23.524f, 44.121f }, { -25.659f, 42.914f },
    { -27.733f, 41.604f }, { -29.74f, 40.194f }, { -31.675f, 38.687f }, { -33.535f, 37.087f },
    { -35.313f, 35.398f }, { -37.007f, 33.623f }, { -38.611f, 31.768f }, { -40.123f, 29.836f },
    { -41.537f, 27.832f }, { -42.852f, 25.762f }, { -44.064f, 23.629f }, { -45.17f, 21.44f },
    { -46.167f, 19.199f }, { -47.053f, 16.911f }, { -47.826f, 14.583f }, { -48.484f, 12.22f },
    { -49.025f, 9.828f }, { -49.448f, 7.412f }, { -49.752f, 4.978f }, { -49.936f, 2.532f }
};

/* Sets the light and the fog that hold until a light file is loaded. */
cWorldLight::cWorldLight()
{
    for (int i = 0; i < CHR_MAX; i++)
        chrLight[i] = NULL;
    file = (LIGHT_FILE *)initFile;
    cut = &initCut;
    light = &initLight;
    memset(file, 0, sizeof(initFile));
    memset(cut, 0, sizeof(LIGHT_CUT));
    memset(light, 0, sizeof(LIGHT_DATA));

    cut->ambient[0] = 1.55f;
    cut->ambient[1] = 1.55f;
    cut->ambient[2] = 1.55f;
    cut->ambient[3] = 1.0f;
    cut->fogColor[0] = 128;
    cut->fogColor[1] = 128;
    cut->fogColor[2] = 128;
    cut->fogColor[3] = 128;
    cut->fog2Color[0] = 128;
    cut->fog2Color[1] = 128;
    cut->fog2Color[2] = 128;
    cut->fog2Color[3] = 128;
    cut->fogFar = 3000.0f;
    cut->fogNear = 0.0f;
    cut->fog2Far = 7140.0f;
    cut->fog2Near = -20.0f;
    light->range = 3000.0f;
    light->pos[0] = 300.0f;
    light->pos[1] = 300.0f;
    light->pos[2] = 300.0f;
    light->range = 3000.0f;
    light->color[0] = 2.0f;
    light->color[1] = 2.0f;
    light->color[2] = 2.0f;
    light->color[3] = 1.0f;

    field_0x6d8 = 0;
    fogA = 0.0f;
    fogB = 0.0f;
    isFogOfsMove = 0;
    fogOfs = 0.0f;
    fogOfsStart = 0.0f;
    fogOfsTarget = 0.0f;
    fogOfsTime = 0;
    fogOfsCount = 0;
}

cWorldLight::~cWorldLight()
{
}

void cWorldLight::Reset()
{
    ResetToInitAmb();
    ResetToInitAmbScr();
    ResetToInitAmbChr();
    ResetToInitFogOfs();
    ResetToInitFog();
}

void cWorldLight::CalcFog()
{
    f32 fogNear = cut->fogNear + fogOfs;
    f32 fogFar = cut->fogFar;

    fogA = ((fogFar + fogNear) * -255.0f / (fogFar - fogNear) + (cut->fogMax + 0.0f)) * 0.5f;
    fogB = fogFar * fogNear * 255.0f / (fogFar - fogNear);
}

void cWorldLight::initGameBgColor()
{
}

/* One frame of the light: the ambient colours, the colour of the fog and its near end move in equal steps to the values
   that SetAmbScr(), SetAmbChr(), SetFogCol() and SetFogOfs() have set. */
void cWorldLight::Move()
{
    CalcFog();
    if (isAmbScrMove == 1) {
        ambScr[0] = ambScrStart[0] + (ambScrTarget[0] - ambScrStart[0]) / ambScrTime * ambScrCount;
        ambScr[1] = ambScrStart[1] + (ambScrTarget[1] - ambScrStart[1]) / ambScrTime * ambScrCount;
        ambScr[2] = ambScrStart[2] + (ambScrTarget[2] - ambScrStart[2]) / ambScrTime * ambScrCount;
        ambScr[3] = ambScrStart[3] + (ambScrTarget[3] - ambScrStart[3]) / ambScrTime * ambScrCount;
        if (ambScrTime == ambScrCount) {
            ambScr[0] = ambScrTarget[0];
            ambScr[1] = ambScrTarget[1];
            ambScr[2] = ambScrTarget[2];
            ambScr[3] = ambScrTarget[3];
            isAmbScrMove = 0;
        }
        ambScrCount++;
    }
    for (int i = 0; i < CHR_MAX; i++) {
        if (isAmbChrMove[i] == 1) {
            ambChr[i][0] = ambChrStart[i][0] + (ambChrTarget[i][0] - ambChrStart[i][0]) / ambChrTime[i] * ambChrCount[i];
            ambChr[i][1] = ambChrStart[i][1] + (ambChrTarget[i][1] - ambChrStart[i][1]) / ambChrTime[i] * ambChrCount[i];
            ambChr[i][2] = ambChrStart[i][2] + (ambChrTarget[i][2] - ambChrStart[i][2]) / ambChrTime[i] * ambChrCount[i];
            ambChr[i][3] = ambChrStart[i][3] + (ambChrTarget[i][3] - ambChrStart[i][3]) / ambChrTime[i] * ambChrCount[i];
            if (ambChrTime[i] == ambChrCount[i]) {
                ambChr[i][0] = ambChrTarget[i][0];
                ambChr[i][1] = ambChrTarget[i][1];
                ambChr[i][2] = ambChrTarget[i][2];
                ambChr[i][3] = ambChrTarget[i][3];
                isAmbChrMove[i] = 0;
            }
            ambChrCount[i]++;
        }
    }
    if (isFogColorMove == 1) {
        /* in integers: a colour that changes by less than fogColorTime jumps at the end */
        fogColor[0] = fogColorStart[0] + (fogColorTarget[0] - fogColorStart[0]) / fogColorTime * fogColorCount;
        fogColor[1] = fogColorStart[1] + (fogColorTarget[1] - fogColorStart[1]) / fogColorTime * fogColorCount;
        fogColor[2] = fogColorStart[2] + (fogColorTarget[2] - fogColorStart[2]) / fogColorTime * fogColorCount;
        fogColor[3] = fogColorStart[3] + (fogColorTarget[3] - fogColorStart[3]) / fogColorTime * fogColorCount;
        if (fogColorTime == fogColorCount) {
            fogColor[0] = fogColorTarget[0];
            fogColor[1] = fogColorTarget[1];
            fogColor[2] = fogColorTarget[2];
            fogColor[3] = fogColorTarget[3];
            isFogColorMove = 0;
        }
        fogColorCount++;
    }
    if (isFogOfsMove == 1) {
        fogOfs = fogOfsStart + (fogOfsTarget - fogOfsStart) / fogOfsTime * fogOfsCount;
        if (fogOfsTime == fogOfsCount) {
            fogOfs = fogOfsTarget;
            isFogOfsMove = 0;
        }
        fogOfsCount++;
    }
}

int cWorldLight::SetPointLight(int priority, f32 *pos, f32 range, f32 *color, f32 power)
{
    int i;
    int j;
    int no = -1;
    POINT_LIGHT_SLOT *slot;
    LIGHT_DATA *data;

    for (i = 0; i < POINT_LIGHT_MAX; i++) {
        if (pointLight[i].isUse == 0) {
            no = i;
            pointLight[i].priority = priority;
            goto set; /* a free slot: no other light has to be replaced */
        }
    }
    /* A slip: if the first light is the one to replace, no stays -1 and nothing is set. */
    slot = &pointLight[0];
    for (j = 1; j < POINT_LIGHT_MAX; j++) {
        if (slot->priority < pointLight[j].priority) {
            slot = &pointLight[j];
            no = j;
        }
    }
    if (no == -1)
        return no;
    slot->priority = priority;

set:
    data = &light[no + 1];
    data->pos[0] = pos[0];
    data->pos[1] = pos[1];
    data->pos[2] = pos[2];
    data->color[0] = color[0] * power;
    data->color[1] = color[1] * power;
    data->color[2] = color[2] * power;
    data->range = range;
    return no;
}

void cWorldLight::KillPointLight(int no)
{
    pointLight[no].isUse = 0;
    pointLight[no].priority = -1;

    LIGHT_DATA *data = &light[no];
    data->color[0] = 0.0f;
    data->color[1] = 0.0f;
    data->color[2] = 0.0f;
}

void cWorldLight::LightMatSet(MTX lightMat, MTX color, MTX world, f32 *pos, f32 *ambient)
{
    VEC lightDir[LIGHT_NUM];
    VEC lightColor[LIGHT_NUM];
    MTX inverse;
    VEC ambientColor;

    sceVu0InversMatrix(inverse, world);
    lightMat[3][3] = 1.0f;
    for (int i = LIGHT_NUM; i != 0; i--) {
        f32 rate;

        capVu0SubVectorXYZ(lightDir[i - 1], pos, light[i - 1].pos);
        if (light[i - 1].kind == LIGHT_DATA::KIND_POINT) {
            rate = lightDir[i - 1][0] * lightDir[i - 1][0] + lightDir[i - 1][1] * lightDir[i - 1][1] +
                   lightDir[i - 1][2] * lightDir[i - 1][2];
            lightMat[3][i - 1] = light[i - 1].power / (light[i - 1].range * light[i - 1].range);
            rate = 1.0f - rate / (light[i - 1].range * light[i - 1].range);
            if (rate < 0.0f)
                rate = 0.0f;
        } else {
            rate = 1.0f;
        }
        sceVu0ScaleVectorXYZ(lightColor[i - 1], light[i - 1].color, rate);
        sceVu0Normalize(lightDir[i - 1], lightDir[i - 1]);
        sceVu0ApplyMatrix(lightDir[i - 1], inverse[0], lightDir[i - 1]);
    }
    sceVu0NormalLightMatrix(lightMat, lightDir[0], lightDir[1], lightDir[2]);
    sceVu0MulVector(ambientColor, ambChr[0], ambient);
    sceVu0LightColorMatrix(color, lightColor[0], lightColor[1], lightColor[2], ambientColor);
}

void cWorldLight::LightMatSetPL(MTX lightMat, MTX color, MTX world, f32 *pos, f32 *ambient, int no)
{
    LIGHT_DATA *own = chrLight[no];
    VEC lightDir[LIGHT_NUM];
    VEC lightColor[LIGHT_NUM];
    MTX inverse;
    VEC ambientColor;

    if (own == NULL)
        return;
    if (no == CHR_ITEM) {
        copyVec(own->pos, pos);
        own->color[0] = 1.3f;
        own->color[1] = 1.3f;
        own->color[2] = 1.3f;
        own->pos[0] += 50.0f;
    }
    sceVu0InversMatrix(inverse, world);
    lightMat[3][3] = 1.0f;
    memcpy(&own[1], &light[1], sizeof(LIGHT_DATA) * (LIGHT_NUM - 1));
    for (int i = LIGHT_NUM; i != 0; i--) {
        f32 rate;

        capVu0SubVectorXYZ(lightDir[i - 1], pos, own[i - 1].pos);
        if (own[i - 1].kind == LIGHT_DATA::KIND_POINT) {
            rate = lightDir[i - 1][0] * lightDir[i - 1][0] + lightDir[i - 1][1] * lightDir[i - 1][1] +
                   lightDir[i - 1][2] * lightDir[i - 1][2];
            lightMat[3][i - 1] = own[i - 1].power / (own[i - 1].range * own[i - 1].range);
            rate = 1.0f - rate / (own[i - 1].range * own[i - 1].range);
            if (rate < 0.0f)
                rate = 0.0f;
        } else {
            rate = 1.0f;
        }
        sceVu0ScaleVectorXYZ(lightColor[i - 1], own[i - 1].color, rate);
        sceVu0Normalize(lightDir[i - 1], lightDir[i - 1]);
        sceVu0ApplyMatrix(lightDir[i - 1], inverse[0], lightDir[i - 1]);
    }
    sceVu0NormalLightMatrix(lightMat, lightDir[0], lightDir[1], lightDir[2]);
    sceVu0MulVector(ambientColor, ambChr[no], ambient);
    sceVu0LightColorMatrix(color, lightColor[0], lightColor[1], lightColor[2], ambientColor);
}

void cWorldLight::LightMatSetItem(MTX lightMat, MTX color, MTX world, f32 *pos, f32 *ambient, int no)
{
    LIGHT_DATA *own = chrLight[CHR_ITEM];
    VEC lightDir[LIGHT_NUM];
    VEC lightColor[LIGHT_NUM];
    MTX inverse;
    VEC ambientColor;

    if (own == NULL)
        return;
    copyVec(own->pos, pos);
    own->pos[0] += pos_tbl[no][0] * 0.1f;
    own->pos[2] += pos_tbl[no][1] * 0.1f;
    own->color[0] = 1.3f;
    own->color[1] = 1.3f;
    own->color[2] = 1.3f;
    sceVu0InversMatrix(inverse, world);
    lightMat[3][3] = 1.0f;
    memcpy(&own[1], &light[1], sizeof(LIGHT_DATA) * (LIGHT_NUM - 1));
    for (int i = LIGHT_NUM; i != 0; i--) {
        f32 rate;

        capVu0SubVectorXYZ(lightDir[i - 1], pos, own[i - 1].pos);
        if (own[i - 1].kind == LIGHT_DATA::KIND_POINT) {
            rate = lightDir[i - 1][0] * lightDir[i - 1][0] + lightDir[i - 1][1] * lightDir[i - 1][1] +
                   lightDir[i - 1][2] * lightDir[i - 1][2];
            lightMat[3][i - 1] = own[i - 1].power / (own[i - 1].range * own[i - 1].range);
            rate = 1.0f - rate / (own[i - 1].range * own[i - 1].range);
            if (rate < 0.0f)
                rate = 0.0f;
        } else {
            rate = 1.0f;
        }
        sceVu0ScaleVectorXYZ(lightColor[i - 1], own[i - 1].color, rate);
        sceVu0Normalize(lightDir[i - 1], lightDir[i - 1]);
        sceVu0ApplyMatrix(lightDir[i - 1], inverse[0], lightDir[i - 1]);
    }
    sceVu0NormalLightMatrix(lightMat, lightDir[0], lightDir[1], lightDir[2]);
    sceVu0MulVector(ambientColor, ambChr[CHR_ITEM], ambient);
    sceVu0LightColorMatrix(color, lightColor[0], lightColor[1], lightColor[2], ambientColor);
}

void cWorldLight::LightMatSetScrOld(MTX lightMat, MTX color, MTX world, f32 *pos, f32 *ambient)
{
    VEC lightDir[LIGHT_NUM];
    VEC lightColor[LIGHT_NUM];
    MTX inverse;
    VEC ambientColor;

    Set_bg_mode(1, cut->bgColor[0], cut->bgColor[1], cut->bgColor[2]);
    sceVu0InversMatrix(inverse, world);
    lightMat[3][3] = 1.0f;
    for (int i = LIGHT_NUM; i != 0; i--) {
        capVu0SubVectorXYZ(lightDir[i - 1], pos, light[i - 1].pos);
        lightMat[3][i - 1] = light[i - 1].power / (light[i - 1].range * light[i - 1].range);
        copyVec(lightColor[i - 1], light[i - 1].color);
    }
    /* a slip: x of the second and the third light minus y and z of the position */
    lightMat[0][0] = light[0].pos[0] - pos[0];
    lightMat[1][0] = light[0].pos[1] - pos[1];
    lightMat[2][0] = light[0].pos[2] - pos[2];
    lightMat[0][1] = light[1].pos[0] - pos[1];
    lightMat[1][1] = light[1].pos[1] - pos[1];
    lightMat[2][1] = light[1].pos[2] - pos[2];
    lightMat[0][2] = light[2].pos[0] - pos[2];
    lightMat[1][2] = light[2].pos[1] - pos[1];
    lightMat[2][2] = light[2].pos[2] - pos[2];
    lightMat[0][3] = 1.0f;
    lightMat[1][3] = 1.0f;
    lightMat[2][3] = 1.0f;
    lightMat[3][3] = 1.0f;
    sceVu0MulVector(ambientColor, cut->ambient, ambient);
    sceVu0LightColorMatrix(color, lightColor[0], lightColor[1], lightColor[2], ambientColor);
}

void cWorldLight::PrepareWorldLightScr()
{
    VEC lightColor[LIGHT_NUM] = { { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, { 1.0f, 1.0f, 1.0f, 1.0f } };
    VEC ambient = { 1.0f, 1.0f, 1.0f, 1.0f };
    VEC ambientColor;

    Set_bg_mode(1, cut->bgColor[0], cut->bgColor[1], cut->bgColor[2]);
    sceVu0MulVector(ambientColor, ambScr, ambient);
    sceVu0LightColorMatrix(scrColor, lightColor[0], lightColor[1], lightColor[2], ambientColor);
}

void cWorldLight::LightMatSetScr(f32 (*dir)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos)
{
    copyMtx(color, scrColor);
}

int cWorldLight::LightLitSet(u32 adr)
{
    if (adr == 0)
        return 0;
    file = (LIGHT_FILE *)adr;
    LightCutSet(0);
    return 1;
}

int cWorldLight::LightLitSetDB()
{
    for (int i = 0; i < CHR_MAX; i++)
        chrLight[i] = light;
    return 1;
}

int cWorldLight::LightLitSetPL(u32 adr, int no)
{
    if (adr == 0)
        return 0;
    chrLight[no] = (LIGHT_DATA *)(adr + 0x10); /* after the header of the file */
    return 1;
}

void cWorldLight::ResetToInitAmb()
{
    copyVec(ambScr, cut->ambient);
    isAmbScrMove = 0;
    for (int i = 0; i < CHR_MAX; i++) {
        copyVec(ambChr[i], cut->ambient);
        isAmbChrMove[i] = 0;
    }
}

void cWorldLight::ResetToInitAmbScr()
{
    copyVec(ambScr, cut->ambient);
    isAmbScrMove = 0;
}

void cWorldLight::ResetToInitAmbChr()
{
    for (int i = 0; i < CHR_MAX; i++) {
        copyVec(ambChr[i], cut->ambient);
        isAmbChrMove[i] = 0;
    }
}

void cWorldLight::ResetToInitFogOfs()
{
    fogOfs = 0.0f;
    isFogOfsMove = 0;
}

void cWorldLight::ResetToInitFogOfs(int time)
{
    SetFogOfs(-fogOfs, time);
}

void cWorldLight::GetInitAmbScr(f32 *color)
{
    copyVec(color, cut->ambient);
}

void cWorldLight::GetInitAmbChr(f32 *color)
{
    copyVec(color, cut->ambient);
}

void cWorldLight::GetAmbScrNow(f32 *color)
{
    copyVec(color, ambScr);
}

void cWorldLight::GetAmbChrNow(f32 *color, int no)
{
    copyVec(color, ambChr[no]);
}

void cWorldLight::SetAmbScr(f32 *color)
{
    copyVec(ambScr, color);
}

void cWorldLight::SetAmbChr(f32 *color, int no)
{
    copyVec(ambChr[no], color);
}

void cWorldLight::SetAmbScr(f32 *color, int time)
{
    if (time != 0) {
        isAmbScrMove = 1;
        ambScrTime = time;
        ambScrCount = 0;
    }
    copyVec(ambScrStart, ambScr);
    copyVec(ambScrTarget, color);
}

void cWorldLight::SetAmbChr(f32 *color, int no, int time)
{
    if (time != 0) {
        ambChrTime[no] = time;
        isAmbChrMove[no] = 1;
        ambChrCount[no] = 0;
    }
    copyVec(ambChrStart[no], ambChr[no]);
    copyVec(ambChrTarget[no], color);
}

void cWorldLight::SetFogCol(u8 r, u8 g, u8 b, int time)
{
    if (time != 0) {
        isFogColorMove = 1;
        fogColorTime = time;
        fogColorCount = 0;
    }
    fogColorStart[0] = fogColor[0];
    fogColorStart[1] = fogColor[1];
    fogColorStart[2] = fogColor[2];
    fogColorTarget[0] = r;
    fogColorTarget[1] = g;
    fogColorTarget[2] = b;
}

void cWorldLight::SetFogOfs(f32 ofs, int time)
{
    if (time != 0) {
        isFogOfsMove = 1;
        fogOfsTime = time;
        fogOfsCount = 0;
    }
    fogOfsStart = fogOfs;
    fogOfsTarget = ofs;
}

void cWorldLight::ResetToInitFog()
{
    fogColor[0] = cut->fogColor[0];
    fogColor[1] = cut->fogColor[1];
    fogColor[2] = cut->fogColor[2];
    isFogColorMove = 0;
}

void cWorldLight::GetInitFog(u8 *r, u8 *g, u8 *b)
{
    *r = cut->fogColor[0];
    *g = cut->fogColor[1];
    *b = cut->fogColor[2];
}

void cWorldLight::GetFogNow(u8 *r, u8 *g, u8 *b)
{
    *r = fogColor[0];
    *g = fogColor[1];
    *b = fogColor[2];
}

void cWorldLight::LightCutSet(int no)
{
    cut = (LIGHT_CUT *)((u8 *)file + file->cutOffset[no]);
    light = (LIGHT_DATA *)(cut + 1);
    if (!Flg_ck(Sys.sysFlag, SYS_LOADING))
        Set_bg_mode(1, cut->bgColor[0], cut->bgColor[1], cut->bgColor[2]);
    ResetToInitAmb();
    ResetToInitFog();
}
