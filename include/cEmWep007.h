#ifndef CEMWEP007_H
#define CEMWEP007_H

#include "types.h"
#include "cEmWep.h"

class cEmWep007 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    inline cEmWep007(); /* inline, not written yet */
    virtual ~cEmWep007() {}
    /* size 0x6D0 */
};

#endif
