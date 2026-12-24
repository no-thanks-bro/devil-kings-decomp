#ifndef TRANS_H
#define TRANS_H

#include "types.h"

void SlowStop();
/* 1 stops everything that moves in a battle, 0 lets it go on. */
void SlowStopFlagSet(u32 on);

#endif
