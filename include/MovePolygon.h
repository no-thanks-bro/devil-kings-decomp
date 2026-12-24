#ifndef MOVEPOLYGON_H
#define MOVEPOLYGON_H

#include "types.h"
#include "vec.h"

class cIdObject;
class cIdPoly4FT;

class MovePolygon
{
public:
    void set_Poly(cIdPoly4FT *);
    void move_Poly();
    void end_Poly();

    VEC field_0x00;        /* 0x000 ? */
    f32 field_0x10;        /* 0x010 */
    u8 field_0x14[0xC];    /* 0x014 */
    int field_0x20;        /* 0x020 */
    cIdObject *field_0x24; /* 0x024 */
    /* size 0x30 or more */
};

#endif
