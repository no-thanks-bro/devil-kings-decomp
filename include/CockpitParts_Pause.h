#ifndef COCKPITPARTS_PAUSE_H
#define COCKPITPARTS_PAUSE_H

#include "types.h"
#include "cCockpitParts.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct PolyData;
class cIdObject;
class cLoadID;
class cTexManager;

class cCockpit_Pause : public cCockpitParts
{
public:
    cCockpit_Pause();
    virtual ~cCockpit_Pause();
    int setPause();
    int isEndPause();
    void init(cLoadID *);
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void setIDPoly(cLoadID *);
    void release();
    virtual void move();
    void init_Pause();
    void move_Fade();
    void move_Fade_end();
    void init_Menu();
    void move_Menu();
    void update_Option();
    void init_Option();
    void move_Option();
    void init_Confirm();
    void _draw_Confirm();
    void move_Confirm();
    void end_Pause();
    void move_Cursor();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 1; }
    virtual int getWorkSize() { return 1; }
    int isSelectBackTitle() { return selectBackTitle; }

    u8 field_0x120[0x94];     /* 0x120 */
    f32 field_0x1b4;          /* 0x1B4 */
    int field_0x1b8;          /* 0x1B8 */
    int selectBackTitle;      /* 0x1BC */
    VEC field_0x1c0;          /* 0x1C0 ? */
    int field_0x1d0;          /* 0x1D0 */
    f32 field_0x1d4;          /* 0x1D4 */
    int field_0x1d8;          /* 0x1D8 ? */
    f32 field_0x1dc;          /* 0x1DC */
    f32 field_0x1e0;          /* 0x1E0 */
    cIdPolyGroup field_0x1e4; /* 0x1E4 ? */
    cIdObject *field_0x238;   /* 0x238 */
    void *field_0x23c;        /* 0x23C */
    cIdObject *field_0x240;   /* 0x240 */
    cIdPolyGroup field_0x244; /* 0x244 ? */
    void *field_0x298;        /* 0x298 */
    void *field_0x29c;        /* 0x29C */
    void *field_0x2a0;        /* 0x2A0 */
    void *field_0x2a4;        /* 0x2A4 */
    void *field_0x2a8;        /* 0x2A8 */
    cIdObject *field_0x2ac;   /* 0x2AC */
    void *field_0x2b0;        /* 0x2B0 */
    void *field_0x2b4;        /* 0x2B4 */
    void *field_0x2b8;        /* 0x2B8 */
    void *field_0x2bc;        /* 0x2BC */
    void *field_0x2c0;        /* 0x2C0 */
    cIdPolyGroup field_0x2c4; /* 0x2C4 ? */
    void *field_0x318;        /* 0x318 ? */
    void *field_0x31c;        /* 0x31C */
    void *field_0x320;        /* 0x320 */
    void *field_0x324;        /* 0x324 */
    void *field_0x328;        /* 0x328 */
    cIdPolyGroup field_0x32c; /* 0x32C ? */
    void *field_0x380;        /* 0x380 */
    void *field_0x384;        /* 0x384 */
    void *field_0x388;        /* 0x388 */
    cSelectList field_0x38c;  /* 0x38C */
    cSelectList field_0x61c;  /* 0x61C */
    cSelectList field_0x8ac;  /* 0x8AC */
    cSelectList *field_0xb3c; /* 0xB3C */
    cIdPolyGroup field_0xb40; /* 0xB40 ? */
    u8 field_0xb94[0x18C];    /* 0xB94 */
    cIdPolyGroup field_0xd20; /* 0xD20 ? */
    u8 field_0xd74[0x18C];    /* 0xD74 */
    cIdPolyGroup field_0xf00; /* 0xF00 ? */
    /* size 0xF60 or more */
};

class cBlockBar
{
public:
    cBlockBar();
    ~cBlockBar();
    void init(bool, cTexManager *);
    void setPolyTemplete(const PolyData *, const PolyData *);
    void setOffset(f32, f32, f32);
    void setBlock(int);

    void *field_0x00[21];    /* 0x000 ? */
    cIdObject *field_0x54;   /* 0x054 ? */
    int field_0x58[9];       /* 0x058 ? */
    cIdObject *field_0x7c;   /* 0x07C */
    int field_0x80[9];       /* 0x080 ? */
    cTexManager *field_0xa4; /* 0x0A4 ? */
    int field_0xa8;          /* 0x0A8 */
    u8 field_0xac[0x4];      /* 0x0AC */
    VEC field_0xb0;          /* 0x0B0 ? */
    VEC field_0xc0;          /* 0x0C0 ? */
    VEC field_0xd0;          /* 0x0D0 ? */
    u8 field_0xe0[96];       /* 0x0E0 ?: 3 of 0x20 bytes, tagVec first in each */
    f32 field_0x140;         /* 0x140 */
    f32 field_0x144;         /* 0x144 ? */
    u8 field_0x148[0x8];     /* 0x148 */
    VEC field_0x150;         /* 0x150 ? */
    VEC field_0x160;         /* 0x160 ? */
    u8 field_0x170[96];      /* 0x170 ?: 3 of 0x20 bytes, tagVec first in each */
    int field_0x1d0;         /* 0x1D0 ? */
    f32 field_0x1d4;         /* 0x1D4 */
    f32 field_0x1d8;         /* 0x1D8 */
    f32 field_0x1dc;         /* 0x1DC */
    /* size 0x1E0 or more */
};

class cIdPolyGroupe_Common
{
public:
    cIdPolyGroupe_Common();
    ~cIdPolyGroupe_Common();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdObject *field_0x54;   /* 0x054 */
    cIdObject *field_0x58;   /* 0x058 */
    cIdObject *field_0x5c;   /* 0x05C */
    /* size 0x60 or more */
};

class cIdPolyGroup_Menu
{
public:
    cIdPolyGroup_Menu();
    ~cIdPolyGroup_Menu();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdObject *field_0x54;   /* 0x054 */
    cIdObject *field_0x58;   /* 0x058 */
    cIdObject *field_0x5c;   /* 0x05C */
    cIdObject *field_0x60;   /* 0x060 */
    cIdObject *field_0x64;   /* 0x064 */
    cIdObject *field_0x68;   /* 0x068 */
    cIdObject *field_0x6c;   /* 0x06C */
    cIdObject *field_0x70;   /* 0x070 */
    cIdObject *field_0x74;   /* 0x074 */
    cIdObject *field_0x78;   /* 0x078 */
    cIdObject *field_0x7c;   /* 0x07C */
    /* size 0x80 or more */
};

class cIdPolyGroup_Option
{
public:
    cIdPolyGroup_Option();
    ~cIdPolyGroup_Option();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdObject *field_0x54;   /* 0x054 */
    cIdObject *field_0x58;   /* 0x058 */
    cIdObject *field_0x5c;   /* 0x05C */
    cIdObject *field_0x60;   /* 0x060 */
    cIdObject *field_0x64;   /* 0x064 */
    /* size 0x68 or more */
};

class cIdPolyGroup_Confirm
{
public:
    cIdPolyGroup_Confirm();
    ~cIdPolyGroup_Confirm();
    void init();
};

extern u8 f_SelectPosTable_menu[0x320]; /* 0x2A7760 ? */
extern u8 f_SelectPosTable_option[0x1D0]; /* 0x2A7A80 ? */
extern u8 f_SubSelectPos_Confirm[0x20]; /* 0x2A7C50 ? */
extern f32 f_TextMargin_Confirm[20]; /* 0x2A7C70 ? */

void TestVibration();
int GetPauseMapInfo(u32);

#endif
