#ifndef CCOCKPITPARTS_H
#define CCOCKPITPARTS_H

#include "types.h"
#include "cIdPoly4F.h"
#include "sub_mori.h"

struct PolyData;
class cCockpit;
class cEnemyHuman;

class cCockpitParts : public cActionCtrl
{
public:
    cCockpitParts();
    virtual ~cCockpitParts();
    void setNullInfo(PolyData *);
    void commonInit();
    virtual void move() = 0;
    virtual void show() = 0;
    virtual void hide() = 0;
    virtual void *getPolyDataPtr() = 0;
    virtual void *getWorkDataPtr() = 0;
    virtual int getPolyNum() = 0;
    virtual int getWorkSize() = 0;
    virtual void idle() {}
    virtual void setPolyDefault() = 0;
    virtual void setUpdateFlag() = 0;
    virtual void update() = 0;

    u8 field_0x14[0xC];      /* 0x014 */
    cEnemyHuman *field_0x20; /* 0x020 */
    u8 field_0x24[0xC];      /* 0x024 */
    cIdPoly4F field_0x30;    /* 0x030 */
    cCockpit *field_0x110;   /* 0x110 */
    int field_0x114;         /* 0x114 ? */
    /* 0x118: virtual table */
    /* size 0x120 or more */
};

#endif
