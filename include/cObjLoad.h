#ifndef COBJLOAD_H
#define COBJLOAD_H

#include "types.h"

/* The models and textures of the characters that are in memory. */
class cObjLoad
{
public:
    int ckMdbLoad(u32 mdbNo);
    int mdbPtrSet(u32 mdb);
};

extern cObjLoad ObjLoad;

#endif
