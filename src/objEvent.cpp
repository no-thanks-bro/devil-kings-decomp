/* GUESS: a model that exists only during an event. Its functions are empty. */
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
