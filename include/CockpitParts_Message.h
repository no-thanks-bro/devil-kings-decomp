#ifndef COCKPITPARTS_MESSAGE_H
#define COCKPITPARTS_MESSAGE_H

#include "types.h"
#include "cCockpitParts.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "sub_mori.h"
#include "vec.h"

class MsgPageInfo;
struct TEX;
class cIdPoly4FT;

class cCockpit_CharactorMessage : public cCockpitParts
{
public:
    cCockpit_CharactorMessage();
    virtual ~cCockpit_CharactorMessage();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    int getFaceTex(u32, TEX *);
    void PopMessage(u32);
    int isUseVoiceEffect(const MsgPageInfo *);
    int playTalkVoice(const MsgPageInfo *);
    int isPlayingTalkVoice(s16, s16, bool);
    void act_PopMessage();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 7; }
    virtual int getWorkSize() { return 2224; }
    void setDrawMessage(bool a) { drawMessage = a; }

    u8 field_0x120[0xF0];    /* 0x120 */
    PolyData field_0x210;    /* 0x210 */
    PolyData field_0x2a0;    /* 0x2A0 */
    PolyData field_0x330;    /* 0x330 */
    PolyData field_0x3c0;    /* 0x3C0 */
    PolyData field_0x450;    /* 0x450 */
    PolyData field_0x4e0;    /* 0x4E0 */
    PolyData field_0x570;    /* 0x570 */
    VEC workDataPtr;         /* 0x600 ? */
    u8 field_0x610[0x10];    /* 0x610 */
    VEC field_0x620;         /* 0x620 ? */
    u8 field_0x630[0x100];   /* 0x630 */
    Action3 field_0x730;     /* 0x730 */
    u8 field_0x7a0[0x70];    /* 0x7A0 */
    Action3 field_0x810;     /* 0x810 */
    Action3 field_0x880;     /* 0x880 */
    Action3 field_0x8f0;     /* 0x8F0 */
    u8 field_0x960[0x250];   /* 0x960 */
    u8 field_0xbb0[768];     /* 0xBB0 ?: 48 of 0x10 bytes, float first in each */
    cIdPoly4F field_0xeb0;   /* 0xEB0 */
    cIdPoly4FT *field_0xf90; /* 0xF90 */
    cIdPoly4FT *field_0xf94; /* 0xF94 */
    cIdPoly4FT *field_0xf98; /* 0xF98 */
    u8 field_0xf9c[0x4];     /* 0xF9C */
    VEC field_0xfa0;         /* 0xFA0 ? */
    VEC field_0xfb0;         /* 0xFB0 ? */
    VEC field_0xfc0[5];      /* 0xFC0 ? */
    VEC field_0x1010;        /* 0x1010 ? */
    VEC field_0x1020;        /* 0x1020 ? */
    u8 field_0x1030[0x50];   /* 0x1030 */
    void *field_0x1080;      /* 0x1080 */
    u8 field_0x1084[0x4];    /* 0x1084 */
    s16 field_0x1088;        /* 0x1088 */
    u16 field_0x108a;        /* 0x108A ? */
    s16 field_0x108c;        /* 0x108C ? */
    s16 field_0x108e;        /* 0x108E ? */
    s16 field_0x1090;        /* 0x1090 ? */
    u8 field_0x1092[0x2];    /* 0x1092 */
    int field_0x1094;        /* 0x1094 ? */
    int drawMessage;         /* 0x1098 */
    f32 field_0x109c;        /* 0x109C ? */
    /* size 0x10A0 or more */
};

class cCockpit_TacticsMessage : public cCockpitParts
{
public:
    cCockpit_TacticsMessage();
    virtual ~cCockpit_TacticsMessage();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void PopMessage(u32);
    void act_PopMessage();
    virtual void move();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 304; }
    void setDrawMessage(bool a) { drawMessage = a; }

    u8 field_0x120[0x40];    /* 0x120 */
    PolyData field_0x160;    /* 0x160 */
    VEC field_0x1f0;         /* 0x1F0 ? */
    u8 field_0x200[0x20];    /* 0x200 */
    f32 field_0x220;         /* 0x220 */
    u8 field_0x224[0x5C];    /* 0x224 */
    VEC field_0x280;         /* 0x280 ? */
    u8 field_0x290[0x20];    /* 0x290 */
    f32 field_0x2b0;         /* 0x2B0 */
    u8 field_0x2b4[0x5C];    /* 0x2B4 */
    Action3 workDataPtr;     /* 0x310 */
    Action3 field_0x380;     /* 0x380 */
    f32 field_0x3f0;         /* 0x3F0 ? */
    f32 field_0x3f4;         /* 0x3F4 ? */
    u8 field_0x3f8[0x8];     /* 0x3F8 */
    f32 field_0x400;         /* 0x400 */
    u8 field_0x404[0xC];     /* 0x404 */
    u8 field_0x410[48];      /* 0x410 ?: 3 of 0x10 bytes, float first in each */
    cIdPoly4FT *field_0x440; /* 0x440 */
    cIdPoly4FT *field_0x444; /* 0x444 */
    void *field_0x448;       /* 0x448 */
    u16 field_0x44c;         /* 0x44C ? */
    s16 field_0x44e;         /* 0x44E */
    f32 field_0x450;         /* 0x450 ? */
    int drawMessage;         /* 0x454 ? */
    /* size 0x460 or more */
};

class cActSetEffect
{
public:
    void move(); /* return type ? */
    void setEffect(u32, f32 *, u8);
    void resetEffect(u32, f32 *, u8);
    void endEffect();

    cActionCtrl field_0x00; /* 0x000 */
    int field_0x14;         /* 0x014 */
    u8 field_0x18[0x8];     /* 0x018 */
    f32 field_0x20;         /* 0x020 */
    u8 field_0x24[0xC];     /* 0x024 */
    s8 field_0x30;          /* 0x030 */
    u8 field_0x31[0xF];     /* 0x031 */
    /* size 0x40 or more */
};

#endif
