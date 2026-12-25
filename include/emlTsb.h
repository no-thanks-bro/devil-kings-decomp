#ifndef EMLTSB_H
#define EMLTSB_H

#include "emlSe.h"
#include "types.h"

/* A table of sounds (TSB): which program and note, and how. A sound can have a next one. */
enum
{
    TSB_NONE,
    TSB_KEY_ON,
    TSB_KEY_OFF,
    TSB_STOP,
    TSB_LFO = 5,
    TSB_KIND_MAX = 12
};

typedef struct TSB_DATA
{
    u8 kind; /* 0x00 */
    u8 field_0x01[3]; /* 0x01: not used by any function */
    u16 flag;       /* 0x04: SE_FLAG_... */
    u8 prog;        /* 0x06 */
    u8 note;        /* 0x07 */
    u8 attr;        /* 0x08 */
    u8 priority;    /* 0x09 */
    u8 id1;         /* 0x0A */
    u8 id2;         /* 0x0B */
    u8 vol;         /* 0x0C */
    u8 pan;         /* 0x0D */
    u16 pitch;      /* 0x0E */
    u32 field_0x10; /* 0x10: SE_PARAM::field_0x14 */
    u8 field_0x14;  /* 0x14: SE_PARAM::field_0x10 */
    u16 next;       /* 0x16: 0xFFFF = none */
    union
    {
        u16 lfo[4]; /* TSB_LFO */
        struct /* TSB_KEY_ON; mlTsbRequest() does the last one, the function of mlTsbRegistExtraFunc() the others */
        {
            u16 pitch_random; /* 0x18: how much the pitch may differ, */
            u16 vol_random;   /* 0x1A: and the volume */
            u16 att_no;       /* 0x1C: how the volume falls with the distance */
            u16 effect;       /* 0x1E: GUESS: not 0 = with the effect of the room */
        } se;
    } param;
} TSB_DATA;

typedef struct TSB_HEAD
{
    u8 field_0x00[0xC]; /* 0x00: not used by any function */
    u32 num;          /* 0x0C */
    TSB_DATA data[1]; /* 0x10 */
} TSB_HEAD;

/* What the caller adds to the values of the table */
typedef struct TSB_REQUEST
{
    int prog;       /* 0x00 */
    int note;       /* 0x04 */
    int id1;        /* 0x08 */
    int id2;        /* 0x0C */
    int priority;   /* 0x10 */
    int vol;        /* 0x14 */
    int pan;        /* 0x18 */
    int pitch;      /* 0x1C */
    int field_0x20; /* 0x20: added to TSB_DATA::field_0x10 */
    int field_0x24; /* 0x24: added to TSB_DATA::field_0x14 */
    int vol_rate;   /* 0x28: percent */
    int attr;       /* 0x2C */
} TSB_REQUEST;

/* Called before a sound starts; may change it */
typedef void (*TSB_EXTRA_FUNC)(SE_PARAM *se, TSB_DATA *data);

#ifdef __cplusplus
extern "C" {
#endif
int mlTsbInit();
int mlTsbExecServer();
int mlTsbStopAll();
int mlTsbRegistExtraFunc(TSB_EXTRA_FUNC func);
int mlTsbSetBankAddr(int bank, const void *tsb);
const void *mlTsbGetBankAddr(int bank);
TSB_DATA *mlTsbGetDataAddr(u32 bank, u32 no);
int mlTsbGetCommand(u16 bank, u16 no);
int mlTsbRequest(u16 bank, u16 no, TSB_REQUEST *request);
#ifdef __cplusplus
}
#endif

#endif
