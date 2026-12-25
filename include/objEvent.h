#ifndef OBJEVENT_H
#define OBJEVENT_H

#include "cObj.h"

/* GUESS: a model that exists only during an event. Nothing creates one, and its functions are empty. */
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
