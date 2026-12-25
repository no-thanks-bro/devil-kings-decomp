/* The sound output mode that the player selected. */
#include "cSoundManager.h"
#include "cADX.h"
#include "cSndSE.h"

cSoundManager SoundManager;

cSoundManager::cSoundManager()
{
}

cSoundManager::~cSoundManager()
{
}

void cSoundManager::init()
{
    setOutputType(OUTPUT_STEREO);
}

void cSoundManager::setOutputType(OUTPUT_TYPE type)
{
    outputType = type;
    switch (type) {
    case OUTPUT_MONO:
        SndSE.setSoundMode(CSE_SD_MONO);
        Adx.setADXOutputMono(1);
        break;
    case OUTPUT_STEREO:
        SndSE.setSoundMode(CSE_SD_STEREO);
        Adx.setADXOutputMono(0);
        break;
    case OUTPUT_DPL2:
        SndSE.setSoundMode(CSE_SD_SURROUND);
        Adx.setADXOutputMono(0);
        break;
    }
    for (u32 i = 0; i < cADX::CHANNEL_NUM; i++) {
        if (Adx.isAlive((cADX::ADXT_CHANNEL)i))
            Adx.stream[i].defaultVolumeRate = Adx.getStreamFileDefaultVolumeRate(Adx.stream[i].fileNo, 0);
    }
    Adx.updateVolumeStream();
}

int cSoundManager::getOutputType()
{
    return outputType;
}
