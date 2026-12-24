#ifndef CSTAGESELECT_H
#define CSTAGESELECT_H

#include "cIdBase.h"

/* The map with the countries. */
class cStageSelect : public cIdBase
{
public:
    cStageSelect();
    virtual ~cStageSelect();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x10C40];
    /* size 0x11170 */
};

#endif
