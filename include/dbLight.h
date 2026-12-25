#ifndef DBLIGHT_H
#define DBLIGHT_H

#include "cMemory.h"

/* To judge by its name, the developers' tool for the lights. The game has none of its code. */
class dbLight
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbLight.h", 0); }
};

#endif
