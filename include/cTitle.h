#ifndef CTITLE_H
#define CTITLE_H

#include "cIdBase.h"

/* The title and its menu. */
class cTitle : public cIdBase
{
public:
    cTitle();
    virtual ~cTitle();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0x240];
    /* size 0x770 */
};

#endif
