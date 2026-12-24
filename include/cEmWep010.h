#ifndef CEMWEP010_H
#define CEMWEP010_H

#include "types.h"
#include "cEmWep.h"

class cEnemy;

class cEmWep010 : public cEmWep
{
public:
    virtual void move();
    void initialize_wep10();
    void emWepR0_move();
    void EmWep_moveLine();
    void EmWep_MoveAng(); /* return type ? */
    void emWepR0_die();
    void set_Blink();
    inline cEmWep010(); /* inline, not written yet */
    virtual ~cEmWep010() {}

    cEnemy *field_0x6d0; /* 0x6D0 ? */
    u8 field_0x6d4[0xC]; /* 0x6D4 */
    /* size 0x6E0 */
};

#endif
