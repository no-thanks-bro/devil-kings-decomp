#ifndef CEMWEP015_H
#define CEMWEP015_H

#include "types.h"
#include "cEmWep.h"

class cEmWep015 : public cEmWep
{
public:
    virtual void ofs_pos_set();
    virtual void move();
    void emWepR0_move();
    void emWepR1_move();
    void emWepR1_piyo();
    void emWepR0_die();
    inline cEmWep015(); /* inline, not written yet */
    virtual ~cEmWep015() {}
    /* size 0x6D0 */
};

#endif
