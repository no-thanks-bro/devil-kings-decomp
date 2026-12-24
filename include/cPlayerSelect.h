#ifndef CPLAYERSELECT_H
#define CPLAYERSELECT_H

#include "cIdBase.h"

/* The choice of a character. */
class cPlayerSelect : public cIdBase
{
public:
    cPlayerSelect();
    virtual ~cPlayerSelect();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0xEF10];
    /* size 0xF440 */
};

#endif
