/* The spawn points of a stage, from its file, and the grid cells in which they are. */
#include "cSetGene.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cGame.h"
#include "cMemory.h"
#include "cRoom.h"
#include "cScroll.h"
#include "hdd.h"
#include "libc.h"

#define SOURCE_FILE "D:/muhon/prog/cSetGene.cpp"

cSetGene cSetG;

cSetGene::cSetGene()
{
}

cSetGene::~cSetGene()
{
}

void cSetGene::Initialize()
{
    blockData = NULL;
    FileRead();
}

void cSetGene::Release()
{
    if (blockData != NULL) {
        Memory.freeHeap(blockData, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 62);
        blockData = NULL;
    }
    if (geneData != NULL) {
        Memory.freeHeap(geneData, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 67);
        geneData = NULL;
    }
}

SET_GENE_BLOCK *cSetGene::Get_SetGeneData(u16 blockNo)
{
    if (blockData == NULL)
        return NULL;
    return &blockData[blockNo];
}

SET_GENE_BLOCK *cSetGene::Get_SetGeneData(f32 *pos)
{
    return Get_SetGeneData(getBlockNo_pos(pos[0], pos[2]));
}

SET_GENE_DATA *cSetGene::Get_SetGeneData_ID(u8 id)
{
    for (int i = 0; i < geneNum; i++) {
        if (geneData[i].id == id)
            return &geneData[i];
    }
    return NULL;
}

u16 cSetGene::getBlockNo_pos(f32 x, f32 z)
{
    u16 blockZ = (int)(z / BLOCK_SIZE);
    u16 blockX = (int)(x / BLOCK_SIZE);
    u16 blockNo = blockX + blockZ * BLOCK_LINE_NUM;

    return blockNo;
}

int cSetGene::FileRead()
{
    SET_GENE_FILE *file = NULL;
    u16 roomNo = Game.get_roomNo();

    if (roomNo < STAGE_TEST)
        file = (SET_GENE_FILE *)FileReadAlloc(roomNo + FILE_SET_GENE, cMemory::HEAP_DEFAULT, NULL);
    if (file == NULL)
        return 1;

    SET_GENE_DATA *gene = (SET_GENE_DATA *)(file + 1);
    s16 oldNo = -1;

    geneNum = file->num;
    geneData = (SET_GENE_DATA *)Memory.allocHeap(file->num * sizeof(SET_GENE_DATA), cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 167);
    memcpy(geneData, gene, file->num * sizeof(SET_GENE_DATA));
    blockData = (SET_GENE_BLOCK *)Memory.allocHeap(BLOCK_NUM * sizeof(SET_GENE_BLOCK), cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 180);
    for (int i = 0; i < file->num; i++) {
        int blockNo = getBlockNo_pos(gene[i].x, gene[i].z);

        blockData[blockNo].num++;
        if (blockNo != oldNo) {
            oldNo = blockNo;
            blockData[blockNo].data = &geneData[i];
        }
    }
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 208);
    return 0;
}

int cSetGene::get_NearBlockNo(f32 *pos, u8 dir)
{
    int x = (int)(pos[0] / BLOCK_SIZE);
    int z = (int)(pos[2] / BLOCK_SIZE);

    switch (dir) {
    case NEAR_UP_LEFT:
        if (x - 1 < 0 || z - 1 < 0)
            return -1;
        x--;
        z--;
        break;
    case NEAR_UP:
        if (z - 1 < 0)
            return -1;
        z--;
        break;
    case NEAR_UP_RIGHT:
        if (x + 1 >= BLOCK_LINE_NUM || z - 1 < 0)
            return -1;
        x++;
        z--;
        break;
    case NEAR_LEFT:
        if (x - 1 < 0)
            return -1;
        x--;
        break;
    case NEAR_CENTER:
        break;
    case NEAR_RIGHT:
        if (x + 1 >= BLOCK_LINE_NUM)
            return -1;
        x++;
        break;
    case NEAR_DOWN_LEFT:
        if (x - 1 < 0 || z + 1 >= BLOCK_LINE_NUM)
            return -1;
        x--;
        z++;
        break;
    case NEAR_DOWN:
        if (z + 1 >= BLOCK_LINE_NUM)
            return -1;
        z++;
        break;
    case NEAR_DOWN_RIGHT:
        if (x + 1 >= BLOCK_LINE_NUM || z + 1 >= BLOCK_LINE_NUM)
            return -1;
        x++;
        z++;
        break;
    }
    return z * BLOCK_LINE_NUM + x;
}

SET_GENE_BLOCK *cSetGene::getGeneData_Block(f32 *pos, u8 &no)
{
    u8 dirTbl[NEAR_BLOCK_NUM] = {
        NEAR_CENTER, NEAR_UP_LEFT, NEAR_UP, NEAR_UP_RIGHT, NEAR_LEFT, NEAR_RIGHT, NEAR_DOWN_LEFT, NEAR_DOWN, NEAR_DOWN_RIGHT
    };
    SET_GENE_BLOCK *gene = NULL;

    while (gene == NULL && no < NEAR_BLOCK_NUM) {
        gene = Get_SetGeneData(get_NearBlockNo(pos, dirTbl[no]));
        no++;
    }
    return gene;
}

SET_GENE_BLOCK *cSetGene::getGeneData_Block_ClipIn(f32 *pos, u8 &no)
{
    u8 dirTbl[NEAR_BLOCK_NUM] = {
        NEAR_CENTER, NEAR_UP_LEFT, NEAR_UP, NEAR_UP_RIGHT, NEAR_LEFT, NEAR_RIGHT, NEAR_DOWN_LEFT, NEAR_DOWN, NEAR_DOWN_RIGHT
    };
    SET_GENE_BLOCK *gene = NULL;

    for (; no < NEAR_BLOCK_NUM; no++) {
        int blockNo = get_NearBlockNo(pos, dirTbl[no]);

        if (check_ClipIn(blockNo))
            gene = Get_SetGeneData(blockNo);
        if (gene != NULL && gene->num != 0)
            return gene;
    }
    return gene;
}

int cSetGene::check_ClipIn(int blockNo)
{
    VEC camPos;

    copyVec(camPos, CamWork.get_pos());
    int x = (int)(camPos[0] / BLOCK_SIZE);
    int z = (int)(camPos[2] / BLOCK_SIZE);
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (g_rScr->GetDrawBlockIndexByIndex(i, x, z) == blockNo)
            return 1;
    }
    return 0;
}

int *cSetGene::get_FarBlockNo()
{
    static u32 farDistance[FAR_BLOCK_NUM];
    static int farBlockNo[FAR_BLOCK_NUM];
    VEC camPos;
    int i;

    for (i = 0; i < FAR_BLOCK_NUM; i++) {
        farDistance[i] = 0;
        farBlockNo[i] = -1;
    }
    copyVec(camPos, CamWork.get_pos());
    u32 x = (u32)(camPos[0] / BLOCK_SIZE);
    u32 z = (u32)(camPos[2] / BLOCK_SIZE);
    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        int blockNo = g_rScr->GetDrawBlockIndexByIndex(i, x, z);

        if (blockNo >= 0) {
            int distX = x - blockNo % BLOCK_LINE_NUM;
            int distZ = z - blockNo / BLOCK_LINE_NUM;
            u32 distance = distX * distX + distZ * distZ;

            if (farDistance[2] < distance) {
                if (farDistance[1] < distance) {
                    if (farDistance[0] < distance) {
                        farBlockNo[2] = farBlockNo[1];
                        farBlockNo[1] = farBlockNo[0];
                        farBlockNo[0] = blockNo;
                        farDistance[2] = farDistance[1];
                        farDistance[1] = farDistance[0];
                        farDistance[0] = distance;
                    } else {
                        farBlockNo[2] = farBlockNo[1];
                        farBlockNo[1] = blockNo;
                        farDistance[2] = farDistance[1];
                        farDistance[1] = distance;
                    }
                } else {
                    farBlockNo[2] = blockNo;
                    farDistance[2] = distance;
                }
            }
        }
    }
    return farBlockNo;
}
