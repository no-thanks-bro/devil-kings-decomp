#ifndef DBSETGENE_H
#define DBSETGENE_H

#include "cMemory.h"

/* The developers' tool that places the points where enemies appear. */
class dbSetGene
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSetGene.h", 0); }
};

#endif
