#ifndef DBSETEST_H
#define DBSETEST_H

#include "cMemory.h"

/* To judge by its name, the developers' menu that plays the sound effects. The game has none of its code. */
class dbSETest
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbSETest.h", 0); }
};

#endif
