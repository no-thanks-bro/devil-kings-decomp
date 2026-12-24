#ifndef CLOGO_H
#define CLOGO_H

#include "cIdBase.h"

/* The pictures of the makers at the start. */
class cLogo : public cIdBase
{
public:
    cLogo();
    virtual ~cLogo();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x40];
    /* size 0x570 */
};

#endif
