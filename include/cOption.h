#ifndef COPTION_H
#define COPTION_H

#include "cIdBase.h"

/* The options. */
class cOption : public cIdBase
{
public:
    cOption();
    virtual ~cOption();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x14];
    int mode; /* 0x544: GUESS: cGame::optionMode, from where it was called */
    u8 field_0x548[0x12F8];
    /* size 0x1840 */
};

#endif
