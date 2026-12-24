#ifndef DBBGMTEST_H
#define DBBGMTEST_H

#include "cMemory.h"

/* The developers' menu that plays the music. */
class dbBGMTest
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbBGMTest.h", 0); }
};

#endif
