#ifndef DBVIBTOOL_H
#define DBVIBTOOL_H

#include "cMemory.h"
#include "types.h"

/* The developers' tool for the motors of the controller. */
class dbVibTool
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbVibTool.h", 0); }
    void line(int x0, int y0, int x1, int y1, u32 color);
};

#endif
