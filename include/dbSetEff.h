#ifndef DBSETEFF_H
#define DBSETEFF_H

#include "cMemory.h"

/* The developers' tool that places the effects of a stage. */
class dbSetEff
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSetEff.h", 0); }
};

#endif
