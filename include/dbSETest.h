#ifndef DBSETEST_H
#define DBSETEST_H

#include "cMemory.h"

/* The developers' menu that plays the sound effects. */
class dbSETest
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSETest.h", 0); }
};

#endif
