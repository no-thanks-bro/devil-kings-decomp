#ifndef CWEAPONSELECT_H
#define CWEAPONSELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "SSWk.h"
#include "global.h"
#include "sub_id.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* The choice of weapon and items before a battle. */
class cWeaponSelect : public cIdBase
{
public:
    /* step */
    enum
    {
        STEP_INIT = 0,
        STEP_MAIN = 1,
        STEP_EXIT = 2,
        STEP_RELEASE = 3
    };
    enum
    {
        RELEASE_END = 99 /* moveStep when everything is given back */
    };
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step behind the end */
    };
    enum
    {
        ORDER_NONE = 0xFF, /* the end of orderNow[] */
        WORK_MAX = 253,
        BG_MAX = 12,
        LIST_ROW_MAX = 12, /* items on the screen at once */
        NUMBER_MAX = 30
    };
    /* places in work[] */
    enum WORK_NO
    {
        WORK_BUTTON_1 = 80, /* GUESS: what the buttons do */
        WORK_BUTTON_2 = 81,
        PART_NO_ALPHA = 123 /* its brightness stays as it is */
    };

    cWeaponSelect();
    virtual ~cWeaponSelect();
    virtual int execute();
    virtual void init();
    void move();
    virtual void main();
    void select_MENU();
    void select_MENU3();
    void select_TECH();
    void select_WEAPON();
    void select_ITEM();
    int CheckSameITEM();
    void DispITEM1stExplan();
    void select_YES_or_NO();
    void Setup_Cursor_Pos(u8, f32, f32); /* return type ? */
    void exit();
    int CheckMoviePlay();
    int CheckAnimePlay();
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
    void ss_w_Poly(cLoadID &, SSWk *);
    void ss_w_SetTex(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type02(SSWk *);
    int move_widthXY(SSWk *);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    void ss_w_prog_type53(SSWk *);
    int move_XY(SSWk *);
    void ss_auto_repeat();
    int Substitution_Tex(u8, u32, u32);
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void UpdateBarStatus(u8, u8);
    void SetupMoveBG(u8);
    void MovieControl();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    void SetupEffectAllOff();
    void Setup_1stTech(u16);
    void SetupDCButton();
    virtual void toRelease()
    {
        step = STEP_RELEASE;
        moveStep = 0;
        field_0x535 = 0;
        isStopEvent = 1;
    }

    int step;                                /* 0x530: STEP */
    u8 moveStep;                             /* 0x534 */
    u8 field_0x535;                          /* 0x535 */
    u8 routine[4];                           /* 0x536 */
    u8 field_0x53a[0x6];                     /* 0x53A */
    SSWk work[WORK_MAX];                     /* 0x540 */
    BGWk bg[BG_MAX];                         /* 0xE2A0 */
    SSWk field_0xe6f0;                       /* 0xE6F0 */
    cIdPoly4F *poly4F[1];                    /* 0xE7D0: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xE7D4 */
    cIdPoly4FT *poly4FT[250];                /* 0xE7D8 */
    cIdPoly4GT *poly4GT[1];                  /* 0xEBC0 */
    u8 workNum;                              /* 0xEBC4 */
    u8 orderNext[WORK_MAX];                  /* 0xEBC5: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xECC2: and in this one */
    u8 *orderNowPos;                         /* 0xEDC0 */
    u8 *orderNextPos;                        /* 0xEDC4 */
    cLoadID loadId;                          /* 0xEDC8 */
    u16 padRepeat;                           /* 0xEF6C: as JOY_WORK::repeat, with the stick */
    s8 padRepeatStep;                        /* 0xEF6E */
    s8 padRepeatTimer;                       /* 0xEF6F */
    int field_0xef70;              /* 0xEF70 ? */
    int field_0xef74;              /* 0xEF74 ? */
    int field_0xef78;              /* 0xEF78 */
    int field_0xef7c;              /* 0xEF7C */
    int field_0xef80;              /* 0xEF80 ? */
    int weaponCursor;                        /* 0xEF84 */
    int field_0xef88;              /* 0xEF88 */
    int field_0xef8c;              /* 0xEF8C ? */
    u8 field_0xef90[0xC];          /* 0xEF90 */
    int itemCursor;                          /* 0xEF9C: the item that the cursor stands on */
    u8 field_0xefa0[0x2];          /* 0xEFA0 */
    u16 field_0xefa2;              /* 0xEFA2 ? */
    u8 field_0xefa4;               /* 0xEFA4 */
    u8 field_0xefa5[0x3];          /* 0xEFA5 */
    int field_0xefa8;              /* 0xEFA8 */
    cDrawNumber number[NUMBER_MAX];          /* 0xEFAC */
    cDrawNumber field_0xf9fc;                /* 0xF9FC */
    cDrawNumber field_0xfa54;                /* 0xFA54 */
    u8 field_0xfaac[0x14];         /* 0xFAAC */
    SSBlackOut blackOut;                     /* 0xFAC0 */
    u8 field_0xfad4[0x18E];        /* 0xFAD4 */
    u8 pauseAction;                          /* 0xFC62: SS_PAUSE_ACTION */
    u8 pauseStep;                            /* 0xFC63 */
    f32 pauseAlpha;                          /* 0xFC64 */
    u8 field_0xfc68[0x8];          /* 0xFC68 */
    int itemTop;                             /* 0xFC70: the first item of the list on the screen */
    u8 field_0xfc74;               /* 0xFC74 */
    u8 field_0xfc75;               /* 0xFC75 */
    u8 field_0xfc76[0x2];          /* 0xFC76 */
    int field_0xfc78;              /* 0xFC78 */
    int field_0xfc7c;              /* 0xFC7C */
    int field_0xfc80;              /* 0xFC80 */
    u8 field_0xfc84;               /* 0xFC84 */
    u8 field_0xfc85[0x3];          /* 0xFC85 */
    JOY_WORK pad;                            /* 0xFC88 */
    u8 field_0xfcdc;               /* 0xFCDC */
    u8 field_0xfcdd[0x1];          /* 0xFCDD */
    u16 field_0xfcde;              /* 0xFCDE */
    int field_0xfce0;              /* 0xFCE0 */
    int field_0xfce4;              /* 0xFCE4 ? */
    SSLetterFade letterFade;                 /* 0xFCE8 */
    u8 field_0xfcf0;               /* 0xFCF0 */
    u8 field_0xfcf1[0x1];          /* 0xFCF1 */
    u16 field_0xfcf2;              /* 0xFCF2 ? */
    int field_0xfcf4;              /* 0xFCF4 ? */
    int field_0xfcf8;              /* 0xFCF8 ? */
    u8 field_0xfcfc[0x1];          /* 0xFCFC */
    u8 field_0xfcfd;               /* 0xFCFD ? */
    u8 field_0xfcfe[0x6];          /* 0xFCFE */
    u8 isStopEvent;                /* 0xFD04: 1 = the end stops a stream of the events too */
    /* size 0xFD10 */
};

/* The tables of the screen */
extern SSPolyData weapon_select_poly_data[]; /* its parts */
extern u16 ws_cursor_parent_data[];          /* the part that a light round the cursor belongs to */
extern SS_XY ws_cursor_correct_data[];
extern f32 ws_cursor_effect_data[][8];
extern f32 ws_cursor_effect_data2[];
extern SSMoveData ws_type03_speed_data[];
extern SSMoveData ws_type04_speed_data[];
extern SSMoveData ws_BG_speed_data[];
extern s16 MoveBGTimeData[2][9];
extern u8 Tech1stData[][2];
extern SSLetterData ws_letter_pos_data[];
extern SSLetterData ws_name_pos_data[];
extern SSNumberData ws_numerical_pos_data[];
extern f32 ws_letter_color_data[][4];
extern f32 ws_eff_correct_data[][2];
extern u32 ws_ItemTexData[];
extern SS_XY ITEM_EquipmentIcon_PosData[];
extern SS_XY EquipmentIcon_PosData[];
extern SS_XY TECH_EquipmentIcon_PosData[];
extern u8 WS_type07_FaceUVData[][2];
extern u8 WS_type07_TechUVData[][2];
extern u8 WS_type07_TechUVConvertData[][6];
extern u8 WS_type08_AttributeUVData[][2];
extern u8 WS_type08_WeaponUVData[][2];
extern u8 WS_type08_EMNameUVData[][2];
extern u8 WS_type09_ItemUVData[][2];
extern u8 WS_type10_ItemUVData[][2];

#endif
