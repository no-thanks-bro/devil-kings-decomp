#ifndef CEMWEP007_H
#define CEMWEP007_H

#include "types.h"
#include "cEmWep.h"

/* The wooden box on the back of an EM_TYPE_NIGE. */
class cEmWep007 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    cEmWep007() {}
    virtual ~cEmWep007() {}
    /* size 0x6D0 */
};

#endif
