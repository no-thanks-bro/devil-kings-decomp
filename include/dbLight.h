#ifndef DBLIGHT_H
#define DBLIGHT_H

#include "cMemory.h"

/* The developers' tool for the lights. */
class dbLight
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbLight.h", 0); }
};

#endif
