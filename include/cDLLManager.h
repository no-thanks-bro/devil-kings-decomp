#ifndef CDLLMANAGER_H
#define CDLLMANAGER_H

#include "types.h"

/* The loaded modules: rooms, menus, players, weapons. */
class cDLLManager
{
public:
    enum
    {
        DLL_MAX = 20
    };

    struct DLL
    {
        void *data; /* 0x0: NULL = free slot */
        u32 fileNo; /* 0x4 */
    };

    cDLLManager();
    virtual ~cDLLManager();
    void init();
    /* Loads the module fileNo if it is not loaded yet. */
    void loadDLL(u32 fileNo);
    void unloadDLL(u32 fileNo);

    int num;          /* 0x00: number of loaded modules */
    DLL dll[DLL_MAX]; /* 0x04 */
    /* 0xA4: virtual table */
    /* size 0xA8 */
};

extern cDLLManager DLLManager; /* 0x488E58 */

#endif
