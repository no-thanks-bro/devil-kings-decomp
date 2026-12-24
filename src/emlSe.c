#include "emlSe.h"
#include "cselib.h"
#include "eflSifRpc.h"
#include "emlMemMap.h"
#include "emlPhd.h"
#include "emlRpcQueue.h"
#include "libc.h"

/* What the I/O processor is asked to do */
enum {
    SE_KEY_ON = 0x10000000,
    SE_KEY_OFF = 0x10000001,
    SE_STOP = 0x10000002,
    SE_CHANGE = 0x10000003,
    SE_LFO = 0x10000004,
    SE_SET_CONDITION = 0x10000006,
    SE_EFFECT = 0x10000007,
    SE_MIX = 0x10000008,
    SE_USED_VOICES = 0x20000002,
    SE_TRANSFER = 0x30000000
};

/* The requests */
typedef struct KEY_ON_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;     /* 0x08 */
    PHD_VOICE voice; /* 0x24 */
} KEY_ON_REQUEST;

typedef struct SE_REQUEST {
    RPC_HEAD head;
    SE_PARAM se; /* 0x08 */
} SE_REQUEST;

typedef struct LFO_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;  /* 0x08 */
    u16 value[4]; /* 0x24 */
} LFO_REQUEST;

typedef struct CONDITION_REQUEST {
    RPC_HEAD head;
    SE_PARAM se;            /* 0x08 */
    SE_CONDITION condition; /* 0x24 */
} CONDITION_REQUEST;

typedef struct EFFECT_REQUEST {
    RPC_HEAD head;
    int core;    /* 0x08 */
    int mode;    /* 0x0C */
    s16 depth;   /* 0x10 */
    u8 delay;    /* 0x12 */
    u8 feedback; /* 0x13 */
} EFFECT_REQUEST;

typedef struct TRANSFER_REQUEST {
    RPC_HEAD head;
    const void* data; /* 0x08 */
    u32 addr;         /* 0x0C */
    u32 size;         /* 0x10 */
} TRANSFER_REQUEST;

typedef struct MIX_REQUEST {
    RPC_HEAD head;
    u16 core; /* 0x8 */
    u16 mix;  /* 0xA */
} MIX_REQUEST;

/* The reply to SE_USED_VOICES */
typedef struct VOICES_REPLY {
    u8 field_0x00[0x1C];
    u8 voice_num; /* 0x1C */
} VOICES_REPLY;

static int checkParam(SE_PARAM* se);
static int sendCommand(SE_PARAM* se, int command);

int mlSeSetLfo(SE_PARAM* se, u16 a, u16 b, u16 c, u16 d) {
    LFO_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_LFO;
    request.se = *se;
    request.value[0] = a;
    request.value[1] = b;
    request.value[2] = c;
    request.value[3] = d;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlSeStop(SE_PARAM* se) {
    return sendCommand(se, SE_STOP);
}

int mlSeKeyoff(SE_PARAM* se) {
    return sendCommand(se, SE_KEY_OFF);
}

int mlSeStopAll() {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    return sendCommand(&se, SE_STOP);
}

int mlSeKeyoffAll() {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    return sendCommand(&se, SE_KEY_OFF);
}

int mlSeStopBankAll(int bank) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_BANK;
    se.bank = bank & 0xF;
    return sendCommand(&se, SE_STOP);
}

int mlSeKeyoffBankAll(int bank) {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_BANK;
    se.bank = bank & 0xF;
    return sendCommand(&se, SE_KEY_OFF);
}

int mlSeStopGlobalAll() {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_PRIORITY | SE_FLAG_GLOBAL;
    se.priority = 0x7F;
    return sendCommand(&se, SE_STOP);
}

int mlSeKeyoffGlobalAll() {
    SE_PARAM se;

    memset(&se, 0, sizeof(se));
    se.flag = SE_FLAG_PRIORITY | SE_FLAG_GLOBAL;
    se.priority = 0x7F;
    return sendCommand(&se, SE_KEY_OFF);
}

int mlSeSetRealTimeParam(SE_PARAM* se) {
    return sendCommand(se, SE_CHANGE);
}

int mlSeSetCondition(SE_PARAM* se, SE_CONDITION* condition) {
    CONDITION_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_SET_CONDITION;
    request.se = *se;
    request.condition = *condition;
    if (checkParam(&request.se) == -1) {
        return -1;
    }
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlSeSetEffect(int core, int mode, s16 depth, u8 delay, u8 feedback) {
    EFFECT_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_EFFECT;
    request.core = core;
    request.mode = mode;
    request.depth = depth;
    request.delay = delay;
    request.feedback = feedback;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

/* Copies the sounds of a bank into the memory of the sound chip */
int mlSeSendBd2Spu(const void* bd, u32 addr, u32 size) {
    TRANSFER_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_TRANSFER;
    request.data = bd;
    request.addr = addr;
    request.size = size;
    mlRpcQueueSetData(RPC_TRANSFER, &request, sizeof(request));
    return 0;
}

/* How many voices play the sounds that are meant */
int mlSeGetUsedVoiceNumOnReq(SE_PARAM* se) {
    SE_REQUEST request;
    VOICES_REPLY* reply;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_USED_VOICES;
    request.se = *se;
    if (checkParam(&request.se) == -1) {
        return -1;
    }
    reply = flSifRpcSend(RPC_STATUS, &request, sizeof(request));
    return reply->voice_num;
}

static int sendKeyOn(PHD_VOICE* voice, SE_PARAM* se) {
    KEY_ON_REQUEST request;

    request.head.command = SE_KEY_ON;
    request.voice = *voice;
    request.se = *se;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

static __inline__ void clearPhdParam(PHD_PARAM* param) {
    memset(param, 0, sizeof(*param));
}

/* Starts all splits of a program that contain the note */
int PlaySe(SE_PARAM* se, u16 bank, u16 prog) {
    PHD_PARAM param;
    PHD_VOICE voice;
    const void* phd;
    int num;
    int i;

    clearPhdParam(&param);
    phd = mlMemMapGetPhdAddr(bank);
    num = GetNumSplit(phd, prog);
    for (i = 0; i < num; i++) {
        if (GetPhdParam(&param, phd, prog, se->note, i) >= 0) {
            CalcPhdParam(&voice, &param, se->note, mlMemMapGetBankAddr(bank));
            sendKeyOn(&voice, se);
        }
    }
    return 0;
}

static int checkParam(SE_PARAM* se) {
    if (se->flag & SE_FLAG_PRIORITY) {
        se->priority &= 0x7F;
    } else {
        se->flag |= SE_FLAG_PRIORITY;
        se->priority = 0x7F;
    }
    if (se->flag & SE_FLAG_ID1) {
        if (!(se->flag & (SE_FLAG_GLOBAL | SE_FLAG_PHYSICAL | SE_FLAG_BANK))) {
            return -1;
        }
    } else if (se->flag & SE_FLAG_ID2) {
        return -1;
    }
    if (se->flag & SE_FLAG_NOTE) {
        se->note &= 0x7F;
    }
    return 0;
}

static int sendCommand(SE_PARAM* se, int command) {
    SE_REQUEST request;

    memset(&request, 0, sizeof(request));
    switch (command) {
    case SE_KEY_OFF:
    case SE_STOP:
    case SE_CHANGE:
        break;
    default:
        scePrintf(" : Match UNKNOWN Command!?\n");
        return -1;
    }
    request.head.command = command;
    request.se = *se;
    if (checkParam(&request.se) == -1) {
        return -1;
    }
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}

int mlAddPrioReq(SE_PARAM* se, u32 priority) {
    if (priority >= 0x80) {
        return -1;
    }
    se->priority = priority;
    se->flag |= SE_FLAG_PRIORITY;
    return 0;
}

int mlAddGlobalBankReq(SE_PARAM* se) {
    se->flag &= ~SE_FLAG_BANK;
    se->flag |= SE_FLAG_GLOBAL;
    return 0;
}

int mlAddPhysBankReq(SE_PARAM* se, int bank) {
    se->flag &= ~SE_FLAG_BANK;
    se->flag |= SE_FLAG_PHYSICAL;
    se->bank = bank % BANK_MAX;
    return 0;
}

int mlAddBankReq(SE_PARAM* se, int bank) {
    se->flag &= ~(SE_FLAG_GLOBAL | SE_FLAG_PHYSICAL);
    se->flag |= SE_FLAG_BANK;
    se->bank = bank % BANK_MAX;
    return 0;
}

int mlAddId1Req(SE_PARAM* se, int id1) {
    se->flag |= SE_FLAG_ID1;
    se->id1 = id1;
    return 0;
}

int mlAddId2Req(SE_PARAM* se, int id2) {
    se->flag |= SE_FLAG_ID2;
    se->id2 = id2;
    return 0;
}

int mlAddNoteReq(SE_PARAM* se, int note) {
    se->flag |= SE_FLAG_NOTE;
    se->note = note & 0x7F;
    return 0;
}

int mlAddGuidReq(SE_PARAM* se, u32 guid) {
    se->flag |= SE_FLAG_GUID;
    se->guid = guid;
    return 0;
}

int mlAddVolAbsReq(SE_PARAM* se, int vol) {
    se->flag &= ~(SE_FLAG_VOL_REL | SE_FLAG_VOL_PEC);
    se->flag |= SE_FLAG_VOL_ABS;
    se->vol = vol & 0x7F;
    return 0;
}

int mlAddVolRelReq(SE_PARAM* se, int vol) {
    se->flag &= ~(SE_FLAG_VOL_ABS | SE_FLAG_VOL_PEC);
    se->flag |= SE_FLAG_VOL_REL;
    se->vol = vol & 0xFF;
    return 0;
}

int mlAddVolPecReq(SE_PARAM* se, int percent) {
    se->flag &= ~(SE_FLAG_VOL_ABS | SE_FLAG_VOL_REL);
    se->flag |= SE_FLAG_VOL_PEC;
    se->vol = percent & 0x1FF;
    return 0;
}

int mlAddPanAbsReq(SE_PARAM* se, int pan) {
    se->flag &= ~SE_FLAG_PAN_REL;
    se->flag |= SE_FLAG_PAN_ABS;
    se->pan = pan & 0x7F;
    return 0;
}

int mlAddPanRelReq(SE_PARAM* se, int pan) {
    se->flag &= ~SE_FLAG_PAN_ABS;
    se->flag |= SE_FLAG_PAN_REL;
    se->pan = pan & 0x7F;
    return 0;
}

int mlAddPitchAbsReq(SE_PARAM* se, int pitch) {
    se->flag &= ~SE_FLAG_PITCH_REL;
    se->flag |= SE_FLAG_PITCH_ABS;
    se->pitch = pitch;
    return 0;
}

int mlAddPitchRelReq(SE_PARAM* se, int pitch) {
    se->flag &= ~SE_FLAG_PITCH_ABS;
    se->flag |= SE_FLAG_PITCH_REL;
    se->pitch = pitch;
    return 0;
}

int mlAddPitchbendReq(SE_PARAM* se, int pitchbend) {
    se->flag |= SE_FLAG_PITCHBEND;
    se->pitchbend = pitchbend;
    return 0;
}

int mlSeSetMMIX(int core, u16 mix) {
    MIX_REQUEST request;

    memset(&request, 0, sizeof(request));
    request.head.command = SE_MIX;
    request.core = core;
    request.mix = mix;
    mlRpcQueueSetData(RPC_COMMAND, &request, sizeof(request));
    return 0;
}
