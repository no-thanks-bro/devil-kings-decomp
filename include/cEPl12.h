#ifndef CEPL12_H
#define CEPL12_H

#include "types.h"
#include "cPl12.h"

class cEPl12 : public cPl12
{
public:
    cEPl12();
    virtual ~cEPl12();
    virtual void sub_move();
    /* size 0x1700 */
};

#endif
