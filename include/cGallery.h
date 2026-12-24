#ifndef CGALLERY_H
#define CGALLERY_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"

class cIdPoly4FT;

/* Movies and music that were seen and heard. */
class cGallery : public cIdBase
{
public:
    enum GALLERY_R0
    {
        GALLERY_R0_0
    };

    enum GALLERY_R1
    {
        GALLERY_R1_0
    };

    enum GALLERY_R2
    {
        GALLERY_R2_0
    };

    cGallery();
    virtual ~cGallery();
    virtual int execute();
    virtual void init();
    virtual void main();
    virtual void release();
    virtual void toRelease();
    void move();
    void get_Joy();
    void set_JoyTime();
    void Gallery_Default();
    void Gallery_Profile();
    void Draw_Infomation();
    void Draw_RealTimeTexture(u32);
    void load_RealTimeTexture_2();
    void get_Realtime_TexNumber(s8 *);
    void set_moveIllust(s8, u8);
    void move_Illust();
    int change_pos(u16, f32, f32);
    void Draw_Illust(u16);
    void set_Illust();
    void Gallery_Movie();
    void Gallery_Music();
    void reset_effect_music();
    void effect_music();
    void Gallery_Stage();
    int load_RealTimeTexture(u32, u32, u32, int);
    void Ya_On(u32);
    void set_Prof_Voice();
    void set_Prof_Waku_2();
    void set_Prof_Waku();
    void set_Prof_One();
    void set_Prof_Chara();
    void set_Prof_Extra();
    void change_Draw_Profile();
    void change_Draw_Movie();
    void change_Draw_Music();
    void change_Draw_Stage();
    void set_BarPos(u32, f32);
    void get_Stat(s8, s8 *, s8, s8, s8);
    void start_BGM(u32, u32);
    int stop_BGM(u32);
    void set_BlackOut();
    int move_BlackOut();
    void reset_BlackOut(); /* return type ? */
    void set_BlackIn();
    int move_BlackIn();
    int get_VoiceId(s8);
    void Msg_Init_Chara();
    void Msg_Init(u32);
    int move_Polygon(u32);
    void move_alpha(cIdPoly4FT *, f32 &);
    int stop_Voice();
    int fadeout_Voice();
    int ck_PlayingVoice();
    void set_PolyAlpha();
    int move_PolyAlpha(u32);
    int move_PolyAlpha2(u32);
    int check_LockProfile(s8);
    int check_CursolStop(s8);
    int get_CharaId(u32);
    int Gallery_CheckClearStage(u32);
    int CheckMusicGallery(u32);
    int CheckClearEveryone();
    int CheckClearPL(u32);
    inline int check_Joy(u16); /* inline, not written yet */
    void change_routine_2(GALLERY_R2 a) { field_0x538 = a; }
    void change_routine_1(GALLERY_R1 a)
    {
        field_0x534 = a;
        field_0x538 = 0;
    }
    void change_routine_0(GALLERY_R0 a)
    {
        field_0x530 = a;
        field_0x534 = 0;
        field_0x538 = 0;
    }

    int field_0x530;                 /* 0x530 */
    int field_0x534;                 /* 0x534 */
    int field_0x538;                 /* 0x538 */
    int field_0x53c;                 /* 0x53C */
    u8 field_0x540;                  /* 0x540 */
    s8 field_0x541;                  /* 0x541 */
    s8 field_0x542;                  /* 0x542 ? */
    s8 field_0x543;                  /* 0x543 ? */
    s8 field_0x544;                  /* 0x544 ? */
    s8 field_0x545;                  /* 0x545 */
    u8 field_0x546;                  /* 0x546 */
    u8 field_0x547;                  /* 0x547 ? */
    u8 field_0x548;                  /* 0x548 */
    u8 field_0x549;                  /* 0x549 ? */
    s8 field_0x54a;                  /* 0x54A ? */
    s8 field_0x54b;                  /* 0x54B ? */
    s8 field_0x54c;                  /* 0x54C */
    u8 field_0x54d[0x1];             /* 0x54D */
    u8 field_0x54e;                  /* 0x54E ? */
    u8 field_0x54f;                  /* 0x54F ? */
    u16 field_0x550;                 /* 0x550 */
    u16 field_0x552;                 /* 0x552 */
    u16 field_0x554;                 /* 0x554 */
    s16 field_0x556;                 /* 0x556 ? */
    int field_0x558;                 /* 0x558 ? */
    int field_0x55c;                 /* 0x55C */
    f32 field_0x560;                 /* 0x560 */
    int field_0x564;                 /* 0x564 */
    int field_0x568;                 /* 0x568 */
    int field_0x56c;                 /* 0x56C */
    int field_0x570;                 /* 0x570 */
    int field_0x574;                 /* 0x574 */
    int field_0x578;                 /* 0x578 */
    int field_0x57c;                 /* 0x57C ? */
    u16 field_0x580;                 /* 0x580 */
    u16 field_0x582;                 /* 0x582 */
    u16 field_0x584;                 /* 0x584 */
    u16 field_0x586;                 /* 0x586 ? */
    u16 field_0x588;                 /* 0x588 ? */
    u16 field_0x58a;                 /* 0x58A ? */
    u16 field_0x58c;                 /* 0x58C ? */
    u16 field_0x58e;                 /* 0x58E ? */
    u16 field_0x590;                 /* 0x590 */
    u16 field_0x592;                 /* 0x592 ? */
    u16 field_0x594;                 /* 0x594 ? */
    u16 field_0x596;                 /* 0x596 */
    cLoadID field_0x598;             /* 0x598 */
    cAsyncLoadRTManager field_0x73c; /* 0x73C */
    u8 field_0xa84[0xC];             /* 0xA84 */
    PolyData field_0xa90;            /* 0xA90 */
    s8 field_0xb20;                  /* 0xB20 */
    s8 field_0xb21[7];               /* 0xB21 */
    s8 field_0xb28;                  /* 0xB28 */
    s8 field_0xb29;                  /* 0xB29 ? */
    s8 field_0xb2a;                  /* 0xB2A ? */
    s8 field_0xb2b;                  /* 0xB2B */
    s8 field_0xb2c;                  /* 0xB2C */
    u8 field_0xb2d[0x1B];            /* 0xB2D */
    int field_0xb48;                 /* 0xB48 */
    u8 field_0xb4c[0x4];             /* 0xB4C */
    f32 field_0xb50;                 /* 0xB50 */
    f32 field_0xb54;                 /* 0xB54 */
    f32 field_0xb58;                 /* 0xB58 */
    cIdPoly4FT *field_0xb5c;         /* 0xB5C */
    cIdPoly4FT *field_0xb60;         /* 0xB60 */
    cIdObject *field_0xb64;          /* 0xB64 */
    cIdObject *field_0xb68;          /* 0xB68 ? */
    cIdObject *field_0xb6c;          /* 0xB6C ? */
    cIdObject *field_0xb70;          /* 0xB70 ? */
    cIdObject *field_0xb74[4];       /* 0xB74 ? */
    cIdObject *field_0xb84;          /* 0xB84 */
    cIdObject *field_0xb88;          /* 0xB88 */
    cIdObject *field_0xb8c;          /* 0xB8C ? */
    cIdObject *field_0xb90;          /* 0xB90 */
    cIdPoly4FT *field_0xb94;         /* 0xB94 */
    cIdPoly4FT *field_0xb98;         /* 0xB98 */
    cIdObject *field_0xb9c;          /* 0xB9C ? */
    cIdObject *field_0xba0;          /* 0xBA0 ? */
    cIdPoly4FT *field_0xba4;         /* 0xBA4 */
    cIdPoly4FT *field_0xba8;         /* 0xBA8 ? */
    cIdPoly4FT *field_0xbac;         /* 0xBAC */
    u8 field_0xbb0[0x4];             /* 0xBB0 */
    cIdPoly4FT *field_0xbb4[4];      /* 0xBB4 ? */
    cIdObject *field_0xbc4;          /* 0xBC4 */
    cIdObject *field_0xbc8;          /* 0xBC8 */
    cIdObject *field_0xbcc;          /* 0xBCC */
    cIdObject *field_0xbd0;          /* 0xBD0 */
    cIdObject *field_0xbd4;          /* 0xBD4 */
    cIdObject *field_0xbd8;          /* 0xBD8 */
    cIdPoly4FT *field_0xbdc;         /* 0xBDC */
    cIdPoly4FT *field_0xbe0;         /* 0xBE0 */
    cIdPoly4FT *field_0xbe4;         /* 0xBE4 */
    cIdObject *field_0xbe8;          /* 0xBE8 */
    cIdObject *field_0xbec;          /* 0xBEC */
    cIdObject *field_0xbf0;          /* 0xBF0 */
    cIdObject *field_0xbf4;          /* 0xBF4 */
    cIdObject *field_0xbf8;          /* 0xBF8 ? */
    cIdObject *field_0xbfc;          /* 0xBFC ? */
    cIdObject *field_0xc00;          /* 0xC00 ? */
    cIdObject *field_0xc04;          /* 0xC04 ? */
    u8 field_0xc08[0x10];            /* 0xC08 */
    cIdPoly4FT *field_0xc18;         /* 0xC18 */
    cIdObject *field_0xc1c;          /* 0xC1C ? */
    cIdPoly4FT *field_0xc20;         /* 0xC20 ? */
    cIdObject *field_0xc24;          /* 0xC24 */
    cIdObject *field_0xc28;          /* 0xC28 ? */
    u8 field_0xc2c[0x30];            /* 0xC2C */
    cIdObject *field_0xc5c;          /* 0xC5C */
    f32 field_0xc60;                 /* 0xC60 */
    u8 field_0xc64[0xC];             /* 0xC64 */
    f32 field_0xc70;                 /* 0xC70 */
    int field_0xc74;                 /* 0xC74 ? */
    int field_0xc78;                 /* 0xC78 ? */
    f32 field_0xc7c;                 /* 0xC7C */
    /* size 0xC80 */
};

#endif
