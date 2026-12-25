#ifndef CSCENARIO_H
#define CSCENARIO_H

#include "types.h"

class RoomBase;

/* Creates the room of the battle and runs it. */
class cScenario
{
public:
    cScenario();
    ~cScenario();
    void Init();
    void RoomInit();
    void Move();
    void Release();
    /* The program and the modules use this object as if it were the room. */
    RoomBase *operator->() { return room; }
    operator RoomBase *() { return room; }

    RoomBase *room; /* 0x0: NULL outside of battles */
};

extern cScenario Scenario;

#endif
