#ifndef CSEDMC_H
#define CSEDMC_H

#include "Cse.h"
#include "types.h"
#include "vec.h"

/* The effect (reverb) of one of the two cores of the sound chip (SPU2) */
struct SndEffectAttr
{
    u8 core;   /* 0x0 */
    u8 mode;   /* 0x1 */
    s16 depth; /* 0x2 */
};

/* A sound that is to be repeated; nothing requests one or calls SeLoopReqServer() */
struct SELOOPREQ
{
    enum KIND
    {
        KIND_3D,
        KIND_2D
    };

    s8 kind;      /* 0x00 */
    s16 interval; /* 0x02: frames between two repetitions */
    s16 count;    /* 0x04: remaining repetitions; 0 = free slot, negative = endless */
    f32 timer;    /* 0x08 */
    u32 bank;     /* 0x0C */
    u32 no;       /* 0x10 */
    u32 prog;     /* 0x14 */
    u32 id1;      /* 0x18 */
    u32 id2;      /* 0x1C */
    union
    {
        f32 pos[4] __attribute__((aligned(16))); /* 0x20: of a 3D sound */
        f32 pan;                                 /* 0x20: of a 2D sound */
    };
};

/* Where the sounds are heard: position and directions */
struct LISTENER
{
    VEC pos;      /* 0x00 */
    VEC front;    /* 0x10 */
    VEC velocity; /* 0x20: always 0 (GUESS: the name) */
    VEC up;       /* 0x30 */

    void clear(const VEC &zero)
    {
        copyVec(pos, zero);
        copyVec(front, zero);
        copyVec(velocity, zero);
    }
    void set(const VEC &p, const VEC &f, const VEC &u, const VEC &v)
    {
        copyVec(pos, p);
        copyVec(front, f);
        copyVec(up, u);
        copyVec(velocity, v);
    }
};

/* The sounds of the game: 3D position, volume and repeated sounds. */
class CCseDmc : public CCse
{
public:
    enum
    {
        SELOOPREQ_MAX = 8,
        BANK_NUM = 16,
        VOLUME_MAX = 0x7F,
        PAN_MAX = 256
    };

    CCseDmc();
    ~CCseDmc();

    void Init();
    void Server();

    const void *GetSpuMapDataAddr();
    const void *GetTsbDataAddr(u32 bank);
    const void *GetPhdDataAddr(u32 bank);
    u32 GetSpuMapDataSize();
    u32 GetTsbDataSize(u32 bank);
    u32 GetPhdDataSize(u32 bank);
    int GetBdDataSize(void *phd);
    int PhdMerge(void *out, void **phd, u32 num);

    void SetListener(f32 *pos, f32 *front, f32 *up);
    void SetListener(f32 (*matrix)[4]);
    void SeReq2D(u32 bank, u32 no, int pan);
    void SeReq3D(u32 bank, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2, bool low);

    void SetReverb(SndEffectAttr *attr);
    void ResetReverb();
    void MenuFadeOut();
    void MenuFadeIn();
    void MenuFadeReset();

    int SeLoopReq2D(s16 interval, s16 count, u32 bank, u32 no, int pan);
    int SeLoopReq3D(s16 interval, s16 count, u32 bank, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2);
    void SeLoopReqServer();
    void SeLoopReqStop(s8 id);
    void SeLoopReqStopAll();

    SndEffectAttr getStageFxTbl(u16 no);

private:
    SELOOPREQ loop_req[SELOOPREQ_MAX]; /* 0x010 */
    LISTENER listener;                 /* 0x190: only written, SeReq3D() uses the matrix */
    MTX listener_matrix;               /* 0x1D0: from the world to the listener */
    const void *spu_map;               /* 0x210 */
    const void *tsb[BANK_NUM];         /* 0x214 */
    const void *phd[BANK_NUM];         /* 0x254 */
};

extern CCseDmc CseDmc;

f32 CalcAtt(f32 distance, u32 no);

#endif
