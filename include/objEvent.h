#ifndef OBJEVENT_H
#define OBJEVENT_H

#include "cObj.h"

/* A model that only an event shows. */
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
