#ifndef EMLSE_H
#define EMLSE_H

#include "types.h"

/* A sound: what to play, or which ones are meant and what to change. `flag` says what is given;
   the functions mlAdd...Req() set a value together with its flag. */
enum
{
    SE_FLAG_PRIORITY = 0x1,
    SE_FLAG_GLOBAL = 0x2,   /* one of: all banks, */
    SE_FLAG_PHYSICAL = 0x4, /* the bank with this number in the memory map, */
    SE_FLAG_BANK = 0x8,     /* or the bank */
    SE_FLAG_NOTE = 0x10,
    SE_FLAG_ID1 = 0x20,
    SE_FLAG_ID2 = 0x40,
    SE_FLAG_GUID = 0x80,
    SE_FLAG_VOL_ABS = 0x100, /* one of: the volume itself, */
    SE_FLAG_VOL_REL = 0x200, /* a difference, */
    SE_FLAG_VOL_PEC = 0x400, /* or percent */
    SE_FLAG_PAN_ABS = 0x800,
    SE_FLAG_PAN_REL = 0x1000,
    SE_FLAG_PITCH_ABS = 0x2000,
    SE_FLAG_PITCH_REL = 0x4000,
    SE_FLAG_PITCHBEND = 0x8000
};

/* `attr` of a sound. GUESS: a sound on the left has SE_ATTR_FRONT alone, one behind the listener lacks it. */
enum
{
    SE_ATTR_FRONT = 0x1,
    SE_ATTR_RIGHT = 0x40,
    SE_ATTR_REAR = 0x80
};

/* mlSeSetMMIX(): what one half of the sound chip lets through to its output, for the left and the right side.
   IN is what comes in from outside; for the second half that is the first one. */
enum
{
    SD_MMIX_SINER = 0x1, /* the last letters: E = with the effect */
    SD_MMIX_SINEL = 0x2,
    SD_MMIX_SINR = 0x4,
    SD_MMIX_SINL = 0x8,
    SD_MMIX_MINER = 0x10, /* what the I/O processor sends from its memory */
    SD_MMIX_MINEL = 0x20,
    SD_MMIX_MINR = 0x40,
    SD_MMIX_MINL = 0x80,
    SD_MMIX_MSNDER = 0x100, /* the voices */
    SD_MMIX_MSNDEL = 0x200,
    SD_MMIX_MSNDR = 0x400,
    SD_MMIX_MSNDL = 0x800
};

typedef struct SE_PARAM
{
    u16 flag;       /* 0x00 */
    u8 attr;        /* 0x02 */
    u8 priority;    /* 0x03 */
    u8 bank;        /* 0x04 */
    u8 note;        /* 0x05 */
    u8 id1;         /* 0x06 */
    u8 id2;         /* 0x07 */
    s16 vol;        /* 0x08 */
    s16 pan;        /* 0x0A */
    s16 pitch;      /* 0x0C */
    s16 pitchbend;  /* 0x0E */
    u8 voice_max;   /* 0x10: so many sounds that `flag` counts as alike may be heard at once: a new one ends the least important
                       of them; 0 = any number */
    u32 play_time;  /* 0x14: after so many steps of the sound driver it gets a key off; 0 = never */
    u32 guid;       /* 0x18 */
} SE_PARAM;

/* What belongs to a request of mlSeSetCondition(); nobody calls it. */
typedef struct SE_CONDITION
{
    s16 field_0x0[3]; /* 0x0: not used */
} SE_CONDITION;

#ifdef __cplusplus
extern "C" {
#endif
int mlSeSetLfo(SE_PARAM *se, u16 a, u16 b, u16 c, u16 d);
int mlSeStop(SE_PARAM *se);
int mlSeKeyoff(SE_PARAM *se);
int mlSeStopAll();
int mlSeKeyoffAll();
int mlSeStopBankAll(int bank);
int mlSeKeyoffBankAll(int bank);
int mlSeStopGlobalAll();
int mlSeKeyoffGlobalAll();
int mlSeSetRealTimeParam(SE_PARAM *se);
int mlSeSetCondition(SE_PARAM *se, SE_CONDITION *condition);
int mlSeSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback);
int mlSeSendBd2Spu(const void *bd, u32 addr, u32 size);
int mlSeGetUsedVoiceNumOnReq(SE_PARAM *se);
int PlaySe(SE_PARAM *se, u16 bank, u16 prog);

int mlAddPrioReq(SE_PARAM *se, u32 priority);
int mlAddGlobalBankReq(SE_PARAM *se);
int mlAddPhysBankReq(SE_PARAM *se, int bank);
int mlAddBankReq(SE_PARAM *se, int bank);
int mlAddId1Req(SE_PARAM *se, int id1);
int mlAddId2Req(SE_PARAM *se, int id2);
int mlAddNoteReq(SE_PARAM *se, int note);
int mlAddGuidReq(SE_PARAM *se, u32 guid);
int mlAddVolAbsReq(SE_PARAM *se, int vol);
int mlAddVolRelReq(SE_PARAM *se, int vol);
int mlAddVolPecReq(SE_PARAM *se, int percent);
int mlAddPanAbsReq(SE_PARAM *se, int pan);
int mlAddPanRelReq(SE_PARAM *se, int pan);
int mlAddPitchAbsReq(SE_PARAM *se, int pitch);
int mlAddPitchRelReq(SE_PARAM *se, int pitch);
int mlAddPitchbendReq(SE_PARAM *se, int pitchbend);

int mlSeSetMMIX(int core, u16 mix);
#ifdef __cplusplus
}
#endif

#endif
