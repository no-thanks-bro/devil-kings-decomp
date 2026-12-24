#ifndef CBOOTPADCHECK_H
#define CBOOTPADCHECK_H

#include "cIdBase.h"

/* Waits until a controller is there. */
class cBootPadCheck : public cIdBase
{
public:
    cBootPadCheck();
    virtual ~cBootPadCheck();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x40];
    /* size 0x570 */
};

#endif
