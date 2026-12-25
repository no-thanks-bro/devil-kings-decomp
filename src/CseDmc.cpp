/* The sounds of the game on top of the sound library: volume and panning by the position, small random changes, repeated
   sounds. */
#include "CseDmc.h"
#include <new>
#include "cSndSE.h"
#include "cse_.h"
#include "cselib.h"
#include "emlSe.h"
#include "emlTsb.h"
#include "libc.h"
#include "vec.h"
#include "caplib.h"
#include "main.h"

#define SOURCE_FILE "D:/muhon/prog/CSE/CseDmc.cpp"

/* How the volume (in percent) falls with the distance */
struct ATT_POINT
{
    u16 distance;
    u16 vol;
};

enum
{
    ATT_POINT_NUM = 8,
    PITCHBEND_MAX = 0x2000,
    PITCH_OCTAVE = 1200 /* 100 = a semitone */
};

/* The first row does not fade with the distance; the others reach 0 at a distance between 70 and 800. */
static ATT_POINT AttTbl[][ATT_POINT_NUM] = {
    { { 0, 100 }, { 0, 100 }, { 0, 100 }, { 0, 100 }, { 0, 100 }, { 0, 100 }, { 0, 100 }, { 0, 100 } },
    { { 50, 100 }, { 100, 80 }, { 150, 50 }, { 200, 30 }, { 300, 15 }, { 400, 10 }, { 600, 0 }, { 800, 0 } },
    { { 50, 100 }, { 100, 80 }, { 150, 50 }, { 200, 25 }, { 300, 10 }, { 800, 0 }, { 850, 0 }, { 800, 0 } },
    { { 100, 100 }, { 200, 80 }, { 300, 50 }, { 400, 40 }, { 500, 30 }, { 600, 20 }, { 700, 10 }, { 800, 0 } },
    { { 30, 100 }, { 50, 60 }, { 70, 30 }, { 150, 10 }, { 200, 0 }, { 800, 0 }, { 850, 0 }, { 800, 0 } },
    { { 15, 100 }, { 30, 70 }, { 50, 30 }, { 70, 0 }, { 200, 0 }, { 800, 0 }, { 850, 0 }, { 800, 0 } },
};

/* The effect of each stage */
SndEffectAttr StageFxTbl[] = {
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
    { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 }, { 1, cSndSE::SND_TYPE_STUDIO_B, 0x1700 },
};

CCseDmc CseDmc;

/* A distance that is exactly one of the points between the first and the last gives 0: neither interval includes it. */
f32 CalcAtt(f32 distance, u32 no)
{
    ATT_POINT *tbl = AttTbl[no];

    if (distance <= tbl[0].distance)
        return tbl[0].vol;
    if (distance >= tbl[ATT_POINT_NUM - 1].distance)
        return tbl[ATT_POINT_NUM - 1].vol;
    for (u32 i = 0; i < ATT_POINT_NUM - 1; i++) {
        if (tbl[i].distance < distance && distance < tbl[i + 1].distance)
            return tbl[i].vol - (distance - tbl[i].distance) / (tbl[i + 1].distance - tbl[i].distance) * ((f32)tbl[i].vol - tbl[i + 1].vol);
    }
    return 0.0f;
}

/* Called before a sound starts: varies its pitch and volume a little, as its table says */
static void randomize(SE_PARAM *se, TSB_DATA *data)
{
    if (data->param.se.pitch_random != 0) {
        int range = data->param.se.pitch_random;
        se->flag |= SE_FLAG_PITCHBEND;
        if (range < 0)
            range = 0;
        if (range > PITCHBEND_MAX)
            range = PITCHBEND_MAX;
        se->pitchbend += ((int)Rnd() << 5) % (range * 2) - range;
    }
    if (data->param.se.vol_random != 0) {
        int range = data->param.se.vol_random;
        if (range < 0)
            range = 0;
        if (range > CCseDmc::VOLUME_MAX)
            range = CCseDmc::VOLUME_MAX;
        se->vol += (int)Rnd() % (range * 2) - range;
        if (se->vol < 0)
            se->vol = 0;
        if (se->vol > CCseDmc::VOLUME_MAX)
            se->vol = CCseDmc::VOLUME_MAX;
    }
}

CCseDmc::CCseDmc()
{
    spu_map = NULL;
    for (u32 i = 0; i < BANK_NUM; i++) {
        tsb[i] = NULL;
        phd[i] = NULL;
    }
}

CCseDmc::~CCseDmc()
{
}

void CCseDmc::Init()
{
    Cse.Init();
    VEC zero = { 0.0f, 0.0f, 0.0f, 0.0f };
    listener.clear(zero);
    CseDmc.RegistExtraFunc((void *)randomize);
    SetMMIX(0, SD_MMIX_MSNDL | SD_MMIX_MSNDR | SD_MMIX_MSNDEL | SD_MMIX_MSNDER | SD_MMIX_MINL | SD_MMIX_MINR);
    SetMMIX(1, SD_MMIX_MSNDL | SD_MMIX_MSNDR | SD_MMIX_MSNDEL | SD_MMIX_MSNDER | SD_MMIX_MINL | SD_MMIX_MINR
                   | SD_MMIX_SINL | SD_MMIX_SINR);
}

void CCseDmc::Server()
{
    Cse.Server();
}

const void *CCseDmc::GetSpuMapDataAddr()
{
    return spu_map;
}

const void *CCseDmc::GetTsbDataAddr(u32 bank)
{
    if (bank >= BANK_NUM)
        return NULL;
    return tsb[bank];
}

const void *CCseDmc::GetPhdDataAddr(u32 bank)
{
    if (bank >= BANK_NUM)
        return NULL;
    return phd[bank];
}

u32 CCseDmc::GetSpuMapDataSize()
{
    return 0;
}

u32 CCseDmc::GetTsbDataSize(u32)
{
    return 0;
}

u32 CCseDmc::GetPhdDataSize(u32)
{
    return 0;
}

int CCseDmc::GetBdDataSize(void *phd)
{
    return Cse.GetBdSize(phd);
}

int CCseDmc::PhdMerge(void *out, void **phd, u32 num)
{
    return Cse.PhdMerge(out, phd, num);
}

void CCseDmc::SetListener(f32 *pos, f32 *front, f32 *up)
{
    VEC velocity = { 0.0f, 0.0f, 0.0f, 1.0f };

    sceVu0Normalize(front, front);
    sceVu0Normalize(up, up);
    listener.set(*(VEC *)pos, *(VEC *)front, *(VEC *)up, velocity);
}

void CCseDmc::SetListener(f32 (*matrix)[4])
{
    copyVec(listener_matrix[0], *(VEC *)matrix[0]);
    copyVec(listener_matrix[1], *(VEC *)matrix[1]);
    copyVec(listener_matrix[2], *(VEC *)matrix[2]);
    copyVec(listener_matrix[3], *(VEC *)matrix[3]);
}

/* pan: -256 (left) to 256 (right) */
void CCseDmc::SeReq2D(u32 bank, u32 no, int pan)
{
    if (pan < -PAN_MAX)
        pan = -PAN_MAX;
    if (pan > PAN_MAX)
        pan = PAN_MAX;
    cseTsbRequest(bank, no, 1, TSB_ARG_PAN, pan / 16);
}

/* Starts a sound at a position: its volume and panning depend on the listener */
void CCseDmc::SeReq3D(u32 bank, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2, bool low)
{
    TSB_DATA *data = (TSB_DATA *)CCse::GetTsbDataAddr(bank, no);
    if (data == NULL)
        return;

    VEC origin = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC axis;
    VEC rel;
    copyVec(rel, *(VEC *)pos);
    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 1.0f;
    axis[3] = 1.0f;
    rel[3] = 1.0f;
    sceVu0ApplyMatrix(rel, listener_matrix[0], rel);
    f32 vol = CalcAtt(capVu0LengthAB(origin, rel), data->param.se.att_no);
    if (vol < 1.0f)
        return;

    VEC dir;
    VEC cross;
    sceVu0SubVector(dir, rel, origin);
    sceVu0Normalize(dir, dir);
    dir[1] = 0.0f;
    f32 dot = sceVu0InnerProduct(axis, dir);
    sceVu0OuterProduct(cross, axis, dir);
    f32 angle = acosf(dot) * (180.0f / PI);
    f32 side;
    if (angle < 90.0f)
        side = (s16)angle;
    else
        side = 90.0f - (angle - 90.0f);
    s16 pan = (s16)(cross[1] < 0.0f ? -(side / 90.0f * 64.0f) : side / 90.0f * 64.0f);
    u8 attr = 0;
    attr |= cross[1] < 0.0f ? SE_ATTR_FRONT : SE_ATTR_RIGHT;
    switch (sound_mode) {
    case CSE_SD_MONO:
    case CSE_SD_STEREO:
        attr |= SE_ATTR_FRONT;
        break;
    case CSE_SD_SURROUND:
        attr |= dot > 0.0f ? SE_ATTR_FRONT : SE_ATTR_REAR;
        break;
    }
    cseTsbRequest(bank, no, 7, TSB_ARG_PAN, pan, TSB_ARG_PROG, prog, TSB_ARG_ID1, id1, TSB_ARG_ID2, id2, TSB_ARG_VOL_RATE, (int)vol,
                  TSB_ARG_ATTR, attr, TSB_ARG_PITCH, low ? -PITCH_OCTAVE : 0);
}

void CCseDmc::SetReverb(SndEffectAttr *attr)
{
    SetEffect(attr->core, attr->mode, attr->depth, 0, 0);
}

void CCseDmc::ResetReverb()
{
    ResetEffect(0);
    ResetEffect(1);
}

/* The sound banks of the battle are silent while a menu is open */
enum
{
    MENU_FADE_TIME = (CCseDmc::VOLUME_MAX << 24) / 250 /* GUESS: a step of the volume, with 24 bits behind the point */
};

void CCseDmc::MenuFadeOut()
{
    SetBankFade(1, 0, MENU_FADE_TIME);
    SetBankFade(2, 0, MENU_FADE_TIME);
    SetBankFade(7, 0, MENU_FADE_TIME);
    SetBankFade(8, 0, MENU_FADE_TIME);
}

void CCseDmc::MenuFadeIn()
{
    SetBankFade(1, VOLUME_MAX, MENU_FADE_TIME);
    SetBankFade(2, VOLUME_MAX, MENU_FADE_TIME);
    SetBankFade(7, VOLUME_MAX, MENU_FADE_TIME);
    SetBankFade(8, VOLUME_MAX, MENU_FADE_TIME);
}

void CCseDmc::MenuFadeReset()
{
    ResetBankFade(1);
    ResetBankFade(2);
    ResetBankFade(7);
    ResetBankFade(8);
}

/* Starts a sound and plays it `count` times in total, every `interval` frames; returns the number for SeLoopReqStop(), -1 = no free slot */
int CCseDmc::SeLoopReq2D(s16 interval, s16 count, u32 bank, u32 no, int pan)
{
    SELOOPREQ *req = NULL;
    int id;

    for (id = 0; id < SELOOPREQ_MAX; id++) {
        if (loop_req[id].count == 0) {
            req = &loop_req[id];
            break;
        }
    }
    if (req == NULL)
        return -1;
    req->kind = SELOOPREQ::KIND_2D;
    req->interval = interval;
    req->count = count - 1;
    req->timer = interval;
    req->bank = bank;
    req->no = no;
    req->pan = pan;
    SeReq2D(bank, no, pan);
    return (s8)id;
}

int CCseDmc::SeLoopReq3D(s16 interval, s16 count, u32 bank, u32 no, f32 *pos, u32 prog, u32 id1, u32 id2)
{
    SELOOPREQ *req = NULL;
    int id;

    for (id = 0; id < SELOOPREQ_MAX; id++) {
        if (loop_req[id].count == 0) {
            req = &loop_req[id];
            break;
        }
    }
    if (req == NULL)
        return -1;
    req->kind = SELOOPREQ::KIND_3D;
    req->interval = interval;
    req->count = count - 1;
    req->timer = interval;
    req->bank = bank;
    req->no = no;
    req->prog = prog;
    req->id1 = id1;
    req->id2 = id2;
    copyVec(*(VEC *)req->pos, *(VEC *)pos);
    SeReq3D(bank, no, pos, prog, id1, id2, false);
    return (s8)id;
}

void CCseDmc::SeLoopReqServer()
{
    for (int i = 0; i < SELOOPREQ_MAX; i++) {
        SELOOPREQ *req = &loop_req[i];
        if (req->count == 0)
            continue;
        req->timer -= 1.0f;
        if (req->timer <= 0.0f) {
            switch (req->kind) {
            case SELOOPREQ::KIND_3D:
                SeReq3D(req->bank, req->no, req->pos, req->prog, req->id1, req->id2, false);
                break;
            case SELOOPREQ::KIND_2D:
                SeReq2D(req->bank, req->no, (int)req->pan);
                break;
            }
            if (req->count > 0)
                req->count--;
            req->timer = req->interval;
        }
    }
}

void CCseDmc::SeLoopReqStop(s8 id)
{
    CSE_ASSERT(0 <= id && id < SELOOPREQ_MAX, 0x682);
    loop_req[id].count = 0;
}

void CCseDmc::SeLoopReqStopAll()
{
    for (int i = 0; i < SELOOPREQ_MAX; i++)
        SeLoopReqStop(i);
}

SndEffectAttr CCseDmc::getStageFxTbl(u16 no)
{
    return StageFxTbl[no];
}
