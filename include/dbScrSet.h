#ifndef DBSCRSET_H
#define DBSCRSET_H

#include "cMemory.h"

/* The developers' tool that places the models of a stage. */
class dbScrSet
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbScrSet.h", 0); }
};

#endif
