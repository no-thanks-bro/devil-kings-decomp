#ifndef CEFFSYS_H
#define CEFFSYS_H

#include "types.h"
#include "cListCtrl.h"
#include "vec.h"
#include "cEffCom.h"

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

/* The axis that an effect rotates around: EMI_DATA::sizeRandAxis, cEFF_COM::turnAxis */
enum EFF_AXIS
{
    EFF_AXIS_X = 1,
    EFF_AXIS_Y = 2,
    EFF_AXIS_Z = 3,
    EFF_AXIS_ALL = 4
};

/* The effects that are started by more than one source file. */
enum EFF_COM
{
    EFF_COM_KAGE_SHINOBI = 0x27, /* the shadow of a ninja */
    EFF_COM_KAGE = 0x28, /* the shadow of all others */
    EFF_COM_GUARD = 0x43, /* a hit is guarded */
    EFF_COM_KABE = 0x5B, /* somebody is knocked against a wall */
    EFF_COM_HIT = 0x85, /* a hit without an element (fire, ice...) */
    EFF_COM_ITEM_FLASH = 0x9E,
    EFF_COM_STEP_WATER = 0xA7,
    EFF_COM_FALL_WATER = 0xA8,
    EFF_COM_LAND = 0xBE, /* the dust of a landing or of a heavy attack from the air */
    EFF_COM_HINOTAMA = 0xC0, /* a burning rock that falls from above (cEFF_EFM) */
    EFF_COM_SHOT = 0xC5, /* the fire of a gun; also entered as the trail of weapons that have none of their own */
    EFF_COM_BAKUHATU = 0x109,
    EFF_COM_BOUND = 0x138, /* a body or a weapon hits the ground */
    EFF_COM_LIGHTNING_PL07 = 0x150, /* on player 07 while the ball of lightning forms */
    EFF_COM_IWA_THROW = 0x17A,
    EFF_COM_IWA_DUST = 0x17B, /* grains that fall from the next rock */
    EFF_COM_IWA_BROKEN = 0x17C,
    EFF_COM_SP_COMBO_LOOP = 0x190, /* runs during the super combo */
    EFF_COM_LAND_WATER = 0x1AB,
    EFF_COM_UMA_JUMP = 0x1CB, /* at the front feet of a horse when it jumps or falls dead */
    EFF_COM_UMA_FALL = 0x1CC,
    EFF_COM_SP_COMBO_BODY = 0x1F6, /* a super combo: a blue light on the body */
    EFF_COM_SP_COMBO = 0x1F7, /* the start of a super combo: the screen is blurred */
    EFF_COM_WARP = 0x1FB, /* the smoke in which somebody vanishes */
    EFF_COM_SP_COMBO_BODY_2 = 0x21D, /* the same in red */
    EFF_COM_WEP_PL07 = 0x237, /* on the bow of player 07 when he attacks */
    EFF_COM_UMA_JUMP_WATER = 0x255,
    EFF_COM_UMA_FALL_WATER = 0x256,
    EFF_COM_UMA_STEP = 0x25B,
    EFF_COM_UMA_STEP_2 = 0x25C,
    EFF_COM_UMA_STEP_WATER = 0x25D,
    EFF_COM_UMA_STEP_2_WATER = 0x25E,
    EFF_COM_PIYO = 0x367, /* stunned */
    EFF_COM_ATK_UP = 0x41F, /* charging up */
    EFF_COM_DEVIL = 0x420, /* started again every third frame during the devil mode or the fever */
    EFF_COM_DM_REPEAT = 0x4E8 /* a series of hits on the same target */
};

/* The shadows of a player, started in r0_init, kageDispSet. */
enum PL_EFF
{
    PL_EFF_KAGE_BODY = 10, /* on the root */
    PL_EFF_KAGE_LIMB = 11, /* on arms and legs */
    PL_EFF_KAGE_BODY_2 = 12,
    /* the same for cPl11 and cPl13 */
    PL_EFF_BIG_KAGE_BODY = 0x4B5,
    PL_EFF_BIG_KAGE_LIMB = 0x4B6,
    PL_EFF_BIG_KAGE_BODY_2 = 0x4B7
};

struct EMI_DATA
{
    VEC spd;            /* 0x000 */
    VEC spdRand;        /* 0x010: maximum random deviation of spd */
    VEC spdMul;         /* 0x020: the speed is multiplied by it every frame */
    VEC size;           /* 0x030: of a ribbon: the vector from one edge to the other; otherwise the rotation angles */
    VEC pos;            /* 0x040 */
    VEC colorMul;       /* 0x050: the colour is multiplied by it every frame */
    u8 r;               /* 0x060: the colour */
    u8 g;               /* 0x061 */
    u8 b;               /* 0x062 */
    u8 a;               /* 0x063 */
    f32 sizeSpd;        /* 0x064: growth per frame */
    f32 sizeSpdMul;     /* 0x068: the growth is multiplied by it every frame */
    u16 life;           /* 0x06C: duration in frames */
    f32 shake;          /* 0x070: of a ribbon: how far its links shake, or half its width; of a cEFF_EFM: a power or the width of its lines; otherwise the scale */
    f32 shakeRand;      /* 0x074 */
    f32 width;          /* 0x078 */
    f32 height;         /* 0x07C */
    f32 rotSpd;         /* 0x080 */
    f32 sizeRand;       /* 0x084: maximum random deviation of size, sizeRandAxis */
    f32 gravity;        /* 0x088: added to the falling speed every frame */
    int flag;           /* 0x08C: EFF_ON_SCREEN */
    u8 growWait;        /* 0x090: frames until it starts to grow */
    u8 followTime;      /* 0x091: number of frames that it follows its parent, 255 = always */
    u8 fadeInTime;      /* 0x092 */
    s8 depthOfs;        /* 0x093 */
    f32 posRandX;       /* 0x094: maximum random deviation of pos */
    f32 posRandY;       /* 0x098 */
    f32 posRandZ;       /* 0x09C */
    u16 anmNo;          /* 0x0A0: cEFF_SYSTEM::anmTbl */
    u8 moveType;        /* 0x0A2 */
    u8 patNo;           /* 0x0A3: the first frame of the animation */
    u8 drawType;        /* 0x0A4: EFF_DRAW_BAND ... */
    u8 alphaNo;         /* 0x0A5: alpha_tbl */
    u8 linkNum;         /* 0x0A6: of a ribbon: the length in links, times 8; the low bits are the palette */
    u8 sizeRandAxis;    /* 0x0A7: EFF_AXIS */
    s8 screenShift;     /* 0x0A8: EFF_DRAW_POLY2D_SCREEN: how far the background is contracted, in hundredths; EFF_DRAW_BLUR: the size of the blur */
    u8 patTime;         /* 0x0A9: duration of each frame of the animation */
    u16 startTime;      /* 0x0AA: of an emitter: frames until it starts */
    u8 interval;        /* 0x0AC: frames between two emissions */
    u8 setNum;          /* 0x0AD: number of effects per emission */
    u8 emitTime;        /* 0x0AE: duration of the emitter in frames, with emitTimeAdd; 0 = endless */
    u8 mdlNo;           /* 0x0AF: of an effect with a model: index in cEFF_SYSTEM::efmMdlTbl */
    f32 alphaMulIn;     /* 0x0B0: colorMul for the alpha during the fade-in */
    f32 widthSpd;       /* 0x0B4 */
    f32 heightSpd;      /* 0x0B8 */
    f32 farX;           /* 0x0BC: the far end of a ribbon */
    f32 farY;           /* 0x0C0 */
    f32 farZ;           /* 0x0C4 */
    f32 farRandX;       /* 0x0C8 */
    f32 farRandY;       /* 0x0CC */
    f32 farRandZ;       /* 0x0D0 */
    u16 fallWait;       /* 0x0D4: frames until it starts to fall */
    u16 lifeRand;       /* 0x0D6: random addition to EMI_DATA::life, less than this value */
    f32 alphaMulRand;   /* 0x0D8 */
    u16 emitTimeAdd;    /* 0x0DC */
    u8 field_0xde[0x12]; /* 0x0DE: not used */
    /* size 0xF0 */
};

/* EMI_DATA::flag */
enum
{
    EFF_ON_SCREEN = 0x1,  /* its position is on the screen, not in the world */
    EFF_FADED_IN = 0x2    /* set in the effect when alphaMax is reached */
};

/* The header of an emitter in its file. */
struct EMI_HEAD
{
    u16 no;   /* 0x00: index in cEFF_SYSTEM::emiTbl */
    u16 flag; /* 0x02 */
    u8 partsNo;  /* 0x04: the joint of obj that it follows, EMI_PARTS_NONE */
    u8 num;      /* 0x05: number of entries in data */
    u8 field_0x06[0x4]; /* 0x06: not used */
    s8 mdlNo;    /* 0x0A: the model of a cutscene that it follows */
    s8 mdlSubNo; /* 0x0B */
    u8 field_0x0c[0x4]; /* 0x0C: padding */
    EMI_DATA data[1]; /* 0x10 */
};

enum
{
    EMI_FILTER = 0x2, /* EMI_HEAD::flag: drawn over the rest of the battle */
    EMI_PARTS_NONE = 0xFF
};

struct EMI_TBL
{
    EMI_HEAD *data; /* 0x0 */
    u16 no;         /* 0x4 */
    u8 use;         /* 0x6 */
};

/* A file with emitters. */
struct EMI_FILE
{
    u32 num;
    u8 field_0x04[0xC]; /* 0x04: not used */
    u32 ofs[1]; /* 0x10: num of them */
};

/* The frames of an animated texture. */
struct ANM_HEAD
{
    u16 flag;        /* 0x00 */
    u8 clutNum;      /* 0x02 */
    u8 patNum;       /* 0x03 */
    u8 texNo;        /* 0x04: relative to the first texture of the effects */
    f32 centerX;     /* 0x08: the point of the image that is placed at pos: 1 = the centre, 0 = the left edge */
    f32 centerY;     /* 0x0C */
};

enum
{
    ANM_LOOP = 0x1,    /* ANM_HEAD::flag: restarts after the last frame */
    ANM_STAY = 0x2,    /* the last frame stays; without both flags the effect ends */
    ANM_CLUT_256 = 0x4 /* palettes of 256 colours, else of 16 */
};

struct ANM_PAT
{
    VEC uv; /* left, top, right, bottom */
};

struct ANM_TBL
{
    ANM_HEAD *head; /* 0x00 */
    ANM_PAT *pat;   /* 0x04 */
    u16 no;         /* 0x08 */
    u8 use;         /* 0x0A */
    u8 texNo;       /* 0x0B: index in Vinfo */
    u8 clutNo;      /* 0x0C */
    u8 clutPage;    /* 0x0D: which group of 16 colours of the palette */
    u32 texAddr;    /* 0x10 */
    u32 clutAddr;   /* 0x14 */
};

/* A file with animated textures. */
struct ANM_FILE_ENTRY
{
    u16 ofsLow;
    u16 ofsHigh;
    u16 no; /* index in cEFF_SYSTEM::anmTbl */
};

struct ANM_FILE
{
    u16 num;
    u16 field_0x02;          /* 0x02: not used */
    ANM_FILE_ENTRY entry[1]; /* num of them */
};

/* A model that is used by effects. */
struct EFM_MDL_TBL
{
    u16 mdbNo; /* 0x0 */
    u16 t32No; /* 0x2 */
    u16 field_0x04; /* 0x04: not used */
};

/* The effects on one kind of ground: a step, a fall and a third one. */
struct LEG_EFF_TBL
{
    u16 no[3];
};

/* The kinds of ground in the effect tables, one for each FLOOR_... */
enum
{
    LEG_EFF_EARTH = 0,
    LEG_EFF_2 = 1,
    LEG_EFF_MUD = 2,
    LEG_EFF_SNOW = 3,
    LEG_EFF_WATER = 4,
    LEG_EFF_20 = 5,
    LEG_EFF_40 = 6,
    LEG_EFF_80 = 7,
    LEG_EFF_GRASS = 8,
    LEG_EFF_SHORE = 9,
    LEG_EFF_MAX = 10
};
/* The replacements for LEG_EFF_MUD: every room has its own mud. */
struct NUKARUMI_TBL
{
    LEG_EFF_TBL em;
    LEG_EFF_TBL pl;
};

/* An effect that runs as long as it is requested in every frame. */
struct EFF_KEEP
{
    u32 no;    /* 0x00: cEFF_SYSTEM::KEEP_FREE */
    MTX *mat;  /* 0x04 */
    cObj *obj; /* 0x08 */
    int kind;  /* 0x0C */
    u8 use;    /* 0x10: requested in this frame */
};

/* All effects: smoke, fire, sparks. */
class cEFF_SYSTEM
{
public:
    enum EFF_KIND
    {
        EFF_KIND_0 = 0,
        EFF_KIND_1 = 1,
        EFF_KIND_2 = 2, /* the shadow of obj */
        EFF_KIND_3 = 3, /* follows a joint of obj */
        EFF_KIND_PIYO = 4, /* above the head of a stunned enemy */
        EFF_KIND_EVENT = 5, /* all numbered effects that start during a cutscene */
        EFF_KIND_HIT = 6, /* hit marks and dust */
        EFF_KIND_PL_ATTACK = 99, /* attacks and weapons of a player; replaces another effect when no slot is free */
        EFF_KIND_ROOM = 180 /* scenery; hidden while a cutscene shows a boss or the defeated player: cEvent::plEventCk() */
    };
    enum
    {
        EFF_NONE = 0xFFF, /* no effect; for eff_del(): all effects */
        ESP_MAX = 400,
        LINE_MAX = 340,
        SRP_MAX = 40,
        EMI_MAX = 80,
        PAR_MAX = 4,
        EFM_MAX = 35,
        LIGHT_MAX = 15,
        BLUR_MAX = 2,
        SRP_TAG_MAX = 2,
        TND_TAG_MAX = 35,
        GROUP_MAX = 3, /* the effects are divided into groups that can be frozen or hidden together, STOP_EFF00 */
        ANM_MAX = 1280,
        ANM_NONE = 255, /* an entry without a file */
        EMI_TBL_MAX = 1280,
        EMI_FILE_MAX = 20,
        EMI_FILE_NONE = 0x19A6,
        KEEP_MAX = 20,
        KEEP_FREE = 0x500,
        EFM_MDL_MAX = 25,
        PAR_PACKET_SIZE = 0x8000
    };
    /* flag of emi_set() */
    enum
    {
        EMI_SET_CTRL = 0x1, /* no is the address of an EMI_DATA instead of a number in emiTbl */
        EMI_SET_KEEP = 0x2, /* EFF_KEEP */
        EMI_SET_PARTS = 0x4, /* follows the joint EMI_HEAD::partsNo of obj */
        EMI_SET_TND = 0x8,
        EMI_SET_EVENT_MDL = 0x20 /* follows the model EMI_HEAD::mdlNo of a cutscene (cEvent) */
    };

    u32 plLefEffCall(u32 part, u32 floorFlag);
    /* Returns the effect of a step (part 0) or a fall (1) on this kind of ground, EFF_NONE = none. */
    u32 emLefEffCall(u32 part, u32 floorFlag);
    void efm_load();
    void effCoreTexFree();
    void efmTexFree();
    void initGame();
    void initIdEffect();
    void loadEmiData(u32 fileNo);
    void allLoadEmiData();
    int getWorkSize();
    void init_room_jump();
    void clear_data();
    void clear_data_id();
    void vram_set(int fileNo, u8 *file, u32 flag);
    void anm_set(u8 *file, u32);
    void emitter_set(u8 *file, u32);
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
    cEFF_ESP *esp_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void line_move();
    cEFF_LINE *line_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void emi_move();
    cEFF_EMI *emi_set(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group);
    cEFF_EMI *emi_set_tnd(u32 no, f32 *pos, f32 *ang, MTX *mat, f32 *farPos, MTX *farMat, cObj *obj, u16 coreFlg, EFF_KIND kind, u16 flag,
                          u8 group);
    /* The same for an effect of the menus and displays; pos is in screen coordinates. */
    cEFF_EMI *emi_set_cockpit(u32 no, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u32 priority, u16 coreFlg, EFF_KIND kind, u16 flag, u8 group);
    void srp_move();
    cEFF_SRP *srp_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u16 group, f32 *farPos, MTX *farMat);
    cEFF_PAR *par_set(u32 no, u16 coreFlg, u16 flag);
    void par_move();
    void initEspList();
    void initParList();
    void initLineList();
    void initSrpList();
    void initEmiList();
    void initLightList();
    void initBlurList();
    void addEspWorkSub(cEFF_ESP *p, u32 group);
    void addLightWorkSub(cEFF_LIGHT *p, u32 group);
    void addBlurWorkSub(cEFF_BLUR *p, u32 group);
    void addParWorkSub(cEFF_PAR *p, u32 group);
    void addLineWorkSub(cEFF_LINE *p, u32 group);
    void addSrpWorkSub(cEFF_SRP *p, u32 group);
    void addEmiDatWorkSub(cEFF_EMI *p, u32 group);
    void addEmiCtrlWorkSub(cEFF_EMI *p, u32 group);
    cEFF_ESP *delEspWorkSub(cEFF_ESP *p, u32 group);
    cEFF_LIGHT *delLightWorkSub(cEFF_LIGHT *p, u32 group);
    cEFF_BLUR *delBlurWorkSub(cEFF_BLUR *p, u32 group);
    cEFF_PAR *delParWorkSub(cEFF_PAR *p, u32 group);
    cEFF_LINE *delLineWorkSub(cEFF_LINE *p, u32 group);
    cEFF_SRP *delSrpWorkSub(cEFF_SRP *p, u32 group);
    cEFF_EMI *delEmiDatWorkSub(cEFF_EMI *p, u32 group);
    cEFF_EMI *delEmiCtrlWorkSub(cEFF_EMI *p, u32 group);
    void esp_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void line_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void srp_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void par_del(u32 no, u32 kind, cObj *obj, s8 time);
    void emi_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    /* time: frames until they end. */
    void eff_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void eff_del_fire(u32 no, u32 kind, MTX *mat, cObj *obj);
    void eff_all_del();
    void esp_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void line_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void par_disp(u8 on, u32 no, u32 kind);
    void srp_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void emi_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void eff_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void eff_event_disp(u8 on);
    void pl_kage_disp(u8 on);
    void kiseki_move();
    cEFF_EFM *getEfmWork();
    void efm_move();
    cEFF_EFM *efm_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void initEfmList();
    void addEfmWorkSub(cEFF_EFM *p, u32 group);
    cEFF_EFM *delEfmWorkSub(cEFF_EFM *p, u32 group);
    void efm_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void efm_disp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
    void light_move();
    cEFF_LIGHT *light_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void light_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void light_disp(u8, u32, u32, MTX *, cObj *);
    void blur_move();
    cEFF_BLUR *blur_set(EMI_DATA *data, f32 *pos, f32 *ang, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u8 group);
    void blur_del(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void blur_disp(u8, u32, u32, MTX *, cObj *);
    void emi_pri_kill();
    void esp_pri_kill();
    void line_pri_kill();
    void srp_pri_kill();
    cEFF_SYSTEM() {}
    virtual ~cEFF_SYSTEM() {}

    EFF_KEEP keep[KEEP_MAX];           /* 0x000 */
    f32 farClip;                       /* 0x190: effects farther away are not drawn */
    int espNum;                        /* 0x194: counted by esp_move() */
    cEfm *efmMdl[EFM_MDL_MAX];         /* 0x198: one object for each model of efm_mdl_tbl */
    cListCtrl<cEfm> efmObjFree;        /* 0x1FC */
    ANM_TBL *anmTbl;                   /* 0x20C */
    EMI_TBL *emiTbl;                   /* 0x210 */
    EFF_ESP_3D_TAG espTag[ESP_MAX] __attribute__((aligned(128))); /* 0x280 */
    cListCtrl<EFF_ESP_3D_TAG> espTagFree; /* 0x4CB80 */
    EFF_LINE_TAG lineTag[LINE_MAX] __attribute__((aligned(128))); /* 0x4CC00 */
    cListCtrl<EFF_LINE_TAG> lineTagFree; /* 0x73440 */
    EFF_SRP_TAG srpTag[SRP_TAG_MAX] __attribute__((aligned(128))); /* 0x73480 */
    cListCtrl<EFF_SRP_TAG> srpTagFree; /* 0x79720 */
    EFF_TND_TAG tndTag[TND_TAG_MAX] __attribute__((aligned(128))); /* 0x79780 */
    cListCtrl<EFF_TND_TAG> tndTagFree; /* 0xB0D70 */
    cListCtrl<cEFF_ESP> espList[GROUP_MAX]; /* 0xB0D80 */
    cListCtrl<cEFF_ESP> espFree; /* 0xB0DB0 */
    cListCtrl<cEFF_LINE> lineList[GROUP_MAX]; /* 0xB0DC0 */
    cListCtrl<cEFF_LINE> lineFree; /* 0xB0DF0 */
    cListCtrl<cEFF_PAR> parList[GROUP_MAX]; /* 0xB0E00 */
    cListCtrl<cEFF_PAR> parFree; /* 0xB0E30 */
    cListCtrl<cEFF_SRP> srpList[GROUP_MAX]; /* 0xB0E40 */
    cListCtrl<cEFF_SRP> srpFree; /* 0xB0E70 */
    cListCtrl<cEFF_EFM> efmList[GROUP_MAX]; /* 0xB0E80 */
    cListCtrl<cEFF_EFM> efmFree; /* 0xB0EB0 */
    cListCtrl<cEFF_LIGHT> lightList[GROUP_MAX]; /* 0xB0EC0 */
    cListCtrl<cEFF_LIGHT> lightFree; /* 0xB0EF0 */
    cListCtrl<cEFF_BLUR> blurList[GROUP_MAX]; /* 0xB0F00 */
    cListCtrl<cEFF_BLUR> blurFree; /* 0xB0F30 */
    cListCtrl<cEFF_EMI> emiDatList[GROUP_MAX]; /* 0xB0F40 */
    cListCtrl<cEFF_EMI> emiCtrlList[GROUP_MAX]; /* 0xB0F70 */
    cListCtrl<cEFF_EMI> emiFree;       /* 0xB0FA0 */
    cEFF_ESP *esp;                     /* 0xB0FB0: the free and used effects: ESP_MAX of this class */
    cEFF_LINE *line;                   /* 0xB0FB4 */
    cEFF_SRP *srp;                     /* 0xB0FB8 */
    cEFF_EMI *emi;                     /* 0xB0FBC */
    cEFF_PAR *par;                     /* 0xB0FC0 */
    cEFF_EFM *efm;                     /* 0xB0FC4 */
    cEFF_LIGHT *light;                 /* 0xB0FC8 */
    cEFF_BLUR *blur;                   /* 0xB0FCC */
    u8 parPacket[2][PAR_PACKET_SIZE] __attribute__((aligned(128))); /* 0xB1000: one for each frame buffer */
    u32 texAddr;                       /* 0xC1000: address of the next texture in GS memory */
    u8 *texFile;                       /* 0xC1004 */
    u8 *anmFile;                       /* 0xC1008 */
    struct
    {
        u8 *data;
        u32 fileNo;                    /* EMI_FILE_NONE */
    } emiFile[EMI_FILE_MAX];           /* 0xC100C */
    u32 emiFileNum;                    /* 0xC10AC */
    u8 texNo;                          /* 0xC10B0: index in Vinfo */
    u8 clutNo;                         /* 0xC10B1 */
    u16 efmMdlNum;                     /* 0xC10B2 */
    EFM_MDL_TBL *efmMdlTbl;            /* 0xC10B4 */
    /* 0xC10B8: virtual table */
};

extern cEFF_SYSTEM effect_sys;

extern LEG_EFF_TBL PlLegEffTbl[LEG_EFF_MAX];
extern LEG_EFF_TBL EmLegEffTbl[LEG_EFF_MAX];
extern NUKARUMI_TBL nukarumi_tbl[18];
extern f32 far_clip_tbl[];
extern EFM_MDL_TBL efm_mdl_tbl[22];

#endif
