#ifndef CWEAPONSELECT_H
#define CWEAPONSELECT_H

#include "cIdBase.h"

/* The choice of weapon and items before a battle. */
class cWeaponSelect : public cIdBase
{
public:
    cWeaponSelect();
    virtual ~cWeaponSelect();
    virtual int execute();
    virtual void toRelease();
    virtual void init();
    virtual void main();
    virtual void release();

    u8 field_0x530[0xF7E0];
    /* size 0xFD10 */
};

#endif
