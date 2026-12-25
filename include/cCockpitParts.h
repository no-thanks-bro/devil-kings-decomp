#ifndef CCOCKPITPARTS_H
#define CCOCKPITPARTS_H

#include "types.h"
#include "cIdPoly4F.h"
#include "sub_mori.h"

struct PolyData;
class cCockpit;
class cPl;

/* A part of the display during a battle. Its images are attached to base; it contains their properties (PolyData) and
   its work data, both read from a file by cCockpit::loadCockpit(). */
class cCockpitParts : public cActionCtrl
{
public:
    enum
    {
        BASE_PRIORITY = 31
    };

    cCockpitParts();
    virtual ~cCockpitParts();
    void setNullInfo(PolyData *data);
    void commonInit();
    /* Called once per frame: idle(), the update of the part, then update(). */
    virtual void move() = 0;
    virtual void show() = 0;
    virtual void hide() = 0;
    virtual void *getPolyDataPtr() = 0;
    virtual void *getWorkDataPtr() = 0;
    virtual int getPolyNum() = 0;
    virtual int getWorkSize() = 0;
    virtual void idle() {}
    /* Sets the default properties. */
    virtual void setPolyDefault() = 0;
    /* Defines which properties are copied to the images: cIdObject::UPDATE_FLAG. */
    virtual void setUpdateFlag() = 0;
    /* Copies the properties to the images. */
    virtual void update() = 0;

    u8 field_0x14[0xC];  /* 0x014: not used */
    cPl *pPl;            /* 0x020: the player's character */
    cIdPoly4F base;      /* 0x030: invisible, the parent of all other images */
    cCockpit *pCockpit;  /* 0x110 */
    int field_0x114;     /* 0x114: only set to 0 */
    /* 0x118: virtual table */
    /* size 0x120 */
};

#endif
