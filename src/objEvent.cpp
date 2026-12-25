/* A model that exists only during an event. */
#include "objEvent.h"

void objEvent::Initialize()
{
}

void objEvent::Main()
{
}

void objEvent::Release()
{
    state &= ~OBJ_ACTIVE;
}
