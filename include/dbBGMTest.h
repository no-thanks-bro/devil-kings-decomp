#ifndef DBBGMTEST_H
#define DBBGMTEST_H

#include "cMemory.h"

/* To judge by its name, the developers' menu that plays the music. The game has none of its code. */
class dbBGMTest
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbBGMTest.h", 0); }
};

#endif
