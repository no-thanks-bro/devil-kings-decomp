#ifndef DBEVENT_H
#define DBEVENT_H

#include "cMemory.h"

/* The developers' menu for the events. */
class dbEvent
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbEvent.h", 0); }
};

#endif
