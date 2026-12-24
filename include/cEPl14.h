#ifndef CEPL14_H
#define CEPL14_H

#include "types.h"
#include "cPl14.h"

class cEnemy;

class cEPl14 : public cPl14
{
public:
    cEPl14();
    virtual ~cEPl14();
    virtual void sub_move();
    virtual void EmPl_Only_Initialize();

    cEnemy *field_0x1700; /* 0x1700 ? */
    void *field_0x1704;   /* 0x1704 ? */
    int field_0x1708;     /* 0x1708 */
    int field_0x170c;     /* 0x170C */
    int field_0x1710;     /* 0x1710 */
    u8 field_0x1714[0xC]; /* 0x1714 */
    /* size 0x1720 */
};

#endif
