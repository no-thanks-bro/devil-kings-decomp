#ifndef DBMOVIETEST_H
#define DBMOVIETEST_H

#include "cMemory.h"

/* The developers' menu that plays the movies. */
class dbMovieTest
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbMovieTest.h", 0); }
};

#endif
