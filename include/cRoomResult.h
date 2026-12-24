#ifndef CROOMRESULT_H
#define CROOMRESULT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cMissionAccomplishment.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct BGWk;
class cIdPoly4FT;

/* What a battle has brought. */
class cRoomResult : public cIdBase
{
public:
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
        field_0x530 = 4;
        field_0x534 = 0;
        field_0xf61c = 1;
    }

    int field_0x530;               /* 0x530 */
    u8 field_0x534;                /* 0x534 */
    u8 field_0x535;                /* 0x535 */
    u8 field_0x536;                /* 0x536 */
    u8 field_0x537[0x9];           /* 0x537 */
    u8 field_0x540;                /* 0x540 */
    u8 field_0x541[0x5];           /* 0x541 */
    u8 field_0x546;                /* 0x546 ? */
    u8 field_0x547;                /* 0x547 ? */
    u8 field_0x548;                /* 0x548 ? */
    u8 field_0x549;                /* 0x549 ? */
    u8 field_0x54a;                /* 0x54A ? */
    u8 field_0x54b;                /* 0x54B ? */
    u8 field_0x54c[0x2];           /* 0x54C */
    u16 field_0x54e;               /* 0x54E ? */
    f32 field_0x550;               /* 0x550 ? */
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
    u8 field_0x620[0x88];          /* 0x620 */
    cDrawNumber field_0x6a8;       /* 0x6A8 */
    u8 field_0x700[0x9];           /* 0x700 */
    u8 field_0x709;                /* 0x709 ? */
    u8 field_0x70a;                /* 0x70A ? */
    u8 field_0x70b[0x3];           /* 0x70B */
    u16 field_0x70e;               /* 0x70E ? */
    u8 field_0x710[0xD9];          /* 0x710 */
    u8 field_0x7e9;                /* 0x7E9 ? */
    u8 field_0x7ea;                /* 0x7EA ? */
    u8 field_0x7eb[0x3];           /* 0x7EB */
    u8 field_0x7ee[448];           /* 0x7EE ?: 2 of 0xe0 bytes, u16 first in each */
    u8 field_0x9ae[0xDB];          /* 0x9AE */
    u8 field_0xa89;                /* 0xA89 ? */
    u8 field_0xa8a;                /* 0xA8A ? */
    u8 field_0xa8b;                /* 0xA8B ? */
    u8 field_0xa8c[0x2];           /* 0xA8C */
    u16 field_0xa8e;               /* 0xA8E ? */
    u8 field_0xa90[0x1B9];         /* 0xA90 */
    u8 field_0xc49;                /* 0xC49 ? */
    u8 field_0xc4a;                /* 0xC4A ? */
    u8 field_0xc4b[0x3];           /* 0xC4B */
    u16 field_0xc4e;               /* 0xC4E ? */
    u8 field_0xc50[0x60];          /* 0xC50 */
    f32 field_0xcb0;               /* 0xCB0 ? */
    u8 field_0xcb4[0x75];          /* 0xCB4 */
    u8 field_0xd29;                /* 0xD29 ? */
    u8 field_0xd2a;                /* 0xD2A ? */
    u8 field_0xd2b[0x3];           /* 0xD2B */
    u16 field_0xd2e;               /* 0xD2E ? */
    u8 field_0xd30[0xDA];          /* 0xD30 */
    u8 field_0xe0a;                /* 0xE0A ? */
    u8 field_0xe0b[0x3];           /* 0xE0B */
    u16 field_0xe0e;               /* 0xE0E ? */
    u8 field_0xe10[0xDA];          /* 0xE10 */
    u8 field_0xeea;                /* 0xEEA ? */
    u8 field_0xeeb[0x3];           /* 0xEEB */
    u8 field_0xeee[6272];          /* 0xEEE ?: 28 of 0xe0 bytes, u16 first in each */
    u8 field_0x276e[0xDB];         /* 0x276E */
    u8 field_0x2849;               /* 0x2849 ? */
    u8 field_0x284a;               /* 0x284A ? */
    u8 field_0x284b[0xDE];         /* 0x284B */
    u8 field_0x2929;               /* 0x2929 ? */
    u8 field_0x292a[6272];         /* 0x292A ?: 28 of 0xe0 bytes, u8 first in each */
    u8 field_0x41aa[0xDF];         /* 0x41AA */
    u8 field_0x4289;               /* 0x4289 ? */
    u8 field_0x428a;               /* 0x428A ? */
    u8 field_0x428b;               /* 0x428B ? */
    u8 field_0x428c[0x2];          /* 0x428C */
    u16 field_0x428e;              /* 0x428E ? */
    u8 field_0x4290[0xD9];         /* 0x4290 */
    u8 field_0x4369;               /* 0x4369 ? */
    u8 field_0x436a;               /* 0x436A ? */
    u8 field_0x436b[0x3];          /* 0x436B */
    u16 field_0x436e;              /* 0x436E ? */
    u8 field_0x4370[0x60];         /* 0x4370 */
    f32 field_0x43d0;              /* 0x43D0 ? */
    u8 field_0x43d4[0x75];         /* 0x43D4 */
    u8 field_0x4449;               /* 0x4449 ? */
    u8 field_0x444a;               /* 0x444A ? */
    u8 field_0x444b[0x3];          /* 0x444B */
    u16 field_0x444e;              /* 0x444E ? */
    u8 field_0x4450[0x60];         /* 0x4450 */
    f32 field_0x44b0;              /* 0x44B0 ? */
    u8 field_0x44b4[0x75];         /* 0x44B4 */
    u8 field_0x4529;               /* 0x4529 ? */
    u8 field_0x452a;               /* 0x452A ? */
    u8 field_0x452b[0x3];          /* 0x452B */
    u16 field_0x452e;              /* 0x452E ? */
    f32 field_0x4530;              /* 0x4530 ? */
    f32 field_0x4534;              /* 0x4534 ? */
    u8 field_0x4538[0xD1];         /* 0x4538 */
    u8 field_0x4609;               /* 0x4609 ? */
    u8 field_0x460a;               /* 0x460A ? */
    u8 field_0x460b[0x3];          /* 0x460B */
    u16 field_0x460e;              /* 0x460E ? */
    u8 field_0x4610[0xD9];         /* 0x4610 */
    u8 field_0x46e9;               /* 0x46E9 ? */
    u8 field_0x46ea;               /* 0x46EA ? */
    u8 field_0x46eb[0x3];          /* 0x46EB */
    u16 field_0x46ee;              /* 0x46EE ? */
    u8 field_0x46f0[0xD9];         /* 0x46F0 */
    u8 field_0x47c9;               /* 0x47C9 ? */
    u8 field_0x47ca;               /* 0x47CA ? */
    u8 field_0x47cb[0xDE];         /* 0x47CB */
    u8 field_0x48a9;               /* 0x48A9 ? */
    u8 field_0x48aa[448];          /* 0x48AA ?: 2 of 0xe0 bytes, u8 first in each */
    u8 field_0x4a6a[5824];         /* 0x4A6A ?: 26 of 0xe0 bytes, u8 first in each */
    u8 field_0x612a[0xDF];         /* 0x612A */
    u8 field_0x6209;               /* 0x6209 ? */
    u8 field_0x620a;               /* 0x620A ? */
    u8 field_0x620b[0x3];          /* 0x620B */
    u16 field_0x620e;              /* 0x620E ? */
    u8 field_0x6210[0x60];         /* 0x6210 */
    f32 field_0x6270;              /* 0x6270 ? */
    int field_0x6274;              /* 0x6274 ? */
    f32 field_0x6278;              /* 0x6278 ? */
    u8 field_0x627c[0x6D];         /* 0x627C */
    u8 field_0x62e9;               /* 0x62E9 ? */
    u8 field_0x62ea;               /* 0x62EA ? */
    u8 field_0x62eb[0x3];          /* 0x62EB */
    u16 field_0x62ee;              /* 0x62EE ? */
    u8 field_0x62f0[0x60];         /* 0x62F0 */
    f32 field_0x6350;              /* 0x6350 ? */
    int field_0x6354;              /* 0x6354 ? */
    f32 field_0x6358;              /* 0x6358 ? */
    u8 field_0x635c[0x6D];         /* 0x635C */
    u8 field_0x63c9;               /* 0x63C9 ? */
    u8 field_0x63ca;               /* 0x63CA ? */
    u8 field_0x63cb[0x3];          /* 0x63CB */
    u16 field_0x63ce;              /* 0x63CE ? */
    u8 field_0x63d0[0xD9];         /* 0x63D0 */
    u8 field_0x64a9;               /* 0x64A9 ? */
    u8 field_0x64aa;               /* 0x64AA ? */
    u8 field_0x64ab[0x3];          /* 0x64AB */
    u16 field_0x64ae;              /* 0x64AE ? */
    u8 field_0x64b0[0xD9];         /* 0x64B0 */
    u8 field_0x6589;               /* 0x6589 ? */
    u8 field_0x658a;               /* 0x658A ? */
    u8 field_0x658b[0x3];          /* 0x658B */
    u16 field_0x658e;              /* 0x658E ? */
    u8 field_0x6590[0xD9];         /* 0x6590 */
    u8 field_0x6669;               /* 0x6669 ? */
    u8 field_0x666a;               /* 0x666A ? */
    u8 field_0x666b[0x65];         /* 0x666B */
    f32 field_0x66d0;              /* 0x66D0 ? */
    int field_0x66d4;              /* 0x66D4 ? */
    f32 field_0x66d8;              /* 0x66D8 ? */
    u8 field_0x66dc[0x6D];         /* 0x66DC */
    u8 field_0x6749;               /* 0x6749 ? */
    u8 field_0x674a;               /* 0x674A ? */
    u8 field_0x674b[0x3];          /* 0x674B */
    u16 field_0x674e;              /* 0x674E ? */
    u8 field_0x6750[0x60];         /* 0x6750 */
    f32 field_0x67b0;              /* 0x67B0 ? */
    int field_0x67b4;              /* 0x67B4 ? */
    u8 field_0x67b8[672];          /* 0x67B8 ?: 3 of 0xe0 bytes, float first in each */
    u8 field_0x6a58[0x68];         /* 0x6A58 */
    SSWk field_0x6ac0;             /* 0x6AC0 */
    u8 field_0x7380[0x1350];       /* 0x7380 */
    f32 field_0x86d0;              /* 0x86D0 ? */
    u8 field_0x86d4[0x615];        /* 0x86D4 */
    u8 field_0x8ce9;               /* 0x8CE9 ? */
    u8 field_0x8cea[448];          /* 0x8CEA ?: 2 of 0xe0 bytes, u8 first in each */
    u8 field_0x8eaa[0xDF];         /* 0x8EAA */
    u8 field_0x8f89;               /* 0x8F89 ? */
    u8 field_0x8f8a;               /* 0x8F8A ? */
    u8 field_0x8f8b[0x3];          /* 0x8F8B */
    u16 field_0x8f8e;              /* 0x8F8E ? */
    u8 field_0x8f90[0xD9];         /* 0x8F90 */
    u8 field_0x9069;               /* 0x9069 ? */
    u8 field_0x906a;               /* 0x906A ? */
    u8 field_0x906b[0x3];          /* 0x906B */
    u16 field_0x906e;              /* 0x906E ? */
    u8 field_0x9070[0xD9];         /* 0x9070 */
    u8 field_0x9149;               /* 0x9149 ? */
    u8 field_0x914a;               /* 0x914A ? */
    u8 field_0x914b[0x3];          /* 0x914B */
    u16 field_0x914e;              /* 0x914E ? */
    u8 field_0x9150[0x60];         /* 0x9150 */
    f32 field_0x91b0;              /* 0x91B0 ? */
    int field_0x91b4;              /* 0x91B4 ? */
    f32 field_0x91b8;              /* 0x91B8 ? */
    u8 field_0x91bc[0x6D];         /* 0x91BC */
    u8 field_0x9229;               /* 0x9229 ? */
    u8 field_0x922a;               /* 0x922A ? */
    u8 field_0x922b[0x3];          /* 0x922B */
    u16 field_0x922e;              /* 0x922E ? */
    u8 field_0x9230[0x70];         /* 0x9230 */
    int field_0x92a0;              /* 0x92A0 ? */
    u8 field_0x92a4[0x65];         /* 0x92A4 */
    u8 field_0x9309;               /* 0x9309 ? */
    u8 field_0x930a;               /* 0x930A ? */
    u8 field_0x930b[0x3];          /* 0x930B */
    u16 field_0x930e;              /* 0x930E ? */
    u8 field_0x9310[0x70];         /* 0x9310 */
    int field_0x9380;              /* 0x9380 ? */
    u8 field_0x9384[0x65];         /* 0x9384 */
    u8 field_0x93e9;               /* 0x93E9 ? */
    u8 field_0x93ea;               /* 0x93EA ? */
    u8 field_0x93eb[0x75];         /* 0x93EB */
    int field_0x9460;              /* 0x9460 ? */
    u8 field_0x9464[0x65];         /* 0x9464 */
    u8 field_0x94c9;               /* 0x94C9 ? */
    u8 field_0x94ca;               /* 0x94CA ? */
    u8 field_0x94cb[0x75];         /* 0x94CB */
    int field_0x9540;              /* 0x9540 ? */
    u8 field_0x9544[0x65];         /* 0x9544 */
    u8 field_0x95a9;               /* 0x95A9 ? */
    u8 field_0x95aa;               /* 0x95AA ? */
    u8 field_0x95ab[0x75];         /* 0x95AB */
    int field_0x9620;              /* 0x9620 ? */
    u8 field_0x9624[0x145];        /* 0x9624 */
    u8 field_0x9769;               /* 0x9769 ? */
    u8 field_0x976a;               /* 0x976A ? */
    u8 field_0x976b[0x75];         /* 0x976B */
    int field_0x97e0;              /* 0x97E0 ? */
    u8 field_0x97e4[0x65];         /* 0x97E4 */
    u8 field_0x9849;               /* 0x9849 ? */
    u8 field_0x984a[448];          /* 0x984A ?: 2 of 0xe0 bytes, u8 first in each */
    u8 field_0x9a0a[0xDF];         /* 0x9A0A */
    u8 field_0x9ae9;               /* 0x9AE9 ? */
    u8 field_0x9aea[1792];         /* 0x9AEA ?: 8 of 0xe0 bytes, u8 first in each */
    u8 field_0xa1ea[0xDF];         /* 0xA1EA */
    u8 field_0xa2c9;               /* 0xA2C9 ? */
    u8 field_0xa2ca;               /* 0xA2CA ? */
    u8 field_0xa2cb[0xDE];         /* 0xA2CB */
    u8 field_0xa3a9;               /* 0xA3A9 ? */
    u8 field_0xa3aa[6272];         /* 0xA3AA ?: 28 of 0xe0 bytes, u8 first in each */
    u8 field_0xbc2a[0xDF];         /* 0xBC2A */
    u8 field_0xbd09;               /* 0xBD09 ? */
    u8 field_0xbd0a;               /* 0xBD0A ? */
    u8 field_0xbd0b[0x3];          /* 0xBD0B */
    u16 field_0xbd0e;              /* 0xBD0E ? */
    u8 field_0xbd10[0x60];         /* 0xBD10 */
    f32 field_0xbd70;              /* 0xBD70 ? */
    u8 field_0xbd74[0x75];         /* 0xBD74 */
    u8 field_0xbde9;               /* 0xBDE9 ? */
    u8 field_0xbdea;               /* 0xBDEA ? */
    u8 field_0xbdeb[0x3];          /* 0xBDEB */
    u16 field_0xbdee;              /* 0xBDEE ? */
    u8 field_0xbdf0[0xD8];         /* 0xBDF0 */
    u8 field_0xbec8;               /* 0xBEC8 ? */
    u8 field_0xbec9[0x1];          /* 0xBEC9 */
    u8 field_0xbeca;               /* 0xBECA ? */
    u8 field_0xbecb[0x3];          /* 0xBECB */
    u16 field_0xbece;              /* 0xBECE ? */
    u8 field_0xbed0[0xD9];         /* 0xBED0 */
    u8 field_0xbfa9;               /* 0xBFA9 ? */
    u8 field_0xbfaa;               /* 0xBFAA ? */
    u8 field_0xbfab[0x3];          /* 0xBFAB */
    u16 field_0xbfae;              /* 0xBFAE ? */
    u8 field_0xbfb0[0xD9];         /* 0xBFB0 */
    u8 field_0xc089;               /* 0xC089 ? */
    u8 field_0xc08a;               /* 0xC08A ? */
    u8 field_0xc08b[0xDE];         /* 0xC08B */
    u8 field_0xc169;               /* 0xC169 ? */
    u8 field_0xc16a[896];          /* 0xC16A ?: 4 of 0xe0 bytes, u8 first in each */
    u8 field_0xc4ea[0xDF];         /* 0xC4EA */
    u8 field_0xc5c9;               /* 0xC5C9 ? */
    u8 field_0xc5ca;               /* 0xC5CA ? */
    u8 field_0xc5cb[0xDE];         /* 0xC5CB */
    u8 field_0xc6a9;               /* 0xC6A9 ? */
    u8 field_0xc6aa;               /* 0xC6AA ? */
    u8 field_0xc6ab[0x7D];         /* 0xC6AB */
    u8 field_0xc728[448];          /* 0xC728 ?: 2 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xc8e8[0x61];         /* 0xC8E8 */
    u8 field_0xc949;               /* 0xC949 ? */
    u8 field_0xc94a;               /* 0xC94A ? */
    u8 field_0xc94b[0x3];          /* 0xC94B */
    u16 field_0xc94e;              /* 0xC94E ? */
    u8 field_0xc950[0xD9];         /* 0xC950 */
    u8 field_0xca29;               /* 0xCA29 ? */
    u8 field_0xca2a;               /* 0xCA2A ? */
    u8 field_0xca2b[0x3];          /* 0xCA2B */
    u16 field_0xca2e;              /* 0xCA2E ? */
    u8 field_0xca30[0xD9];         /* 0xCA30 */
    u8 field_0xcb09;               /* 0xCB09 ? */
    u8 field_0xcb0a;               /* 0xCB0A ? */
    u8 field_0xcb0b[0x65];         /* 0xCB0B */
    f32 field_0xcb70;              /* 0xCB70 ? */
    int field_0xcb74;              /* 0xCB74 ? */
    f32 field_0xcb78;              /* 0xCB78 ? */
    u8 field_0xcb7c[0x6D];         /* 0xCB7C */
    u8 field_0xcbe9;               /* 0xCBE9 ? */
    u8 field_0xcbea;               /* 0xCBEA ? */
    u8 field_0xcbeb[0xDE];         /* 0xCBEB */
    u8 field_0xccc9;               /* 0xCCC9 ? */
    u8 field_0xccca[2912];         /* 0xCCCA ?: 13 of 0xe0 bytes, u8 first in each */
    u8 field_0xd82a[0xE];          /* 0xD82A */
    f32 field_0xd838;              /* 0xD838 ? */
    u8 field_0xd83c[0xDC];         /* 0xD83C */
    f32 field_0xd918;              /* 0xD918 ? */
    u8 field_0xd91c[0x92C];        /* 0xD91C */
    cDrawNumber field_0xe248;      /* 0xE248 */
    u8 field_0xe2a0[0xC];          /* 0xE2A0 */
    f32 field_0xe2ac;              /* 0xE2AC ? */
    u8 field_0xe2b0[1012];         /* 0xE2B0 ?: 11 of 0x5c bytes, tagVec first in each */
    u8 field_0xe6a4[0x4C];         /* 0xE6A4 */
    cIdObject *field_0xe6f0[2];    /* 0xE6F0 */
    cIdPoly4FT *field_0xe6f8[250]; /* 0xE6F8 */
    cIdObject *field_0xeae0;       /* 0xEAE0 */
    u8 field_0xeae4;               /* 0xEAE4 ? */
    u8 field_0xeae5[221];          /* 0xEAE5 ? */
    u8 field_0xebc2[31];           /* 0xEBC2 ? */
    u8 field_0xebe1;               /* 0xEBE1 ? */
    u8 field_0xebe2[254];          /* 0xEBE2 ? */
    void *field_0xece0;            /* 0xECE0 ? */
    void *field_0xece4;            /* 0xECE4 */
    cLoadID field_0xece8;          /* 0xECE8 */
    u16 field_0xee8c;              /* 0xEE8C ? */
    s8 field_0xee8e;               /* 0xEE8E ? */
    u8 field_0xee8f;               /* 0xEE8F ? */
    int field_0xee90;              /* 0xEE90 */
    u8 field_0xee94[0x18];         /* 0xEE94 */
    int field_0xeeac;              /* 0xEEAC ? */
    u8 field_0xeeb0[0x12];         /* 0xEEB0 */
    u16 field_0xeec2;              /* 0xEEC2 */
    u16 field_0xeec4;              /* 0xEEC4 ? */
    u8 field_0xeec6[0xA];          /* 0xEEC6 */
    cShake field_0xeed0;           /* 0xEED0 */
    cShake field_0xef50[4];        /* 0xEF50 */
    ShakeParam field_0xf150;       /* 0xF150 */
    u8 field_0xf190[0x8C];         /* 0xF190 */
    int field_0xf21c;              /* 0xF21C */
    int field_0xf220;              /* 0xF220 ? */
    int field_0xf224;              /* 0xF224 ? */
    f32 field_0xf228;              /* 0xF228 */
    int field_0xf22c;              /* 0xF22C ? */
    f32 field_0xf230;              /* 0xF230 */
    f32 field_0xf234;              /* 0xF234 */
    u8 field_0xf238;               /* 0xF238 ? */
    u8 field_0xf239;               /* 0xF239 */
    u8 field_0xf23a[0x2];          /* 0xF23A */
    f32 field_0xf23c;              /* 0xF23C ? */
    f32 field_0xf240;              /* 0xF240 ? */
    f32 field_0xf244;              /* 0xF244 */
    u8 field_0xf248;               /* 0xF248 */
    u8 field_0xf249;               /* 0xF249 */
    u8 field_0xf24a;               /* 0xF24A */
    u8 field_0xf24b[0x3];          /* 0xF24B */
    u16 field_0xf24e;              /* 0xF24E ? */
    u16 field_0xf250;              /* 0xF250 ? */
    u8 field_0xf252[0x2];          /* 0xF252 */
    int field_0xf254;              /* 0xF254 ? */
    int field_0xf258;              /* 0xF258 ? */
    u8 field_0xf25c[0x4];          /* 0xF25C */
    f32 field_0xf260;              /* 0xF260 ? */
    f32 field_0xf264;              /* 0xF264 ? */
    u8 field_0xf268[0x8];          /* 0xF268 */
    f32 field_0xf270;              /* 0xF270 ? */
    u8 field_0xf274[352];          /* 0xF274 ?: 22 of 0x10 bytes, float first in each */
    u8 field_0xf3d4[0xE];          /* 0xF3D4 */
    u8 field_0xf3e2;               /* 0xF3E2 */
    u8 field_0xf3e3;               /* 0xF3E3 ? */
    f32 field_0xf3e4;              /* 0xF3E4 */
    u8 field_0xf3e8[0x8];          /* 0xF3E8 */
    f32 field_0xf3f0;              /* 0xF3F0 ? */
    u8 field_0xf3f4[0x8];          /* 0xF3F4 */
    u16 field_0xf3fc;              /* 0xF3FC */
    u8 field_0xf3fe[0x2];          /* 0xF3FE */
    u16 field_0xf400;              /* 0xF400 */
    u8 field_0xf402[0x2A];         /* 0xF402 */
    int field_0xf42c;              /* 0xF42C */
    u8 field_0xf430[0x14];         /* 0xF430 */
    int field_0xf444;              /* 0xF444 ? */
    u8 field_0xf448[0x8];          /* 0xF448 */
    u8 field_0xf450;               /* 0xF450 */
    u8 field_0xf451[0x1];          /* 0xF451 */
    u16 field_0xf452;              /* 0xF452 */
    int field_0xf454;              /* 0xF454 */
    int field_0xf458;              /* 0xF458 */
    u8 field_0xf45c;               /* 0xF45C */
    s8 field_0xf45d;               /* 0xF45D */
    u16 field_0xf45e;              /* 0xF45E ? */
    f32 field_0xf460;              /* 0xF460 */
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
    u8 field_0xf61c;               /* 0xF61C */
    u8 field_0xf61d;               /* 0xF61D */
    u8 field_0xf61e[0x2];          /* 0xF61E */
    /* size 0xF620 */
};

#endif
