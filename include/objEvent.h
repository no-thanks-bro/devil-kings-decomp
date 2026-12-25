#ifndef OBJEVENT_H
#define OBJEVENT_H

#include "cObj.h"

/* A model that exists only during an event. */
class objEvent : public cObj
{
public:
    objEvent() {}
    virtual ~objEvent() {}
    virtual void Initialize();
    virtual void Main();
    virtual void Release();
    /* size 0x340 */
};

#endif
