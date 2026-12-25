/* The voices of the characters. Other streams are quieter while one plays. */
#include "cVoice.h"
#include "cADX.h"

cVoice Voice;

/* The first file of each speaker. */
u32 VoiceCategoryFilecodeTopTbl[cVoice::CATEGORY_MAX] = {
    184,  304,  417,  557,  692,  820,  957,  1081, 1212, 1322, 1450, 1568, 1678, 1790, 1892, 2011, 2135,
    2190, 2239, 2321, 2376, 2419, 2424, 2675, 2862, 3029, 3110, 3191, 3192, 3199, 3206, 3213, 3220, 3227,
    3234, 3241, 3248, 3255, 3262, 3269, 3276, 3283, 3290, 3297, 3304, 3555, 3742, 3909, 3990
};

cVoice::cVoice()
{
    channel = NONE;
    fileNo = NONE;
}

cVoice::~cVoice()
{
}

void cVoice::playVoice(u32 charaNo, u32 no, u32 flag, u32 volume)
{
    if (flag & FLAG_WAIT) {
        if (Adx.getChannelByPurpose(cADX::PURPOSE_EVENT) != cADX::CHANNEL_NONE)
            return;
    }

    u32 i;
    int isFirst;
    if (channel == NONE)
        isFirst = 1;
    else
        isFirst = 0;
    channel = Adx.changeStream(cADX::PURPOSE_EVENT, getFilecodeFromVCnNo(charaNo, no), 60, 0, cADX::FLAG_VOICE, volume, 100.0f,
                               0.0f);
    fileNo = Adx.stream[channel].fileNo;
    if (isFirst == 1) {
        for (i = 0; i < cADX::CHANNEL_NUM; i++)
            otherVolumeRate[i] = Adx.getChannelVolumeRateStream((cADX::ADXT_CHANNEL)i);
        for (i = 0; i < cADX::CHANNEL_NUM; i++) {
            if (i != channel)
                Adx.setChannelVolumeRateStream((cADX::ADXT_CHANNEL)i, (int)(otherVolumeRate[i] * 0.6f));
        }
    }
}

void cVoice::playVoiceID(u32 charaNo, u32 no, u32 flag, u32 volume)
{
    if (charaNo >= ID_CHARA_MAX)
        charaNo = 1; /* LORD_MASAMUNE of cGame.h */
    playVoice(charaNo + CATEGORY_ID, no, flag, volume);
}

void cVoice::playVoiceVE(u32 charaNo, u32 no, u32 flag, u32 volume)
{
    playVoice(charaNo + CATEGORY_VE, no, flag, volume);
}

void cVoice::main()
{
    if (channel == NONE)
        return;
    switch (Adx.getStreamStatus((cADX::ADXT_CHANNEL)channel)) {
    case cADX::STATUS_STOP:
    case cADX::STATUS_DECEND:
    case cADX::STATUS_PLAYEND:
    case cADX::STATUS_ERROR:
    case cADX::STATUS_DEAD:
        recoverOtherVolumeRate();
        break;
    }
    if (Adx.stream[channel].fileNo != fileNo)
        recoverOtherVolumeRate();
}

void cVoice::recoverOtherVolumeRate()
{
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++)
        Adx.setChannelVolumeRateStream((cADX::ADXT_CHANNEL)i, otherVolumeRate[i]);
    channel = NONE;
}

int cVoice::getFilecodeFromVCnNo(u32 charaNo, u32 no)
{
    return VoiceCategoryFilecodeTopTbl[charaNo] + no;
}

int cVoice::isPlayingVoice(u32 charaNo, u32 no)
{
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++) {
        if (Adx.isAlive((cADX::ADXT_CHANNEL)i)) {
            if (Adx.stream[i].fileNo == getFilecodeFromVCnNo(charaNo, no))
                return i;
        }
    }
    return cADX::CHANNEL_NONE;
}

int cVoice::isPlayingVoiceID(u32 charaNo, u32 no)
{
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++) {
        if (Adx.isAlive((cADX::ADXT_CHANNEL)i)) {
            if (Adx.stream[i].fileNo == getFilecodeFromVCnNo(charaNo + CATEGORY_ID, no))
                return i;
        }
    }
    return cADX::CHANNEL_NONE;
}

int cVoice::isPlayingVoiceVE(u32 charaNo, u32 no)
{
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++) {
        if (Adx.isAlive((cADX::ADXT_CHANNEL)i)) {
            if (Adx.stream[i].fileNo == getFilecodeFromVCnNo(charaNo + CATEGORY_VE, no))
                return i;
        }
    }
    return cADX::CHANNEL_NONE;
}
