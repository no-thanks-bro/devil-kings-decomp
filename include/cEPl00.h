#ifndef CEPL00_H
#define CEPL00_H

#include "types.h"
#include "cPl00.h"

class cParts;

class cEPl00 : public cPl00
{
public:
    cEPl00();
    virtual ~cEPl00();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    cParts *field_0x1700; /* 0x1700 ? */
    void *field_0x1704;   /* 0x1704 ? */
    int field_0x1708;     /* 0x1708 */
    u8 field_0x170c[0x4]; /* 0x170C */
    /* size 0x1710 */
};

#endif
