#ifndef DBMOVIETEST_H
#define DBMOVIETEST_H

#include "cMemory.h"

/* The developers' menu that plays the movies. */
class dbMovieTest
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbMovieTest.h", 0); }
};

#endif
