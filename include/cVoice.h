#ifndef CVOICE_H
#define CVOICE_H

#include "types.h"

/* The voices of the players and the commanders. They are streams; while one runs the other streams are quieter. */
class cVoice
{
public:
    enum
    {
        NONE = 0x7FFFFFFF,
        CATEGORY_MAX = 49,
        CATEGORY_VE = 22, /* the first one of playVoiceVE() */
        CATEGORY_ID = 28, /* and of playVoiceID(): the players in the menus */
        ID_CHARA_MAX = 16,
        FLAG_WAIT = 1     /* nothing happens while another voice runs */
    };

    cVoice();
    virtual ~cVoice();
    void playVoice(u32 charaNo, u32 no, u32 flag, u32 volume);
    void playVoiceID(u32 charaNo, u32 no, u32 flag, u32 volume);
    void playVoiceVE(u32 charaNo, u32 no, u32 flag, u32 volume);
    void main();
    /* The other streams are as loud as before. */
    void recoverOtherVolumeRate();
    int getFilecodeFromVCnNo(u32 charaNo, u32 no);
    /* These give the channel, cADX::CHANNEL_NONE = it does not run. */
    int isPlayingVoice(u32 charaNo, u32 no);
    int isPlayingVoiceID(u32 charaNo, u32 no);
    int isPlayingVoiceVE(u32 charaNo, u32 no);

    int channel;            /* 0x00: cADX::ADXT_CHANNEL or NONE */
    u32 fileNo;             /* 0x04 */
    u32 otherVolumeRate[3]; /* 0x08: of the streams, before the voice */
    /* 0x14: virtual table */
};

extern cVoice Voice;

#endif
