#ifndef CEPL13_H
#define CEPL13_H

#include "types.h"
#include "cPl13.h"

class cEPl13 : public cPl13
{
public:
    cEPl13();
    virtual ~cEPl13();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    int field_0x1700;     /* 0x1700 */
    int field_0x1704;     /* 0x1704 */
    int field_0x1708;     /* 0x1708 */
    u8 field_0x170c[0x4]; /* 0x170C */
    /* size 0x1710 */
};

#endif
