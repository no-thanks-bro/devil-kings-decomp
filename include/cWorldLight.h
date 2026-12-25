#ifndef CWORLDLIGHT_H
#define CWORLDLIGHT_H

#include "types.h"
#include "vec.h"

/* A light in the light file */
struct LIGHT_DATA
{
    enum
    {
        KIND_POINT = 0 /* a point light: weaker with the distance */
    };

    VEC pos;     /* 0x00 */
    VEC color;   /* 0x10 */
    int field_0x20; /* 0x20: not used, 0 in every file */
    int kind;    /* 0x24 */
    f32 range;   /* 0x28 */
    f32 power;   /* 0x2C */
}; /* size 0x30 */

/* The lighting of a scene; three LIGHT_DATA follow it. */
struct LIGHT_CUT
{
    int lightNum;   /* 0x00: 3 in every file; never read */
    int field_0x04[2]; /* 0x04: not used, 0 in every file */
    u8 bgColor[4];  /* 0x0C */
    VEC ambient;    /* 0x10 */
    u8 fogMax;      /* 0x20: the largest visibility: 255 = no fog up to fogNear, a lower value adds fog everywhere */
    u8 field_0x21[3]; /* 0x21: not used, 0 in every file */
    u8 fogColor[4]; /* 0x24 */
    f32 fogNear;    /* 0x28 */
    f32 fogFar;     /* 0x2C */
    int field_0x30; /* 0x30: not used, 0 in every file */
    /* A second fog, never read. A cut that is not filled in has the same values here as in the first fog. */
    u8 fog2Color[4]; /* 0x34 */
    f32 fog2Near;    /* 0x38: 8000 or 7140 in almost every cut; cWorldLight() sets -20 */
    f32 fog2Far;     /* 0x3C: -20 in almost every cut; cWorldLight() sets 7140 */
}; /* size 0x40 */

/* The light file of a room */
struct LIGHT_FILE
{
    char id[4];       /* 0x00: "LIT", empty in two files */
    int field_0x04;   /* 0x04: not used, 0 in every file */
    u32 cutOffsetOfs; /* 0x08: offset of cutOffset, 16 in every file; never read */
    int field_0x0c;   /* 0x0C: not used, 0 in every file */
    u32 cutOffset[1]; /* 0x10: offset of each LIGHT_CUT from the start of the file */
};

/* The light of the scenery and the characters, and the fog. */
class cWorldLight
{
public:
    enum
    {
        CHR_MAX = 23,        /* characters with a light and an ambient colour of their own */
        CHR_ITEM = 10,       /* the items on the ground */
        CHR_MODEL = 15,      /* models of the effects and movable scenery */
        POINT_LIGHT_MAX = 2, /* SetPointLight() */
        LIGHT_NUM = 3
    };

    /* a light of SetPointLight(); it replaces one of the first lights of the cut */
    struct POINT_LIGHT_SLOT
    {
        int isUse;    /* 0x0: never set, so a new light always takes the first slot */
        int priority; /* 0x4 */
    };

    cWorldLight();
    ~cWorldLight();
    void Reset();
    void CalcFog();
    void initGameBgColor();
    void Move();
    /* Returns the number of the light. */
    int SetPointLight(int priority, f32 *pos, f32 range, f32 *color, f32 power);
    /* no: index of the light in the cut, one more than the return value of SetPointLight(). */
    void KillPointLight(int no);
    /* Calculates the matrices for a model at pos: light directions, and light colours with the ambient colour. */
    void LightMatSet(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient);
    /* The same with the light and ambient colour of character no. */
    void LightMatSetPL(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient, int no);
    /* The same for an item; no: 0 to 127, the position of the light on a circle around it. */
    void LightMatSetItem(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient, int no);
    void LightMatSetScrOld(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient);
    void PrepareWorldLightScr();
    /* The same for the scenery. */
    void LightMatSetScr(f32 (*dir)[4], f32 (*color)[4], f32 (*world)[4], f32 *pos);
    int LightLitSet(u32 adr);
    int LightLitSetDB();
    int LightLitSetPL(u32 adr, int no);
    void ResetToInitAmb();
    void ResetToInitAmbScr();
    void ResetToInitAmbChr();
    void ResetToInitFogOfs();
    /* Moves the fog to -fogOfs instead of 0. A slip: SetFogOfs() expects the target value, not a difference. */
    void ResetToInitFogOfs(int time);
    void GetInitAmbScr(f32 *color);
    void GetInitAmbChr(f32 *color);
    void GetAmbScrNow(f32 *color);
    void GetAmbChrNow(f32 *color, int no);
    void SetAmbScr(f32 *color);
    void SetAmbChr(f32 *color, int no);
    void SetAmbScr(f32 *color, int time);
    void SetAmbChr(f32 *color, int no, int time);
    void SetFogCol(u8 r, u8 g, u8 b, int time);
    /* Moves the near end of the fog to ofs relative to its value in the file, over time frames. */
    void SetFogOfs(f32 ofs, int time);
    void ResetToInitFog();
    void GetInitFog(u8 *r, u8 *g, u8 *b);
    void GetFogNow(u8 *r, u8 *g, u8 *b);
    void LightCutSet(int no);

    LIGHT_FILE *file;                            /* 0x000 */
    LIGHT_CUT *cut;                              /* 0x004: the current lighting */
    LIGHT_DATA *light;                           /* 0x008 */
    u8 initFile[0x10];                           /* 0x00C: this and the next two members are the defaults without a file */
    LIGHT_CUT initCut;                           /* 0x020 */
    LIGHT_DATA initLight;                        /* 0x060 */
    POINT_LIGHT_SLOT pointLight[POINT_LIGHT_MAX]; /* 0x090 */
    LIGHT_DATA *chrLight[CHR_MAX];               /* 0x0A0 */
    /* The colour of the fog changes from start to target in time frames. */
    int fogColorTime;                            /* 0x0FC */
    int isFogColorMove;                          /* 0x100 */
    int fogColorCount;                           /* 0x104 */
    u8 fogColorTarget[4];                        /* 0x108 */
    u8 fogColorStart[4];                         /* 0x10C */
    u8 fogColor[4];                              /* 0x110: red, green, blue */
    VEC ambScrTarget;                            /* 0x120: the ambient colours, changed in the same way */
    VEC ambChrTarget[CHR_MAX];                   /* 0x130 */
    VEC ambScrStart;                             /* 0x2A0 */
    VEC ambChrStart[CHR_MAX];                    /* 0x2B0 */
    VEC ambScr;                                  /* 0x420 */
    VEC ambChr[CHR_MAX];                         /* 0x430 */
    int isAmbScrMove;                            /* 0x5A0 */
    int isAmbChrMove[CHR_MAX];                   /* 0x5A4 */
    int ambScrTime;                              /* 0x600 */
    int ambChrTime[CHR_MAX];                     /* 0x604 */
    int ambScrCount;                             /* 0x660 */
    int ambChrCount[CHR_MAX];                    /* 0x664 */
    int isFogOfsMove;                            /* 0x6C0 */
    f32 fogOfs;                                  /* 0x6C4: offset of the near end of the fog */
    f32 fogOfsStart;                             /* 0x6C8 */
    f32 fogOfsTarget;                            /* 0x6CC */
    int fogOfsTime;                              /* 0x6D0 */
    int fogOfsCount;                             /* 0x6D4 */
    int field_0x6d8;                             /* 0x6D8: only set to 0 */
    f32 fogA;                                    /* 0x6DC: the visibility of a vertex is fogA + fogB / its distance, */
    f32 fogB;                                    /* 0x6E0: from 255 = no fog to 0 = only the fog colour */
    MTX scrColor;                                /* 0x6F0: light colours of the scenery, set by PrepareWorldLightScr() */
}; /* size 0x730 */

extern cWorldLight WorldLight;

/* A circle with the radius 50 */
extern f32 pos_tbl[128][2];

#endif
