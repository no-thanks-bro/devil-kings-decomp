#ifndef CEPL15_H
#define CEPL15_H

#include "types.h"
#include "cPl15.h"

class cEPl15 : public cPl15
{
public:
    cEPl15();
    virtual ~cEPl15();
    virtual void sub_move();
    /* size 0x1700 */
};

#endif
