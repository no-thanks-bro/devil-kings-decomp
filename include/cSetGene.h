#ifndef CSETGENE_H
#define CSETGENE_H

#include "types.h"

struct SET_GENE_DATA;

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
    cSetGene();
    ~cSetGene();
    void Initialize();
    void Release();
    int Get_SetGeneData(u16);
    void Get_SetGeneData(f32 *); /* return type ? */
    SET_GENE_DATA *Get_SetGeneData_ID(u8 id);
    int getBlockNo_pos(f32, f32);
    int FileRead();
    int get_NearBlockNo(f32 *, u8);
    int getGeneData_Block(f32 *, u8 &);
    int getGeneData_Block_ClipIn(f32 *, u8 &);
    int check_ClipIn(int);
    int get_FarBlockNo();

    int field_0x00;     /* 0x000 */
    void *field_0x04;   /* 0x004 ? */
    u16 field_0x08;     /* 0x008 */
    u8 field_0x0a[0x2]; /* 0x00A */
    /* size 0xC or more */
};

extern cSetGene cSetG;

#endif
