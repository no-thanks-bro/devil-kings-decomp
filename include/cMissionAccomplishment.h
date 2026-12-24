#ifndef CMISSIONACCOMPLISHMENT_H
#define CMISSIONACCOMPLISHMENT_H

#include "cIdBase.h"

/* GUESS: the end of a war. */
class cMissionAccomplishment : public cIdBase
{
public:
    cMissionAccomplishment();
    virtual ~cMissionAccomplishment();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0xFCE0];
    /* size 0x10210 */
};

#endif
