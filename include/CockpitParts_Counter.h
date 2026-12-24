#ifndef COCKPITPARTS_COUNTER_H
#define COCKPITPARTS_COUNTER_H

#include "types.h"
#include "cCockpitParts.h"
#include "cEnemyHuman.h"
#include "cIdObject.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct BlurWork;
class cCockpit;
class cIdPoly4FT;

/* One of the places where the trail of a number has been. */
struct BlurWork
{
    VEC xywh; /* 0x00: as in PolyData */
    VEC rot;  /* 0x10: only z is set */
    /* size 0x20 */
};

class cCockpit_ComboCounter : public cCockpitParts
{
public:
    cCockpit_ComboCounter();
    virtual ~cCockpit_ComboCounter();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void initCallEffectFlag();
    void release();
    virtual void move();
    int act_FrameIn();
    int act_FrameOut();
    int act_Flip();
    void act_FlipFlash();
    void act_FlipEffect();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 2; }
    virtual int getWorkSize() { return 656; }

    u8 field_0x120[0x80];    /* 0x120 */
    PolyData field_0x1a0;    /* 0x1A0 */
    VEC field_0x230;         /* 0x230 ? */
    u8 field_0x240[0x10];    /* 0x240 */
    int field_0x250;         /* 0x250 ? */
    u8 field_0x254[0xC];     /* 0x254 */
    f32 field_0x260;         /* 0x260 */
    u8 field_0x264[0x5C];    /* 0x264 */
    f32 workDataPtr;         /* 0x2C0 ? */
    f32 field_0x2c4;         /* 0x2C4 ? */
    f32 field_0x2c8;         /* 0x2C8 ? */
    f32 field_0x2cc;         /* 0x2CC ? */
    int field_0x2d0;         /* 0x2D0 ? */
    u8 field_0x2d4[0xC];     /* 0x2D4 */
    Action3 field_0x2e0;     /* 0x2E0 */
    Action3 field_0x350;     /* 0x350 */
    Action3 field_0x3c0;     /* 0x3C0 */
    Action3 field_0x430;     /* 0x430 */
    f32 field_0x4a0;         /* 0x4A0 */
    u8 field_0x4a4[0xC];     /* 0x4A4 */
    f32 field_0x4b0;         /* 0x4B0 */
    u8 field_0x4b4[0xC];     /* 0x4B4 */
    f32 field_0x4c0;         /* 0x4C0 */
    f32 field_0x4c4;         /* 0x4C4 */
    f32 field_0x4c8;         /* 0x4C8 ? */
    f32 field_0x4cc;         /* 0x4CC ? */
    f32 field_0x4d0;         /* 0x4D0 ? */
    u8 field_0x4d4[0xC];     /* 0x4D4 */
    Action3 field_0x4e0;     /* 0x4E0 */
    int field_0x550;         /* 0x550 */
    int field_0x554;         /* 0x554 */
    int field_0x558;         /* 0x558 ? */
    int field_0x55c;         /* 0x55C ? */
    int field_0x560;         /* 0x560 ? */
    u8 field_0x564[0x14];    /* 0x564 */
    f32 field_0x578;         /* 0x578 */
    f32 field_0x57c;         /* 0x57C */
    f32 field_0x580;         /* 0x580 */
    u8 field_0x584[0xC];     /* 0x584 */
    int field_0x590;         /* 0x590 ? */
    f32 field_0x594;         /* 0x594 */
    f32 field_0x598;         /* 0x598 */
    u8 field_0x59c[0x4];     /* 0x59C */
    f32 field_0x5a0;         /* 0x5A0 */
    u8 field_0x5a4[0xC];     /* 0x5A4 */
    int field_0x5b0;         /* 0x5B0 */
    cDrawNumber field_0x5b4; /* 0x5B4 */
    cDrawNumber field_0x60c; /* 0x60C */
    cIdPoly4FT *field_0x664; /* 0x664 */
    /* size 0x670 or more */
};

class cCockpit_KillCounter : public cCockpitParts
{
public:
    cCockpit_KillCounter();
    virtual ~cCockpit_KillCounter();
    void init();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void release();
    virtual void move();
    void act_Flip();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 2; }
    virtual int getWorkSize() { return 608; }

    u8 field_0x120[0x28];    /* 0x120 */
    Action3 *field_0x148;    /* 0x148 */
    Action3 *field_0x14c;    /* 0x14C */
    int field_0x150;         /* 0x150 */
    u8 field_0x154[0xC];     /* 0x154 */
    PolyData field_0x160;    /* 0x160 */
    PolyData field_0x1f0;    /* 0x1F0 */
    f32 workDataPtr;         /* 0x280 ? */
    f32 field_0x284;         /* 0x284 ? */
    f32 field_0x288;         /* 0x288 ? */
    f32 field_0x28c;         /* 0x28C ? */
    int field_0x290;         /* 0x290 ? */
    u8 field_0x294[0x1CC];   /* 0x294 */
    f32 field_0x460;         /* 0x460 */
    u8 field_0x464[0xC];     /* 0x464 */
    f32 field_0x470;         /* 0x470 */
    u8 field_0x474[0xC];     /* 0x474 */
    f32 field_0x480;         /* 0x480 */
    f32 field_0x484;         /* 0x484 */
    f32 field_0x488;         /* 0x488 ? */
    f32 field_0x48c;         /* 0x48C ? */
    f32 field_0x490;         /* 0x490 ? */
    f32 field_0x494;         /* 0x494 ? */
    u8 field_0x498[0x8];     /* 0x498 */
    ShakeParam field_0x4a0;  /* 0x4A0 */
    f32 field_0x4e0;         /* 0x4E0 */
    f32 field_0x4e4;         /* 0x4E4 */
    u8 field_0x4e8[0x8];     /* 0x4E8 */
    f32 field_0x4f0;         /* 0x4F0 */
    u8 field_0x4f4[0xC];     /* 0x4F4 */
    int field_0x500;         /* 0x500 */
    cDrawNumber field_0x504; /* 0x504 */
    cIdPoly4FT *field_0x55c; /* 0x55C */
    cShake field_0x560;      /* 0x560 */
    cShake field_0x5e0[4];   /* 0x5E0 */
    cShake field_0x7e0;      /* 0x7E0 */
    int field_0x860;         /* 0x860 */
    int field_0x864[4];      /* 0x864 ? */
    int field_0x874;         /* 0x874 */
    u8 field_0x878[0x8];     /* 0x878 */
    /* size 0x880 or more */
};

class cCockpit_ItemCounter : public cCockpitParts
{
public:
    cCockpit_ItemCounter();
    virtual ~cCockpit_ItemCounter();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void init();
    void act_NumberUVUpdate();
    void showNumbers(int);
    void hideNumbers();
    void release();
    virtual void move();
    void move_Item();
    void move_Number();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void update();
    virtual void *getPolyDataPtr() { return (void *)&field_0x150; }
    virtual void *getWorkDataPtr() { return (void *)&workDataPtr; }
    virtual int getPolyNum() { return 6; }
    virtual int getWorkSize() { return 416; }
    inline int getItemCount_now(); /* inline, not written yet */
    inline int getItemCount_pre(); /* inline, not written yet */

    u8 field_0x120[0x14];    /* 0x120 */
    cIdPoly4FT *field_0x134; /* 0x134 */
    cIdPoly4FT *field_0x138; /* 0x138 */
    cIdPoly4FT *field_0x13c; /* 0x13C */
    cIdPoly4FT *field_0x140; /* 0x140 */
    cIdPoly4FT *field_0x144; /* 0x144 */
    u8 field_0x148[0x8];     /* 0x148 */
    PolyData field_0x150;    /* 0x150 */
    PolyData field_0x1e0;    /* 0x1E0 */
    PolyData field_0x270;    /* 0x270 */
    PolyData field_0x300;    /* 0x300 */
    PolyData field_0x390;    /* 0x390 */
    PolyData field_0x420;    /* 0x420 */
    TEX workDataPtr;         /* 0x4B0: the start of the work data, getWorkSize() bytes */
    u8 field_0x4d0[0x180];   /* 0x4D0 */
    f32 field_0x650;         /* 0x650 */
    u8 field_0x654[0xC];     /* 0x654 */
    f32 field_0x660;         /* 0x660 */
    u8 field_0x664[0xC];     /* 0x664 */
    VEC field_0x670;         /* 0x670 ? */
    VEC field_0x680;         /* 0x680 ? */
    int field_0x690;         /* 0x690 */
    int field_0x694;         /* 0x694 */
    /* size 0x6A0 or more */
};

class cCockpit_GetItem : public cCockpitParts
{
public:
    cCockpit_GetItem();
    virtual ~cCockpit_GetItem();
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    virtual void move();
    void act_GetItem();
    virtual void idle();
    void setPop(s16);
    int setItemResouce(s16, TEX **, TEX **, Action3 **, Action3 **, f32 *, f32 *);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 3; }
    virtual int getWorkSize() { return 1360; }

    u8 field_0x120[0x30];    /* 0x120 */
    PolyData field_0x150;    /* 0x150 */
    PolyData field_0x1e0;    /* 0x1E0 */
    PolyData field_0x270;    /* 0x270 */
    u8 field_0x300[0x520];   /* 0x300 */
    f32 field_0x820;         /* 0x820 ? */
    f32 field_0x824;         /* 0x824 ? */
    f32 field_0x828;         /* 0x828 ? */
    f32 field_0x82c;         /* 0x82C ? */
    f32 field_0x830;         /* 0x830 ? */
    f32 field_0x834;         /* 0x834 ? */
    f32 field_0x838;         /* 0x838 ? */
    f32 field_0x83c;         /* 0x83C ? */
    u8 field_0x840[0x10];    /* 0x840 */
    cIdPoly4FT *field_0x850; /* 0x850 */
    cIdPoly4FT *field_0x854; /* 0x854 */
    s16 field_0x858;         /* 0x858 */
    u8 field_0x85a[0x6];     /* 0x85A */
    f32 field_0x860;         /* 0x860 */
    f32 field_0x864;         /* 0x864 ? */
    u8 field_0x868[0x8];     /* 0x868 */
    int field_0x870;         /* 0x870 */
    u8 field_0x874[0xC];     /* 0x874 */
    /* size 0x880 or more */
};

class cExpPacket
{
public:
    cExpPacket();
    ~cExpPacket();
    void set(s16, int, Action3 *);
    int move();

    cActionCtrl field_0x00; /* 0x000 */
    cDrawNumber field_0x14; /* 0x014 */
    int field_0x6c;         /* 0x06C */
    s16 field_0x70;         /* 0x070 */
    u8 field_0x72[0x2];     /* 0x072 */
    int field_0x74;         /* 0x074 */
    Action3 *field_0x78;    /* 0x078 */
    /* size 0x7C or more */
};

class cCockpit_ExpCounter : public cCockpitParts
{
public:
    cCockpit_ExpCounter();
    virtual ~cCockpit_ExpCounter();
    void setExp(u32);
    void init();
    virtual void setPolyDefault();
    virtual void setUpdateFlag();
    void release();
    void move_main();
    virtual void move();
    void act_Flip();
    void act_ExpPacket();
    virtual void idle();
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 5; }
    virtual int getWorkSize() { return 1248; }

    u8 field_0x120[0x20];       /* 0x120 */
    PolyData field_0x140;       /* 0x140 */
    PolyData field_0x1d0;       /* 0x1D0 */
    u8 field_0x260[0x94];       /* 0x260 */
    cExpPacket field_0x2f4[2];  /* 0x2F4 */
    u8 field_0x3ec[0x24];       /* 0x3EC */
    f32 workDataPtr;            /* 0x410 ? */
    f32 field_0x414;            /* 0x414 ? */
    f32 field_0x418;            /* 0x418 ? */
    f32 field_0x41c;            /* 0x41C ? */
    int field_0x420;            /* 0x420 ? */
    u8 field_0x424[0x15C];      /* 0x424 */
    Action3 field_0x580;        /* 0x580 */
    u8 field_0x5f0[0xE0];       /* 0x5F0 */
    VEC field_0x6d0;            /* 0x6D0 ? */
    u8 field_0x6e0[0x10];       /* 0x6E0 */
    f32 field_0x6f0;            /* 0x6F0 ? */
    f32 field_0x6f4;            /* 0x6F4 ? */
    u8 field_0x6f8[0x10C];      /* 0x6F8 */
    f32 field_0x804;            /* 0x804 ? */
    f32 field_0x808;            /* 0x808 ? */
    int field_0x80c;            /* 0x80C ? */
    Action3 field_0x810;        /* 0x810 */
    Action3 field_0x880;        /* 0x880 */
    f32 field_0x8f0;            /* 0x8F0 */
    f32 field_0x8f4;            /* 0x8F4 */
    u8 field_0x8f8[0x8];        /* 0x8F8 */
    f32 field_0x900;            /* 0x900 */
    u8 field_0x904[0xC];        /* 0x904 */
    f32 field_0x910;            /* 0x910 */
    u8 field_0x914[0xC];        /* 0x914 */
    int field_0x920;            /* 0x920 */
    int field_0x924;            /* 0x924 */
    cDrawNumber field_0x928;    /* 0x928 */
    cIdPoly4FT *field_0x980;    /* 0x980 */
    f32 field_0x984;            /* 0x984 ? */
    f32 field_0x988;            /* 0x988 ? */
    cQue field_0x98c;           /* 0x98C */
    cQue field_0xb94;           /* 0xB94 */
    cExpPacket field_0xd9c;     /* 0xD9C */
    cExpPacket field_0xe18[4];  /* 0xE18 */
    cExpPacket field_0x1008;    /* 0x1008 */
    cExpPacket field_0x1084;    /* 0x1084 */
    cExpPacket field_0x1100[2]; /* 0x1100 */
    cExpPacket field_0x11f8;    /* 0x11F8 */
    /* size 0x1280 or more */
};

class cComboEffectItem
{
public:
    cComboEffectItem();
    ~cComboEffectItem();
    void init(cIdObject *, cCockpit *, cTexManager *);
    void release();
    void start(u32);
    void move();
    int move_SlashLine();
    int move_Combo1();
    int move_ComboEffect();
    int move_ComboHitEffect();
    int move_Inmortal_start();
    int move_Inmortal_end();
    int move_Inmortal_move();
    int move_Inmortal_eff();
    int move_Inmortal();
    int move_Combo2();
    void end();
    void update();
    void setUpdateFlag();
    void show();
    void hide();
    void drawOn();
    void drawOff();
    /* GUESS: the whole trail begins where the number is now. */
    void resetBlur(int time)
    {
        BlurWork work;

        blurTime = time;
        copyVec(work.xywh, field_0x110.xywh);
        work.rot[2] = field_0x110.rot[2];
        blur.fill(work);
    }

    cIdObject *field_0x00;             /* 0x000 */
    cCockpit *field_0x04;              /* 0x004 */
    cTexManager *field_0x08;           /* 0x008 ? */
    int field_0x0c;                    /* 0x00C */
    cActionCtrl field_0x10;            /* 0x010 */
    cActionCtrl field_0x24;            /* 0x024 */
    cActionCtrl field_0x38;            /* 0x038 */
    cActionCtrl field_0x4c;            /* 0x04C */
    cActionCtrl field_0x60;            /* 0x060 */
    void *field_0x74;                  /* 0x074 ? */
    void *field_0x78;                  /* 0x078 */
    void *field_0x7c;                  /* 0x07C */
    PolyData field_0x80;               /* 0x080 */
    PolyData field_0x110;              /* 0x110 */
    PolyData field_0x1a0;              /* 0x1A0 */
    PolyData field_0x230;              /* 0x230 */
    Action3 *field_0x2c0;              /* 0x2C0 */
    Action3 *field_0x2c4;              /* 0x2C4 */
    Action3 *field_0x2c8;              /* 0x2C8 */
    Action3 *field_0x2cc;              /* 0x2CC */
    Action3 *field_0x2d0;              /* 0x2D0 */
    Action3 *field_0x2d4;              /* 0x2D4 */
    Action3 *field_0x2d8;              /* 0x2D8 */
    Action3 *field_0x2dc;              /* 0x2DC */
    cIdPoly4FT *field_0x2e0;           /* 0x2E0 */
    cIdPoly4FT *field_0x2e4;           /* 0x2E4 */
    cIdPoly4FT *field_0x2e8;           /* 0x2E8 */
    cIdPoly4FT *field_0x2ec;           /* 0x2EC */
    cIdPoly4FT *field_0x2f0[2];        /* 0x2F0 */
    cIdPoly4FT *field_0x2f8;           /* 0x2F8 */
    cRingBuffer<BlurWork> blur;        /* 0x2FC */
    int blurTime;                      /* 0x30C */
    int field_0x310;                   /* 0x310 */
    u8 field_0x314[0xC];               /* 0x314 */
    /* size 0x320 or more */
};

class cCockpit_ComboEffect : public cCockpitParts
{
public:
    cCockpit_ComboEffect();
    virtual ~cCockpit_ComboEffect();
    void init();
    virtual void setUpdateFlag();
    virtual void setPolyDefault();
    void setActionDefault();
    void release();
    virtual void move();
    virtual void idle();
    void startComboEffect(u32);
    virtual void show();
    virtual void hide();
    virtual void *getPolyDataPtr();
    virtual void *getWorkDataPtr();
    virtual void update();
    virtual int getPolyNum() { return 0; }
    virtual int getWorkSize() { return 1; }

    u8 field_0x120[0x10];            /* 0x120 */
    cComboEffectItem field_0x130;    /* 0x130 */
    cComboEffectItem field_0x450[2]; /* 0x450 */
    cComboEffectItem field_0xa90;    /* 0xA90 */
    /* size 0xDB0 or more */
};

#endif
