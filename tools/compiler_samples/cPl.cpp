//@ umaQuickStart__3cPl
#include "sample.h"

class cPl;
class cEm35
{
public:
    void setUmaNoriquick(cPl *pl);
};

class cPl
{
public:
    void umaQuickStart();

    u8 field_0x000[0x555];
    u8 step;    /* 0x555 */
    u8 subStep; /* 0x556 */
    u8 field_0x557[0x6FC - 0x557];
    cEm35 *uma; /* 0x6FC */
    u8 field_0x700[0x7B8 - 0x700];
    u32 flag; /* 0x7B8 */
};

void cPl::umaQuickStart()
{
    if (uma) {
        uma->setUmaNoriquick(this);
        step = 54;
        subStep = 0;
        flag |= 0x80;
    }
}
