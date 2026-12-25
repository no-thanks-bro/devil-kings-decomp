#ifndef CEMWEP011_H
#define CEMWEP011_H

#include "types.h"
#include "cEmWep.h"

/* The large shield of an EM_TYPE_SHIELD (cEm16). */
class cEmWep011 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    cEmWep011() {}
    virtual ~cEmWep011() {}
    /* size 0x6D0 */
};

#endif
