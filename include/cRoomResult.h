#ifndef CROOMRESULT_H
#define CROOMRESULT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "global.h"
#include "SSWk.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* What a battle has brought. */
class cRoomResult : public cIdBase
{
public:
    enum STEP
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_SCORE = 2,
        STEP_EXIT = 3,
        STEP_RELEASE = 4
    };
    enum
    {
        WORK_MAX = 253,
        BG_MAX = 12,
        ORDER_NONE = 0xFF, /* ends orderNow */
        SHAKE_MAX = 5
    };

    cRoomResult();
    virtual ~cRoomResult();
    virtual int execute();
    virtual void init();
    int CheckTAKEDA();
    virtual void main();
    void score_main();
    void move();
    void score_move();
    void LetterAlphaTransaction();
    void Correct_TotalScorePos();
    int SearchTargetLevel();
    f32 Setup1stExpBar(u32, u8);
    void Setup_Cursor_Pos(u8, f32, f32); /* return type ? */
    void exit();
    int CheckMissionAccomplishment();
    int CheckExtraStage(u16);
    virtual void release();
    void move_ss_work();
    void ss_w_setup_init_data();
    void ss_w_transcation(SSWk *);
    void ss_w_SetCenter(SSWk *);
    void ss_w_get_UV(SSWk *, VEC &);
    void ss_w_set_UV(SSWk *, VEC &);
    void ss_w_get_XYWH(SSWk *, VEC &);
    void ss_w_set_XYWH(SSWk *, VEC &);
    void ss_w_DrawOff(u8, u16);
    void ss_w_DrawOn(u8, u16);
    void ss_w_update(u8, u16);
    void ss_w_Release(u8, u16);
    void ss_w_Poly(cLoadID &, SSWk *);
    void ss_w_SetTex(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type02(SSWk *);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void Setup_ItemUV(u16, u8);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    int move_XY(SSWk *);
    void ss_auto_repeat();
    int Substitution_Tex(u8, u32, u32);
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void Setup_ScoreContents();
    int CheckSPIetmCombination();
    void SetupTresure();
    void SetupTresureDetail(u8, u8, u8);
    int CheckITEMUnlock(u8);
    int DecideTresureType00(u16, u8);
    void SetupItemStatus();
    int move_item_cursor();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    int move_widthXY(SSWk *);
    void CheckWeaponLV();
    void CheckItemLV();
    void UpdateClearData();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        exitStep = 0;
        isAborted = 1;
    }

    int step;                      /* 0x530: STEP */
    u8 exitStep;                   /* 0x534: of release() */
    u8 exitSubStep;                /* 0x535: of exit() */
    u8 moveStep;                   /* 0x536 */
    u8 field_0x537[9];
    SSWk work[WORK_MAX];           /* 0x540 */
    BGWk bg[BG_MAX];               /* 0xE2A0 */
    cIdPoly4F *poly4F[1];          /* 0xE6F0: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];          /* 0xE6F4 */
    cIdPoly4FT *poly4FT[250];      /* 0xE6F8 */
    cIdPoly4GT *poly4GT[1];        /* 0xEAE0 */
    u8 workNum;                    /* 0xEAE4 */
    u8 orderNext[WORK_MAX];        /* 0xEAE5: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];         /* 0xEBE2: and in this one */
    u8 *orderNowPos;               /* 0xECE0 */
    u8 *orderNextPos;              /* 0xECE4 */
    cLoadID loadId;                /* 0xECE8 */
    u16 padRepeat;                 /* 0xEE8C: as JOY_WORK::repeat, with the stick */
    u8 padRepeatStep;              /* 0xEE8E */
    s8 padRepeatTimer;             /* 0xEE8F */
    int field_0xee90[8];           /* 0xEE90 */
    u8 field_0xeeb0[0x12];
    s16 timer;                     /* 0xEEC2 */
    u8 field_0xeec4[0xC];
    cShake shake[SHAKE_MAX];       /* 0xEED0 */
    ShakeParam shakeParam;         /* 0xF150 */
    u8 field_0xf190[0x8C];         /* 0xF190 */
    int field_0xf21c;              /* 0xF21C */
    int field_0xf220;              /* 0xF220 ? */
    int field_0xf224;              /* 0xF224 ? */
    f32 addExp;                    /* 0xF228: experience that still comes on top */
    int field_0xf22c;              /* 0xF22C ? */
    f32 field_0xf230;              /* 0xF230 */
    f32 field_0xf234;              /* 0xF234 */
    u8 field_0xf238;               /* 0xF238 ? */
    u8 field_0xf239;               /* 0xF239 */
    u8 field_0xf23a[0x2];          /* 0xF23A */
    f32 field_0xf23c;              /* 0xF23C ? */
    f32 field_0xf240;              /* 0xF240 ? */
    f32 expBarScale;               /* 0xF244: width of the bar for one point of experience */
    SSBlackOut blackOut;           /* 0xF248 */
    u8 field_0xf25c[4];
    f32 field_0xf260;              /* 0xF260 ? */
    f32 field_0xf264;              /* 0xF264 ? */
    u8 field_0xf268[0x8];          /* 0xF268 */
    f32 field_0xf270;              /* 0xF270 ? */
    u8 field_0xf274[352];          /* 0xF274 ?: 22 of 0x10 bytes, float first in each */
    u8 field_0xf3d4[0xE];          /* 0xF3D4 */
    u8 pauseAction;                /* 0xF3E2: SS_PAUSE_ACTION */
    u8 pauseStep;                  /* 0xF3E3 */
    f32 pauseAlpha;                /* 0xF3E4 */
    u8 field_0xf3e8[8];
    f32 field_0xf3f0;              /* 0xF3F0: GUESS: the line of a list that is chosen */
    u8 field_0xf3f4[8];
    JOY_WORK pad;                  /* 0xF3FC: the first controller */
    u8 field_0xf450;               /* 0xF450 */
    u8 field_0xf451;               /* 0xF451 */
    u16 field_0xf452;              /* 0xF452 */
    int field_0xf454;              /* 0xF454 */
    int field_0xf458;              /* 0xF458 */
    SSLetterFade letterFade;       /* 0xF45C */
    u8 field_0xf464;               /* 0xF464 */
    u8 field_0xf465;               /* 0xF465 */
    u8 field_0xf466;               /* 0xF466 */
    u8 field_0xf467;               /* 0xF467 */
    u8 field_0xf468[116];          /* 0xF468 ?: 29 of 0x4 bytes, u8 first in each */
    u8 field_0xf4dc[32];           /* 0xF4DC */
    int field_0xf4fc;              /* 0xF4FC */
    int field_0xf500;              /* 0xF500 */
    int field_0xf504;              /* 0xF504 */
    int field_0xf508;              /* 0xF508 */
    u8 field_0xf50c[0x4];          /* 0xF50C */
    int field_0xf510;              /* 0xF510 */
    u8 field_0xf514;               /* 0xF514 */
    u8 field_0xf515[0x3];          /* 0xF515 */
    int field_0xf518;              /* 0xF518 */
    int field_0xf51c;              /* 0xF51C */
    int field_0xf520;              /* 0xF520 */
    int field_0xf524;              /* 0xF524 */
    u8 field_0xf528;               /* 0xF528 */
    u8 field_0xf529[0x3];          /* 0xF529 */
    int field_0xf52c;              /* 0xF52C */
    u8 field_0xf530;               /* 0xF530 */
    u8 field_0xf531[0x3];          /* 0xF531 */
    int field_0xf534;              /* 0xF534 ? */
    u8 field_0xf538[0x4];          /* 0xF538 */
    int field_0xf53c;              /* 0xF53C ? */
    int field_0xf540;              /* 0xF540 */
    int field_0xf544;              /* 0xF544 */
    int field_0xf548;              /* 0xF548 ? */
    u8 field_0xf54c[32];           /* 0xF54C */
    u16 field_0xf56c;              /* 0xF56C ? */
    u16 field_0xf56e;              /* 0xF56E ? */
    u8 field_0xf570;               /* 0xF570 */
    u8 field_0xf571;               /* 0xF571 */
    u8 field_0xf572[80];           /* 0xF572 ? */
    u8 field_0xf5c2[6];            /* 0xF5C2 ? */
    u8 field_0xf5c8;               /* 0xF5C8 */
    u8 field_0xf5c9[0x1];          /* 0xF5C9 */
    u16 field_0xf5ca;              /* 0xF5CA ? */
    u16 field_0xf5cc[5];           /* 0xF5CC ? */
    u16 field_0xf5d6;              /* 0xF5D6 ? */
    u8 field_0xf5d8[0xA];          /* 0xF5D8 */
    u16 field_0xf5e2;              /* 0xF5E2 ? */
    u16 field_0xf5e4[5];           /* 0xF5E4 ? */
    u16 field_0xf5ee[18];          /* 0xF5EE ? */
    u16 field_0xf612;              /* 0xF612 ? */
    int field_0xf614;              /* 0xF614 */
    int field_0xf618;              /* 0xF618 */
    u8 isAborted;                  /* 0xF61C: the voice goes too */
    u8 field_0xf61d;               /* 0xF61D */
    u8 field_0xf61e[0x2];          /* 0xF61E */
    /* size 0xF620 */
};

#endif
