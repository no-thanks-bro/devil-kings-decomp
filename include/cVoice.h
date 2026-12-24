#ifndef CVOICE_H
#define CVOICE_H

#include "types.h"

/* The voices of the players and the commanders. */
class cVoice
{
public:
    cVoice();
    virtual ~cVoice();
    void playVoice(u32 charaNo, u32 no, u32 kind, u32 volume);
    void playVoiceID(u32 charaNo, u32 no, u32 kind, u32 volume);
    void playVoiceVE(u32 charaNo, u32 no, u32 kind, u32 volume);
    void main();
    void recoverOtherVolumeRate();
    int getFilecodeFromVCnNo(u32 charaNo, u32 no);
    int isPlayingVoice(u32 charaNo, u32 no);
    int isPlayingVoiceID(u32 charaNo, u32 no);
    int isPlayingVoiceVE(u32 charaNo, u32 no);

    int field_0x00;
    int field_0x04;
    int field_0x08[3]; /* 0x08 */
    /* 0x14: virtual table */
};

extern cVoice Voice;

#endif
