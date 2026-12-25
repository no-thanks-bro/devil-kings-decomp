#ifndef CEMWEP010_H
#define CEMWEP010_H

#include "types.h"
#include "cEmWep.h"

class cEm17;

/* The bomb of an EM_TYPE_BOMB (cEm17). */
class cEmWep010 : public cEmWep
{
public:
    virtual void move();
    void initialize_wep10();
    void emWepR0_move();
    void EmWep_moveLine();
    void EmWep_MoveAng();
    void emWepR0_die();
    void set_Blink();
    cEmWep010() {}
    virtual ~cEmWep010() {}

    cEm17 *owner;        /* 0x6D0 */
    u8 field_0x6d4[0xC]; /* 0x6D4: padding */
    /* size 0x6E0 */
};

#endif
