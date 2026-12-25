#ifndef CVOICE_H
#define CVOICE_H

#include "types.h"

/* The voices of the players and the commanders. They are streams; the other streams are quieter while a voice plays. */
class cVoice
{
public:
    enum
    {
        NONE = 0x7FFFFFFF,
        CATEGORY_MAX = 49,
        CATEGORY_VE = 22, /* the first category of playVoiceVE() */
        CATEGORY_ID = 28, /* the first category of playVoiceID(): the players in the menus */
        ID_CHARA_MAX = 16,
        FLAG_WAIT = 1     /* does nothing while another voice or the sound of a cutscene is playing */
    };

    cVoice();
    virtual ~cVoice();
    void playVoice(u32 charaNo, u32 no, u32 flag, u32 volume);
    void playVoiceID(u32 charaNo, u32 no, u32 flag, u32 volume);
    void playVoiceVE(u32 charaNo, u32 no, u32 flag, u32 volume);
    void main();
    /* Restores the volume of the other streams. */
    void recoverOtherVolumeRate();
    int getFilecodeFromVCnNo(u32 charaNo, u32 no);
    /* These functions return the channel, cADX::CHANNEL_NONE = not playing. */
    int isPlayingVoice(u32 charaNo, u32 no);
    int isPlayingVoiceID(u32 charaNo, u32 no);
    int isPlayingVoiceVE(u32 charaNo, u32 no);

    int channel;            /* 0x00: cADX::ADXT_CHANNEL or NONE */
    u32 fileNo;             /* 0x04 */
    u32 otherVolumeRate[3]; /* 0x08: volumes of the streams before the voice */
    /* 0x14: virtual table */
};

extern cVoice Voice;

#endif
