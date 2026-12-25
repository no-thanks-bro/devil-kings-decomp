#ifndef DBSETEFF_H
#define DBSETEFF_H

#include "cMemory.h"

/* The developers' tool that places the effects of a stage. */
class dbSetEff
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSetEff.h", 0); }
};

#endif
