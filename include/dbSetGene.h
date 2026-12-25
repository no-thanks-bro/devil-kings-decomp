#ifndef DBSETGENE_H
#define DBSETGENE_H

#include "cMemory.h"

/* To judge by its name, the developers' tool that places the points where enemies appear. The game has none of its code. */
class dbSetGene
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSetGene.h", 0); }
};

#endif
