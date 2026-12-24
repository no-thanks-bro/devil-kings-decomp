#ifndef DBEVCAMERA_H
#define DBEVCAMERA_H

#include "cMemory.h"

/* The developers' tool for the cameras of the events. */
class dbEvCamera
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbEvCamera.h", 0); }
};

#endif
