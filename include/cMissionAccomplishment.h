#ifndef CMISSIONACCOMPLISHMENT_H
#define CMISSIONACCOMPLISHMENT_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

struct BGWk;
struct SSWk;
class cIdPoly4FT;
class cIdPoly4GT;

struct SSWk
{
    u8 field_0x00; /* 0x000 */
    u8 field_0x01;           /* 0x001 */
    u8 field_0x02;           /* 0x002 */
    u8 field_0x03;           /* 0x003 */
    u8 field_0x04;           /* 0x004 */
    u8 field_0x05;           /* 0x005 */
    u8 field_0x06;           /* 0x006 ? */
    u8 field_0x07;           /* 0x007 */
    u8 field_0x08;           /* 0x008 */
    u8 field_0x09;           /* 0x009 */
    u8 field_0x0a;           /* 0x00A */
    u8 field_0x0b;           /* 0x00B */
    u8 field_0x0c;           /* 0x00C ? */
    u8 field_0x0d[0x1];      /* 0x00D */
    u16 field_0x0e;          /* 0x00E */
    VEC field_0x10;          /* 0x010 */
    f32 field_0x20;          /* 0x020 */
    f32 field_0x24;          /* 0x024 */
    f32 field_0x28;          /* 0x028 */
    f32 field_0x2c;          /* 0x02C */
    f32 field_0x30;          /* 0x030 */
    f32 field_0x34;          /* 0x034 */
    f32 field_0x38;          /* 0x038 */
    f32 field_0x3c;          /* 0x03C */
    f32 field_0x40;          /* 0x040 */
    f32 field_0x44;          /* 0x044 */
    f32 field_0x48;          /* 0x048 */
    f32 field_0x4c;          /* 0x04C */
    int field_0x50;          /* 0x050 */
    u8 field_0x54[0xC];      /* 0x054 */
    f32 field_0x60;          /* 0x060 */
    f32 field_0x64[3];       /* 0x064 ? */
    f32 field_0x70;          /* 0x070 */
    f32 field_0x74;          /* 0x074 */
    f32 field_0x78;          /* 0x078 */
    u8 field_0x7c;           /* 0x07C */
    u8 field_0x7d;           /* 0x07D */
    u8 field_0x7e[0x2];      /* 0x07E */
    int field_0x80;          /* 0x080 */
    u8 field_0x84;           /* 0x084 */
    u8 field_0x85;           /* 0x085 */
    u8 field_0x86[0x2];      /* 0x086 */
    cDrawNumber field_0x88;  /* 0x088 */
    u8 field_0xe0[0x9];      /* 0x0E0 */
    u8 field_0xe9;           /* 0x0E9 ? */
    u8 field_0xea;           /* 0x0EA ? */
    u8 field_0xeb[0x3];      /* 0x0EB */
    u16 field_0xee;          /* 0x0EE ? */
    f32 field_0xf0;          /* 0x0F0 ? */
    f32 field_0xf4;          /* 0x0F4 ? */
    u8 field_0xf8[0x70];     /* 0x0F8 */
    cDrawNumber field_0x168; /* 0x168 */
    u8 field_0x1c0[0x9];     /* 0x1C0 */
    u8 field_0x1c9;          /* 0x1C9 ? */
    u8 field_0x1ca;          /* 0x1CA ? */
    u8 field_0x1cb[0x3];     /* 0x1CB */
    u16 field_0x1ce;         /* 0x1CE ? */
    u8 field_0x1d0[0xDA];    /* 0x1D0 */
    u8 field_0x2aa;          /* 0x2AA ? */
    u8 field_0x2ab[0x3];     /* 0x2AB */
    u16 field_0x2ae;         /* 0x2AE ? */
    u8 field_0x2b0[0x70];    /* 0x2B0 */
    int field_0x320;         /* 0x320 ? */
    u8 field_0x324[0x66];    /* 0x324 */
    u8 field_0x38a;          /* 0x38A ? */
    u8 field_0x38b[0x3];     /* 0x38B */
    u16 field_0x38e;         /* 0x38E ? */
    u8 field_0x390[0x70];    /* 0x390 */
    int field_0x400;         /* 0x400 ? */
    u8 field_0x404[0x66];    /* 0x404 */
    u8 field_0x46a;          /* 0x46A ? */
    u8 field_0x46b[0x3];     /* 0x46B */
    u16 field_0x46e;         /* 0x46E ? */
    u8 field_0x470[0x70];    /* 0x470 */
    int field_0x4e0;         /* 0x4E0 ? */
    u8 field_0x4e4[0x65];    /* 0x4E4 */
    u8 field_0x549;          /* 0x549 ? */
    u8 field_0x54a;          /* 0x54A ? */
    u8 field_0x54b[0x3];     /* 0x54B */
    u16 field_0x54e;         /* 0x54E ? */
    u8 field_0x550[0xD9];    /* 0x550 */
    u8 field_0x629;          /* 0x629 ? */
    u8 field_0x62a;          /* 0x62A ? */
    u8 field_0x62b[0x3];     /* 0x62B */
    u16 field_0x62e;         /* 0x62E ? */
    u8 field_0x630[0x238];   /* 0x630 */
    cDrawNumber field_0x868; /* 0x868 */
    /* size 0x8C0 */
};

/* GUESS: the end of a war. */
class cMissionAccomplishment : public cIdBase
{
public:
    cMissionAccomplishment();
    virtual ~cMissionAccomplishment();
    virtual int execute();
    virtual void init();
    virtual void main();
    void score_main();
    void move();
    int CheckVoiceFinish();
    void score_move();
    void LetterAlphaTransaction();
    int SearchTargetLevel();
    f32 Setup1stExpBar(u32, u8);
    void Setup_Cursor_Pos(u8, f32, f32); /* return type ? */
    virtual void release();
    void exit();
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
    void setup_MAP_color(SSWk *, u8, u16, VEC &);
    void ss_w_prog_type03(SSWk *);
    void ss_w_prog_type04(SSWk *);
    void ss_w_prog_type05(SSWk *);
    void ss_w_prog_type06(SSWk *);
    void ss_w_prog_type07(SSWk *);
    void ss_w_prog_type08(SSWk *);
    int move_widthXY(SSWk *);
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
    void BlackOut();
    void FlashColorProcessing();
    void SetupEffect(SSWk *, u32, s8, u8);
    void UpdateEndingData();
    void CheckDifficultyMax();
    void SetupAuraEffect(u32, u16, s8);
    void TimingPrpcessing();
    virtual void toRelease()
    {
        field_0x530 = 4;
        field_0x534 = 0;
        field_0x535 = 0;
        field_0x10209 = 1;
    }

    int field_0x530;               /* 0x530 */
    u8 field_0x534;                /* 0x534 */
    u8 field_0x535;                /* 0x535 */
    u8 field_0x536;                /* 0x536 */
    u8 field_0x537;                /* 0x537 ? */
    u8 field_0x538[0x8];           /* 0x538 */
    u8 field_0x540;                /* 0x540 */
    u8 field_0x541[0x5];           /* 0x541 */
    u8 field_0x546;                /* 0x546 ? */
    u8 field_0x547;                /* 0x547 ? */
    u8 field_0x548;                /* 0x548 ? */
    u8 field_0x549[0x5];           /* 0x549 */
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
    u8 field_0x700[0xE9];          /* 0x700 */
    u8 field_0x7e9;                /* 0x7E9 ? */
    u8 field_0x7ea;                /* 0x7EA ? */
    u8 field_0x7eb[0x3];           /* 0x7EB */
    u16 field_0x7ee;               /* 0x7EE ? */
    u8 field_0x7f0[0xD9];          /* 0x7F0 */
    u8 field_0x8c9;                /* 0x8C9 ? */
    u8 field_0x8ca;                /* 0x8CA ? */
    u8 field_0x8cb[0x3];           /* 0x8CB */
    u8 field_0x8ce[1568];          /* 0x8CE ?: 7 of 0xe0 bytes, u16 first in each */
    u8 field_0xeee[0xDB];          /* 0xEEE */
    u8 field_0xfc9;                /* 0xFC9 ? */
    u8 field_0xfca;                /* 0xFCA ? */
    u8 field_0xfcb[0x3];           /* 0xFCB */
    u16 field_0xfce;               /* 0xFCE ? */
    u8 field_0xfd0[0xDA];          /* 0xFD0 */
    u8 field_0x10aa;               /* 0x10AA ? */
    u8 field_0x10ab[0x2DD];        /* 0x10AB */
    f32 field_0x1388;              /* 0x1388 ? */
    u8 field_0x138c[0x9D];         /* 0x138C */
    u8 field_0x1429;               /* 0x1429 ? */
    u8 field_0x142a;               /* 0x142A ? */
    u8 field_0x142b[0x3];          /* 0x142B */
    u16 field_0x142e;              /* 0x142E ? */
    u8 field_0x1430[0xD9];         /* 0x1430 */
    u8 field_0x1509;               /* 0x1509 ? */
    u8 field_0x150a;               /* 0x150A ? */
    u8 field_0x150b[0x3];          /* 0x150B */
    u16 field_0x150e;              /* 0x150E ? */
    u8 field_0x1510[0xD9];         /* 0x1510 */
    u8 field_0x15e9;               /* 0x15E9 ? */
    u8 field_0x15ea;               /* 0x15EA ? */
    u8 field_0x15eb[0x3];          /* 0x15EB */
    u16 field_0x15ee;              /* 0x15EE ? */
    u8 field_0x15f0[0xD9];         /* 0x15F0 */
    u8 field_0x16c9;               /* 0x16C9 ? */
    u8 field_0x16ca;               /* 0x16CA ? */
    u8 field_0x16cb[0x3];          /* 0x16CB */
    u8 field_0x16ce[2688];         /* 0x16CE ?: 6 of 0x1c0 bytes, u16 first in each */
    u8 field_0x214e[0xDB];         /* 0x214E */
    u8 field_0x2229;               /* 0x2229 ? */
    u8 field_0x222a;               /* 0x222A ? */
    u8 field_0x222b[0x3];          /* 0x222B */
    u16 field_0x222e;              /* 0x222E ? */
    u8 field_0x2230[0xD9];         /* 0x2230 */
    u8 field_0x2309;               /* 0x2309 ? */
    u8 field_0x230a;               /* 0x230A ? */
    u8 field_0x230b[0x3];          /* 0x230B */
    u16 field_0x230e;              /* 0x230E ? */
    u8 field_0x2310[0xD9];         /* 0x2310 */
    u8 field_0x23e9;               /* 0x23E9 ? */
    u8 field_0x23ea;               /* 0x23EA ? */
    u8 field_0x23eb[0x3];          /* 0x23EB */
    u16 field_0x23ee;              /* 0x23EE ? */
    u8 field_0x23f0[0xD9];         /* 0x23F0 */
    u8 field_0x24c9;               /* 0x24C9 ? */
    u8 field_0x24ca;               /* 0x24CA ? */
    u8 field_0x24cb[0x3];          /* 0x24CB */
    u16 field_0x24ce;              /* 0x24CE ? */
    u8 field_0x24d0[0xD9];         /* 0x24D0 */
    u8 field_0x25a9;               /* 0x25A9 ? */
    u8 field_0x25aa;               /* 0x25AA ? */
    u8 field_0x25ab[0x3];          /* 0x25AB */
    u8 field_0x25ae[6496];         /* 0x25AE ?: 29 of 0xe0 bytes, u16 first in each */
    u8 field_0x3f0e[0xDB];         /* 0x3F0E */
    u8 field_0x3fe9;               /* 0x3FE9 ? */
    u8 field_0x3fea;               /* 0x3FEA ? */
    u8 field_0x3feb[0x3];          /* 0x3FEB */
    u16 field_0x3fee;              /* 0x3FEE ? */
    u8 field_0x3ff0[0x60];         /* 0x3FF0 */
    f32 field_0x4050;              /* 0x4050 ? */
    int field_0x4054;              /* 0x4054 ? */
    f32 field_0x4058;              /* 0x4058 ? */
    u8 field_0x405c[0x6D];         /* 0x405C */
    u8 field_0x40c9;               /* 0x40C9 ? */
    u8 field_0x40ca;               /* 0x40CA ? */
    u8 field_0x40cb[0x3];          /* 0x40CB */
    u16 field_0x40ce;              /* 0x40CE ? */
    u8 field_0x40d0[0x60];         /* 0x40D0 */
    f32 field_0x4130;              /* 0x4130 ? */
    int field_0x4134;              /* 0x4134 ? */
    f32 field_0x4138;              /* 0x4138 ? */
    u8 field_0x413c[0x6D];         /* 0x413C */
    u8 field_0x41a9;               /* 0x41A9 ? */
    u8 field_0x41aa;               /* 0x41AA ? */
    u8 field_0x41ab[0x3];          /* 0x41AB */
    u16 field_0x41ae;              /* 0x41AE ? */
    u8 field_0x41b0[0xD9];         /* 0x41B0 */
    u8 field_0x4289;               /* 0x4289 ? */
    u8 field_0x428a;               /* 0x428A ? */
    u8 field_0x428b[0x3];          /* 0x428B */
    u16 field_0x428e;              /* 0x428E ? */
    u8 field_0x4290[0xDA];         /* 0x4290 */
    u8 field_0x436a;               /* 0x436A ? */
    u8 field_0x436b[0x3D];         /* 0x436B */
    f32 field_0x43a8;              /* 0x43A8 ? */
    u8 field_0x43ac[0x9E];         /* 0x43AC */
    u8 field_0x444a;               /* 0x444A ? */
    u8 field_0x444b[0x3D];         /* 0x444B */
    u8 field_0x4488[672];          /* 0x4488 ?: 3 of 0xe0 bytes, float first in each */
    u8 field_0x4728[0xA1];         /* 0x4728 */
    u8 field_0x47c9;               /* 0x47C9 ? */
    u8 field_0x47ca;               /* 0x47CA ? */
    u8 field_0x47cb[0x3];          /* 0x47CB */
    u16 field_0x47ce;              /* 0x47CE ? */
    u8 field_0x47d0[0x38];         /* 0x47D0 */
    f32 field_0x4808;              /* 0x4808 ? */
    f32 field_0x480c;              /* 0x480C ? */
    u8 field_0x4810[0x20];         /* 0x4810 */
    f32 field_0x4830;              /* 0x4830 ? */
    int field_0x4834;              /* 0x4834 ? */
    f32 field_0x4838;              /* 0x4838 ? */
    u8 field_0x483c[0xAC];         /* 0x483C */
    f32 field_0x48e8;              /* 0x48E8 ? */
    u8 field_0x48ec[0xDC];         /* 0x48EC */
    f32 field_0x49c8;              /* 0x49C8 ? */
    u8 field_0x49cc[0x17D];        /* 0x49CC */
    u8 field_0x4b49;               /* 0x4B49 ? */
    u8 field_0x4b4a;               /* 0x4B4A ? */
    u8 field_0x4b4b[0x3];          /* 0x4B4B */
    u16 field_0x4b4e;              /* 0x4B4E ? */
    u8 field_0x4b50[0xD9];         /* 0x4B50 */
    u8 field_0x4c29;               /* 0x4C29 ? */
    u8 field_0x4c2a;               /* 0x4C2A ? */
    u8 field_0x4c2b[0x3];          /* 0x4C2B */
    u8 field_0x4c2e[672];          /* 0x4C2E ?: 3 of 0xe0 bytes, u16 first in each */
    u8 field_0x4ece[0xDB];         /* 0x4ECE */
    u8 field_0x4fa9;               /* 0x4FA9 ? */
    u8 field_0x4faa;               /* 0x4FAA ? */
    u8 field_0x4fab[0x3];          /* 0x4FAB */
    u16 field_0x4fae;              /* 0x4FAE ? */
    u8 field_0x4fb0[0xD9];         /* 0x4FB0 */
    u8 field_0x5089;               /* 0x5089 ? */
    u8 field_0x508a;               /* 0x508A ? */
    u8 field_0x508b[0x3];          /* 0x508B */
    u16 field_0x508e;              /* 0x508E ? */
    u8 field_0x5090[0xD9];         /* 0x5090 */
    u8 field_0x5169;               /* 0x5169 ? */
    u8 field_0x516a;               /* 0x516A ? */
    u8 field_0x516b[0x3];          /* 0x516B */
    u16 field_0x516e;              /* 0x516E ? */
    u8 field_0x5170[0xD9];         /* 0x5170 */
    u8 field_0x5249;               /* 0x5249 ? */
    u8 field_0x524a;               /* 0x524A ? */
    u8 field_0x524b[0x3];          /* 0x524B */
    u16 field_0x524e;              /* 0x524E ? */
    u8 field_0x5250[0xD9];         /* 0x5250 */
    u8 field_0x5329;               /* 0x5329 ? */
    u8 field_0x532a;               /* 0x532A ? */
    u8 field_0x532b[0x3];          /* 0x532B */
    u16 field_0x532e;              /* 0x532E ? */
    u8 field_0x5330[0xD9];         /* 0x5330 */
    u8 field_0x5409;               /* 0x5409 ? */
    u8 field_0x540a;               /* 0x540A ? */
    u8 field_0x540b[0x3];          /* 0x540B */
    u16 field_0x540e;              /* 0x540E ? */
    u8 field_0x5410[0xD9];         /* 0x5410 */
    u8 field_0x54e9;               /* 0x54E9 ? */
    u8 field_0x54ea;               /* 0x54EA ? */
    u8 field_0x54eb[0x3];          /* 0x54EB */
    u16 field_0x54ee;              /* 0x54EE ? */
    u8 field_0x54f0[0xD9];         /* 0x54F0 */
    u8 field_0x55c9;               /* 0x55C9 ? */
    u8 field_0x55ca;               /* 0x55CA ? */
    u8 field_0x55cb[0x3];          /* 0x55CB */
    u8 field_0x55ce[5376];         /* 0x55CE ?: 6 of 0x380 bytes, u16 first in each */
    u8 field_0x6ace[0xDB];         /* 0x6ACE */
    u8 field_0x6ba9;               /* 0x6BA9 ? */
    u8 field_0x6baa;               /* 0x6BAA ? */
    u8 field_0x6bab[0x3];          /* 0x6BAB */
    u16 field_0x6bae;              /* 0x6BAE ? */
    u8 field_0x6bb0[0xD9];         /* 0x6BB0 */
    u8 field_0x6c89;               /* 0x6C89 ? */
    u8 field_0x6c8a;               /* 0x6C8A ? */
    u8 field_0x6c8b[0x3];          /* 0x6C8B */
    u16 field_0x6c8e;              /* 0x6C8E ? */
    u8 field_0x6c90[0xD9];         /* 0x6C90 */
    u8 field_0x6d69;               /* 0x6D69 ? */
    u8 field_0x6d6a;               /* 0x6D6A ? */
    u8 field_0x6d6b[0x3];          /* 0x6D6B */
    u16 field_0x6d6e;              /* 0x6D6E ? */
    u8 field_0x6d70[0xD9];         /* 0x6D70 */
    u8 field_0x6e49;               /* 0x6E49 ? */
    u8 field_0x6e4a;               /* 0x6E4A ? */
    u8 field_0x6e4b[0x3];          /* 0x6E4B */
    u16 field_0x6e4e;              /* 0x6E4E ? */
    u8 field_0x6e50[0xD9];         /* 0x6E50 */
    u8 field_0x6f29;               /* 0x6F29 ? */
    u8 field_0x6f2a;               /* 0x6F2A ? */
    u8 field_0x6f2b[0x57FD];       /* 0x6F2B */
    u8 field_0xc728[2016];         /* 0xC728 ?: 9 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xcf08[0xD0];         /* 0xCF08 */
    u8 field_0xcfd8[2016];         /* 0xCFD8 ?: 9 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xd7b8[2688];         /* 0xD7B8 ?: 12 of 0xe0 bytes, cDrawNumber first in each */
    u8 field_0xe238[0x10];         /* 0xE238 */
    cDrawNumber field_0xe248;      /* 0xE248 */
    u8 field_0xe2a0[0xC];          /* 0xE2A0 */
    f32 field_0xe2ac;              /* 0xE2AC ? */
    VEC field_0xe2b0;              /* 0xE2B0 ? */
    u8 field_0xe2c0[0x9B];         /* 0xE2C0 */
    u8 field_0xe35b;               /* 0xE35B ? */
    u8 field_0xe35c;               /* 0xE35C ? */
    u8 field_0xe35d;               /* 0xE35D ? */
    u8 field_0xe35e[0x2];          /* 0xE35E */
    u16 field_0xe360;              /* 0xE360 ? */
    u8 field_0xe362[0x62];         /* 0xE362 */
    f32 field_0xe3c4;              /* 0xE3C4 */
    u8 field_0xe3c8[0x58];         /* 0xE3C8 */
    f32 field_0xe420;              /* 0xE420 ? */
    u8 field_0xe424[0x4B];         /* 0xE424 */
    u8 field_0xe46f;               /* 0xE46F ? */
    u8 field_0xe470;               /* 0xE470 ? */
    u8 field_0xe471;               /* 0xE471 ? */
    u8 field_0xe472[0x2];          /* 0xE472 */
    u16 field_0xe474;              /* 0xE474 ? */
    u8 field_0xe476[0x55];         /* 0xE476 */
    u8 field_0xe4cb;               /* 0xE4CB ? */
    u8 field_0xe4cc;               /* 0xE4CC ? */
    u8 field_0xe4cd;               /* 0xE4CD ? */
    u8 field_0xe4ce[0x2];          /* 0xE4CE */
    u8 field_0xe4d0[184];          /* 0xE4D0 ?: 2 of 0x5c bytes, u16 first in each */
    u8 field_0xe588[0x57];         /* 0xE588 */
    u8 field_0xe5df;               /* 0xE5DF ? */
    u8 field_0xe5e0[0x116];        /* 0xE5E0 */
    u8 field_0xe6f6;               /* 0xE6F6 ? */
    u8 field_0xe6f7[0x1];          /* 0xE6F7 */
    u8 field_0xe6f8;               /* 0xE6F8 ? */
    u8 field_0xe6f9[0x1];          /* 0xE6F9 */
    u8 field_0xe6fa;               /* 0xE6FA ? */
    u8 field_0xe6fb[0x3];          /* 0xE6FB */
    u16 field_0xe6fe;              /* 0xE6FE ? */
    u8 field_0xe700[0x78];         /* 0xE700 */
    cDrawNumber field_0xe778;      /* 0xE778 */
    u8 field_0xe7d0[0x6];          /* 0xE7D0 */
    u8 field_0xe7d6;               /* 0xE7D6 ? */
    u8 field_0xe7d7[0x1];          /* 0xE7D7 */
    u8 field_0xe7d8;               /* 0xE7D8 ? */
    u8 field_0xe7d9[0x7F];         /* 0xE7D9 */
    cDrawNumber field_0xe858;      /* 0xE858 */
    u8 field_0xe8b0[0xA];          /* 0xE8B0 */
    u8 field_0xe8ba;               /* 0xE8BA ? */
    u8 field_0xe8bb[0x3];          /* 0xE8BB */
    u16 field_0xe8be;              /* 0xE8BE ? */
    u8 field_0xe8c0[0x1B8];        /* 0xE8C0 */
    u8 field_0xea78;               /* 0xEA78 ? */
    u8 field_0xea79[0x1];          /* 0xEA79 */
    u8 field_0xea7a;               /* 0xEA7A ? */
    u8 field_0xea7b[0x3];          /* 0xEA7B */
    u16 field_0xea7e;              /* 0xEA7E ? */
    u8 field_0xea80[0x78];         /* 0xEA80 */
    cDrawNumber field_0xeaf8;      /* 0xEAF8 */
    u8 field_0xeb50[0x2];          /* 0xEB50 */
    u8 field_0xeb52;               /* 0xEB52 ? */
    u8 field_0xeb53[0x5];          /* 0xEB53 */
    u8 field_0xeb58;               /* 0xEB58 ? */
    u8 field_0xeb59[0x5];          /* 0xEB59 */
    u16 field_0xeb5e;              /* 0xEB5E ? */
    u8 field_0xeb60[0x78];         /* 0xEB60 */
    cDrawNumber field_0xebd8;      /* 0xEBD8 */
    u8 field_0xec30[0x2];          /* 0xEC30 */
    u8 field_0xec32;               /* 0xEC32 ? */
    u8 field_0xec33[0x5];          /* 0xEC33 */
    u8 field_0xec38;               /* 0xEC38 ? */
    u8 field_0xec39[0x5];          /* 0xEC39 */
    u16 field_0xec3e;              /* 0xEC3E ? */
    u8 field_0xec40[0x78];         /* 0xEC40 */
    u8 field_0xecb8[1344];         /* 0xECB8 ?: 6 of 0xe0 bytes, cDrawNumber first in each */
    cDrawNumber field_0xf1f8;      /* 0xF1F8 */
    s16 field_0xf250[5];           /* 0xF250 ? */
    u8 field_0xf25a[2];            /* 0xF25A ? */
    u8 field_0xf25c;               /* 0xF25C */
    u8 field_0xf25d[0x3];          /* 0xF25D */
    cIdObject *field_0xf260[2];    /* 0xF260 */
    cIdPoly4FT *field_0xf268[250]; /* 0xF268 */
    cIdPoly4GT *field_0xf650;      /* 0xF650 */
    u8 field_0xf654;               /* 0xF654 ? */
    u8 field_0xf655[221];          /* 0xF655 ? */
    u8 field_0xf732[31];           /* 0xF732 ? */
    u8 field_0xf751;               /* 0xF751 ? */
    u8 field_0xf752[254];          /* 0xF752 ? */
    void *field_0xf850;            /* 0xF850 ? */
    void *field_0xf854;            /* 0xF854 */
    cLoadID field_0xf858;          /* 0xF858 */
    u16 field_0xf9fc;              /* 0xF9FC */
    s8 field_0xf9fe;               /* 0xF9FE ? */
    u8 field_0xf9ff;               /* 0xF9FF ? */
    u8 field_0xfa00[0x1C];         /* 0xFA00 */
    int field_0xfa1c;              /* 0xFA1C ? */
    u8 field_0xfa20[0x12];         /* 0xFA20 */
    u16 field_0xfa32;              /* 0xFA32 ? */
    u8 field_0xfa34[0xA0];         /* 0xFA34 */
    f32 field_0xfad4;              /* 0xFAD4 ? */
    u8 field_0xfad8[0x14];         /* 0xFAD8 */
    f32 field_0xfaec;              /* 0xFAEC ? */
    u8 field_0xfaf0;               /* 0xFAF0 */
    u8 field_0xfaf1;               /* 0xFAF1 */
    u8 field_0xfaf2;               /* 0xFAF2 */
    u8 field_0xfaf3;               /* 0xFAF3 */
    u8 field_0xfaf4;               /* 0xFAF4 ? */
    u8 field_0xfaf5[0x1];          /* 0xFAF5 */
    u16 field_0xfaf6;              /* 0xFAF6 ? */
    u16 field_0xfaf8;              /* 0xFAF8 ? */
    u8 field_0xfafa[0x2];          /* 0xFAFA */
    int field_0xfafc;              /* 0xFAFC ? */
    int field_0xfb00;              /* 0xFB00 ? */
    u8 field_0xfb04[0xC];          /* 0xFB04 */
    f32 field_0xfb10;              /* 0xFB10 ? */
    f32 field_0xfb14;              /* 0xFB14 ? */
    u8 field_0xfb18[0x8];          /* 0xFB18 */
    f32 field_0xfb20;              /* 0xFB20 ? */
    u8 field_0xfb24[352];          /* 0xFB24 ?: 22 of 0x10 bytes, float first in each */
    u8 field_0xfc84[0xE];          /* 0xFC84 */
    u8 field_0xfc92;               /* 0xFC92 */
    u8 field_0xfc93;               /* 0xFC93 ? */
    f32 field_0xfc94;              /* 0xFC94 */
    u8 field_0xfc98[0x8];          /* 0xFC98 */
    f32 field_0xfca0;              /* 0xFCA0 ? */
    u8 field_0xfca4[0x8];          /* 0xFCA4 */
    u16 field_0xfcac;              /* 0xFCAC */
    u8 field_0xfcae[0x2];          /* 0xFCAE */
    u16 field_0xfcb0;              /* 0xFCB0 */
    u8 field_0xfcb2[0x2A];         /* 0xFCB2 */
    int field_0xfcdc;              /* 0xFCDC ? */
    u8 field_0xfce0[0x20];         /* 0xFCE0 */
    u8 field_0xfd00;               /* 0xFD00 ? */
    u8 field_0xfd01[0x7];          /* 0xFD01 */
    int field_0xfd08;              /* 0xFD08 ? */
    u8 field_0xfd0c;               /* 0xFD0C ? */
    s8 field_0xfd0d;               /* 0xFD0D */
    u16 field_0xfd0e;              /* 0xFD0E ? */
    f32 field_0xfd10;              /* 0xFD10 */
    u8 field_0xfd14[0x1BC];        /* 0xFD14 */
    cShake field_0xfed0;           /* 0xFED0 */
    cShake field_0xff50[4];        /* 0xFF50 */
    ShakeParam field_0x10150;      /* 0x10150 */
    int field_0x10190;             /* 0x10190 ? */
    int field_0x10194;             /* 0x10194 ? */
    u8 field_0x10198[84];          /* 0x10198 ?: 7 of 0xc bytes, int first in each */
    u8 field_0x101ec[0x4];         /* 0x101EC */
    int field_0x101f0;             /* 0x101F0 */
    int field_0x101f4;             /* 0x101F4 */
    int field_0x101f8;             /* 0x101F8 */
    int field_0x101fc;             /* 0x101FC */
    int field_0x10200;             /* 0x10200 ? */
    int field_0x10204;             /* 0x10204 ? */
    u8 field_0x10208;              /* 0x10208 ? */
    u8 field_0x10209;              /* 0x10209 */
    u8 field_0x1020a;              /* 0x1020A */
    /* size 0x10210 */
};

#endif
