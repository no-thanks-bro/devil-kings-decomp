#ifndef CSCENARIO_H
#define CSCENARIO_H

#include "types.h"

class RoomBase;

/* The events of the room in which the battle is. */
class cScenario
{
public:
    cScenario();
    ~cScenario();
    void Init();
    void RoomInit();
    void Move();
    void Release();
    /* GUESS: main and the modules reach the room through the object itself. */
    RoomBase *operator->() { return room; }
    operator RoomBase *() { return room; }

    RoomBase *room; /* 0x0: NULL outside of a battle */
};

extern cScenario Scenario;

#endif
