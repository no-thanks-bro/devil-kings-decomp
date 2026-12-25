#ifndef DBVIBTOOL_H
#define DBVIBTOOL_H

#include "cMemory.h"
#include "types.h"

/* To judge by its name, the developers' tool for the motors of the controller. The game has only line() of it. */
class dbVibTool
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbVibTool.h", 0); }
    void line(int x0, int y0, int x1, int y1, u32 color);
};

#endif
