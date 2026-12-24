#ifndef CSCENARIO_H
#define CSCENARIO_H

#include "types.h"

class r007;

class cScenario
{
public:
    cScenario();
    ~cScenario();
    void Init();
    void RoomInit();
    void Move();
    void Release();

    r007 *field_0x00; /* 0x000 */
    /* size 0x4 or more */
};

#endif
