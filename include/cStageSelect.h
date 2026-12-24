#ifndef CSTAGESELECT_H
#define CSTAGESELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "SSWk.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;
class cIdPoly4GT;

/* The map with the countries. */
class cStageSelect : public cIdBase
{
public:
    enum
    {
        BLACK_OUT_END = 99 /* SSBlackOut::step behind the end */
    };
    enum
    {
        ORDER_NONE = 0xFF, /* the end of orderNow[] */
        WORK_MAX = 253,
        BG_MAX = 12,
        FLASH_MAX = 8
    };

    cStageSelect();
    virtual ~cStageSelect();
    virtual int execute();
    void FireProcessing();
    void AuraProcessing();
    void SetupAuraEffect(u32, u16, s8);
    void ConquestProcessing();
    void SelectProcessing();
    void DecideProcessing();
    virtual void init();
    virtual void main();
    void after_result_main();
    void after_defence_main();
    void defence_main();
    void SetupFireEffect(u32, u16, s8);
    void honnouji_main();
    void cpu_battle_main();
    void before_main();
    void move();
    void LetterAlphaTransaction();
    void exit();
    int CheckEscapeMODE();
    virtual void release();
    void SetupOmikujiType();
    void setup_Muhon(u8);
    int research_force_number();
    int CheckODATroops(u16);
    int CheckODATroops2(u8, u8);
    int CheckODATroops3(u16);
    int research_next_country(u8, u8);
    int research_battle_country(u8, u32, u8);
    int setup_CPU_battle();
    void setup_WinLose_country_list();
    int check_worthy_CPU(u8, s16);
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
    void ss_w_prog_type02(SSWk *);
    void FlashColorProcessing();
    int setup_MAP_flash_color(SSWk *, u8);
    void setup_MAP_color(SSWk *, u8, u16, VEC &);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    int SelectSHINGENStage();
    void SetupStagePanelNextPos(SSWk *);
    void SetupDark(SSWk *, f32);
    void setup_DISP_OFF_type_06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    int move_XY(SSWk *);
    int move_widthXY(SSWk *);
    void ss_auto_repeat();
    void select_EM();
    void SetupStageName();
    int Setup_SpecialCombination();
    int Substitution_Tex(u8, u32, u32);
    int judge_CPU_battle();
    void ControlAsyncLoad();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void BlackOut();
    void SetupNextBattleCountry();
    int CheckSameLord(s16, s16);
    void SetupNextEMList();
    void Warning_SE();
    void BackupCPUbattleControlStatus();
    void BackLastControlStatus();
    void PushBackControlStatus();
    virtual void toRelease()
    {
        field_0x530 = 11;
        field_0xf640 = 0;
        field_0xf641 = 0;
        isStopEvent = 1;
    }

    int field_0x530;                   /* 0x530 */
    u16 field_0x534;                   /* 0x534 ? */
    u16 field_0x536;                   /* 0x536 */
    s8 field_0x538;                    /* 0x538 ? */
    u8 field_0x539;                    /* 0x539 ? */
    u8 field_0x53a[15];                /* 0x53A ? */
    u8 field_0x549[15];                /* 0x549 ? */
    u16 field_0x558;                   /* 0x558 */
    u16 field_0x55a[14];               /* 0x55A ? */
    u8 field_0x576;                    /* 0x576 */
    u8 field_0x577;                    /* 0x577 */
    u8 field_0x578[0x8];               /* 0x578 */
    SSWk work[WORK_MAX];                     /* 0x580 */
    BGWk bg[BG_MAX];                         /* 0xE2E0 */
    SSWk flash[FLASH_MAX];                   /* 0xE730: the colours that flash, see FlashColorProcessing() */
    cIdPoly4F *poly4F[1];                    /* 0xEE30: the pictures of work[], for each SS_POLY_KIND */
    cIdPoly4G *poly4G[1];                    /* 0xEE34 */
    cIdPoly4FT *poly4FT[250];                /* 0xEE38 */
    cIdPoly4GT *poly4GT[1];                  /* 0xF220 */
    u8 workNum;                              /* 0xF224 */
    u8 orderNext[WORK_MAX];                  /* 0xF225: the parts to move in the next frame */
    u8 orderNow[WORK_MAX];                   /* 0xF322: and in this one */
    u8 *orderNowPos;                         /* 0xF420 */
    u8 *orderNextPos;                        /* 0xF424 */
    cLoadID loadId;                          /* 0xF428 */
    u8 field_0xf5cc;                   /* 0xF5CC ? */
    u8 field_0xf5cd;                   /* 0xF5CD ? */
    u8 field_0xf5ce[0x2];              /* 0xF5CE */
    f32 field_0xf5d0;                  /* 0xF5D0 ? */
    int field_0xf5d4;                  /* 0xF5D4 */
    int field_0xf5d8;                  /* 0xF5D8 */
    int field_0xf5dc[20];              /* 0xF5DC */
    SSBlackOut blackOut;                     /* 0xF62C */
    u8 field_0xf640;                   /* 0xF640 */
    u8 field_0xf641;                   /* 0xF641 */
    u8 field_0xf642;                   /* 0xF642 */
    u8 field_0xf643[14];               /* 0xF643 ? */
    u8 field_0xf651;                   /* 0xF651 */
    u8 field_0xf652[14];               /* 0xF652 ? */
    u8 field_0xf660;                   /* 0xF660 */
    u8 field_0xf661;                   /* 0xF661 */
    u8 field_0xf662;                   /* 0xF662 */
    u8 field_0xf663;                   /* 0xF663 ? */
    int field_0xf664;                  /* 0xF664 ? */
    u8 field_0xf668[0x2];              /* 0xF668 */
    u16 field_0xf66a;                  /* 0xF66A */
    u8 field_0xf66c[20];               /* 0xF66C ? */
    u8 field_0xf680;                   /* 0xF680 ? */
    u8 field_0xf681;                   /* 0xF681 ? */
    u8 field_0xf682;                   /* 0xF682 ? */
    u8 field_0xf683;                   /* 0xF683 */
    u8 field_0xf684;                   /* 0xF684 */
    u8 field_0xf685[0x3];              /* 0xF685 */
    int field_0xf688;                  /* 0xF688 ? */
    u16 field_0xf68c;                  /* 0xF68C */
    u8 field_0xf68e[0x2];              /* 0xF68E */
    u16 field_0xf690;                  /* 0xF690 */
    u8 field_0xf692[0x2A];             /* 0xF692 */
    int field_0xf6bc;                  /* 0xF6BC ? */
    u8 field_0xf6c0[0x20];             /* 0xF6C0 */
    u8 field_0xf6e0;                   /* 0xF6E0 */
    u8 field_0xf6e1[0x1];              /* 0xF6E1 */
    u16 field_0xf6e2;                  /* 0xF6E2 */
    int field_0xf6e4;                  /* 0xF6E4 ? */
    int field_0xf6e8;                  /* 0xF6E8 ? */
    SSLetterFade letterFade;                 /* 0xF6EC */
    u8 field_0xf6f4;                   /* 0xF6F4 ? */
    u8 field_0xf6f5[0x1];              /* 0xF6F5 */
    u16 field_0xf6f6;                  /* 0xF6F6 ? */
    int field_0xf6f8;                  /* 0xF6F8 ? */
    int field_0xf6fc;                  /* 0xF6FC ? */
    u8 field_0xf700[0x1];              /* 0xF700 */
    u8 field_0xf701;                   /* 0xF701 ? */
    u8 field_0xf702[0x6];              /* 0xF702 */
    f32 field_0xf708;                  /* 0xF708 */
    f32 field_0xf70c;                  /* 0xF70C */
    f32 field_0xf710;                  /* 0xF710 */
    f32 field_0xf714;                  /* 0xF714 */
    f32 field_0xf718;                  /* 0xF718 */
    f32 field_0xf71c;                  /* 0xF71C */
    f32 field_0xf720;                  /* 0xF720 */
    u8 field_0xf724[48];               /* 0xF724 ?: 3 of 0x10 bytes, float first in each */
    u8 field_0xf754[0x4];              /* 0xF754 */
    s16 field_0xf758;                  /* 0xF758 ? */
    s16 field_0xf75a;                  /* 0xF75A ? */
    u8 field_0xf75c[0x6];              /* 0xF75C */
    u8 field_0xf762;                   /* 0xF762 ? */
    u8 field_0xf763;                   /* 0xF763 ? */
    u8 field_0xf764[0x5];              /* 0xF764 */
    u8 field_0xf769;                   /* 0xF769 */
    u8 field_0xf76a[0x7E];             /* 0xF76A */
    cDrawNumber field_0xf7e8;          /* 0xF7E8 */
    u8 field_0xf840[0x1];              /* 0xF840 */
    u8 field_0xf841;                   /* 0xF841 ? */
    u8 field_0xf842;                   /* 0xF842 ? */
    u8 field_0xf843[0x5];              /* 0xF843 */
    u8 field_0xf848;                   /* 0xF848 */
    u8 field_0xf849;                   /* 0xF849 */
    u8 field_0xf84a;                   /* 0xF84A */
    u8 field_0xf84b[0x3];              /* 0xF84B */
    u16 field_0xf84e;                  /* 0xF84E ? */
    u8 field_0xf850[0x78];             /* 0xF850 */
    cDrawNumber field_0xf8c8;          /* 0xF8C8 */
    u8 field_0xf920[0x8];              /* 0xF920 */
    u8 field_0xf928;                   /* 0xF928 ? */
    u8 field_0xf929;                   /* 0xF929 ? */
    u8 field_0xf92a;                   /* 0xF92A ? */
    u8 field_0xf92b[0x7D];             /* 0xF92B */
    cDrawNumber field_0xf9a8;          /* 0xF9A8 */
    u8 field_0xfa00[0x8];              /* 0xFA00 */
    u8 field_0xfa08;                   /* 0xFA08 ? */
    u8 field_0xfa09;                   /* 0xFA09 ? */
    u8 field_0xfa0a;                   /* 0xFA0A ? */
    u8 field_0xfa0b[0x7D];             /* 0xFA0B */
    cDrawNumber field_0xfa88;          /* 0xFA88 */
    u8 field_0xfae0[0x8];              /* 0xFAE0 */
    u8 field_0xfae8;                   /* 0xFAE8 ? */
    u8 field_0xfae9;                   /* 0xFAE9 ? */
    u8 field_0xfaea;                   /* 0xFAEA ? */
    u8 field_0xfaeb[0x7D];             /* 0xFAEB */
    cDrawNumber field_0xfb68;          /* 0xFB68 */
    u8 field_0xfbc0[0x8];              /* 0xFBC0 */
    u8 field_0xfbc8;                   /* 0xFBC8 ? */
    u8 field_0xfbc9;                   /* 0xFBC9 ? */
    u8 field_0xfbca;                   /* 0xFBCA ? */
    u8 field_0xfbcb[0x7D];             /* 0xFBCB */
    cDrawNumber field_0xfc48;          /* 0xFC48 */
    u8 field_0xfca0[0x88];             /* 0xFCA0 */
    u8 field_0xfd28[2912];             /* 0xFD28 ?: 13 of 0xe0 bytes, cDrawNumber first in each */
    cDrawNumber field_0x10888;         /* 0x10888 */
    u8 field_0x108e0[0x2];             /* 0x108E0 */
    u8 field_0x108e2;                  /* 0x108E2 */
    u8 field_0x108e3[0xB];             /* 0x108E3 */
    u16 field_0x108ee;                 /* 0x108EE ? */
    u8 field_0x108f0[0x78];            /* 0x108F0 */
    cDrawNumber field_0x10968;         /* 0x10968 */
    u8 field_0x109c0[0x2];             /* 0x109C0 */
    u8 field_0x109c2;                  /* 0x109C2 ? */
    u8 field_0x109c3[0xB];             /* 0x109C3 */
    u16 field_0x109ce;                 /* 0x109CE ? */
    u8 field_0x109d0[0x78];            /* 0x109D0 */
    cDrawNumber field_0x10a48;         /* 0x10A48 */
    cAsyncLoadRTManager field_0x10aa0; /* 0x10AA0 */
    u8 field_0x10de8[0x98];            /* 0x10DE8 */
    u8 field_0x10e80;                  /* 0x10E80 */
    u8 field_0x10e81;                  /* 0x10E81 */
    u8 field_0x10e82;                  /* 0x10E82 */
    u8 field_0x10e83[0x1];             /* 0x10E83 */
    s16 field_0x10e84[7];              /* 0x10E84 ? */
    u8 field_0x10e92[2];               /* 0x10E92 */
    u8 field_0x10e94;                  /* 0x10E94 */
    u8 field_0x10e95[0x1];             /* 0x10E95 */
    u8 field_0x10e96;                  /* 0x10E96 ? */
    u8 field_0x10e97;                  /* 0x10E97 ? */
    u8 field_0x10e98[0x8];             /* 0x10E98 */
    cShake field_0x10ea0;              /* 0x10EA0 */
    cShake field_0x10f20;              /* 0x10F20 */
    ShakeParam field_0x10fa0;          /* 0x10FA0 */
    u8 field_0x10fe0[0x8];             /* 0x10FE0 */
    int field_0x10fe8;                 /* 0x10FE8 */
    u8 field_0x10fec[0x8];             /* 0x10FEC */
    u8 field_0x10ff4[348];             /* 0x10FF4 ?: 29 of 0xc bytes, int first in each */
    u8 field_0x11150[0x4];             /* 0x11150 */
    int field_0x11154;                 /* 0x11154 */
    u8 field_0x11158;                  /* 0x11158 ? */
    u8 isStopEvent;                /* 0x11159: 1 = the end stops a stream of the events too */
    u8 field_0x1115a[0x2];             /* 0x1115A */
    int field_0x1115c;                 /* 0x1115C ? */
    u8 field_0x11160;                  /* 0x11160 */
    /* size 0x11170 */
};

extern SSPolyData stage_select_poly_data[]; /* the table of its parts */

#endif
