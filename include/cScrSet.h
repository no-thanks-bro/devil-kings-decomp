#ifndef CSCRSET_H
#define CSCRSET_H

#include "cScrSetMdl.h"

/* The scenery of a room. */
class cScrSet
{
public:
    u8 field_0x000[0x470];
    cScrSetMdl *mdl[0x19C]; /* 0x470 */
};

extern cScrSet *pScrSetWork;

#endif
