#ifndef CEMWEP003_H
#define CEMWEP003_H

#include "types.h"
#include "cEmWep.h"

/* The rock that an EM_TYPE_IWA holds. */
class cEmWep003 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    cEmWep003() {}
    virtual ~cEmWep003() {}
    /* size 0x6D0 */
};

#endif
