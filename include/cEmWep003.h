#ifndef CEMWEP003_H
#define CEMWEP003_H

#include "types.h"
#include "cEmWep.h"

class cEmWep003 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    inline cEmWep003(); /* inline, not written yet */
    virtual ~cEmWep003() {}
    /* size 0x6D0 */
};

#endif
