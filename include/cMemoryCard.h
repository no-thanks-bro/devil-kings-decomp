#ifndef CMEMORYCARD_H
#define CMEMORYCARD_H

#include "cIdBase.h"

/* Saving and loading. */
class cMemoryCard : public cIdBase
{
public:
    cMemoryCard();
    virtual ~cMemoryCard();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0xC50];
    /* size 0x1180 */
};

#endif
