#ifndef CWEAPONSELECT_H
#define CWEAPONSELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cMissionAccomplishment.h"
#include "sub_id.h"
#include "vec.h"

struct BGWk;
class cIdPoly4FT;
class cIdPoly4GT;

/* The choice of weapon and items before a battle. */
class cWeaponSelect : public cIdBase
{
public:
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
        field_0x530 = 3;
        field_0x534 = 0;
        field_0x535 = 0;
        field_0xfd04 = 1;
    }

    int field_0x530;               /* 0x530 */
    u8 field_0x534;                /* 0x534 */
    u8 field_0x535;                /* 0x535 */
    u8 field_0x536;                /* 0x536 */
    u8 field_0x537;                /* 0x537 */
    u8 field_0x538[0x1];           /* 0x538 */
    u8 field_0x539;                /* 0x539 ? */
    u8 field_0x53a[0x6];           /* 0x53A */
    u8 field_0x540;                /* 0x540 */
    u8 field_0x541;                /* 0x541 ? */
    u8 field_0x542[0x4];           /* 0x542 */
    u8 field_0x546;                /* 0x546 ? */
    u8 field_0x547;                /* 0x547 ? */
    u8 field_0x548;                /* 0x548 ? */
    u8 field_0x549;                /* 0x549 ? */
    u8 field_0x54a;                /* 0x54A ? */
    u8 field_0x54b[0x3];           /* 0x54B */
    u16 field_0x54e;               /* 0x54E ? */
    f32 field_0x550;               /* 0x550 */
    f32 field_0x554;               /* 0x554 ? */
    u8 field_0x558[0x30];          /* 0x558 */
    f32 field_0x588;               /* 0x588 ? */
    f32 field_0x58c;               /* 0x58C ? */
    u8 field_0x590[0x10];          /* 0x590 */
    f32 field_0x5a0;               /* 0x5A0 */
    u8 field_0x5a4[0x18];          /* 0x5A4 */
    u8 field_0x5bc;                /* 0x5BC */
    u8 field_0x5bd;                /* 0x5BD */
    u8 field_0x5be[0x2];           /* 0x5BE */
    int field_0x5c0;               /* 0x5C0 ? */
    u8 field_0x5c4;                /* 0x5C4 ? */
    u8 field_0x5c5;                /* 0x5C5 ? */
    u8 field_0x5c6[0x2];           /* 0x5C6 */
    cDrawNumber field_0x5c8;       /* 0x5C8 */
    u8 field_0x620[0xA];           /* 0x620 */
    u8 field_0x62a;                /* 0x62A ? */
    u8 field_0x62b[0x7D];          /* 0x62B */
    u8 field_0x6a8[1792];          /* 0x6A8 ?: 8 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xda8[0x62];          /* 0xDA8 */
    u8 field_0xe0a;                /* 0xE0A ? */
    u8 field_0xe0b[0x1BE];         /* 0xE0B */
    u8 field_0xfc9;                /* 0xFC9 ? */
    u8 field_0xfca;                /* 0xFCA ? */
    u8 field_0xfcb[0x3];           /* 0xFCB */
    u16 field_0xfce;               /* 0xFCE ? */
    u8 field_0xfd0[0xDA];          /* 0xFD0 */
    u8 field_0x10aa;               /* 0x10AA ? */
    u8 field_0x10ab[0x3];          /* 0x10AB */
    u16 field_0x10ae;              /* 0x10AE ? */
    u8 field_0x10b0[0x1B9];        /* 0x10B0 */
    u8 field_0x1269;               /* 0x1269 ? */
    u8 field_0x126a;               /* 0x126A ? */
    u8 field_0x126b[0x3];          /* 0x126B */
    u16 field_0x126e;              /* 0x126E ? */
    u8 field_0x1270[0xD9];         /* 0x1270 */
    u8 field_0x1349;               /* 0x1349 ? */
    u8 field_0x134a;               /* 0x134A ? */
    u8 field_0x134b[0x3];          /* 0x134B */
    u8 field_0x134e[2240];         /* 0x134E ?: 10 of 0xe0 bytes, u16 first in each */
    u8 field_0x1c0e[0xDC];         /* 0x1C0E */
    u8 field_0x1cea;               /* 0x1CEA ? */
    u8 field_0x1ceb[0x3];          /* 0x1CEB */
    u16 field_0x1cee;              /* 0x1CEE ? */
    u8 field_0x1cf0[0xD9];         /* 0x1CF0 */
    u8 field_0x1dc9;               /* 0x1DC9 ? */
    u8 field_0x1dca;               /* 0x1DCA ? */
    u8 field_0x1dcb[0xDF];         /* 0x1DCB */
    u8 field_0x1eaa;               /* 0x1EAA ? */
    u8 field_0x1eab[0x3];          /* 0x1EAB */
    u8 field_0x1eae[1120];         /* 0x1EAE ?: 5 of 0xe0 bytes, u16 first in each */
    u8 field_0x230e[0xDC];         /* 0x230E */
    u8 field_0x23ea;               /* 0x23EA ? */
    u8 field_0x23eb[0x3];          /* 0x23EB */
    u16 field_0x23ee;              /* 0x23EE ? */
    u8 field_0x23f0[0xDA];         /* 0x23F0 */
    u8 field_0x24ca[1120];         /* 0x24CA ?: 5 of 0xe0 bytes, u8 first in each */
    u8 field_0x292a;               /* 0x292A ? */
    u8 field_0x292b[0x3];          /* 0x292B */
    u8 field_0x292e[1120];         /* 0x292E ?: 5 of 0xe0 bytes, u16 first in each */
    u8 field_0x2d8e[0xD2];         /* 0x2D8E */
    SSWk field_0x2e60;             /* 0x2E60 */
    u8 field_0x3720[0x1CA];        /* 0x3720 */
    u8 field_0x38ea;               /* 0x38EA ? */
    u8 field_0x38eb[0x3];          /* 0x38EB */
    u16 field_0x38ee;              /* 0x38EE ? */
    u8 field_0x38f0[0xDA];         /* 0x38F0 */
    u8 field_0x39ca;               /* 0x39CA ? */
    u8 field_0x39cb[0x3];          /* 0x39CB */
    u16 field_0x39ce;              /* 0x39CE ? */
    u8 field_0x39d0[0x1B9];        /* 0x39D0 */
    u8 field_0x3b89;               /* 0x3B89 ? */
    u8 field_0x3b8a;               /* 0x3B8A ? */
    u8 field_0x3b8b[0x3];          /* 0x3B8B */
    u16 field_0x3b8e;              /* 0x3B8E ? */
    u8 field_0x3b90[0xD9];         /* 0x3B90 */
    u8 field_0x3c69;               /* 0x3C69 ? */
    u8 field_0x3c6a;               /* 0x3C6A ? */
    u8 field_0x3c6b[0x3];          /* 0x3C6B */
    u16 field_0x3c6e;              /* 0x3C6E ? */
    u8 field_0x3c70[0x60];         /* 0x3C70 */
    f32 field_0x3cd0;              /* 0x3CD0 ? */
    u8 field_0x3cd4[0x156];        /* 0x3CD4 */
    u8 field_0x3e2a[448];          /* 0x3E2A ?: 2 of 0xe0 bytes, u8 first in each */
    u8 field_0x3fea;               /* 0x3FEA ? */
    u8 field_0x3feb[0x3];          /* 0x3FEB */
    u16 field_0x3fee;              /* 0x3FEE ? */
    u8 field_0x3ff0[0xDA];         /* 0x3FF0 */
    u8 field_0x40ca;               /* 0x40CA ? */
    u8 field_0x40cb[0x3];          /* 0x40CB */
    u8 field_0x40ce[1792];         /* 0x40CE ?: 8 of 0xe0 bytes, u16 first in each */
    u8 field_0x47ce[0xDC];         /* 0x47CE */
    u8 field_0x48aa;               /* 0x48AA ? */
    u8 field_0x48ab[0x3];          /* 0x48AB */
    u16 field_0x48ae;              /* 0x48AE ? */
    u8 field_0x48b0[0x299];        /* 0x48B0 */
    u8 field_0x4b49;               /* 0x4B49 ? */
    u8 field_0x4b4a;               /* 0x4B4A ? */
    u8 field_0x4b4b[0x3];          /* 0x4B4B */
    u16 field_0x4b4e;              /* 0x4B4E ? */
    u8 field_0x4b50[0xD9];         /* 0x4B50 */
    u8 field_0x4c29;               /* 0x4C29 ? */
    u8 field_0x4c2a;               /* 0x4C2A ? */
    u8 field_0x4c2b[0x3];          /* 0x4C2B */
    u16 field_0x4c2e;              /* 0x4C2E ? */
    u8 field_0x4c30[0x29A];        /* 0x4C30 */
    u8 field_0x4eca;               /* 0x4ECA ? */
    u8 field_0x4ecb[0xD6];         /* 0x4ECB */
    u8 field_0x4fa1;               /* 0x4FA1 ? */
    u8 field_0x4fa2[0x8];          /* 0x4FA2 */
    u8 field_0x4faa;               /* 0x4FAA ? */
    u8 field_0x4fab[0x3];          /* 0x4FAB */
    u16 field_0x4fae;              /* 0x4FAE ? */
    f32 field_0x4fb0;              /* 0x4FB0 ? */
    f32 field_0x4fb4;              /* 0x4FB4 ? */
    u8 field_0x4fb8[0x48];         /* 0x4FB8 */
    f32 field_0x5000;              /* 0x5000 */
    f32 field_0x5004[2];           /* 0x5004 ? */
    f32 field_0x500c;              /* 0x500C ? */
    u8 field_0x5010[0xD];          /* 0x5010 */
    u8 field_0x501d;               /* 0x501D ? */
    u8 field_0x501e[0x63];         /* 0x501E */
    u8 field_0x5081;               /* 0x5081 ? */
    u8 field_0x5082[0x8];          /* 0x5082 */
    u8 field_0x508a;               /* 0x508A ? */
    u8 field_0x508b[0x3];          /* 0x508B */
    u16 field_0x508e;              /* 0x508E ? */
    f32 field_0x5090;              /* 0x5090 ? */
    f32 field_0x5094;              /* 0x5094 ? */
    u8 field_0x5098[0x48];         /* 0x5098 */
    f32 field_0x50e0;              /* 0x50E0 ? */
    f32 field_0x50e4[2];           /* 0x50E4 ? */
    f32 field_0x50ec;              /* 0x50EC ? */
    u8 field_0x50f0[0xD];          /* 0x50F0 */
    u8 field_0x50fd;               /* 0x50FD ? */
    u8 field_0x50fe[0x63];         /* 0x50FE */
    u8 field_0x5161;               /* 0x5161 ? */
    u8 field_0x5162[0x8];          /* 0x5162 */
    u8 field_0x516a;               /* 0x516A ? */
    u8 field_0x516b[0x3];          /* 0x516B */
    u16 field_0x516e;              /* 0x516E ? */
    f32 field_0x5170;              /* 0x5170 ? */
    f32 field_0x5174;              /* 0x5174 ? */
    u8 field_0x5178[0x48];         /* 0x5178 */
    f32 field_0x51c0;              /* 0x51C0 */
    u8 field_0x51c4[0x19];         /* 0x51C4 */
    u8 field_0x51dd;               /* 0x51DD ? */
    u8 field_0x51de[0x6B];         /* 0x51DE */
    u8 field_0x5249;               /* 0x5249 ? */
    u8 field_0x524a;               /* 0x524A ? */
    u8 field_0x524b[0x3];          /* 0x524B */
    u16 field_0x524e;              /* 0x524E ? */
    f32 field_0x5250;              /* 0x5250 */
    f32 field_0x5254;              /* 0x5254 */
    u8 field_0x5258[0xD2];         /* 0x5258 */
    u8 field_0x532a;               /* 0x532A ? */
    u8 field_0x532b[0x3];          /* 0x532B */
    u16 field_0x532e;              /* 0x532E ? */
    f32 field_0x5330;              /* 0x5330 ? */
    f32 field_0x5334;              /* 0x5334 ? */
    u8 field_0x5338[0xD1];         /* 0x5338 */
    u8 field_0x5409;               /* 0x5409 ? */
    u8 field_0x540a;               /* 0x540A ? */
    u8 field_0x540b[0x3];          /* 0x540B */
    u16 field_0x540e;              /* 0x540E ? */
    f32 field_0x5410;              /* 0x5410 ? */
    f32 field_0x5414;              /* 0x5414 ? */
    u8 field_0x5418[0xD2];         /* 0x5418 */
    u8 field_0x54ea;               /* 0x54EA ? */
    u8 field_0x54eb[0x3];          /* 0x54EB */
    u16 field_0x54ee;              /* 0x54EE ? */
    u8 field_0x54f0[0xDA];         /* 0x54F0 */
    u8 field_0x55ca;               /* 0x55CA ? */
    u8 field_0x55cb[0xDF];         /* 0x55CB */
    u8 field_0x56aa;               /* 0x56AA ? */
    u8 field_0x56ab[0xDF];         /* 0x56AB */
    u8 field_0x578a;               /* 0x578A ? */
    u8 field_0x578b[0x3];          /* 0x578B */
    u16 field_0x578e;              /* 0x578E ? */
    u8 field_0x5790[0x1BA];        /* 0x5790 */
    u8 field_0x594a;               /* 0x594A ? */
    u8 field_0x594b[0x6FF];        /* 0x594B */
    u8 field_0x604a;               /* 0x604A ? */
    u8 field_0x604b[0x3];          /* 0x604B */
    u16 field_0x604e;              /* 0x604E ? */
    u8 field_0x6050[0xDA];         /* 0x6050 */
    u8 field_0x612a;               /* 0x612A ? */
    u8 field_0x612b[0x3];          /* 0x612B */
    u8 field_0x612e[2464];         /* 0x612E ?: 11 of 0xe0 bytes, u16 first in each */
    u8 field_0x6ace[0xDC];         /* 0x6ACE */
    u8 field_0x6baa;               /* 0x6BAA ? */
    u8 field_0x6bab[0x3];          /* 0x6BAB */
    u16 field_0x6bae;              /* 0x6BAE ? */
    u8 field_0x6bb0[0xDA];         /* 0x6BB0 */
    u8 field_0x6c8a[896];          /* 0x6C8A ?: 4 of 0xe0 bytes, u8 first in each */
    u8 field_0x700a[0xDF];         /* 0x700A */
    u8 field_0x70e9;               /* 0x70E9 ? */
    u8 field_0x70ea;               /* 0x70EA ? */
    u8 field_0x70eb[0x3];          /* 0x70EB */
    u16 field_0x70ee;              /* 0x70EE ? */
    u8 field_0x70f0[0x60];         /* 0x70F0 */
    f32 field_0x7150;              /* 0x7150 ? */
    u8 field_0x7154[0x4];          /* 0x7154 */
    f32 field_0x7158;              /* 0x7158 ? */
    u8 field_0x715c[0x6E];         /* 0x715C */
    u8 field_0x71ca;               /* 0x71CA ? */
    u8 field_0x71cb[0x3];          /* 0x71CB */
    u16 field_0x71ce;              /* 0x71CE ? */
    u8 field_0x71d0[0xDA];         /* 0x71D0 */
    u8 field_0x72aa;               /* 0x72AA ? */
    u8 field_0x72ab[0x3];          /* 0x72AB */
    u16 field_0x72ae;              /* 0x72AE ? */
    u8 field_0x72b0[0xDA];         /* 0x72B0 */
    u8 field_0x738a;               /* 0x738A ? */
    u8 field_0x738b[0x3];          /* 0x738B */
    u16 field_0x738e;              /* 0x738E ? */
    u8 field_0x7390[0xDA];         /* 0x7390 */
    u8 field_0x746a;               /* 0x746A ? */
    u8 field_0x746b[0x3];          /* 0x746B */
    u16 field_0x746e;              /* 0x746E ? */
    u8 field_0x7470[0xDA];         /* 0x7470 */
    u8 field_0x754a;               /* 0x754A ? */
    u8 field_0x754b[0x3D];         /* 0x754B */
    f32 field_0x7588;              /* 0x7588 ? */
    u8 field_0x758c[0x9E];         /* 0x758C */
    u8 field_0x762a;               /* 0x762A ? */
    u8 field_0x762b[0x3D];         /* 0x762B */
    u8 field_0x7668[448];          /* 0x7668 ?: 2 of 0xe0 bytes, float first in each */
    f32 field_0x7828;              /* 0x7828 */
    u8 field_0x782c[0xDC];         /* 0x782C */
    f32 field_0x7908;              /* 0x7908 ? */
    u8 field_0x790c[0x17D];        /* 0x790C */
    u8 field_0x7a89;               /* 0x7A89 ? */
    u8 field_0x7a8a;               /* 0x7A8A ? */
    u8 field_0x7a8b[0x3];          /* 0x7A8B */
    u16 field_0x7a8e;              /* 0x7A8E ? */
    u8 field_0x7a90[0x1BA];        /* 0x7A90 */
    u8 field_0x7c4a;               /* 0x7C4A ? */
    u8 field_0x7c4b[0x3];          /* 0x7C4B */
    u16 field_0x7c4e;              /* 0x7C4E ? */
    u8 field_0x7c50[0xDA];         /* 0x7C50 */
    u8 field_0x7d2a;               /* 0x7D2A ? */
    u8 field_0x7d2b[0x3];          /* 0x7D2B */
    u8 field_0x7d2e[1568];         /* 0x7D2E ?: 7 of 0xe0 bytes, u16 first in each */
    u8 field_0x834e[0xDC];         /* 0x834E */
    u8 field_0x842a;               /* 0x842A ? */
    u8 field_0x842b[0x3];          /* 0x842B */
    u16 field_0x842e;              /* 0x842E ? */
    u8 field_0x8430[0xDA];         /* 0x8430 */
    u8 field_0x850a;               /* 0x850A ? */
    u8 field_0x850b[0x3];          /* 0x850B */
    u16 field_0x850e;              /* 0x850E ? */
    u8 field_0x8510[0x1B9];        /* 0x8510 */
    u8 field_0x86c9;               /* 0x86C9 ? */
    u8 field_0x86ca;               /* 0x86CA ? */
    u8 field_0x86cb[0x3];          /* 0x86CB */
    u16 field_0x86ce;              /* 0x86CE ? */
    u8 field_0x86d0[0xD8];         /* 0x86D0 */
    u8 field_0x87a8;               /* 0x87A8 ? */
    u8 field_0x87a9;               /* 0x87A9 ? */
    u8 field_0x87aa;               /* 0x87AA ? */
    u8 field_0x87ab[0x3];          /* 0x87AB */
    u16 field_0x87ae;              /* 0x87AE ? */
    u8 field_0x87b0[0xD9];         /* 0x87B0 */
    u8 field_0x8889;               /* 0x8889 ? */
    u8 field_0x888a;               /* 0x888A ? */
    u8 field_0x888b[0xDE];         /* 0x888B */
    u8 field_0x8969;               /* 0x8969 ? */
    u8 field_0x896a[672];          /* 0x896A ?: 3 of 0xe0 bytes, u8 first in each */
    u8 field_0x8c0a;               /* 0x8C0A ? */
    u8 field_0x8c0b[0xDF];         /* 0x8C0B */
    u8 field_0x8cea;               /* 0x8CEA ? */
    u8 field_0x8ceb[0xDE];         /* 0x8CEB */
    u8 field_0x8dc9;               /* 0x8DC9 ? */
    u8 field_0x8dca;               /* 0x8DCA ? */
    u8 field_0x8dcb[0x3];          /* 0x8DCB */
    u16 field_0x8dce;              /* 0x8DCE ? */
    u8 field_0x8dd0[0xDA];         /* 0x8DD0 */
    u8 field_0x8eaa;               /* 0x8EAA ? */
    u8 field_0x8eab[0x3];          /* 0x8EAB */
    u8 field_0x8eae[672];          /* 0x8EAE ?: 3 of 0xe0 bytes, u16 first in each */
    u8 field_0x914e[0xDC];         /* 0x914E */
    u8 field_0x922a;               /* 0x922A ? */
    u8 field_0x922b[0x3];          /* 0x922B */
    u16 field_0x922e;              /* 0x922E ? */
    u8 field_0x9230[0xDA];         /* 0x9230 */
    u8 field_0x930a;               /* 0x930A ? */
    u8 field_0x930b[0x3];          /* 0x930B */
    u16 field_0x930e;              /* 0x930E ? */
    u8 field_0x9310[0xDA];         /* 0x9310 */
    u8 field_0x93ea;               /* 0x93EA ? */
    u8 field_0x93eb[0x3];          /* 0x93EB */
    u16 field_0x93ee;              /* 0x93EE ? */
    u8 field_0x93f0[0xDA];         /* 0x93F0 */
    u8 field_0x94ca;               /* 0x94CA ? */
    u8 field_0x94cb[0x3];          /* 0x94CB */
    u16 field_0x94ce;              /* 0x94CE ? */
    u8 field_0x94d0[0xDA];         /* 0x94D0 */
    u8 field_0x95aa[1120];         /* 0x95AA ?: 5 of 0xe0 bytes, u8 first in each */
    u8 field_0x9a0a;               /* 0x9A0A ? */
    u8 field_0x9a0b[0x3];          /* 0x9A0B */
    u16 field_0x9a0e;              /* 0x9A0E ? */
    u8 field_0x9a10[0xDA];         /* 0x9A10 */
    u8 field_0x9aea[1120];         /* 0x9AEA ?: 5 of 0xe0 bytes, u8 first in each */
    u8 field_0x9f4a;               /* 0x9F4A ? */
    u8 field_0x9f4b[0x3];          /* 0x9F4B */
    u8 field_0x9f4e[1792];         /* 0x9F4E ?: 8 of 0xe0 bytes, u16 first in each */
    u8 field_0xa64e[0xDC];         /* 0xA64E */
    u8 field_0xa72a;               /* 0xA72A ? */
    u8 field_0xa72b[0xDE];         /* 0xA72B */
    u8 field_0xa809;               /* 0xA809 ? */
    u8 field_0xa80a;               /* 0xA80A ? */
    u8 field_0xa80b[0x3];          /* 0xA80B */
    u16 field_0xa80e;              /* 0xA80E ? */
    u8 field_0xa810[0xD9];         /* 0xA810 */
    u8 field_0xa8e9;               /* 0xA8E9 ? */
    u8 field_0xa8ea;               /* 0xA8EA ? */
    u8 field_0xa8eb[0x3];          /* 0xA8EB */
    u16 field_0xa8ee;              /* 0xA8EE ? */
    u8 field_0xa8f0[0x70];         /* 0xA8F0 */
    int field_0xa960;              /* 0xA960 ? */
    u8 field_0xa964[0x65];         /* 0xA964 */
    u8 field_0xa9c9;               /* 0xA9C9 ? */
    u8 field_0xa9ca;               /* 0xA9CA ? */
    u8 field_0xa9cb[0x3];          /* 0xA9CB */
    u16 field_0xa9ce;              /* 0xA9CE ? */
    u8 field_0xa9d0[0x70];         /* 0xA9D0 */
    u8 field_0xaa40[2464];         /* 0xAA40 ?: 11 of 0xe0 bytes, int first in each */
    u8 field_0xb3e0[0x69];         /* 0xB3E0 */
    u8 field_0xb449;               /* 0xB449 ? */
    u8 field_0xb44a;               /* 0xB44A ? */
    u8 field_0xb44b[0x3];          /* 0xB44B */
    u16 field_0xb44e;              /* 0xB44E ? */
    u8 field_0xb450[0xD9];         /* 0xB450 */
    u8 field_0xb529;               /* 0xB529 ? */
    u8 field_0xb52a;               /* 0xB52A ? */
    u8 field_0xb52b[0x3];          /* 0xB52B */
    u16 field_0xb52e;              /* 0xB52E ? */
    u8 field_0xb530[0x70];         /* 0xB530 */
    int field_0xb5a0;              /* 0xB5A0 ? */
    u8 field_0xb5a4[0x65];         /* 0xB5A4 */
    u8 field_0xb609;               /* 0xB609 ? */
    u8 field_0xb60a;               /* 0xB60A ? */
    u8 field_0xb60b[0x3];          /* 0xB60B */
    u16 field_0xb60e;              /* 0xB60E ? */
    u8 field_0xb610[0x70];         /* 0xB610 */
    u8 field_0xb680[4256];         /* 0xB680 ?: 19 of 0xe0 bytes, int first in each */
    u8 field_0xc720[0x8];          /* 0xC720 */
    u8 field_0xc728[6944];         /* 0xC728 ?: 31 of 0xe0 bytes, cDrawNumber first in each */
    cDrawNumber field_0xe248;      /* 0xE248 */
    u8 field_0xe2a0[0xC];          /* 0xE2A0 */
    f32 field_0xe2ac;              /* 0xE2AC ? */
    VEC field_0xe2b0;              /* 0xE2B0 ? */
    u8 field_0xe2c0[0x3E];         /* 0xE2C0 */
    u8 field_0xe2fe;               /* 0xE2FE ? */
    u8 field_0xe2ff;               /* 0xE2FF ? */
    u8 field_0xe300;               /* 0xE300 ? */
    u8 field_0xe301;               /* 0xE301 ? */
    u8 field_0xe302[0x2];          /* 0xE302 */
    u16 field_0xe304;              /* 0xE304 ? */
    u8 field_0xe306[0x54];         /* 0xE306 */
    u8 field_0xe35a;               /* 0xE35A ? */
    u8 field_0xe35b;               /* 0xE35B ? */
    u8 field_0xe35c;               /* 0xE35C ? */
    u8 field_0xe35d;               /* 0xE35D ? */
    u8 field_0xe35e[0x2];          /* 0xE35E */
    u16 field_0xe360;              /* 0xE360 ? */
    u8 field_0xe362[0x54];         /* 0xE362 */
    u8 field_0xe3b6;               /* 0xE3B6 ? */
    u8 field_0xe3b7;               /* 0xE3B7 ? */
    u8 field_0xe3b8;               /* 0xE3B8 ? */
    u8 field_0xe3b9;               /* 0xE3B9 ? */
    u8 field_0xe3ba[0x2];          /* 0xE3BA */
    u16 field_0xe3bc;              /* 0xE3BC ? */
    u8 field_0xe3be[0x55];         /* 0xE3BE */
    u8 field_0xe413;               /* 0xE413 ? */
    u8 field_0xe414;               /* 0xE414 ? */
    u8 field_0xe415;               /* 0xE415 ? */
    u8 field_0xe416[0x2];          /* 0xE416 */
    u16 field_0xe418;              /* 0xE418 ? */
    u8 field_0xe41a[0x55];         /* 0xE41A */
    u8 field_0xe46f;               /* 0xE46F ? */
    u8 field_0xe470;               /* 0xE470 ? */
    u8 field_0xe471;               /* 0xE471 ? */
    u8 field_0xe472[0x2];          /* 0xE472 */
    u8 field_0xe474[552];          /* 0xE474 ?: 6 of 0x5c bytes, u16 first in each */
    u8 field_0xe69c[0x56];         /* 0xE69C */
    u8 field_0xe6f2;               /* 0xE6F2 ? */
    u8 field_0xe6f3;               /* 0xE6F3 */
    u8 field_0xe6f4[0x5];          /* 0xE6F4 */
    u8 field_0xe6f9;               /* 0xE6F9 */
    u8 field_0xe6fa;               /* 0xE6FA */
    u8 field_0xe6fb[0x75];         /* 0xE6FB */
    int field_0xe770;              /* 0xE770 */
    u8 field_0xe774[0x4];          /* 0xE774 */
    cDrawNumber field_0xe778;      /* 0xE778 */
    cIdObject *field_0xe7d0[2];    /* 0xE7D0 */
    cIdPoly4FT *field_0xe7d8[250]; /* 0xE7D8 */
    cIdPoly4GT *field_0xebc0;      /* 0xEBC0 */
    u8 field_0xebc4;               /* 0xEBC4 ? */
    u8 field_0xebc5[221];          /* 0xEBC5 ? */
    u8 field_0xeca2[31];           /* 0xECA2 ? */
    u8 field_0xecc1;               /* 0xECC1 ? */
    u8 field_0xecc2[254];          /* 0xECC2 ? */
    void *field_0xedc0;            /* 0xEDC0 ? */
    void *field_0xedc4;            /* 0xEDC4 */
    cLoadID field_0xedc8;          /* 0xEDC8 */
    u16 field_0xef6c;              /* 0xEF6C */
    s8 field_0xef6e;               /* 0xEF6E ? */
    u8 field_0xef6f;               /* 0xEF6F ? */
    int field_0xef70;              /* 0xEF70 ? */
    int field_0xef74;              /* 0xEF74 ? */
    int field_0xef78;              /* 0xEF78 */
    int field_0xef7c;              /* 0xEF7C */
    int field_0xef80;              /* 0xEF80 ? */
    int field_0xef84;              /* 0xEF84 ? */
    int field_0xef88;              /* 0xEF88 */
    int field_0xef8c;              /* 0xEF8C ? */
    u8 field_0xef90[0xC];          /* 0xEF90 */
    int field_0xef9c;              /* 0xEF9C ? */
    u8 field_0xefa0[0x2];          /* 0xEFA0 */
    u16 field_0xefa2;              /* 0xEFA2 ? */
    u8 field_0xefa4;               /* 0xEFA4 */
    u8 field_0xefa5[0x3];          /* 0xEFA5 */
    int field_0xefa8;              /* 0xEFA8 */
    cDrawNumber field_0xefac;      /* 0xEFAC */
    cDrawNumber field_0xf004[28];  /* 0xF004 */
    cDrawNumber field_0xf9a4;      /* 0xF9A4 */
    cDrawNumber field_0xf9fc;      /* 0xF9FC */
    cDrawNumber field_0xfa54;      /* 0xFA54 */
    u8 field_0xfaac[0x14];         /* 0xFAAC */
    u8 field_0xfac0;               /* 0xFAC0 */
    u8 field_0xfac1;               /* 0xFAC1 */
    u8 field_0xfac2;               /* 0xFAC2 */
    u8 field_0xfac3;               /* 0xFAC3 */
    u8 field_0xfac4;               /* 0xFAC4 ? */
    u8 field_0xfac5[0x1];          /* 0xFAC5 */
    u16 field_0xfac6;              /* 0xFAC6 ? */
    u16 field_0xfac8;              /* 0xFAC8 ? */
    u8 field_0xfaca[0x2];          /* 0xFACA */
    int field_0xfacc;              /* 0xFACC ? */
    int field_0xfad0;              /* 0xFAD0 ? */
    u8 field_0xfad4[0x18E];        /* 0xFAD4 */
    u8 field_0xfc62;               /* 0xFC62 */
    u8 field_0xfc63;               /* 0xFC63 */
    f32 field_0xfc64;              /* 0xFC64 */
    u8 field_0xfc68[0x8];          /* 0xFC68 */
    int field_0xfc70;              /* 0xFC70 ? */
    u8 field_0xfc74;               /* 0xFC74 */
    u8 field_0xfc75;               /* 0xFC75 */
    u8 field_0xfc76[0x2];          /* 0xFC76 */
    int field_0xfc78;              /* 0xFC78 */
    int field_0xfc7c;              /* 0xFC7C */
    int field_0xfc80;              /* 0xFC80 */
    u8 field_0xfc84;               /* 0xFC84 */
    u8 field_0xfc85[0x3];          /* 0xFC85 */
    u16 field_0xfc88;              /* 0xFC88 */
    u8 field_0xfc8a[0x2];          /* 0xFC8A */
    u16 field_0xfc8c;              /* 0xFC8C */
    u8 field_0xfc8e[0x2];          /* 0xFC8E */
    int field_0xfc90[2];           /* 0xFC90 ? */
    int field_0xfc98[2];           /* 0xFC98 ? */
    int field_0xfca0[2];           /* 0xFCA0 ? */
    int field_0xfca8[2];           /* 0xFCA8 ? */
    int field_0xfcb0[2];           /* 0xFCB0 ? */
    int field_0xfcb8;              /* 0xFCB8 ? */
    u8 field_0xfcbc[0x4];          /* 0xFCBC */
    int field_0xfcc0[2];           /* 0xFCC0 ? */
    u8 field_0xfcc8[0x14];         /* 0xFCC8 */
    u8 field_0xfcdc;               /* 0xFCDC */
    u8 field_0xfcdd[0x1];          /* 0xFCDD */
    u16 field_0xfcde;              /* 0xFCDE */
    int field_0xfce0;              /* 0xFCE0 */
    int field_0xfce4;              /* 0xFCE4 ? */
    u8 field_0xfce8[0x1];          /* 0xFCE8 */
    s8 field_0xfce9;               /* 0xFCE9 */
    u8 field_0xfcea[0x2];          /* 0xFCEA */
    f32 field_0xfcec;              /* 0xFCEC */
    u8 field_0xfcf0;               /* 0xFCF0 */
    u8 field_0xfcf1[0x1];          /* 0xFCF1 */
    u16 field_0xfcf2;              /* 0xFCF2 ? */
    int field_0xfcf4;              /* 0xFCF4 ? */
    int field_0xfcf8;              /* 0xFCF8 ? */
    u8 field_0xfcfc[0x1];          /* 0xFCFC */
    u8 field_0xfcfd;               /* 0xFCFD ? */
    u8 field_0xfcfe[0x6];          /* 0xFCFE */
    u8 field_0xfd04;               /* 0xFD04 */
    /* size 0xFD10 */
};

#endif
