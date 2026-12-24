#ifndef CENEMY_H
#define CENEMY_H

#include "cObj.h"

enum eEmId
{
    EM_ID_EVENT_ARROW = 0x3BA, /* the arrow over the place where the event is */
    EM_ID_MAX = 0x7fffffff
};

/* cEnemy::emflg */
enum EM_FLAG
{
    EMFLG_EVENT = 0x80,            /* GUESS: an event has it, it takes no damage */
    EMFLG_DIE_EVENT = 0x100,       /* GUESS: its last scene runs */
    EMFLG_DIE = 0x2000,
    EMFLG_EVENT_WAIT = 0x1000000   /* GUESS: its event is still to come */
};

class cObjMove : public cObj
{
public:
    u8 field_0x340[0x200];
};

/* Everything that lives: enemies, friends, players. */
class cEnemy : public cObjMove
{
public:
    cEnemy();
    virtual ~cEnemy();
    virtual void setId(eEmId id);
    virtual int getId() const;
    virtual void evtReturn();
    virtual void evtStart();
    void setDmCnt(s16 cnt);
    int getHp() const { return hp; }
    int getInitHp() const { return initHp; }

    u8 field_0x540[0x84];
    u32 emflg;    /* 0x5C4: EM_FLAG */
    int field_0x5c8;
    int hp;       /* 0x5CC */
    int oldHp;    /* 0x5D0 */
    int initHp;   /* 0x5D4 */
    u8 field_0x5d8[0x68];
};

#endif
