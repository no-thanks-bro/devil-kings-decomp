#ifndef DBFLAGEDIT_H
#define DBFLAGEDIT_H

#include "cMemory.h"

/* To judge by its name, the developers' menu that shows and changes the flags of SYSTEM_WORK. The game has only the names
   of the flags (dbFlagEdit.cpp), none of its code. */
class dbFlagEdit
{
public:
    /* GUESS: nothing calls it; the game has only its string with this file's name. */
    void freeWork(void *work) { Memory.freeHeap(work, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/dbFlagEdit.h", 0); }
};

#endif
