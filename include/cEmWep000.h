#ifndef CEMWEP000_H
#define CEMWEP000_H

#include "types.h"
#include "cEmWep.h"
#include "vec.h"

class cEmWep000 : public cEmWep
{
public:
    virtual void move();
    void emWepR0_move();
    void emWepR0_die();
    inline cEmWep000(); /* inline, not written yet */
    virtual ~cEmWep000() {}
    inline virtual void sp_init(); /* inline, not written yet */

    VEC field_0x6d0; /* 0x6D0 ? */
    VEC field_0x6e0; /* 0x6E0 ? */
    VEC field_0x6f0; /* 0x6F0 ? */
    VEC field_0x700; /* 0x700 ? */
    /* size 0x710 */
};

#endif
