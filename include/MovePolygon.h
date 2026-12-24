#ifndef MOVEPOLYGON_H
#define MOVEPOLYGON_H

#include "types.h"
#include "vec.h"

class cIdPoly4FT;

/* The glow of a menu's cursor: the picture grows and fades away, again and again. */
class MovePolygon
{
public:
    void set_Poly(cIdPoly4FT *);
    void move_Poly();
    void end_Poly();

    VEC xywh;         /* 0x00: the picture as it was, for the end: its place and size */
    VEC rgba;         /* 0x10 */
    int wait;         /* 0x20: pictures until it grows again */
    cIdPoly4FT *poly; /* 0x24 */
    /* size 0x30 */
};

#endif
