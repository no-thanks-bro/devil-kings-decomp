#ifndef CSTAGESELECT_H
#define CSTAGESELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "cMissionAccomplishment.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct BGWk;
class cIdPoly4FT;
class cIdPoly4GT;

/* The map with the countries. */
class cStageSelect : public cIdBase
{
public:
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
        field_0x11159 = 1;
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
    u8 field_0x580;                    /* 0x580 */
    u8 field_0x581[0x5];               /* 0x581 */
    u8 field_0x586;                    /* 0x586 ? */
    u8 field_0x587;                    /* 0x587 ? */
    u8 field_0x588;                    /* 0x588 ? */
    u8 field_0x589;                    /* 0x589 ? */
    u8 field_0x58a;                    /* 0x58A ? */
    u8 field_0x58b[0x3];               /* 0x58B */
    u16 field_0x58e;                   /* 0x58E ? */
    f32 field_0x590;                   /* 0x590 ? */
    f32 field_0x594;                   /* 0x594 ? */
    u8 field_0x598[0x30];              /* 0x598 */
    f32 field_0x5c8;                   /* 0x5C8 ? */
    f32 field_0x5cc;                   /* 0x5CC ? */
    u8 field_0x5d0[0x10];              /* 0x5D0 */
    f32 field_0x5e0;                   /* 0x5E0 */
    u8 field_0x5e4[0x18];              /* 0x5E4 */
    u8 field_0x5fc;                    /* 0x5FC */
    u8 field_0x5fd;                    /* 0x5FD */
    u8 field_0x5fe[0x2];               /* 0x5FE */
    int field_0x600;                   /* 0x600 ? */
    u8 field_0x604;                    /* 0x604 ? */
    u8 field_0x605;                    /* 0x605 ? */
    u8 field_0x606[0x2];               /* 0x606 */
    cDrawNumber field_0x608;           /* 0x608 */
    u8 field_0x660[0x88];              /* 0x660 */
    cDrawNumber field_0x6e8;           /* 0x6E8 */
    u8 field_0x740[0x9];               /* 0x740 */
    u8 field_0x749;                    /* 0x749 ? */
    u8 field_0x74a;                    /* 0x74A ? */
    u8 field_0x74b[0x3];               /* 0x74B */
    u16 field_0x74e;                   /* 0x74E ? */
    u8 field_0x750[0xD9];              /* 0x750 */
    u8 field_0x829;                    /* 0x829 ? */
    u8 field_0x82a;                    /* 0x82A ? */
    u8 field_0x82b[0x3];               /* 0x82B */
    u16 field_0x82e;                   /* 0x82E ? */
    u8 field_0x830[0xD9];              /* 0x830 */
    u8 field_0x909;                    /* 0x909 ? */
    u8 field_0x90a;                    /* 0x90A ? */
    u8 field_0x90b[0x3];               /* 0x90B */
    u8 field_0x90e[2464];              /* 0x90E ?: 11 of 0xe0 bytes, u16 first in each */
    u8 field_0x12ae[0xDC];             /* 0x12AE */
    u8 field_0x138a;                   /* 0x138A ? */
    u8 field_0x138b[0x1B7];            /* 0x138B */
    u8 field_0x1542;                   /* 0x1542 ? */
    u8 field_0x1543[0x6];              /* 0x1543 */
    u8 field_0x1549;                   /* 0x1549 ? */
    u8 field_0x154a;                   /* 0x154A ? */
    u8 field_0x154b[0x3];              /* 0x154B */
    u16 field_0x154e;                  /* 0x154E ? */
    f32 field_0x1550;                  /* 0x1550 */
    f32 field_0x1554;                  /* 0x1554 */
    u8 field_0x1558[0x30];             /* 0x1558 */
    f32 field_0x1588;                  /* 0x1588 */
    f32 field_0x158c;                  /* 0x158C */
    u8 field_0x1590[0x92];             /* 0x1590 */
    u8 field_0x1622;                   /* 0x1622 ? */
    u8 field_0x1623[0x6];              /* 0x1623 */
    u8 field_0x1629;                   /* 0x1629 ? */
    u8 field_0x162a;                   /* 0x162A ? */
    u8 field_0x162b[0x3];              /* 0x162B */
    u16 field_0x162e;                  /* 0x162E ? */
    f32 field_0x1630;                  /* 0x1630 */
    f32 field_0x1634;                  /* 0x1634 */
    u8 field_0x1638[0x30];             /* 0x1638 */
    f32 field_0x1668;                  /* 0x1668 */
    f32 field_0x166c;                  /* 0x166C */
    u8 field_0x1670[0x99];             /* 0x1670 */
    u8 field_0x1709;                   /* 0x1709 ? */
    u8 field_0x170a;                   /* 0x170A ? */
    u8 field_0x170b[0x3];              /* 0x170B */
    u8 field_0x170e[896];              /* 0x170E ?: 4 of 0xe0 bytes, u16 first in each */
    u8 field_0x1a8e[0xDC];             /* 0x1A8E */
    u8 field_0x1b6a;                   /* 0x1B6A ? */
    u8 field_0x1b6b[0x3];              /* 0x1B6B */
    u16 field_0x1b6e;                  /* 0x1B6E ? */
    u8 field_0x1b70[0xDA];             /* 0x1B70 */
    u8 field_0x1c4a;                   /* 0x1C4A ? */
    u8 field_0x1c4b[0x3];              /* 0x1C4B */
    u16 field_0x1c4e;                  /* 0x1C4E ? */
    u8 field_0x1c50[0xED9];            /* 0x1C50 */
    u8 field_0x2b29;                   /* 0x2B29 ? */
    u8 field_0x2b2a;                   /* 0x2B2A ? */
    u8 field_0x2b2b[0x3];              /* 0x2B2B */
    u16 field_0x2b2e;                  /* 0x2B2E ? */
    u8 field_0x2b30[0xD9];             /* 0x2B30 */
    u8 field_0x2c09;                   /* 0x2C09 ? */
    u8 field_0x2c0a;                   /* 0x2C0A ? */
    u8 field_0x2c0b[0x3];              /* 0x2C0B */
    u8 field_0x2c0e[2464];             /* 0x2C0E ?: 11 of 0xe0 bytes, u16 first in each */
    u8 field_0x35ae[0xDC];             /* 0x35AE */
    u8 field_0x368a;                   /* 0x368A ? */
    u8 field_0x368b[0x29E];            /* 0x368B */
    u8 field_0x3929;                   /* 0x3929 ? */
    u8 field_0x392a;                   /* 0x392A ? */
    u8 field_0x392b[0x3];              /* 0x392B */
    u16 field_0x392e;                  /* 0x392E ? */
    u8 field_0x3930[0xD9];             /* 0x3930 */
    u8 field_0x3a09;                   /* 0x3A09 ? */
    u8 field_0x3a0a;                   /* 0x3A0A ? */
    u8 field_0x3a0b[0x3];              /* 0x3A0B */
    u8 field_0x3a0e[896];              /* 0x3A0E ?: 4 of 0xe0 bytes, u16 first in each */
    u8 field_0x3d8e[0xDC];             /* 0x3D8E */
    u8 field_0x3e6a[2016];             /* 0x3E6A ?: 9 of 0xe0 bytes, u8 first in each */
    u8 field_0x464a;                   /* 0x464A ? */
    u8 field_0x464b[0x3D];             /* 0x464B */
    f32 field_0x4688;                  /* 0x4688 ? */
    u8 field_0x468c[0x9E];             /* 0x468C */
    u8 field_0x472a;                   /* 0x472A ? */
    u8 field_0x472b[0x3D];             /* 0x472B */
    u8 field_0x4768[448];              /* 0x4768 ?: 2 of 0xe0 bytes, float first in each */
    u8 field_0x4928[0xA1];             /* 0x4928 */
    u8 field_0x49c9;                   /* 0x49C9 ? */
    u8 field_0x49ca;                   /* 0x49CA ? */
    u8 field_0x49cb[0x3];              /* 0x49CB */
    u16 field_0x49ce;                  /* 0x49CE ? */
    u8 field_0x49d0[0xD0];             /* 0x49D0 */
    SSWk field_0x4aa0;                 /* 0x4AA0 */
    u8 field_0x5360[0x54A];            /* 0x5360 */
    u8 field_0x58aa;                   /* 0x58AA ? */
    u8 field_0x58ab[0xDF];             /* 0x58AB */
    u8 field_0x598a;                   /* 0x598A ? */
    u8 field_0x598b[0xDE];             /* 0x598B */
    u8 field_0x5a69;                   /* 0x5A69 ? */
    u8 field_0x5a6a;                   /* 0x5A6A ? */
    u8 field_0x5a6b[0x3];              /* 0x5A6B */
    u16 field_0x5a6e;                  /* 0x5A6E ? */
    u8 field_0x5a70[0xD9];             /* 0x5A70 */
    u8 field_0x5b49;                   /* 0x5B49 ? */
    u8 field_0x5b4a;                   /* 0x5B4A ? */
    u8 field_0x5b4b[0x3];              /* 0x5B4B */
    u16 field_0x5b4e;                  /* 0x5B4E ? */
    u8 field_0x5b50[0x1099];           /* 0x5B50 */
    u8 field_0x6be9;                   /* 0x6BE9 ? */
    u8 field_0x6bea;                   /* 0x6BEA ? */
    u8 field_0x6beb[0xDE];             /* 0x6BEB */
    u8 field_0x6cc9;                   /* 0x6CC9 ? */
    u8 field_0x6cca;                   /* 0x6CCA ? */
    u8 field_0x6ccb[0x3];              /* 0x6CCB */
    u16 field_0x6cce;                  /* 0x6CCE ? */
    u8 field_0x6cd0[0xD9];             /* 0x6CD0 */
    u8 field_0x6da9;                   /* 0x6DA9 ? */
    u8 field_0x6daa;                   /* 0x6DAA ? */
    u8 field_0x6dab[0x3];              /* 0x6DAB */
    u16 field_0x6dae;                  /* 0x6DAE ? */
    u8 field_0x6db0[0x38];             /* 0x6DB0 */
    f32 field_0x6de8;                  /* 0x6DE8 */
    f32 field_0x6dec;                  /* 0x6DEC */
    u8 field_0x6df0[0x99];             /* 0x6DF0 */
    u8 field_0x6e89;                   /* 0x6E89 ? */
    u8 field_0x6e8a;                   /* 0x6E8A ? */
    u8 field_0x6e8b[0x3];              /* 0x6E8B */
    u16 field_0x6e8e;                  /* 0x6E8E ? */
    u8 field_0x6e90[0x1B8];            /* 0x6E90 */
    u8 field_0x7048;                   /* 0x7048 ? */
    u8 field_0x7049;                   /* 0x7049 ? */
    u8 field_0x704a;                   /* 0x704A ? */
    u8 field_0x704b[0x3];              /* 0x704B */
    u16 field_0x704e;                  /* 0x704E ? */
    u8 field_0x7050[0xD8];             /* 0x7050 */
    u8 field_0x7128;                   /* 0x7128 ? */
    u8 field_0x7129;                   /* 0x7129 ? */
    u8 field_0x712a[3136];             /* 0x712A ?: 14 of 0xe0 bytes, u8 first in each */
    u8 field_0x7d6a[0x3E];             /* 0x7D6A */
    f32 field_0x7da8;                  /* 0x7DA8 ? */
    u8 field_0x7dac[0xDC];             /* 0x7DAC */
    f32 field_0x7e88;                  /* 0x7E88 ? */
    u8 field_0x7e8c[0x17D];            /* 0x7E8C */
    u8 field_0x8009;                   /* 0x8009 ? */
    u8 field_0x800a;                   /* 0x800A ? */
    u8 field_0x800b[0x3];              /* 0x800B */
    u16 field_0x800e;                  /* 0x800E ? */
    u8 field_0x8010[0xD9];             /* 0x8010 */
    u8 field_0x80e9;                   /* 0x80E9 ? */
    u8 field_0x80ea;                   /* 0x80EA ? */
    u8 field_0x80eb[0x3];              /* 0x80EB */
    u8 field_0x80ee[2912];             /* 0x80EE ?: 13 of 0xe0 bytes, u16 first in each */
    u8 field_0x8c4e[0xDB];             /* 0x8C4E */
    u8 field_0x8d29;                   /* 0x8D29 ? */
    u8 field_0x8d2a;                   /* 0x8D2A ? */
    u8 field_0x8d2b[0x3];              /* 0x8D2B */
    u16 field_0x8d2e;                  /* 0x8D2E ? */
    u8 field_0x8d30[0xD9];             /* 0x8D30 */
    u8 field_0x8e09;                   /* 0x8E09 ? */
    u8 field_0x8e0a;                   /* 0x8E0A ? */
    u8 field_0x8e0b[0x3];              /* 0x8E0B */
    u8 field_0x8e0e[14560];            /* 0x8E0E ?: 65 of 0xe0 bytes, u16 first in each */
    u8 field_0xc6ee[0x7A];             /* 0xC6EE */
    u8 field_0xc768[2464];             /* 0xC768 ?: 11 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xd108[0xD0];             /* 0xD108 */
    u8 field_0xd1d8[448];              /* 0xD1D8 ?: 2 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xd398[3360];             /* 0xD398 ?: 15 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xe0b8[0x70];             /* 0xE0B8 */
    cDrawNumber field_0xe128;          /* 0xE128 */
    u8 field_0xe180[0x108];            /* 0xE180 */
    cDrawNumber field_0xe288;          /* 0xE288 */
    u8 field_0xe2e0[0xC];              /* 0xE2E0 */
    f32 field_0xe2ec;                  /* 0xE2EC ? */
    VEC field_0xe2f0;                  /* 0xE2F0 ? */
    u8 field_0xe300[0x3F];             /* 0xE300 */
    u8 field_0xe33f;                   /* 0xE33F ? */
    u8 field_0xe340;                   /* 0xE340 ? */
    u8 field_0xe341;                   /* 0xE341 ? */
    u8 field_0xe342[0x2];              /* 0xE342 */
    u16 field_0xe344;                  /* 0xE344 ? */
    u8 field_0xe346[0x55];             /* 0xE346 */
    u8 field_0xe39b;                   /* 0xE39B ? */
    u8 field_0xe39c;                   /* 0xE39C ? */
    u8 field_0xe39d;                   /* 0xE39D ? */
    u8 field_0xe39e[0x2];              /* 0xE39E */
    u16 field_0xe3a0;                  /* 0xE3A0 ? */
    u8 field_0xe3a2[0x55];             /* 0xE3A2 */
    u8 field_0xe3f7;                   /* 0xE3F7 ? */
    u8 field_0xe3f8;                   /* 0xE3F8 ? */
    u8 field_0xe3f9;                   /* 0xE3F9 ? */
    u8 field_0xe3fa[0x2];              /* 0xE3FA */
    u16 field_0xe3fc;                  /* 0xE3FC ? */
    u8 field_0xe3fe[0x338];            /* 0xE3FE */
    u8 field_0xe736;                   /* 0xE736 ? */
    u8 field_0xe737[0x1];              /* 0xE737 */
    u8 field_0xe738;                   /* 0xE738 ? */
    u8 field_0xe739[0x1];              /* 0xE739 */
    u8 field_0xe73a;                   /* 0xE73A ? */
    u8 field_0xe73b[0x3];              /* 0xE73B */
    u16 field_0xe73e;                  /* 0xE73E ? */
    u8 field_0xe740[0x78];             /* 0xE740 */
    cDrawNumber field_0xe7b8;          /* 0xE7B8 */
    u8 field_0xe810[0x88];             /* 0xE810 */
    cDrawNumber field_0xe898;          /* 0xE898 */
    u8 field_0xe8f0[0xA];              /* 0xE8F0 */
    u8 field_0xe8fa;                   /* 0xE8FA ? */
    u8 field_0xe8fb[0x3];              /* 0xE8FB */
    u16 field_0xe8fe;                  /* 0xE8FE ? */
    u8 field_0xe900[0x1B8];            /* 0xE900 */
    u8 field_0xeab8;                   /* 0xEAB8 ? */
    u8 field_0xeab9[0x1];              /* 0xEAB9 */
    u8 field_0xeaba;                   /* 0xEABA ? */
    u8 field_0xeabb[0x3];              /* 0xEABB */
    u16 field_0xeabe;                  /* 0xEABE ? */
    u8 field_0xeac0[0xD8];             /* 0xEAC0 */
    u8 field_0xeb98;                   /* 0xEB98 ? */
    u8 field_0xeb99[0x1];              /* 0xEB99 */
    u8 field_0xeb9a;                   /* 0xEB9A ? */
    u8 field_0xeb9b[0x3];              /* 0xEB9B */
    u16 field_0xeb9e;                  /* 0xEB9E ? */
    u8 field_0xeba0[0xD8];             /* 0xEBA0 */
    u8 field_0xec78;                   /* 0xEC78 ? */
    u8 field_0xec79[0x1];              /* 0xEC79 */
    u8 field_0xec7a;                   /* 0xEC7A ? */
    u8 field_0xec7b[0x3];              /* 0xEC7B */
    u16 field_0xec7e;                  /* 0xEC7E ? */
    u8 field_0xec80[0x78];             /* 0xEC80 */
    cDrawNumber field_0xecf8;          /* 0xECF8 */
    u8 field_0xed50[0x2];              /* 0xED50 */
    u8 field_0xed52;                   /* 0xED52 */
    u8 field_0xed53[0xB];              /* 0xED53 */
    u16 field_0xed5e;                  /* 0xED5E */
    u8 field_0xed60[0x78];             /* 0xED60 */
    cDrawNumber field_0xedd8;          /* 0xEDD8 */
    cIdObject *field_0xee30[2];        /* 0xEE30 */
    cIdPoly4FT *field_0xee38[4];       /* 0xEE38 */
    cDrawNumber field_0xee48;          /* 0xEE48 */
    u8 field_0xeea0[0x18];             /* 0xEEA0 */
    u8 field_0xeeb8[672];              /* 0xEEB8 ?: 3 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xf158[0xC8];             /* 0xF158 */
    cIdPoly4GT *field_0xf220;          /* 0xF220 */
    u8 field_0xf224;                   /* 0xF224 ? */
    u8 field_0xf225[221];              /* 0xF225 ? */
    u8 field_0xf302[31];               /* 0xF302 ? */
    u8 field_0xf321;                   /* 0xF321 ? */
    u8 field_0xf322[254];              /* 0xF322 ? */
    void *field_0xf420;                /* 0xF420 ? */
    void *field_0xf424;                /* 0xF424 */
    cLoadID field_0xf428;              /* 0xF428 */
    u8 field_0xf5cc;                   /* 0xF5CC ? */
    u8 field_0xf5cd;                   /* 0xF5CD ? */
    u8 field_0xf5ce[0x2];              /* 0xF5CE */
    f32 field_0xf5d0;                  /* 0xF5D0 ? */
    int field_0xf5d4;                  /* 0xF5D4 */
    int field_0xf5d8;                  /* 0xF5D8 */
    int field_0xf5dc[20];              /* 0xF5DC */
    u8 field_0xf62c;                   /* 0xF62C */
    u8 field_0xf62d;                   /* 0xF62D */
    u8 field_0xf62e;                   /* 0xF62E */
    u8 field_0xf62f[0x1];              /* 0xF62F */
    u8 field_0xf630;                   /* 0xF630 ? */
    u8 field_0xf631[0x1];              /* 0xF631 */
    u16 field_0xf632;                  /* 0xF632 ? */
    u16 field_0xf634;                  /* 0xF634 */
    u8 field_0xf636[0x2];              /* 0xF636 */
    int field_0xf638;                  /* 0xF638 ? */
    int field_0xf63c;                  /* 0xF63C ? */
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
    u8 field_0xf6ec;                   /* 0xF6EC ? */
    s8 field_0xf6ed;                   /* 0xF6ED */
    u16 field_0xf6ee;                  /* 0xF6EE ? */
    f32 field_0xf6f0;                  /* 0xF6F0 */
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
    u8 field_0x10de4[0x9C];            /* 0x10DE4 */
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
    u8 field_0x11159;                  /* 0x11159 ? */
    u8 field_0x1115a[0x2];             /* 0x1115A */
    int field_0x1115c;                 /* 0x1115C ? */
    u8 field_0x11160;                  /* 0x11160 */
    /* size 0x11170 */
};

#endif
