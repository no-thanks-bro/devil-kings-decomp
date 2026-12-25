#ifndef CWORLDLIGHT_H
#define CWORLDLIGHT_H

#include "types.h"
#include "vec.h"

/* One light of a file */
struct LIGHT_DATA
{
    enum
    {
        KIND_POINT = 0 /* gets weaker with the distance */
    };

    VEC pos;     /* 0x00 */
    VEC color;   /* 0x10 */
    int field_0x20; /* 0x20: not used, 0 in every file */
    int kind;    /* 0x24 */
    f32 range;   /* 0x28 */
    f32 power;   /* 0x2C */
}; /* size 0x30 */

/* The light of a scene; three LIGHT_DATA follow it. */
struct LIGHT_CUT
{
    int lightNum;   /* 0x00: 3 in every file, nothing reads it */
    int field_0x04[2]; /* 0x04: not used, 0 in every file */
    u8 bgColor[4];  /* 0x0C */
    VEC ambient;    /* 0x10 */
    u8 fogMax;      /* 0x20: 255 = there is no fog up to fogNear; with less everything lies deeper in it */
    u8 field_0x21[3]; /* 0x21: not used, 0 in every file */
    u8 fogColor[4]; /* 0x24 */
    f32 fogNear;    /* 0x28 */
    f32 fogFar;     /* 0x2C */
    int field_0x30; /* 0x30: not used, 0 in every file */
    /* GUESS: a second fog; nothing reads it, and the files have its two distances the other way round than cWorldLight() */
    u8 fog2Color[4]; /* 0x34 */
    f32 fog2Near;    /* 0x38: in most files 7140; cWorldLight() sets -20 */
    f32 fog2Far;     /* 0x3C: in most files -20; cWorldLight() sets 7140 */
}; /* size 0x40 */

/* The file of the lights of a room */
struct LIGHT_FILE
{
    char id[4];       /* 0x00: "LIT", in two files nothing */
    int field_0x04;   /* 0x04: not used, 0 in every file */
    u32 cutOffsetOfs; /* 0x08: where cutOffset stands, 16 in every file; nothing reads it */
    int field_0x0c;   /* 0x0C: not used, 0 in every file */
    u32 cutOffset[1]; /* 0x10: of each LIGHT_CUT, from the start of the file */
};

/* The light of the scenery and the characters, and the fog. */
class cWorldLight
{
public:
    enum
    {
        CHR_MAX = 23,        /* characters with a light and an ambient colour of their own */
        CHR_ITEM = 10,       /* the items that lie on the ground */
        CHR_MODEL = 15,      /* the models of the effects and the moving ones of the scenery */
        POINT_LIGHT_MAX = 2, /* SetPointLight() */
        LIGHT_NUM = 3
    };

    /* a light of SetPointLight(); it lies in the first ones of the cut */
    struct POINT_LIGHT_SLOT
    {
        int isUse;    /* 0x0: never set, so that a new light always takes the first place */
        int priority; /* 0x4 */
    };

    cWorldLight();
    ~cWorldLight();
    void Reset();
    void CalcFog();
    void initGameBgColor();
    void Move();
    /* Gives the number of the light. */
    int SetPointLight(int priority, f32 *pos, f32 range, f32 *color, f32 power);
    /* no: of the light in the cut, one more than what SetPointLight() gives. */
    void KillPointLight(int no);
    /* The matrices for a model at pos: the directions of the lights, and their colours with the ambient one. */
    void LightMatSet(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient);
    /* The same with the light and the ambient colour of the character no. */
    void LightMatSetPL(MTX light, MTX color, MTX world, f32 *pos, f32 *ambient, int no);
    /* For an item; no: 0 to 127, the light goes round it. */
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
    /* Moves it to the same distance on the other side, not to 0: a mistake of the game, SetFogOfs() takes the end itself. */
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
    /* The near end of the fog moves to ofs behind its place in the file, step by step in time frames. */
    void SetFogOfs(f32 ofs, int time);
    void ResetToInitFog();
    void GetInitFog(u8 *r, u8 *g, u8 *b);
    void GetFogNow(u8 *r, u8 *g, u8 *b);
    void LightCutSet(int no);

    LIGHT_FILE *file;                            /* 0x000 */
    LIGHT_CUT *cut;                              /* 0x004: the one in use */
    LIGHT_DATA *light;                           /* 0x008 */
    u8 initFile[0x10];                           /* 0x00C: these three are used as long as there is no file */
    LIGHT_CUT initCut;                           /* 0x020 */
    LIGHT_DATA initLight;                        /* 0x060 */
    POINT_LIGHT_SLOT pointLight[POINT_LIGHT_MAX]; /* 0x090 */
    LIGHT_DATA *chrLight[CHR_MAX];               /* 0x0A0 */
    /* The colour of the fog goes from start to target in time frames. */
    int fogColorTime;                            /* 0x0FC */
    int isFogColorMove;                          /* 0x100 */
    int fogColorCount;                           /* 0x104 */
    u8 fogColorTarget[4];                        /* 0x108 */
    u8 fogColorStart[4];                         /* 0x10C */
    u8 fogColor[4];                              /* 0x110: red, green, blue */
    VEC ambScrTarget;                            /* 0x120: the ambient colours, in the same way */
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
    f32 fogOfs;                                  /* 0x6C4: the near end of the fog moves by it */
    f32 fogOfsStart;                             /* 0x6C8 */
    f32 fogOfsTarget;                            /* 0x6CC */
    int fogOfsTime;                              /* 0x6D0 */
    int fogOfsCount;                             /* 0x6D4 */
    int field_0x6d8;                             /* 0x6D8: only set to 0 */
    f32 fogA;                                    /* 0x6DC: the fog of a vertex is fogA + fogB / its distance, */
    f32 fogB;                                    /* 0x6E0: from 255 = none to 0 = only the colour of the fog */
    MTX scrColor;                                /* 0x6F0: of the scenery, PrepareWorldLightScr() makes it */
}; /* size 0x730 */

extern cWorldLight WorldLight;

/* A circle with the radius 50 */
extern f32 pos_tbl[128][2];

#endif
