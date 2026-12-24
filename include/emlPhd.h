#ifndef EMLPHD_H
#define EMLPHD_H

#include "types.h"

/* The header of a sound bank (PHD): programs -> splits (ranges of notes) -> samples -> sound data.
   The sound data (BD) itself is a file of its own. */
enum
{
    PHD_ID_HEAD = 0x64616548, /* "Head" */
    PHD_ID_PROG = 0x676F7250, /* "Prog" */
    PHD_ID_SMPL = 0x6C706D53, /* "Smpl" */
    PHD_ID_VAGI = 0x69676156  /* "Vagi" */
};

typedef struct PHD_HEAD
{
    u32 id;          /* PHD_ID_HEAD */
    u32 size;        /* 0x04: of this chunk */
    u32 version;     /* 0x08 */
    u32 file_size;   /* 0x0C */
    u32 bd_size;     /* 0x10 */
    u32 prog_offset; /* 0x14 */
    u32 smpl_offset; /* 0x18 */
    u32 vagi_offset; /* 0x1C */
} PHD_HEAD;

typedef struct PHD_SPLIT
{
    u8 field_0x0; /* not used by any function */
    u8 field_0x1; /* not used by any function */
    u8 note_low;  /* 0x2 */
    u8 note_high; /* 0x3 */
    u16 adsr1;    /* 0x4 */
    u16 adsr2;    /* 0x6 */
    s8 vol;       /* 0x8 */
    s8 pan;       /* 0x9 */
    s8 semitone;  /* 0xA */
    s8 cent;      /* 0xB */
    u16 smpl;     /* 0xC */
} PHD_SPLIT;

typedef struct PHD_PROG
{
    u8 split_num; /* 0x0 */
    u8 field_0x1; /* not used by any function */
    u8 vol;      /* 0x2 */
    s8 pan;      /* 0x3 */
    s8 semitone; /* 0x4 */
    s8 cent;     /* 0x5 */
    u8 field_0x6[2];    /* not used by any function */
    PHD_SPLIT split[0]; /* 0x8 */
} PHD_PROG;

/* In the following chunks `max` is the number of the last entry. */
typedef struct PHD_PROG_CHUNK
{
    u32 id;         /* PHD_ID_PROG */
    u32 size;       /* 0x04 */
    u32 max;        /* 0x08 */
    u32 field_0x0c; /* always 0xFFFFFFFF */
    u32 offset[0];  /* 0x10: 0xFFFFFFFF = none */
} PHD_PROG_CHUNK;

typedef struct PHD_SMPL
{
    u16 adsr1; /* 0x0 */
    u16 adsr2; /* 0x2 */
    u8 field_0x4; /* not used by any function */
    u8 note;     /* 0x5: the note it was recorded with */
    s8 vol;      /* 0x6 */
    s8 pan;      /* 0x7 */
    s8 semitone; /* 0x8 */
    s8 cent;     /* 0x9 */
    u16 vagi;    /* 0xA */
} PHD_SMPL;

typedef struct PHD_SMPL_CHUNK
{
    u32 id;         /* PHD_ID_SMPL */
    u32 size;       /* 0x04 */
    u32 max;        /* 0x08 */
    u32 field_0x0c;   /* always 0xFFFFFFFF */
    PHD_SMPL smpl[0]; /* 0x10 */
} PHD_SMPL_CHUNK;

typedef struct PHD_VAGI
{
    u32 offset; /* 0x0 */
    u8 field_0x4[8]; /* not used by any function */
    u32 rate; /* 0xC */
} PHD_VAGI;

typedef struct PHD_VAGI_CHUNK
{
    u32 id;         /* PHD_ID_VAGI */
    u32 size;       /* 0x04 */
    u32 max;        /* 0x08 */
    u32 field_0x0c;   /* always 0xFFFFFFFF */
    PHD_VAGI vagi[0]; /* 0x10 */
} PHD_VAGI_CHUNK;

/* What belongs to one split */
typedef struct PHD_PARAM
{
    PHD_PROG *prog;
    PHD_SPLIT *split;
    PHD_SMPL *smpl;
    PHD_VAGI *vagi;
} PHD_PARAM;

/* What the I/O processor needs of it to start a voice */
typedef struct PHD_VOICE
{
    u8 vol;      /* 0x00 */
    u8 pan;      /* 0x01 */
    s16 pitch;   /* 0x02: 100 = a semitone */
    u16 adsr[4]; /* 0x04 */
    u32 rate;    /* 0x0C */
    u32 addr;    /* 0x10 */
} PHD_VOICE;

/* What the functions return */
enum
{
    PHD_ERR_NOTE = -1, /* the note does not belong to the split */
    PHD_ERR_HEAD = -1, /* chunks */
    PHD_ERR_PROG = -2,
    PHD_ERR_SMPL = -3,
    PHD_ERR_VAGI = -4,
    PHD_ERR_NO_PROG = -11 /* no such program */
};

#ifdef __cplusplus
extern "C" {
#endif
int IsSafeHeadChunk(const void *chunk);
int IsSafeProgChunk(const void *chunk);
int IsSafeSmplChunk(const void *chunk);
int IsSafeVagiChunk(const void *chunk);
int GetNumSplit(const void *phd, u8 prog);
int GetPhdParam(PHD_PARAM *param, const void *phd, u8 prog, u8 note, u8 split);
int CalcPhdParam(PHD_VOICE *voice, PHD_PARAM *param, u8 note, u32 addr);
int GetBdSize(const void *phd);
#ifdef __cplusplus
}
#endif

#endif
