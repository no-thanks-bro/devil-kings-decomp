#ifndef DBEVENT_H
#define DBEVENT_H

#include "cMemory.h"

/* The developers' menu for the events. */
class dbEvent
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbEvent.h", 0); }
};

#endif
