#ifndef CEPL16_H
#define CEPL16_H

#include "types.h"
#include "cPl16.h"

class cEPl16 : public cPl16
{
public:
    cEPl16();
    virtual ~cEPl16();
    virtual void sub_move();
    /* size 0x16F0 */
};

#endif
