#ifndef CMEMORYCARD_H
#define CMEMORYCARD_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "vec.h"

struct BGWk;
struct SSWk;
class cIdPoly4FT;
class cIdPoly4GT;

struct BGWk
{
    u8 field_0x00[0xC]; /* 0x000 */
    f32 field_0x0c;      /* 0x00C ? */
    f32 field_0x10;      /* 0x010 ? */
    u8 field_0x14[0x18]; /* 0x014 */
    f32 field_0x2c;      /* 0x02C ? */
    VEC field_0x30;      /* 0x030 ? */
    u8 field_0x40[0xC];  /* 0x040 */
    f32 field_0x4c;      /* 0x04C ? */
    f32 field_0x50;      /* 0x050 ? */
    /* size 0x60 or more */
};

/* Saving and loading. */
class cMemoryCard : public cIdBase
{
public:
    cMemoryCard();
    virtual ~cMemoryCard();
    virtual int execute();
    virtual void init();
    virtual void main();
    void move();
    void CheckDispNext();
    int UnlockPlayer();
    int CheckAllClear();
    int AskExitMC();
    int WaitSlotCard();
    void AfterResult();
    void AfterEnding();
    void AutoLoad();
    void OptionLoad();
    void SetupMCMessage(u8);
    void MCProcess();
    void MCPullCard();
    void MCExistCheck();
    void MC1stCheck();
    void exit();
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
    void ss_w_Release(u8, u16); /* return type ? */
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
    void ss_w_prog_type11(SSWk *);
    void ss_w_prog_type49(SSWk *);
    void ss_w_prog_type50(SSWk *);
    void ss_w_prog_type51(SSWk *);
    void ss_w_prog_type52(SSWk *);
    void ss_auto_repeat();
    void SetupDark(SSWk *, f32);
    int PickupPadData();
    void BG_Control();
    int BGmove_XY(BGWk *);
    void SetupMoveBG(u8);
    void select_YES_or_NO();
    void DispYESorNO();
    void initSubFunction();
    void BlackOut();
    void SetupDefaultData();
    void Setup1stMusicGalleryData();
    void Setup1stMovieGalleryData();
    void Setup1stPLData();
    void Setup1stGameData();
    int CheckEndingData(u16, u8);
    virtual void toRelease()
    {
        field_0x530 = 3;
        field_0x1177 = 1;
        field_0x534 = 0;
    }

    int field_0x530;              /* 0x530 */
    u8 field_0x534;               /* 0x534 */
    u8 field_0x535;               /* 0x535 */
    u8 field_0x536;               /* 0x536 */
    u8 field_0x537;               /* 0x537 */
    u8 field_0x538;               /* 0x538 ? */
    u8 field_0x539[0xF];          /* 0x539 */
    f32 field_0x548;              /* 0x548 ? */
    f32 field_0x54c;              /* 0x54C ? */
    f32 field_0x550;              /* 0x550 */
    u8 field_0x554[368];          /* 0x554 ?: 4 of 0x5c bytes, float first in each */
    u8 field_0x6c4[0x47];         /* 0x6C4 */
    u8 field_0x70b;               /* 0x70B ? */
    u8 field_0x70c;               /* 0x70C ? */
    u8 field_0x70d;               /* 0x70D ? */
    u8 field_0x70e[0x2];          /* 0x70E */
    u16 field_0x710;              /* 0x710 ? */
    u8 field_0x712[0x55];         /* 0x712 */
    u8 field_0x767;               /* 0x767 ? */
    u8 field_0x768;               /* 0x768 ? */
    u8 field_0x769;               /* 0x769 ? */
    u8 field_0x76a[0x2];          /* 0x76A */
    u8 field_0x76c[184];          /* 0x76C ?: 2 of 0x5c bytes, u16 first in each */
    u8 field_0x824[0x57];         /* 0x824 */
    u8 field_0x87b;               /* 0x87B ? */
    u8 field_0x87c[0x110];        /* 0x87C */
    cIdObject *field_0x98c;       /* 0x98C */
    cIdObject *field_0x990;       /* 0x990 */
    cIdPoly4FT *field_0x994[250]; /* 0x994 */
    cIdPoly4GT *field_0xd7c[4];   /* 0xD7C */
    u8 field_0xd8c[0x1];          /* 0xD8C */
    s8 field_0xd8d;               /* 0xD8D */
    u8 field_0xd8e[0x2];          /* 0xD8E */
    f32 field_0xd90;              /* 0xD90 */
    u8 field_0xd94;               /* 0xD94 ? */
    u8 field_0xd95[9];            /* 0xD95 ? */
    u8 field_0xd9e;               /* 0xD9E ? */
    u8 field_0xd9f[0xF3];         /* 0xD9F */
    u8 field_0xe92[254];          /* 0xE92 ? */
    void *field_0xf90;            /* 0xF90 ? */
    void *field_0xf94;            /* 0xF94 */
    cLoadID field_0xf98;          /* 0xF98 */
    s8 field_0x113c;              /* 0x113C ? */
    u8 field_0x113d;              /* 0x113D ? */
    u8 field_0x113e[0x2];         /* 0x113E */
    u16 field_0x1140;             /* 0x1140 ? */
    u8 field_0x1142;              /* 0x1142 */
    u8 field_0x1143;              /* 0x1143 */
    u8 field_0x1144;              /* 0x1144 ? */
    u8 field_0x1145[0x3];         /* 0x1145 */
    f32 field_0x1148;             /* 0x1148 */
    int field_0x114c;             /* 0x114C ? */
    int field_0x1150;             /* 0x1150 ? */
    int field_0x1154;             /* 0x1154 ? */
    u8 field_0x1158;              /* 0x1158 */
    u8 field_0x1159;              /* 0x1159 */
    u8 field_0x115a;              /* 0x115A */
    u8 field_0x115b[0x3];         /* 0x115B */
    u16 field_0x115e;             /* 0x115E ? */
    u16 field_0x1160;             /* 0x1160 ? */
    u8 field_0x1162[0x2];         /* 0x1162 */
    int field_0x1164;             /* 0x1164 ? */
    int field_0x1168;             /* 0x1168 ? */
    u8 field_0x116c;              /* 0x116C */
    u8 field_0x116d;              /* 0x116D ? */
    u8 field_0x116e[0x1];         /* 0x116E */
    u8 field_0x116f;              /* 0x116F */
    int field_0x1170;             /* 0x1170 ? */
    u8 field_0x1174[0x3];         /* 0x1174 */
    u8 field_0x1177;              /* 0x1177 */
    u8 field_0x1178[0x8];         /* 0x1178 */
    /* size 0x1180 */
};

int firstCheckSub();

extern "C" {
void appInitialize(); /* parameters and return type ? */
}

#endif
