#ifndef DBLIGHT_H
#define DBLIGHT_H

#include "cMemory.h"

/* The developers' tool for the lights. */
class dbLight
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbLight.h", 0); }
};

#endif
