#ifndef CENEMYHUMAN_H
#define CENEMYHUMAN_H

#include "cEnemy.h"

class cEnemyHuman : public cEnemy
{
public:
    cEnemyHuman();
    virtual ~cEnemyHuman();

    u8 field_0x640[0x170];
};

#endif
