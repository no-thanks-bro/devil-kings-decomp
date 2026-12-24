#ifndef COPTION_H
#define COPTION_H

#include "types.h"
#include "CockpitParts_Pause.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdPoly4F.h"
#include "pad.h"
#include "sub_id.h"
#include "sub_mori.h"
#include "vec.h"

class cIdPoly4FT;

/* The options. */
class cOption : public cIdBase
{
public:
    cOption();
    virtual ~cOption();
    cOption *getButtonUV(u32, f32 *);
    virtual int execute();
    virtual void init();
    void setIDPoly();
    virtual void release();
    int move_Fade();
    int move_Fade_end();
    void update_Option();
    void init_Option();
    void _draw_Option();
    int move_Option();
    void update_KeyConfig();
    void init_KeyConfig();
    void _draw_KeyConfig();
    int move_KeyConfig();
    void init_Confirm();
    void _draw_Confirm();
    int move_Confirm();
    void move_Cursor();
    void update();
    virtual void main() {}
    inline virtual void toRelease(); /* inline, not written yet */

    cActionCtrl field_0x530;   /* 0x530 */
    int mode;           /* 0x544: GUESS: cGame::optionMode, from where it was called */
    u8 field_0x548[0x8];       /* 0x548 */
    cIdPoly4F field_0x550;     /* 0x550 */
    cIdPolyGroup field_0x630;  /* 0x630 ? */
    void *field_0x684;         /* 0x684 ? */
    void *field_0x688[15];     /* 0x688 ? */
    cIdPolyGroup field_0x6c4;  /* 0x6C4 ? */
    cIdObject *field_0x718;    /* 0x718 */
    void *field_0x71c[11];     /* 0x71C ? */
    cIdPolyGroup field_0x748;  /* 0x748 ? */
    void *field_0x79c;         /* 0x79C ? */
    void *field_0x7a0;         /* 0x7A0 ? */
    void *field_0x7a4;         /* 0x7A4 ? */
    void *field_0x7a8;         /* 0x7A8 ? */
    cIdPolyGroup field_0x7ac;  /* 0x7AC ? */
    void *field_0x800;         /* 0x800 ? */
    cIdPoly4FT *field_0x804;   /* 0x804 */
    void *field_0x808[7];      /* 0x808 ? */
    void *field_0x824;         /* 0x824 ? */
    cIdPolyGroup field_0x828;  /* 0x828 ? */
    cIdObject *field_0x87c;    /* 0x87C */
    void *field_0x880;         /* 0x880 ? */
    cIdObject *field_0x884;    /* 0x884 */
    cSelectList field_0x888;   /* 0x888 */
    cSelectList field_0xb18;   /* 0xB18 */
    cSelectList field_0xda8;   /* 0xDA8 */
    cSelectList *field_0x1038; /* 0x1038 */
    u8 field_0x103c[0x4];      /* 0x103C */
    cBlockBar field_0x1040;    /* 0x1040 ? */
    cBlockBar field_0x1220;    /* 0x1220 ? */
    cBlockBar field_0x1400;    /* 0x1400 ? */
    cLoadID field_0x15e0;      /* 0x15E0 */
    f32 field_0x1784;          /* 0x1784 */
    f32 field_0x1788;          /* 0x1788 */
    u8 field_0x178c;           /* 0x178C */
    u8 field_0x178d[0x3];      /* 0x178D */
    void *field_0x1790;        /* 0x1790 */
    int field_0x1794;          /* 0x1794 */
    f32 field_0x1798;          /* 0x1798 */
    f32 field_0x179c;          /* 0x179C */
    int field_0x17a0;          /* 0x17A0 */
    int field_0x17a4;          /* 0x17A4 */
    int field_0x17a8;          /* 0x17A8 */
    u8 field_0x17ac[0x4];      /* 0x17AC */
    VEC field_0x17b0;          /* 0x17B0 ? */
    VEC field_0x17c0[7];       /* 0x17C0 ? */
    int field_0x1830;          /* 0x1830 */
    /* size 0x1840 */
};

class cIdPolyOption_Common
{
public:
    cIdPolyOption_Common();
    ~cIdPolyOption_Common();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdPoly4FT *field_0x54;  /* 0x054 ? */
    cIdPoly4FT *field_0x58;  /* 0x058 ? */
    /* size 0x5C or more */
};

class cIdPolyOption_Select
{
public:
    cIdPolyOption_Select();
    ~cIdPolyOption_Select();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdPoly4FT *field_0x54;  /* 0x054 ? */
    cIdPoly4FT *field_0x58;  /* 0x058 ? */
    /* size 0x5C or more */
};

class cIdPolyOption_Option
{
public:
    cIdPolyOption_Option();
    ~cIdPolyOption_Option();
    void init();

    cIdPolyGroup field_0x00; /* 0x000 */
    cIdObject *field_0x54;   /* 0x054 */
    cIdObject *field_0x58;   /* 0x058 */
    cIdObject *field_0x5c;   /* 0x05C */
    cIdObject *field_0x60;   /* 0x060 */
    /* size 0x64 or more */
};

class cIdPolyOption_KeyConfig
{
public:
    cIdPolyOption_KeyConfig();
    ~cIdPolyOption_KeyConfig();
    void init();

    cIdPolyGroup field_0x00;   /* 0x000 */
    cIdObject *field_0x54;     /* 0x054 */
    cIdPoly4FT *field_0x58;    /* 0x058 ? */
    cIdPoly4FT *field_0x5c[7]; /* 0x05C ? */
    cIdObject *field_0x78;     /* 0x078 */
    /* size 0x7C or more */
};

void SetKeyConfig(cPadCheck::PAD_BUTTON_MEANING, u32, u32);

#endif
