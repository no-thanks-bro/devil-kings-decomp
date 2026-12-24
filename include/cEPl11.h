#ifndef CEPL11_H
#define CEPL11_H

#include "types.h"
#include "cPl11.h"

class cEPl11 : public cPl11
{
public:
    cEPl11();
    virtual ~cEPl11();
    virtual void sub_move();
    /* size 0x1700 */
};

#endif
