#ifndef CDLLMANAGER_H
#define CDLLMANAGER_H

#include "types.h"

struct _PLAYER_PARAM;

class cDLLManager
{
public:
    cDLLManager();
    virtual ~cDLLManager();
    void init();
    void loadDLL(u32);
    void unloadDLL(u32);

    int field_0x00;            /* 0x000 */
    _PLAYER_PARAM *field_0x04; /* 0x004 ? */
    int field_0x08;            /* 0x008 */
    int field_0x0c;            /* 0x00C */
    u8 field_0x10[0x94];       /* 0x010 */
    /* 0x0A4: virtual table */
    /* size 0xA8 */
};

extern cDLLManager DLLManager; /* 0x488E58 */

#endif
