#ifndef EMLSE_H
#define EMLSE_H

#include "types.h"

/* A sound request: which sound to play, or which sounds to change and how. `flag` tells which values are given; the
   functions mlAdd...Req() set a value together with its flag. */
enum
{
    SE_FLAG_PRIORITY = 0x1,
    SE_FLAG_GLOBAL = 0x2,   /* one of these three: all banks, */
    SE_FLAG_PHYSICAL = 0x4, /* GUESS: the bank with this number in the memory map, */
    SE_FLAG_BANK = 0x8,     /* or the bank */
    SE_FLAG_NOTE = 0x10,
    SE_FLAG_ID1 = 0x20,
    SE_FLAG_ID2 = 0x40,
    SE_FLAG_GUID = 0x80,
    SE_FLAG_VOL_ABS = 0x100, /* one of these three: an absolute volume, */
    SE_FLAG_VOL_REL = 0x200, /* a difference, */
    SE_FLAG_VOL_PEC = 0x400, /* or a percentage */
    SE_FLAG_PAN_ABS = 0x800,
    SE_FLAG_PAN_REL = 0x1000,
    SE_FLAG_PITCH_ABS = 0x2000,
    SE_FLAG_PITCH_REL = 0x4000,
    SE_FLAG_PITCHBEND = 0x8000
};

/* `attr` of a sound. CCseDmc::SeReq3D() sets SE_ATTR_FRONT on the left and SE_ATTR_RIGHT on the right; in surround also SE_ATTR_FRONT
   in front of the listener and SE_ATTR_REAR behind him, otherwise always SE_ATTR_FRONT. GUESS: the names. */
enum
{
    SE_ATTR_FRONT = 0x1,
    SE_ATTR_RIGHT = 0x40,
    SE_ATTR_REAR = 0x80
};

/* mlSeSetMMIX(): the signals that one core of the sound chip mixes into its output, for the left and the right
   channel. IN is the external input; for the second core that is the output of the first one. */
enum
{
    SD_MMIX_SINER = 0x1, /* suffix: E = with the effect */
    SD_MMIX_SINEL = 0x2,
    SD_MMIX_SINR = 0x4,
    SD_MMIX_SINL = 0x8,
    SD_MMIX_MINER = 0x10, /* sound data sent from the memory of the I/O processor */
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
    u8 voice_max;   /* 0x10: GUESS, only the I/O processor uses it: maximum number of simultaneous sounds of the same
                       group, defined by `flag`: a new one replaces the least important one; 0 = unlimited */
    u32 play_time;  /* 0x14: GUESS, only the I/O processor uses it: number of sound driver steps until the key off; 0 = never */
    u32 guid;       /* 0x18 */
} SE_PARAM;

/* The data of a request by mlSeSetCondition(), which is never called. */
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
