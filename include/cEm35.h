#ifndef CEM35_H
#define CEM35_H

#include "cEnemyHuman.h"

/* The horse. */
class cEm35 : public cEnemyHuman
{
public:
    /* Whether its rider is getting off or was thrown off. */
    int ckUmaOri();
};

#endif
