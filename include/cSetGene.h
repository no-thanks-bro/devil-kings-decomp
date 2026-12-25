#ifndef CSETGENE_H
#define CSETGENE_H

#include "types.h"

/* Where groups of enemies come from. */
struct SET_GENE_DATA
{
    f32 x; /* 0x00 */
    f32 z; /* 0x04 */
    u8 id;      /* 0x08: Get_SetGeneData_ID() */
    u8 groupId; /* 0x09: which soldiers come (Group_id_tbl) */
};

/* The places in one square of the stage. */
struct SET_GENE_BLOCK
{
    u16 num;             /* 0x0 */
    SET_GENE_DATA *data; /* 0x4 */
};

/* The file of a stage; the places follow it. */
struct SET_GENE_FILE
{
    u16 num; /* 0x00: of the places, in the order of their squares */
    u8 field_0x02[0xE]; /* 0x02: not used by any function */
}; /* size 0x10 */

class cSetGene
{
public:
    enum
    {
        BLOCK_LINE_NUM = 60, /* the stage has 60 x 60 squares */
        BLOCK_NUM = BLOCK_LINE_NUM * BLOCK_LINE_NUM,
        /* a square and the ones around it; up = the row before */
        NEAR_UP_LEFT = 0,
        NEAR_UP = 1,
        NEAR_UP_RIGHT = 2,
        NEAR_LEFT = 3,
        NEAR_CENTER = 4,
        NEAR_RIGHT = 5,
        NEAR_DOWN_LEFT = 6,
        NEAR_DOWN = 7,
        NEAR_DOWN_RIGHT = 8,
        NEAR_BLOCK_NUM = 9,
        CLIP_BLOCK_NUM = 27, /* the squares that are drawn */
        FAR_BLOCK_NUM = 3
    };

    cSetGene();
    ~cSetGene();
    void Initialize();
    void Release();
    SET_GENE_BLOCK *Get_SetGeneData(u16 blockNo);
    SET_GENE_BLOCK *Get_SetGeneData(f32 *pos);
    SET_GENE_DATA *Get_SetGeneData_ID(u8 id);
    u16 getBlockNo_pos(f32 x, f32 z);
    /* 1 = there is none for this stage */
    int FileRead();
    /* The square beside the one of pos; dir: NEAR_UP_LEFT to NEAR_DOWN_RIGHT. -1 = outside of the stage. */
    int get_NearBlockNo(f32 *pos, u8 dir);
    /* Looks in the squares around pos, from no on (0 to 8), which counts on. */
    SET_GENE_BLOCK *getGeneData_Block(f32 *pos, u8 &no);
    /* The same, only squares that are drawn, and with something in them. */
    SET_GENE_BLOCK *getGeneData_Block_ClipIn(f32 *pos, u8 &no);
    int check_ClipIn(int blockNo);
    /* The three drawn squares that are farthest from the camera, -1 = none. */
    int *get_FarBlockNo();

    SET_GENE_BLOCK *blockData; /* 0x0: of each square */
    SET_GENE_DATA *geneData;   /* 0x4 */
    u16 geneNum;               /* 0x8 */
}; /* size 0xC */

extern cSetGene cSetG;

#endif
