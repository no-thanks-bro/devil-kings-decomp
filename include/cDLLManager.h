#ifndef CDLLMANAGER_H
#define CDLLMANAGER_H

#include "types.h"

/* The loadable modules that are in memory: rooms, menus, players, weapons. */
class cDLLManager
{
public:
    enum
    {
        DLL_MAX = 20
    };

    struct DLL
    {
        void *data; /* 0x0: NULL = a free place */
        u32 fileNo; /* 0x4 */
    };

    cDLLManager();
    virtual ~cDLLManager();
    void init();
    /* Loads the module fileNo if it is not there yet. */
    void loadDLL(u32 fileNo);
    void unloadDLL(u32 fileNo);

    int num;          /* 0x00: how many are loaded */
    DLL dll[DLL_MAX]; /* 0x04 */
    /* 0xA4: virtual table */
    /* size 0xA8 */
};

extern cDLLManager DLLManager; /* 0x488E58 */

#endif
