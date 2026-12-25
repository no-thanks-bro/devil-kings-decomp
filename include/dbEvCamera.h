#ifndef DBEVCAMERA_H
#define DBEVCAMERA_H

#include "cMemory.h"

/* The developers' tool for the cameras of the events. */
class dbEvCamera
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbEvCamera.h", 0); }
};

#endif
