#ifndef DBSETEST_H
#define DBSETEST_H

#include "cMemory.h"

/* The developers' menu that plays the sound effects. */
class dbSETest
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSETest.h", 0); }
};

#endif
