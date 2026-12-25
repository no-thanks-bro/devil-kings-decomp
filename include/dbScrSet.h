#ifndef DBSCRSET_H
#define DBSCRSET_H

#include "cMemory.h"

/* To judge by its name, the developers' tool that places the models of a stage. The game has none of its code. */
class dbScrSet
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbScrSet.h", 0); }
};

#endif
