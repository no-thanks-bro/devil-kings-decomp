#ifndef DBBGMTEST_H
#define DBBGMTEST_H

#include "cMemory.h"

/* The developers' menu that plays the music. */
class dbBGMTest
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbBGMTest.h", 0); }
};

#endif
