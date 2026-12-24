#ifndef CROOMRESULT_H
#define CROOMRESULT_H

#include "cIdBase.h"

/* What a battle has brought. */
class cRoomResult : public cIdBase
{
public:
    cRoomResult();
    virtual ~cRoomResult();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0xF0F0];
    /* size 0xF620 */
};

#endif
