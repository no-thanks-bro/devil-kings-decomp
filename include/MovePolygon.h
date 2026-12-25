#ifndef MOVEPOLYGON_H
#define MOVEPOLYGON_H

#include "types.h"
#include "vec.h"

class cIdPoly4FT;

/* The glow of a menu cursor: a copy of the image that repeatedly grows and fades out. */
class MovePolygon
{
public:
    void set_Poly(cIdPoly4FT *);
    void move_Poly();
    void end_Poly();

    VEC xywh;         /* 0x00: original position and size of the image, restored each time it has faded out and at the end */
    VEC rgba;         /* 0x10 */
    int wait;         /* 0x20: frames until it grows again */
    cIdPoly4FT *poly; /* 0x24 */
    /* size 0x30 */
};

#endif
