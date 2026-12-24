#ifndef CPLAYERSELECT_H
#define CPLAYERSELECT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "cMissionAccomplishment.h"
#include "sub_id.h"
#include "vec.h"

struct SS_W_DATA;
class cIdPoly4FT;
class cIdPoly4GT;

struct SS_W_DATA
{
    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01;      /* 0x001 ? */
    u8 field_0x02;      /* 0x002 ? */
    u8 field_0x03[0x1]; /* 0x003 */
    u16 field_0x04;     /* 0x004 ? */
    u8 field_0x06[0x2]; /* 0x006 */
    int field_0x08;     /* 0x008 ? */
    u8 field_0x0c[0x4]; /* 0x00C */
    u8 field_0x10;      /* 0x010 ? */
    u8 field_0x11[0x3]; /* 0x011 */
    /* size 0x14 or more */
};

/* The choice of a character. */
class cPlayerSelect : public cIdBase
{
public:
    cPlayerSelect();
    virtual ~cPlayerSelect();
    virtual int execute();
    virtual void init();
    int ConvertMapID(u32);
    virtual void main();
    void main_free();
    virtual void release();
    void SetupCPURanking();
    int SetupMAXCPU(u16);
    void move();
    void move_free_PL();
    void move_free_STAGE();
    void select_DIFFICULTY();
    void EraseDiffObject();
    void select_DIFFICULTY_F();
    void select_PL();
    void select_PLF();
    void select_STAGE();
    void select_DIFFICULTY_sub(u8, u8);
    void select_DIFFICULTY_F_sub();
    int PickupPadData();
    void move_ss_work();
    void ss_w_setup_init_data(SS_W_DATA *);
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
    int move_XY(SSWk *);
    int move_widthXY(SSWk *);
    void ss_w_prog_type00(SSWk *);
    void ss_w_prog_type01(SSWk *);
    void ss_w_prog_type02(SSWk *);
    void SetupDark(SSWk *, f32);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void FadeOut_Alpha(SSWk *, f32);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    void ss_w_prog_type09(SSWk *);
    void ss_w_prog_type10(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    int Substitution_Tex(u8, u32, u32);
    void ss_auto_repeat();
    int Reserch_ClearStageNum();
    int Setup_BattleCounter(s8);
    void SetupDiffParts(u8);
    void SetupDiffParts_F(u8);
    void SetupDiffCursor1stPos(u8);
    void ControlAsyncLoad();
    void BG_Control();
    void BlackOut();
    void SetupEffect(SSWk *, u32, s8, u8);
    void RenewalPLDataPS();
    void RenewalPLDataPSF();
    void SetupOmikujiType();
    void Setup1stStageCursor(u32);
    void SetupPlusParameter();
    int CheckSamePL();
    virtual void toRelease()
    {
        field_0x530 = 3;
        field_0x534 = 0;
        field_0x535 = 0;
        field_0xef52 = 1;
    }

    int field_0x530;                  /* 0x530 */
    u8 field_0x534;                   /* 0x534 */
    u8 field_0x535;                   /* 0x535 */
    u8 field_0x536[0xA];              /* 0x536 */
    u8 field_0x540;                   /* 0x540 */
    u8 field_0x541[0x5];              /* 0x541 */
    u8 field_0x546;                   /* 0x546 ? */
    u8 field_0x547;                   /* 0x547 ? */
    u8 field_0x548;                   /* 0x548 ? */
    u8 field_0x549;                   /* 0x549 ? */
    u8 field_0x54a;                   /* 0x54A ? */
    u8 field_0x54b[0x3];              /* 0x54B */
    u16 field_0x54e;                  /* 0x54E ? */
    f32 field_0x550;                  /* 0x550 */
    f32 field_0x554;                  /* 0x554 */
    u8 field_0x558[0x30];             /* 0x558 */
    f32 field_0x588;                  /* 0x588 ? */
    f32 field_0x58c;                  /* 0x58C ? */
    u8 field_0x590[0x10];             /* 0x590 */
    f32 field_0x5a0;                  /* 0x5A0 */
    u8 field_0x5a4[0x18];             /* 0x5A4 */
    u8 field_0x5bc;                   /* 0x5BC */
    u8 field_0x5bd;                   /* 0x5BD */
    u8 field_0x5be[0x2];              /* 0x5BE */
    int field_0x5c0;                  /* 0x5C0 ? */
    u8 field_0x5c4;                   /* 0x5C4 ? */
    u8 field_0x5c5[0x3];              /* 0x5C5 */
    cDrawNumber field_0x5c8;          /* 0x5C8 */
    u8 field_0x620[0x88];             /* 0x620 */
    u8 field_0x6a8[672];              /* 0x6A8 ?: 3 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0x948[0x62];             /* 0x948 */
    u8 field_0x9aa;                   /* 0x9AA ? */
    u8 field_0x9ab[0xDF];             /* 0x9AB */
    u8 field_0xa8a;                   /* 0xA8A ? */
    u8 field_0xa8b[0xDF];             /* 0xA8B */
    u8 field_0xb6a;                   /* 0xB6A ? */
    u8 field_0xb6b[0xDF];             /* 0xB6B */
    u8 field_0xc4a[1344];             /* 0xC4A ?: 6 of 0xe0 bytes, u8 first in each */
    u8 field_0x118a;                  /* 0x118A ? */
    u8 field_0x118b[0xDF];            /* 0x118B */
    u8 field_0x126a;                  /* 0x126A ? */
    u8 field_0x126b[0x1BE];           /* 0x126B */
    u8 field_0x1429;                  /* 0x1429 ? */
    u8 field_0x142a;                  /* 0x142A ? */
    u8 field_0x142b[0x3];             /* 0x142B */
    u16 field_0x142e;                 /* 0x142E ? */
    u8 field_0x1430[0xD9];            /* 0x1430 */
    u8 field_0x1509;                  /* 0x1509 ? */
    u8 field_0x150a;                  /* 0x150A ? */
    u8 field_0x150b[0x1BF];           /* 0x150B */
    u8 field_0x16ca;                  /* 0x16CA ? */
    u8 field_0x16cb[0x3];             /* 0x16CB */
    u16 field_0x16ce;                 /* 0x16CE ? */
    u8 field_0x16d0[0xDA];            /* 0x16D0 */
    u8 field_0x17aa;                  /* 0x17AA ? */
    u8 field_0x17ab[0x3];             /* 0x17AB */
    u16 field_0x17ae;                 /* 0x17AE ? */
    u8 field_0x17b0[0xDA];            /* 0x17B0 */
    u8 field_0x188a;                  /* 0x188A ? */
    u8 field_0x188b[0xDF];            /* 0x188B */
    u8 field_0x196a[1568];            /* 0x196A ?: 7 of 0xe0 bytes, u8 first in each */
    u8 field_0x1f8a;                  /* 0x1F8A ? */
    u8 field_0x1f8b[0x1BF];           /* 0x1F8B */
    u8 field_0x214a;                  /* 0x214A ? */
    u8 field_0x214b[0x3D];            /* 0x214B */
    f32 field_0x2188;                 /* 0x2188 */
    u8 field_0x218c[0x9E];            /* 0x218C */
    u8 field_0x222a;                  /* 0x222A ? */
    u8 field_0x222b[0x3D];            /* 0x222B */
    u8 field_0x2268[896];             /* 0x2268 ?: 4 of 0xe0 bytes, float first in each */
    u8 field_0x25e8[0x98];            /* 0x25E8 */
    SSWk field_0x2680;                /* 0x2680 */
    u8 field_0x2f40[0x1CA];           /* 0x2F40 */
    u8 field_0x310a[448];             /* 0x310A ?: 2 of 0xe0 bytes, u8 first in each */
    u8 field_0x32ca[0xDF];            /* 0x32CA */
    u8 field_0x33a9;                  /* 0x33A9 ? */
    u8 field_0x33aa;                  /* 0x33AA ? */
    u8 field_0x33ab[0x3];             /* 0x33AB */
    u16 field_0x33ae;                 /* 0x33AE ? */
    u8 field_0x33b0[0xD9];            /* 0x33B0 */
    u8 field_0x3489;                  /* 0x3489 ? */
    u8 field_0x348a;                  /* 0x348A ? */
    u8 field_0x348b[0x3];             /* 0x348B */
    u16 field_0x348e;                 /* 0x348E ? */
    f32 field_0x3490;                 /* 0x3490 */
    f32 field_0x3494;                 /* 0x3494 */
    u8 field_0x3498[0xD1];            /* 0x3498 */
    u8 field_0x3569;                  /* 0x3569 ? */
    u8 field_0x356a;                  /* 0x356A ? */
    u8 field_0x356b[0x3];             /* 0x356B */
    u16 field_0x356e;                 /* 0x356E ? */
    u8 field_0x3570[0xD9];            /* 0x3570 */
    u8 field_0x3649;                  /* 0x3649 ? */
    u8 field_0x364a;                  /* 0x364A ? */
    u8 field_0x364b[0x3];             /* 0x364B */
    u16 field_0x364e;                 /* 0x364E ? */
    u8 field_0x3650[0xD9];            /* 0x3650 */
    u8 field_0x3729;                  /* 0x3729 ? */
    u8 field_0x372a;                  /* 0x372A ? */
    u8 field_0x372b[0x3];             /* 0x372B */
    u16 field_0x372e;                 /* 0x372E ? */
    u8 field_0x3730[0xD9];            /* 0x3730 */
    u8 field_0x3809;                  /* 0x3809 ? */
    u8 field_0x380a;                  /* 0x380A ? */
    u8 field_0x380b[0x3];             /* 0x380B */
    u16 field_0x380e;                 /* 0x380E ? */
    u8 field_0x3810[0xD9];            /* 0x3810 */
    u8 field_0x38e9;                  /* 0x38E9 ? */
    u8 field_0x38ea;                  /* 0x38EA ? */
    u8 field_0x38eb[0x3];             /* 0x38EB */
    u16 field_0x38ee;                 /* 0x38EE ? */
    u8 field_0x38f0[0x299];           /* 0x38F0 */
    u8 field_0x3b89;                  /* 0x3B89 ? */
    u8 field_0x3b8a;                  /* 0x3B8A ? */
    u8 field_0x3b8b[0x3];             /* 0x3B8B */
    u16 field_0x3b8e;                 /* 0x3B8E ? */
    u8 field_0x3b90[0xD9];            /* 0x3B90 */
    u8 field_0x3c69;                  /* 0x3C69 ? */
    u8 field_0x3c6a;                  /* 0x3C6A ? */
    u8 field_0x3c6b[0x3];             /* 0x3C6B */
    u16 field_0x3c6e;                 /* 0x3C6E ? */
    f32 field_0x3c70;                 /* 0x3C70 ? */
    f32 field_0x3c74;                 /* 0x3C74 ? */
    u8 field_0x3c78[0x570];           /* 0x3C78 */
    f32 field_0x41e8;                 /* 0x41E8 ? */
    u8 field_0x41ec[0xDC];            /* 0x41EC */
    f32 field_0x42c8;                 /* 0x42C8 ? */
    u8 field_0x42cc[0x17E];           /* 0x42CC */
    u8 field_0x444a;                  /* 0x444A ? */
    u8 field_0x444b[0xDF];            /* 0x444B */
    u8 field_0x452a;                  /* 0x452A ? */
    u8 field_0x452b[0xDE];            /* 0x452B */
    u8 field_0x4609;                  /* 0x4609 ? */
    u8 field_0x460a;                  /* 0x460A ? */
    u8 field_0x460b[0xDD];            /* 0x460B */
    u8 field_0x46e8;                  /* 0x46E8 ? */
    u8 field_0x46e9;                  /* 0x46E9 ? */
    u8 field_0x46ea;                  /* 0x46EA ? */
    u8 field_0x46eb[0xDD];            /* 0x46EB */
    u8 field_0x47c8[1120];            /* 0x47C8 ?: 5 of 0xe0 bytes, u8 first in each */
    u8 field_0x4c28[0x2];             /* 0x4C28 */
    u8 field_0x4c2a;                  /* 0x4C2A ? */
    u8 field_0x4c2b[0x53F];           /* 0x4C2B */
    u8 field_0x516a;                  /* 0x516A ? */
    u8 field_0x516b[0x6FF];           /* 0x516B */
    u8 field_0x586a;                  /* 0x586A ? */
    u8 field_0x586b[0x3];             /* 0x586B */
    u16 field_0x586e;                 /* 0x586E ? */
    u8 field_0x5870[0xDA];            /* 0x5870 */
    u8 field_0x594a;                  /* 0x594A ? */
    u8 field_0x594b[0x3];             /* 0x594B */
    u16 field_0x594e;                 /* 0x594E ? */
    u8 field_0x5950[0x6DD8];          /* 0x5950 */
    u8 field_0xc728[6944];            /* 0xC728 ?: 31 of 0xe0 bytes, cDrawNumber first in each */
    cDrawNumber field_0xe248;         /* 0xE248 */
    u8 field_0xe2a0[0xC];             /* 0xE2A0 */
    f32 field_0xe2ac;                 /* 0xE2AC ? */
    u8 field_0xe2b0[1012];            /* 0xE2B0 ?: 11 of 0x5c bytes, tagVec first in each */
    u8 field_0xe6a4[0x4C];            /* 0xE6A4 */
    cIdObject *field_0xe6f0[2];       /* 0xE6F0 */
    cIdPoly4FT *field_0xe6f8[250];    /* 0xE6F8 */
    cIdPoly4GT *field_0xeae0;         /* 0xEAE0 */
    u8 field_0xeae4;                  /* 0xEAE4 ? */
    u8 field_0xeae5[221];             /* 0xEAE5 ? */
    u8 field_0xebc2[31];              /* 0xEBC2 ? */
    u8 field_0xebe1;                  /* 0xEBE1 ? */
    u8 field_0xebe2[254];             /* 0xEBE2 ? */
    void *field_0xece0;               /* 0xECE0 ? */
    void *field_0xece4;               /* 0xECE4 */
    cLoadID field_0xece8;             /* 0xECE8 */
    u16 field_0xee8c;                 /* 0xEE8C */
    s8 field_0xee8e;                  /* 0xEE8E ? */
    u8 field_0xee8f;                  /* 0xEE8F ? */
    int field_0xee90;                 /* 0xEE90 ? */
    int field_0xee94;                 /* 0xEE94 */
    u8 field_0xee98;                  /* 0xEE98 ? */
    s8 field_0xee99;                  /* 0xEE99 ? */
    u8 field_0xee9a;                  /* 0xEE9A ? */
    u8 field_0xee9b;                  /* 0xEE9B */
    u8 field_0xee9c[0x2];             /* 0xEE9C */
    u8 field_0xee9e[22];              /* 0xEE9E */
    u16 field_0xeeb4;                 /* 0xEEB4 ? */
    u8 field_0xeeb6[0x2];             /* 0xEEB6 */
    u16 field_0xeeb8;                 /* 0xEEB8 */
    u8 field_0xeeba[0x2A];            /* 0xEEBA */
    int field_0xeee4;                 /* 0xEEE4 ? */
    u8 field_0xeee8[0x20];            /* 0xEEE8 */
    s16 field_0xef08;                 /* 0xEF08 */
    u16 field_0xef0a;                 /* 0xEF0A ? */
    u16 field_0xef0c;                 /* 0xEF0C ? */
    u16 field_0xef0e;                 /* 0xEF0E ? */
    u16 field_0xef10;                 /* 0xEF10 */
    u8 field_0xef12;                  /* 0xEF12 ? */
    u8 field_0xef13[0x33];            /* 0xEF13 */
    s16 field_0xef46;                 /* 0xEF46 ? */
    s8 field_0xef48;                  /* 0xEF48 ? */
    u8 field_0xef49[0x3];             /* 0xEF49 */
    int field_0xef4c;                 /* 0xEF4C ? */
    u16 field_0xef50;                 /* 0xEF50 ? */
    u8 field_0xef52;                  /* 0xEF52 */
    u8 field_0xef53[0xF];             /* 0xEF53 */
    u8 field_0xef62;                  /* 0xEF62 ? */
    u8 field_0xef63;                  /* 0xEF63 ? */
    u8 field_0xef64[0x5];             /* 0xEF64 */
    u8 field_0xef69;                  /* 0xEF69 ? */
    u8 field_0xef6a[0x7E];            /* 0xEF6A */
    cDrawNumber field_0xefe8;         /* 0xEFE8 */
    cAsyncLoadRTManager field_0xf040; /* 0xF040 */
    u8 field_0xf388[0x98];            /* 0xF388 */
    int field_0xf420;                 /* 0xF420 */
    int field_0xf424;                 /* 0xF424 */
    u8 field_0xf428[0x1];             /* 0xF428 */
    u8 field_0xf429;                  /* 0xF429 */
    u8 field_0xf42a[0x2];             /* 0xF42A */
    u8 field_0xf42c;                  /* 0xF42C */
    u8 field_0xf42d;                  /* 0xF42D */
    u8 field_0xf42e;                  /* 0xF42E */
    u8 field_0xf42f[0x3];             /* 0xF42F */
    u16 field_0xf432;                 /* 0xF432 ? */
    u16 field_0xf434;                 /* 0xF434 ? */
    u8 field_0xf436[0x2];             /* 0xF436 */
    int field_0xf438;                 /* 0xF438 ? */
    int field_0xf43c;                 /* 0xF43C ? */
    /* size 0xF440 */
};

#endif
