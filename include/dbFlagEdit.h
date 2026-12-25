#ifndef DBFLAGEDIT_H
#define DBFLAGEDIT_H

#include "cMemory.h"

/* The developers' menu that shows and changes the flags of SYSTEM_WORK. */
class dbFlagEdit
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbFlagEdit.h", 0); }
};

#endif
