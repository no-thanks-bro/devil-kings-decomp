/* A light that the game does not use. */
#include "cLight.h"
#include <new>

cLight::cLight()
{
    field_0x00 = 0;
    field_0x04 = 1000.0f;
    field_0x08 = 0;
    field_0x0c = 1.0f;
    field_0x10 = 0.25f;
    field_0x14 = 0.25f;
    field_0x18 = 0.25f;
    field_0x1c = 1.0f;
    field_0x28 = 100.0f;
    field_0x2c = 1.0f;
}

cLight::~cLight()
{
}
