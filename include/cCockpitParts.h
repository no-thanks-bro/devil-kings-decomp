#ifndef CCOCKPITPARTS_H
#define CCOCKPITPARTS_H

#include "types.h"
#include "cIdPoly4F.h"
#include "sub_mori.h"

struct PolyData;
class cCockpit;
class cEnemyHuman;

/* What cVoice::isPlayingVoice() returns when nothing is to be heard any more (GUESS: the name). */
enum
{
    COCKPIT_VOICE_END = 4
};

/*
 * A part of the display during a battle. Its pictures hang on base; it holds the looks of them (PolyData) and its work data, both
 * read from a file by cCockpit::loadCockpit().
 */
class cCockpitParts : public cActionCtrl
{
public:
    cCockpitParts();
    virtual ~cCockpitParts();
    void setNullInfo(PolyData *data);
    void commonInit();
    /* Once in a frame: idle(), what the part does, update(). */
    virtual void move() = 0;
    virtual void show() = 0;
    virtual void hide() = 0;
    virtual void *getPolyDataPtr() = 0;
    virtual void *getWorkDataPtr() = 0;
    virtual int getPolyNum() = 0;
    virtual int getWorkSize() = 0;
    virtual void idle() {}
    /* The first values of the looks. */
    virtual void setPolyDefault() = 0;
    /* Which values the pictures take over: cIdObject::UPDATE_FLAG. */
    virtual void setUpdateFlag() = 0;
    /* Hands the looks to the pictures. */
    virtual void update() = 0;

    u8 field_0x14[0xC];  /* 0x014 */
    cEnemyHuman *pPl;    /* 0x020: the player's character */
    u8 field_0x24[0xC];  /* 0x024 */
    cIdPoly4F base;      /* 0x030: is not seen, the parent of the others */
    cCockpit *pCockpit;  /* 0x110 */
    int field_0x114;     /* 0x114 */
    /* 0x118: virtual table */
    /* size 0x120 */
};

#endif
