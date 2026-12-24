#ifndef DBFLAGEDIT_H
#define DBFLAGEDIT_H

#include "cMemory.h"

/* The developers' menu that shows and changes the flags of SYSTEM_WORK. */
class dbFlagEdit
{
public:
    /* GUESS: nothing calls it; only the name of this file, which it brings along, is in the game. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbFlagEdit.h", 0); }
};

#endif
