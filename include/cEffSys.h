#ifndef CEFFSYS_H
#define CEFFSYS_H

#include "types.h"
#include "cListCtrl.h"
#include "vec.h"

class EFF_ESP_3D_TAG;
class EFF_LINE_TAG;
struct EFF_SRP_TAG;
struct EFF_TND_TAG;
struct EMI_DATA;
struct _PLAYER_PARAM;
class cEFF_BLUR;
class cEFF_COM;
class cEFF_EFM;
class cEFF_EMI;
class cEFF_ESP;
class cEFF_LIGHT;
class cEFF_LINE;
class cEFF_PAR;
class cEFF_SRP;
class cEfm;
class cObj;

struct EMI_DATA
{
    VEC field_0x00; /* 0x000 ? */
    VEC field_0x10;     /* 0x010 ? */
    VEC field_0x20;     /* 0x020 ? */
    f32 field_0x30;     /* 0x030 */
    f32 field_0x34;     /* 0x034 ? */
    u8 field_0x38[0x8]; /* 0x038 */
    VEC field_0x40;     /* 0x040 ? */
    VEC field_0x50;     /* 0x050 ? */
    u8 field_0x60;      /* 0x060 */
    u8 field_0x61;      /* 0x061 */
    u8 field_0x62;      /* 0x062 */
    u8 field_0x63;      /* 0x063 */
    f32 field_0x64;     /* 0x064 */
    f32 field_0x68;     /* 0x068 */
    u16 field_0x6c;     /* 0x06C */
    u8 field_0x6e[0x2]; /* 0x06E */
    f32 field_0x70;     /* 0x070 */
    f32 field_0x74;     /* 0x074 */
    f32 field_0x78;     /* 0x078 */
    f32 field_0x7c;     /* 0x07C */
    f32 field_0x80;     /* 0x080 */
    f32 field_0x84;     /* 0x084 */
    f32 field_0x88;     /* 0x088 */
    int field_0x8c;     /* 0x08C */
    u8 field_0x90;      /* 0x090 */
    u8 field_0x91;      /* 0x091 */
    u8 field_0x92;      /* 0x092 */
    u8 field_0x93;      /* 0x093 ? */
    f32 field_0x94;     /* 0x094 */
    f32 field_0x98;     /* 0x098 */
    f32 field_0x9c;     /* 0x09C */
    u16 field_0xa0;     /* 0x0A0 */
    u8 field_0xa2;      /* 0x0A2 */
    u8 field_0xa3;      /* 0x0A3 */
    u8 field_0xa4;      /* 0x0A4 */
    u8 field_0xa5;      /* 0x0A5 */
    u8 field_0xa6;      /* 0x0A6 */
    u8 field_0xa7;      /* 0x0A7 */
    s8 field_0xa8;      /* 0x0A8 */
    u8 field_0xa9;      /* 0x0A9 */
    u16 field_0xaa;     /* 0x0AA ? */
    u8 field_0xac;      /* 0x0AC ? */
    u8 field_0xad;      /* 0x0AD ? */
    u8 field_0xae;      /* 0x0AE */
    u8 field_0xaf;      /* 0x0AF ? */
    f32 field_0xb0;     /* 0x0B0 */
    f32 field_0xb4;     /* 0x0B4 */
    f32 field_0xb8;     /* 0x0B8 */
    f32 field_0xbc;     /* 0x0BC */
    f32 field_0xc0;     /* 0x0C0 ? */
    f32 field_0xc4;     /* 0x0C4 ? */
    f32 field_0xc8;     /* 0x0C8 ? */
    f32 field_0xcc;     /* 0x0CC ? */
    f32 field_0xd0;     /* 0x0D0 ? */
    u16 field_0xd4;     /* 0x0D4 ? */
    u16 field_0xd6;     /* 0x0D6 ? */
    f32 field_0xd8;     /* 0x0D8 ? */
    u16 field_0xdc;     /* 0x0DC */
    /* size 0xE0 or more */
};

/* All effects: smoke, fire, sparks. */
class cEFF_SYSTEM
{
public:
    enum EFF_KIND
    {
        EFF_KIND_0 = 0,
        EFF_KIND_2 = 2, /* the shadow of obj */
        EFF_KIND_3 = 3, /* goes with a part of obj */
        EFF_KIND_5 = 5, /* GUESS: goes with a scene */
        EFF_KIND_6 = 6, /* GUESS: the same, once */
        EFF_KIND_180 = 180
    };

    int plLefEffCall(u32, u32);
    /* The effect of a step (part 0) or a fall (1) on this kind of ground, EFF_ALL = none. */
    u32 emLefEffCall(u32 part, u32 floorFlag);
    void efm_load();
    void effCoreTexFree();
    void efmTexFree();
    void initGame();
    void initIdEffect();
    void loadEmiData(u32);
    void allLoadEmiData();
    int getWorkSize();
    void init_room_jump();
    void clear_data();
    void clear_data_id();
    cEFF_SYSTEM *vram_set(int, u8 *, u32);
    void anm_set(u8 *, u32);
    void emitter_set(u8 *, u32);
    void eff_trans();
    void eff_tag_set();
    cEFF_ESP *getEspWork();
    cEFF_PAR *getParWork();
    cEFF_LIGHT *getLightWork();
    cEFF_BLUR *getBlurWork();
    cEFF_LINE *getLineWork();
    cEFF_SRP *getSrpWork();
    cEFF_EMI *getEmiWork();
    void eff_move();
    void eff_all_move();
    void esp_move();
    cEFF_ESP *esp_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void line_move();
    cEFF_LINE *line_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void emi_move();
    int emi_set(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 partsNo, EFF_KIND kind, u16 flag, u8 group);
    cEFF_EMI *emi_set_tnd(u32, f32 *, f32 *, MTX *, f32 *, MTX *, cObj *, u16, EFF_KIND, u16, u8);
    /* The same for an effect of the menus and displays; pos is on the screen. */
    int emi_set_cockpit(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u32 priority, u16 partsNo, EFF_KIND kind, u16 flag, u8 group);
    void srp_move();
    cEFF_SRP *srp_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u16, f32 *, MTX *);
    void *par_set(u32 no, u16 partsNo, u16 flag);
    void par_move();
    void initEspList();
    void initParList();
    void initLineList();
    void initSrpList();
    void initEmiList();
    void initLightList();
    void initBlurList();
    void addEspWorkSub(cEFF_ESP *, u32);
    void addLightWorkSub(cEFF_LIGHT *, u32);
    void addBlurWorkSub(cEFF_BLUR *, u32);
    void addParWorkSub(cEFF_PAR *, u32);
    void addLineWorkSub(cEFF_LINE *, u32);
    void addSrpWorkSub(cEFF_SRP *, u32);
    void addEmiDatWorkSub(cEFF_EMI *, u32);
    void addEmiCtrlWorkSub(cEFF_EMI *, u32);
    cEFF_ESP *delEspWorkSub(cEFF_ESP *, u32);
    cEFF_COM *delLightWorkSub(cEFF_LIGHT *, u32);
    cEFF_COM *delBlurWorkSub(cEFF_BLUR *, u32);
    cEFF_COM *delParWorkSub(cEFF_PAR *, u32);
    cEFF_LINE *delLineWorkSub(cEFF_LINE *, u32);
    cEFF_COM *delSrpWorkSub(cEFF_SRP *, u32);
    cEFF_EMI *delEmiDatWorkSub(cEFF_EMI *, u32);
    cEFF_EMI *delEmiCtrlWorkSub(cEFF_EMI *, u32);
    void esp_del(u32, u32, MTX *, cObj *, s8);
    void line_del(u32, u32, MTX *, cObj *, s8);
    void srp_del(u32, u32, MTX *, cObj *, s8);
    void par_del(u32 no, u32 kind, cObj *obj, s8 a);
    void emi_del(u32, u32, MTX *, cObj *, s8);
    void eff_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 partsNo);
    void eff_del_fire(u32 no, u32 kind, MTX *mat, cObj *obj);
    void eff_all_del();
    void esp_disp(u8, u32, u32, MTX *, cObj *);
    void line_disp(u8, u32, u32, MTX *, cObj *);
    void par_disp(u8, u32, u32);
    void srp_disp(u8, u32, u32, MTX *, cObj *);
    void emi_disp(u8, u32, u32, MTX *, cObj *);
    void eff_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void eff_event_disp(u8);
    void pl_kage_disp(u8);
    void kiseki_move();
    cEFF_EFM *getEfmWork();
    void efm_move();
    cEFF_EFM *efm_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void initEfmList();
    void addEfmWorkSub(cEFF_EFM *, u32);
    cEFF_EFM *delEfmWorkSub(cEFF_EFM *, u32);
    void efm_del(u32, u32, MTX *, cObj *, s8);
    void efm_disp(u8, u32, u32, MTX *, cObj *);
    void light_move();
    int light_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void light_del(u32, u32, MTX *, cObj *, s8);
    void light_disp(u8, u32, u32, MTX *, cObj *);
    void blur_move();
    int blur_set(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void blur_del(u32, u32, MTX *, cObj *, s8);
    void blur_disp(u8, u32, u32, MTX *, cObj *);
    void emi_pri_kill();
    void esp_pri_kill();
    void line_pri_kill();
    void srp_pri_kill();
    virtual ~cEFF_SYSTEM() {}

    int field_0x00;                          /* 0x000 */
    int field_0x04;                          /* 0x004 */
    cObj *field_0x08;                        /* 0x008 */
    int field_0x0c;                          /* 0x00C */
    u8 field_0x10;                           /* 0x010 */
    u8 field_0x11[0x3];                      /* 0x011 */
    int field_0x14;                          /* 0x014 */
    int field_0x18;                          /* 0x018 ? */
    u8 field_0x1c[0x4];                      /* 0x01C */
    int field_0x20;                          /* 0x020 ? */
    u8 field_0x24[0x4];                      /* 0x024 */
    int field_0x28;                          /* 0x028 ? */
    u8 field_0x2c[0x4];                      /* 0x02C */
    int field_0x30;                          /* 0x030 ? */
    u8 field_0x34[0x4];                      /* 0x034 */
    int field_0x38;                          /* 0x038 ? */
    u8 field_0x3c[0x4];                      /* 0x03C */
    int field_0x40;                          /* 0x040 ? */
    u8 field_0x44[0x4];                      /* 0x044 */
    int field_0x48;                          /* 0x048 ? */
    u8 field_0x4c[0x4];                      /* 0x04C */
    int field_0x50;                          /* 0x050 ? */
    u8 field_0x54[0x4];                      /* 0x054 */
    int field_0x58;                          /* 0x058 ? */
    u8 field_0x5c[0x4];                      /* 0x05C */
    int field_0x60;                          /* 0x060 ? */
    u8 field_0x64[0x4];                      /* 0x064 */
    int field_0x68;                          /* 0x068 ? */
    u8 field_0x6c[0x4];                      /* 0x06C */
    int field_0x70;                          /* 0x070 ? */
    u8 field_0x74[0x4];                      /* 0x074 */
    int field_0x78;                          /* 0x078 ? */
    u8 field_0x7c[0x4];                      /* 0x07C */
    int field_0x80;                          /* 0x080 ? */
    u8 field_0x84[0x4];                      /* 0x084 */
    int field_0x88;                          /* 0x088 ? */
    u8 field_0x8c[0x4];                      /* 0x08C */
    int field_0x90;                          /* 0x090 ? */
    u8 field_0x94[0x4];                      /* 0x094 */
    int field_0x98;                          /* 0x098 ? */
    u8 field_0x9c[0x44];                     /* 0x09C */
    int field_0xe0;                          /* 0x0E0 ? */
    u8 field_0xe4[0x4];                      /* 0x0E4 */
    int field_0xe8;                          /* 0x0E8 ? */
    u8 field_0xec[0x4];                      /* 0x0EC */
    int field_0xf0;                          /* 0x0F0 ? */
    u8 field_0xf4[0x4];                      /* 0x0F4 */
    int field_0xf8;                          /* 0x0F8 ? */
    u8 field_0xfc[0x4];                      /* 0x0FC */
    int field_0x100;                         /* 0x100 ? */
    u8 field_0x104[0x4];                     /* 0x104 */
    int field_0x108;                         /* 0x108 ? */
    u8 field_0x10c[0x4];                     /* 0x10C */
    int field_0x110;                         /* 0x110 ? */
    u8 field_0x114[0x4];                     /* 0x114 */
    int field_0x118;                         /* 0x118 ? */
    u8 field_0x11c[0x4];                     /* 0x11C */
    int field_0x120;                         /* 0x120 ? */
    u8 field_0x124[0x4];                     /* 0x124 */
    int field_0x128;                         /* 0x128 ? */
    u8 field_0x12c[0x4];                     /* 0x12C */
    int field_0x130;                         /* 0x130 ? */
    u8 field_0x134[0x4];                     /* 0x134 */
    u8 field_0x138[64];                      /* 0x138 ?: 4 of 0x10 bytes, int first in each */
    u8 field_0x178[0x4];                     /* 0x178 */
    int field_0x17c;                         /* 0x17C ? */
    int field_0x180;                         /* 0x180 ? */
    u8 field_0x184[0x4];                     /* 0x184 */
    int field_0x188;                         /* 0x188 ? */
    u8 field_0x18c[0x4];                     /* 0x18C */
    f32 field_0x190;                         /* 0x190 */
    int field_0x194;                         /* 0x194 */
    cObj *field_0x198[2];                    /* 0x198 */
    int field_0x1a0;                         /* 0x1A0 ? */
    u8 field_0x1a4[0x4];                     /* 0x1A4 */
    int field_0x1a8;                         /* 0x1A8 ? */
    u8 field_0x1ac[0x4];                     /* 0x1AC */
    int field_0x1b0;                         /* 0x1B0 ? */
    u8 field_0x1b4[0x4];                     /* 0x1B4 */
    int field_0x1b8;                         /* 0x1B8 ? */
    u8 field_0x1bc[0x4];                     /* 0x1BC */
    int field_0x1c0;                         /* 0x1C0 ? */
    int field_0x1c4;                         /* 0x1C4 ? */
    int field_0x1c8;                         /* 0x1C8 ? */
    u8 field_0x1cc[0x4];                     /* 0x1CC */
    int field_0x1d0;                         /* 0x1D0 ? */
    u8 field_0x1d4[0x4];                     /* 0x1D4 */
    int field_0x1d8;                         /* 0x1D8 ? */
    u8 field_0x1dc[0x4];                     /* 0x1DC */
    int field_0x1e0;                         /* 0x1E0 ? */
    u8 field_0x1e4[0x4];                     /* 0x1E4 */
    int field_0x1e8;                         /* 0x1E8 ? */
    u8 field_0x1ec[0x4];                     /* 0x1EC */
    int field_0x1f0;                         /* 0x1F0 ? */
    u8 field_0x1f4[0x4];                     /* 0x1F4 */
    int field_0x1f8;                         /* 0x1F8 ? */
    cListCtrl<cEfm> field_0x1fc;             /* 0x1FC */
    void *field_0x20c;                       /* 0x20C */
    int field_0x210;                         /* 0x210 */
    u8 field_0x214[0x4];                     /* 0x214 */
    int field_0x218;                         /* 0x218 ? */
    u8 field_0x21c[0xE4];                    /* 0x21C */
    void *field_0x300;                       /* 0x300 ? */
    cEFF_SYSTEM *field_0x304;                /* 0x304 ? */
    u8 field_0x308[0x998];                   /* 0x308 */
    int field_0xca0;                         /* 0xCA0 ? */
    u8 field_0xca4[0x4];                     /* 0xCA4 */
    int field_0xca8;                         /* 0xCA8 ? */
    u8 field_0xcac[0x4];                     /* 0xCAC */
    int field_0xcb0;                         /* 0xCB0 ? */
    u8 field_0xcb4[0x4];                     /* 0xCB4 */
    int field_0xcb8;                         /* 0xCB8 ? */
    u8 field_0xcbc[0x4];                     /* 0xCBC */
    int field_0xcc0;                         /* 0xCC0 ? */
    u8 field_0xcc4[0x4];                     /* 0xCC4 */
    int field_0xcc8;                         /* 0xCC8 ? */
    u8 field_0xccc[0x4];                     /* 0xCCC */
    int field_0xcd0;                         /* 0xCD0 ? */
    u8 field_0xcd4[0x4];                     /* 0xCD4 */
    int field_0xcd8;                         /* 0xCD8 ? */
    u8 field_0xcdc[0x4];                     /* 0xCDC */
    int field_0xce0;                         /* 0xCE0 ? */
    u8 field_0xce4[0x4];                     /* 0xCE4 */
    int field_0xce8;                         /* 0xCE8 ? */
    u8 field_0xcec[0x4];                     /* 0xCEC */
    int field_0xcf0;                         /* 0xCF0 ? */
    u8 field_0xcf4[0x4];                     /* 0xCF4 */
    int field_0xcf8;                         /* 0xCF8 ? */
    u8 field_0xcfc[0x4];                     /* 0xCFC */
    int field_0xd00;                         /* 0xD00 ? */
    u8 field_0xd04[0x4];                     /* 0xD04 */
    int field_0xd08;                         /* 0xD08 ? */
    u8 field_0xd0c[0x4];                     /* 0xD0C */
    int field_0xd10;                         /* 0xD10 ? */
    u8 field_0xd14[0x4];                     /* 0xD14 */
    int field_0xd18;                         /* 0xD18 ? */
    u8 field_0xd1c[0x4];                     /* 0xD1C */
    int field_0xd20;                         /* 0xD20 ? */
    u8 field_0xd24[0x4];                     /* 0xD24 */
    int field_0xd28;                         /* 0xD28 ? */
    u8 field_0xd2c[0x4];                     /* 0xD2C */
    int field_0xd30;                         /* 0xD30 ? */
    u8 field_0xd34[0x4];                     /* 0xD34 */
    int field_0xd38;                         /* 0xD38 ? */
    u8 field_0xd3c[0xC04];                   /* 0xD3C */
    void *field_0x1940;                      /* 0x1940 ? */
    cEFF_SYSTEM *field_0x1944;               /* 0x1944 ? */
    u8 field_0x1948[0x66B4];                 /* 0x1948 */
    u8 field_0x7ffc[262144];                 /* 0x7FFC ?: 8 of 0x8000 bytes, u32 first in each */
    u8 field_0x47ffc[0x4B84];                /* 0x47FFC */
    cListCtrl<EFF_ESP_3D_TAG> field_0x4cb80; /* 0x4CB80 */
    u8 field_0x4cb90[0x268B0];               /* 0x4CB90 */
    cListCtrl<EFF_LINE_TAG> field_0x73440;   /* 0x73440 */
    u8 field_0x73450[0x30];                  /* 0x73450 */
    int field_0x73480;                       /* 0x73480 ? */
    u8 field_0x73484[0x4];                   /* 0x73484 */
    int field_0x73488;                       /* 0x73488 ? */
    u8 field_0x7348c[0x4];                   /* 0x7348C */
    int field_0x73490;                       /* 0x73490 ? */
    u8 field_0x73494[0x4];                   /* 0x73494 */
    int field_0x73498;                       /* 0x73498 ? */
    u8 field_0x7349c[0x4];                   /* 0x7349C */
    int field_0x734a0;                       /* 0x734A0 ? */
    u8 field_0x734a4[0x4];                   /* 0x734A4 */
    int field_0x734a8;                       /* 0x734A8 ? */
    u8 field_0x734ac[0x4];                   /* 0x734AC */
    int field_0x734b0;                       /* 0x734B0 ? */
    u8 field_0x734b4[0x4];                   /* 0x734B4 */
    int field_0x734b8;                       /* 0x734B8 ? */
    u8 field_0x734bc[0x4];                   /* 0x734BC */
    int field_0x734c0;                       /* 0x734C0 ? */
    u8 field_0x734c4[0x4];                   /* 0x734C4 */
    int field_0x734c8;                       /* 0x734C8 ? */
    u8 field_0x734cc[0x4];                   /* 0x734CC */
    int field_0x734d0;                       /* 0x734D0 ? */
    u8 field_0x734d4[0x4];                   /* 0x734D4 */
    int field_0x734d8;                       /* 0x734D8 ? */
    u8 field_0x734dc[0x4];                   /* 0x734DC */
    int field_0x734e0;                       /* 0x734E0 ? */
    u8 field_0x734e4[0x4];                   /* 0x734E4 */
    int field_0x734e8;                       /* 0x734E8 ? */
    u8 field_0x734ec[0x4];                   /* 0x734EC */
    int field_0x734f0;                       /* 0x734F0 ? */
    u8 field_0x734f4[0x4];                   /* 0x734F4 */
    int field_0x734f8;                       /* 0x734F8 ? */
    u8 field_0x734fc[0x4];                   /* 0x734FC */
    int field_0x73500;                       /* 0x73500 ? */
    u8 field_0x73504[0x4];                   /* 0x73504 */
    int field_0x73508;                       /* 0x73508 ? */
    u8 field_0x7350c[0x4];                   /* 0x7350C */
    int field_0x73510;                       /* 0x73510 ? */
    u8 field_0x73514[0x4];                   /* 0x73514 */
    int field_0x73518;                       /* 0x73518 ? */
    u8 field_0x7351c[0x1804];                /* 0x7351C */
    int field_0x74d20;                       /* 0x74D20 ? */
    u8 field_0x74d24[0x4];                   /* 0x74D24 */
    int field_0x74d28;                       /* 0x74D28 ? */
    u8 field_0x74d2c[0x4];                   /* 0x74D2C */
    int field_0x74d30;                       /* 0x74D30 ? */
    u8 field_0x74d34[0x4];                   /* 0x74D34 */
    int field_0x74d38;                       /* 0x74D38 ? */
    u8 field_0x74d3c[0x4];                   /* 0x74D3C */
    int field_0x74d40;                       /* 0x74D40 ? */
    u8 field_0x74d44[0x4];                   /* 0x74D44 */
    int field_0x74d48;                       /* 0x74D48 ? */
    u8 field_0x74d4c[0x4];                   /* 0x74D4C */
    int field_0x74d50;                       /* 0x74D50 ? */
    u8 field_0x74d54[0x4];                   /* 0x74D54 */
    int field_0x74d58;                       /* 0x74D58 ? */
    u8 field_0x74d5c[0x4];                   /* 0x74D5C */
    int field_0x74d60;                       /* 0x74D60 ? */
    u8 field_0x74d64[0x4];                   /* 0x74D64 */
    int field_0x74d68;                       /* 0x74D68 ? */
    u8 field_0x74d6c[0x4];                   /* 0x74D6C */
    int field_0x74d70;                       /* 0x74D70 ? */
    u8 field_0x74d74[0x4];                   /* 0x74D74 */
    int field_0x74d78;                       /* 0x74D78 ? */
    u8 field_0x74d7c[0x4];                   /* 0x74D7C */
    int field_0x74d80;                       /* 0x74D80 ? */
    u8 field_0x74d84[0x4];                   /* 0x74D84 */
    int field_0x74d88;                       /* 0x74D88 ? */
    u8 field_0x74d8c[0x4];                   /* 0x74D8C */
    int field_0x74d90;                       /* 0x74D90 ? */
    u8 field_0x74d94[0x4];                   /* 0x74D94 */
    int field_0x74d98;                       /* 0x74D98 ? */
    u8 field_0x74d9c[0x4];                   /* 0x74D9C */
    int field_0x74da0;                       /* 0x74DA0 ? */
    u8 field_0x74da4[0x4];                   /* 0x74DA4 */
    int field_0x74da8;                       /* 0x74DA8 ? */
    u8 field_0x74dac[0x4];                   /* 0x74DAC */
    int field_0x74db0;                       /* 0x74DB0 ? */
    u8 field_0x74db4[0x4];                   /* 0x74DB4 */
    u8 field_0x74db8[6144];                  /* 0x74DB8 ?: 384 of 0x10 bytes, int first in each */
    u8 field_0x765b8[0x8];                   /* 0x765B8 */
    int field_0x765c0;                       /* 0x765C0 ? */
    int field_0x765c4;                       /* 0x765C4 ? */
    u8 field_0x765c8[0x8];                   /* 0x765C8 */
    int field_0x765d0;                       /* 0x765D0 ? */
    u8 field_0x765d4[0x4];                   /* 0x765D4 */
    int field_0x765d8;                       /* 0x765D8 ? */
    u8 field_0x765dc[0x4];                   /* 0x765DC */
    int field_0x765e0;                       /* 0x765E0 ? */
    u8 field_0x765e4[0x4];                   /* 0x765E4 */
    int field_0x765e8;                       /* 0x765E8 ? */
    u8 field_0x765ec[0x4];                   /* 0x765EC */
    int field_0x765f0;                       /* 0x765F0 ? */
    u8 field_0x765f4[0x4];                   /* 0x765F4 */
    int field_0x765f8;                       /* 0x765F8 ? */
    u8 field_0x765fc[0x4];                   /* 0x765FC */
    int field_0x76600;                       /* 0x76600 ? */
    u8 field_0x76604[0x4];                   /* 0x76604 */
    int field_0x76608;                       /* 0x76608 ? */
    u8 field_0x7660c[0x4];                   /* 0x7660C */
    int field_0x76610;                       /* 0x76610 ? */
    u8 field_0x76614[0x4];                   /* 0x76614 */
    int field_0x76618;                       /* 0x76618 ? */
    u8 field_0x7661c[0x4];                   /* 0x7661C */
    int field_0x76620;                       /* 0x76620 ? */
    u8 field_0x76624[0x4];                   /* 0x76624 */
    int field_0x76628;                       /* 0x76628 ? */
    u8 field_0x7662c[0x4];                   /* 0x7662C */
    int field_0x76630;                       /* 0x76630 ? */
    u8 field_0x76634[0x4];                   /* 0x76634 */
    int field_0x76638;                       /* 0x76638 ? */
    u8 field_0x7663c[0x4];                   /* 0x7663C */
    int field_0x76640;                       /* 0x76640 ? */
    u8 field_0x76644[0x4];                   /* 0x76644 */
    int field_0x76648;                       /* 0x76648 ? */
    u8 field_0x7664c[0x4];                   /* 0x7664C */
    int field_0x76650;                       /* 0x76650 ? */
    u8 field_0x76654[0x4];                   /* 0x76654 */
    int field_0x76658;                       /* 0x76658 ? */
    u8 field_0x7665c[0x4];                   /* 0x7665C */
    int field_0x76660;                       /* 0x76660 ? */
    u8 field_0x76664[0x4];                   /* 0x76664 */
    int field_0x76668;                       /* 0x76668 ? */
    u8 field_0x7666c[0x30B4];                /* 0x7666C */
    cListCtrl<EFF_SRP_TAG> field_0x79720;    /* 0x79720 */
    u8 field_0x79730[0x3748C];               /* 0x79730 */
    u8 field_0xb0bbc[64];                    /* 0xB0BBC ?: 4 of 0x10 bytes, void* first in each */
    void *field_0xb0bfc;                     /* 0xB0BFC ? */
    u8 field_0xb0c00[0xC];                   /* 0xB0C00 */
    u8 field_0xb0c0c[64];                    /* 0xB0C0C ?: 4 of 0x10 bytes, void* first in each */
    u8 field_0xb0c4c[64];                    /* 0xB0C4C ?: 4 of 0x10 bytes, void* first in each */
    u8 field_0xb0c8c[64];                    /* 0xB0C8C ?: 4 of 0x10 bytes, void* first in each */
    u8 field_0xb0ccc[64];                    /* 0xB0CCC ?: 4 of 0x10 bytes, void* first in each */
    u8 field_0xb0d0c[64];                    /* 0xB0D0C ?: 4 of 0x10 bytes, void* first in each */
    u8 field_0xb0d4c[32];                    /* 0xB0D4C ?: 2 of 0x10 bytes, void* first in each */
    u8 field_0xb0d6c[0x4];                   /* 0xB0D6C */
    cListCtrl<EFF_TND_TAG> field_0xb0d70;    /* 0xB0D70 */
    cListCtrl<cEFF_ESP> field_0xb0d80;       /* 0xB0D80 */
    int field_0xb0d90;                       /* 0xB0D90 */
    int field_0xb0d94;                       /* 0xB0D94 ? */
    int field_0xb0d98;                       /* 0xB0D98 ? */
    int field_0xb0d9c;                       /* 0xB0D9C ? */
    u8 field_0xb0da0[0xC];                   /* 0xB0DA0 */
    void *field_0xb0dac;                     /* 0xB0DAC */
    cListCtrl<cEFF_ESP> field_0xb0db0;       /* 0xB0DB0 */
    cListCtrl<cEFF_LINE> field_0xb0dc0;      /* 0xB0DC0 */
    int field_0xb0dd0;                       /* 0xB0DD0 */
    int field_0xb0dd4;                       /* 0xB0DD4 ? */
    int field_0xb0dd8;                       /* 0xB0DD8 ? */
    int field_0xb0ddc;                       /* 0xB0DDC ? */
    u8 field_0xb0de0[0xC];                   /* 0xB0DE0 */
    void *field_0xb0dec;                     /* 0xB0DEC */
    cListCtrl<cEFF_LINE> field_0xb0df0;      /* 0xB0DF0 */
    cListCtrl<cEFF_PAR> field_0xb0e00;       /* 0xB0E00 */
    int field_0xb0e10;                       /* 0xB0E10 */
    int field_0xb0e14;                       /* 0xB0E14 ? */
    int field_0xb0e18;                       /* 0xB0E18 ? */
    int field_0xb0e1c;                       /* 0xB0E1C ? */
    u8 field_0xb0e20[0xC];                   /* 0xB0E20 */
    void *field_0xb0e2c;                     /* 0xB0E2C */
    cListCtrl<cEFF_PAR> field_0xb0e30;       /* 0xB0E30 */
    cListCtrl<cEFF_SRP> field_0xb0e40;       /* 0xB0E40 */
    int field_0xb0e50;                       /* 0xB0E50 */
    int field_0xb0e54;                       /* 0xB0E54 ? */
    int field_0xb0e58;                       /* 0xB0E58 ? */
    int field_0xb0e5c;                       /* 0xB0E5C ? */
    u8 field_0xb0e60[0xC];                   /* 0xB0E60 */
    void *field_0xb0e6c;                     /* 0xB0E6C */
    cListCtrl<cEFF_SRP> field_0xb0e70;       /* 0xB0E70 */
    cListCtrl<cEFF_EFM> field_0xb0e80;       /* 0xB0E80 */
    int field_0xb0e90;                       /* 0xB0E90 ? */
    int field_0xb0e94;                       /* 0xB0E94 ? */
    int field_0xb0e98;                       /* 0xB0E98 ? */
    int field_0xb0e9c;                       /* 0xB0E9C ? */
    u8 field_0xb0ea0[0xC];                   /* 0xB0EA0 */
    void *field_0xb0eac;                     /* 0xB0EAC */
    cListCtrl<cEFF_EFM> field_0xb0eb0;       /* 0xB0EB0 */
    cListCtrl<cEFF_LIGHT> field_0xb0ec0;     /* 0xB0EC0 */
    int field_0xb0ed0;                       /* 0xB0ED0 ? */
    int field_0xb0ed4;                       /* 0xB0ED4 ? */
    int field_0xb0ed8;                       /* 0xB0ED8 ? */
    int field_0xb0edc;                       /* 0xB0EDC ? */
    u8 field_0xb0ee0[0xC];                   /* 0xB0EE0 */
    void *field_0xb0eec;                     /* 0xB0EEC */
    cListCtrl<cEFF_LIGHT> field_0xb0ef0;     /* 0xB0EF0 */
    cListCtrl<cEFF_BLUR> field_0xb0f00;      /* 0xB0F00 */
    int field_0xb0f10;                       /* 0xB0F10 ? */
    int field_0xb0f14;                       /* 0xB0F14 ? */
    int field_0xb0f18;                       /* 0xB0F18 ? */
    int field_0xb0f1c;                       /* 0xB0F1C ? */
    u8 field_0xb0f20[0xC];                   /* 0xB0F20 */
    void *field_0xb0f2c;                     /* 0xB0F2C */
    cListCtrl<cEFF_BLUR> field_0xb0f30;      /* 0xB0F30 */
    cListCtrl<cEFF_EMI> field_0xb0f40;       /* 0xB0F40 */
    int field_0xb0f50;                       /* 0xB0F50 ? */
    int field_0xb0f54;                       /* 0xB0F54 ? */
    int field_0xb0f58;                       /* 0xB0F58 ? */
    int field_0xb0f5c;                       /* 0xB0F5C ? */
    u8 field_0xb0f60[0xC];                   /* 0xB0F60 */
    void *field_0xb0f6c;                     /* 0xB0F6C */
    cListCtrl<cEFF_EMI> field_0xb0f70;       /* 0xB0F70 */
    int field_0xb0f80;                       /* 0xB0F80 */
    int field_0xb0f84;                       /* 0xB0F84 ? */
    int field_0xb0f88;                       /* 0xB0F88 ? */
    int field_0xb0f8c;                       /* 0xB0F8C ? */
    u8 field_0xb0f90[0xC];                   /* 0xB0F90 */
    void *field_0xb0f9c;                     /* 0xB0F9C */
    cListCtrl<cEFF_EMI> field_0xb0fa0;       /* 0xB0FA0 */
    int field_0xb0fb0;                       /* 0xB0FB0 */
    int field_0xb0fb4;                       /* 0xB0FB4 */
    int field_0xb0fb8;                       /* 0xB0FB8 */
    int field_0xb0fbc;                       /* 0xB0FBC */
    int field_0xb0fc0;                       /* 0xB0FC0 */
    int field_0xb0fc4;                       /* 0xB0FC4 */
    int field_0xb0fc8;                       /* 0xB0FC8 */
    int field_0xb0fcc;                       /* 0xB0FCC */
    u8 field_0xb0fd0[0x10030];               /* 0xB0FD0 */
    int field_0xc1000;                       /* 0xC1000 */
    _PLAYER_PARAM *field_0xc1004;            /* 0xC1004 */
    _PLAYER_PARAM *field_0xc1008;            /* 0xC1008 */
    _PLAYER_PARAM *field_0xc100c;            /* 0xC100C */
    int field_0xc1010;                       /* 0xC1010 */
    int field_0xc1014;                       /* 0xC1014 ? */
    u8 field_0xc1018[144];                   /* 0xC1018 ?: 18 of 0x8 bytes, int first in each */
    u8 field_0xc10a8[0x4];                   /* 0xC10A8 */
    int field_0xc10ac;                       /* 0xC10AC */
    u8 field_0xc10b0;                        /* 0xC10B0 */
    u8 field_0xc10b1;                        /* 0xC10B1 */
    u16 field_0xc10b2;                       /* 0xC10B2 */
    int field_0xc10b4;                       /* 0xC10B4 */
    /* 0xC10B8: virtual table */
    /* size 0xC10BC or more */
};

extern cEFF_SYSTEM effect_sys;

extern u8 PlLegEffTbl[0x40]; /* 0x2A8B00 ? */
extern u8 EmLegEffTbl[0x40]; /* 0x2A8B40 ? */
extern u8 nukarumi_tbl[0xD8]; /* 0x2A8B80 ? */
extern u8 far_clip_tbl[0xA8]; /* 0x2A8C58 ? */
extern u8 efm_mdl_tbl[0x90]; /* 0x2A8D00 ? */

#endif
