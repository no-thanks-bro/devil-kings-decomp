#ifndef TRANS_H
#define TRANS_H

#include "types.h"

/* Draws the battle. */
void Trans();
/* The same without the drawing chain of the menus and the images of cIdDrawManager. */
void DebTrans();
/* Empty. */
void TransId();
void SlowStop();
/* 1 freezes everything that moves in a battle, 0 lets it continue. */
void SlowStopFlagSet(u32 on);

#endif
