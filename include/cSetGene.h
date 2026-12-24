#ifndef CSETGENE_H
#define CSETGENE_H

#include "types.h"

/* Where groups of enemies come from. */
struct SET_GENE_DATA
{
    f32 x; /* 0x00 */
    f32 z; /* 0x04 */
    u8 field_0x08;
    u8 groupId; /* 0x09: which soldiers come (Group_id_tbl) */
    u8 field_0x0a[0x2];
};

class cSetGene
{
public:
    SET_GENE_DATA *Get_SetGeneData_ID(u8 id);
};

extern cSetGene cSetG;

#endif
