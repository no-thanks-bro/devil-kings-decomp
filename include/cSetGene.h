#ifndef CSETGENE_H
#define CSETGENE_H

#include "types.h"

/* Where groups of enemies come from. */
struct SET_GENE_DATA
{
    f32 x; /* 0x00 */
    f32 z; /* 0x04 */
};

class cSetGene
{
public:
    SET_GENE_DATA *Get_SetGeneData_ID(u8 id);
};

extern cSetGene cSetG;

#endif
