#ifndef CSOUNDMANAGER_H
#define CSOUNDMANAGER_H

/* What the player has chosen for the sound: how it comes out of the speakers. */
class cSoundManager
{
public:
    enum OUTPUT_TYPE
    {
        OUTPUT_MONO = 0,
        OUTPUT_STEREO = 1,
        OUTPUT_DPL2 = 2 /* Dolby Pro Logic II */
    };

    cSoundManager();
    virtual ~cSoundManager();
    void init();
    void setOutputType(OUTPUT_TYPE type);
    int getOutputType();

    int outputType; /* 0x00: OUTPUT_TYPE */
    /* 0x04: virtual table */
    /* size 0x08 */
};

extern cSoundManager SoundManager;

#endif
