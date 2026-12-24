#ifndef CEPL01_H
#define CEPL01_H

#include "types.h"
#include "cPl01.h"

/* GUESS: a step that the computer chooses now and then. Nothing reads it. */
struct EPL_SP_ACT
{
    int rno1; /* PL_RNO1, SP_ACT_END = end of the list */
    int time; /* GUESS: frames */
    int field_0x08[3]; /* 0x08: not used by any function */
};

enum
{
    SP_ACT_END = 0xFF
};

class cEPl01 : public cPl01
{
public:
    cEPl01();
    virtual ~cEPl01();
    virtual void sub_move();
    /* size 0x1710 */
};

#endif
