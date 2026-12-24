#ifndef CEVENT_H
#define CEVENT_H

#include "types.h"
#include "vec.h"

struct EVENT_COMMAND_LIST;
struct EVT_WORK;
struct _PLAYER_PARAM;
class cEm35;
class cObj;
class cParts;
class cPl;

struct EVENT_COMMAND_LIST
{
    u8 field_0x00[0x4]; /* 0x000 */
    int field_0x04; /* 0x004 ? */
    int field_0x08; /* 0x008 */
    /* size 0xC or more */
};

struct EVT_WORK
{
    int field_0x00; /* 0x000 ? */
    u16 field_0x04;      /* 0x004 */
    u16 field_0x06;      /* 0x006 */
    f32 field_0x08;      /* 0x008 */
    u8 field_0x0c[0x4];  /* 0x00C */
    VEC field_0x10;      /* 0x010 ? */
    u8 field_0x20[0x10]; /* 0x020 */
    int field_0x30;      /* 0x030 */
    u8 field_0x34[0x4];  /* 0x034 */
    u8 field_0x38;       /* 0x038 */
    u8 field_0x39[0x7];  /* 0x039 */
    u8 field_0x40;       /* 0x040 */
    u8 field_0x41[0xF];  /* 0x041 */
    s8 field_0x50;       /* 0x050 */
    u8 field_0x51[0x1];  /* 0x051 */
    u8 field_0x52;       /* 0x052 */
    u8 field_0x53[0x1];  /* 0x053 */
    u8 field_0x54;       /* 0x054 */
    u8 field_0x55;       /* 0x055 */
    u8 field_0x56[0x2];  /* 0x056 */
    int field_0x58;      /* 0x058 */
    int field_0x5c;      /* 0x05C ? */
    /* size 0x60 or more */
};

/* The player of scenes: models, their motions and the camera. */
class cEvent
{
public:
    cEvent();
    ~cEvent();
    void evtDataLoadInit();
    int evtDataLoad(u32 no);
    int evtDataLoadSub(EVENT_COMMAND_LIST *);
    void evtCall(u32);
    void evtCallAtPos(u32 no, u32 cameraNo, f32 *pos);
    int evtCamDataLoad(u32 no);
    void evtCamDataLoadBlock(u32 no);
    void evtCamFree();
    void evtCamCallAtPos(u32 no, f32 *pos);
    void evtSet(EVENT_COMMAND_LIST *);
    int getPkmPtr(u32);
    int getPksPtr(u32);
    void loadPkmSet(EVT_WORK *);
    void evtObjMdlInit(EVT_WORK *);
    void evtObjMdlInitDebug(EVT_WORK *);
    void evtScrMdlInit(EVT_WORK *);
    int evtMove(u32);
    int evtMdlMove(EVT_WORK *, u32, u32);
    int evtScrMdlMove(EVT_WORK *, u32, u32);
    void evtExit();
    cObj *getEvtMdlPtrEff(u32, u32);
    cParts *getEvtScrMdlPtrEff(u32);
    int Initialize();
    void Release();
    void pkmFree();
    int plEventCk();
    void evtEndLight(int);
    void evtStartLight(int);
    void setEvtMot();
    void setEvtMotDebug();

    VEC field_0x00;                  /* 0x000 ? */
    VEC field_0x10;                  /* 0x010 ? */
    VEC field_0x20;                  /* 0x020 ? */
    VEC field_0x30;                  /* 0x030 ? */
    cEm35 *field_0x40;               /* 0x040 */
    u16 field_0x44;                  /* 0x044 */
    u8 field_0x46[0x2];              /* 0x046 */
    cPl *field_0x48;                 /* 0x048 */
    cObj *field_0x4c;                /* 0x04C */
    cParts *field_0x50;              /* 0x050 ? */
    _PLAYER_PARAM *field_0x54;       /* 0x054 */
    _PLAYER_PARAM *field_0x58;       /* 0x058 */
    int field_0x5c;                  /* 0x05C */
    u16 field_0x60;                  /* 0x060 */
    u16 field_0x62;                  /* 0x062 */
    u8 field_0x64;                   /* 0x064 */
    u8 field_0x65;                   /* 0x065 */
    u8 field_0x66[0x2];              /* 0x066 */
    int field_0x68;                  /* 0x068 */
    int field_0x6c;                  /* 0x06C */
    u8 field_0x70[0x48];             /* 0x070 */
    int field_0xb8;                  /* 0x0B8 ? */
    int field_0xbc;                  /* 0x0BC ? */
    int field_0xc0;                  /* 0x0C0 ? */
    int field_0xc4;                  /* 0x0C4 ? */
    int field_0xc8;                  /* 0x0C8 ? */
    int field_0xcc;                  /* 0x0CC ? */
    u8 field_0xd0[0x4];              /* 0x0D0 */
    u8 field_0xd4;                   /* 0x0D4 ? */
    u8 field_0xd5[0x3];              /* 0x0D5 */
    int field_0xd8;                  /* 0x0D8 */
    u8 field_0xdc[2016];             /* 0x0DC ?: 18 of 0x70 bytes, int first in each */
    u8 field_0x8bc[0x4];             /* 0x8BC */
    int field_0x8c0;                 /* 0x8C0 ? */
    EVENT_COMMAND_LIST *field_0x8c4; /* 0x8C4 */
    void *field_0x8c8;               /* 0x8C8 */
    void *field_0x8cc;               /* 0x8CC */
    int field_0x8d0;                 /* 0x8D0 ? */
    int field_0x8d4;                 /* 0x8D4 ? */
    int field_0x8d8;                 /* 0x8D8 ? */
    _PLAYER_PARAM *field_0x8dc;      /* 0x8DC ? */
    int field_0x8e0;                 /* 0x8E0 ? */
    int field_0x8e4;                 /* 0x8E4 ? */
    int playing;                     /* 0x8E8 */
    void *field_0x8ec;               /* 0x8EC */
    int field_0x8f0;                 /* 0x8F0 */
    int field_0x8f4;                 /* 0x8F4 */
    int field_0x8f8;                 /* 0x8F8 */
    u8 field_0x8fc[0x4];             /* 0x8FC */
    f32 field_0x900;                 /* 0x900 */
    u8 field_0x904[0xC];             /* 0x904 */
    int field_0x910;                 /* 0x910 */
    int field_0x914;                 /* 0x914 */
    int field_0x918;                 /* 0x918 */
    int field_0x91c;                 /* 0x91C */
    int field_0x920;                 /* 0x920 */
    int field_0x924;                 /* 0x924 */
    int field_0x928;                 /* 0x928 */
    int field_0x92c;                 /* 0x92C ? */
    int field_0x930;                 /* 0x930 */
    int field_0x934;                 /* 0x934 */
    int field_0x938;                 /* 0x938 ? */
    u8 field_0x93c[0x4];             /* 0x93C */
    int field_0x940;                 /* 0x940 */
    int field_0x944;                 /* 0x944 */
    u16 field_0x948;                 /* 0x948 */
    u16 field_0x94a;                 /* 0x94A */
    int field_0x94c;                 /* 0x94C ? */
    int field_0x950;                 /* 0x950 ? */
    int field_0x954;                 /* 0x954 ? */
    int field_0x958;                 /* 0x958 */
    int field_0x95c;                 /* 0x95C */
    void *field_0x960;               /* 0x960 */
    int field_0x964;                 /* 0x964 */
    int field_0x968;                 /* 0x968 */
    int field_0x96c;                 /* 0x96C ? */
    int field_0x970;                 /* 0x970 ? */
    void *field_0x974;               /* 0x974 */
    void *field_0x978;               /* 0x978 */
    int field_0x97c;                 /* 0x97C */
    u8 field_0x980[432];             /* 0x980 ?: 18 of 0x18 bytes, int first in each */
    u8 field_0xb30[0x14];            /* 0xB30 */
    int field_0xb44;                 /* 0xB44 */
    int field_0xb48;                 /* 0xB48 */
    int field_0xb4c;                 /* 0xB4C */
    int field_0xb50;                 /* 0xB50 */
    int field_0xb54;                 /* 0xB54 */
    int field_0xb58;                 /* 0xB58 */
    int field_0xb5c;                 /* 0xB5C */
    u8 field_0xb60;                  /* 0xB60 */
    u8 field_0xb61;                  /* 0xB61 */
    u8 field_0xb62;                  /* 0xB62 */
    u8 field_0xb63[0xD];             /* 0xB63 */
    f32 field_0xb70;                 /* 0xB70 */
    u8 field_0xb74[0xC];             /* 0xB74 */
    f32 field_0xb80;                 /* 0xB80 */
    /* size 0xB90 or more */
};

extern cEvent Event;

extern u8 door_evt_type[0xB0]; /* 0x2AC9C0 ? */
extern u8 event_mot_index[0x58]; /* 0x2ACA70 ? */

#endif
