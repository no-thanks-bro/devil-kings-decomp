#ifndef CCLOTH_H
#define CCLOTH_H

#include "cEnemy.h"
#include "types.h"

void PenClothSet(cEnemy *, CLOTH_INFO *, f32);
void PenClothReset(cEnemy *, CLOTH_INFO *);
void PenClothMove3(cEnemy *, CLOTH_INFO *, u32);
int penClothAtCkParallel(f32 *, f32 *, cEnemy *, CLOTH_INFO *);

#endif
