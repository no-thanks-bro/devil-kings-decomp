#ifndef CENEMYHUMAN_H
#define CENEMYHUMAN_H

#include "cEnemy.h"

/* cEnemyHuman::emflg2 */
enum EM_FLAG2
{
    EMFLG2_CLIP = 0x4000000 /* the camera does not see it */
};

class cEnemyHuman : public cEnemy
{
public:
    cEnemyHuman();
    virtual ~cEnemyHuman();

    void setMoveArea(u8 no) { moveArea = no; }
    u8 getMoveArea() { return moveArea; }

    u8 field_0x640[0x94];
    u32 emflg2; /* 0x6D4: EM_FLAG2 */
    u8 field_0x6d8[0x5D];
    u8 moveArea; /* 0x735: where it may walk */
    u8 field_0x736[0x7A];
};

#endif
