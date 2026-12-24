#ifndef TRANS_H
#define TRANS_H

#include "types.h"

/* Draws the battle. */
void Trans();
/* Without the menus' chain and the pictures of cIdDrawManager. */
void DebTrans();
/* Nothing is left of it. */
void TransId();
void SlowStop();
/* 1 stops everything that moves in a battle, 0 lets it go on. */
void SlowStopFlagSet(u32 on);

#endif
