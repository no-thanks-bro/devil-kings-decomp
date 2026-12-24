#include "cObj.h"
#include "cEnemy.h"
#include "cEmCtrl.h"
#include "cMdb.h"
#include "cInstanceParts.h"
#include "cPartsMangager.h"

#define HEADER ((MDB_HEADER *)field_0x00)

cMdb::cMdb(u32 mdb)
{
    field_0x00 = (void *)mdb;
}

cMdb::~cMdb()
{
}

int cMdb::getPartsNum() const
{
    return HEADER->partsNum;
}

MDB_PARTS cMdb::getPartsOffset(int no) const
{
    return ((MDB_PARTS *)(HEADER->parts + (u32)field_0x00))[no];
}

int cMdb::getStripNum() const
{
    return HEADER->stripNum;
}

int cMdb::IsCombinationModel()
{
    isExistModel_b();
    return HEADER->combination != 0;
}

void cMdb::setPartsNo(int kind, s8 no)
{
    if (HEADER->combination)
        getCombination(HEADER)->partsNo[kind] = no;
}

int cMdb::getPartsNo(int kind) const
{
    if (HEADER->combination == 0)
        return 0;
    return getCombination(HEADER)->partsNo[kind];
}

void cMdb::setClutNo(s8 kind, s8 no)
{
    if (HEADER->combination)
        getCombination(HEADER)->clutNo[kind] = no;
}

int cMdb::getClutNo(int kind) const
{
    if (HEADER->combination == 0)
        return 0;
    return clutOffset[getCombination(HEADER)->clutNo[kind]];
}

int cMdb::getClutNo_Direct(int kind) const
{
    if (HEADER->combination == 0)
        return 0;
    return getCombination(HEADER)->clutNo[kind];
}

void cMdb::setClutNo_Direct(s8 kind, s8 no)
{
    if (HEADER->combination)
        getCombination(HEADER)->clutNo[kind] = no;
}

void cMdb::setTransOffset(int kind, _VECTOR3 *offset)
{
    if (HEADER->combination) {
        MDB_COMBINATION *combination = getCombination(HEADER);
        combination->transOffset[kind].x = offset->x;
        combination->transOffset[kind].y = offset->y;
        combination->transOffset[kind].z = offset->z;
    }
}

int cMdb::getTransOffset(int kind) const
{
    if (HEADER->combination == 0)
        return 0;
    return (int)&getCombination(HEADER)->transOffset[kind];
}

void cMdb::setRotFactor(int kind, _VECTOR3 *factor)
{
    if (HEADER->combination) {
        MDB_COMBINATION *combination = getCombination(HEADER);
        combination->rotFactor[kind].x = factor->x;
        combination->rotFactor[kind].y = factor->y;
        combination->rotFactor[kind].z = factor->z;
    }
}

int cMdb::getRotFactor(int kind) const
{
    if (HEADER->combination == 0)
        return 0;
    return (int)&getCombination(HEADER)->rotFactor[kind];
}

/* Counts the strips of all pieces anew. */
int cMdb::RecalcNumStrip()
{
    u16 num = 0;

    if (HEADER->combination) {
        for (int kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            PMDL_HEADER *parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            num += parts->stripNum;
        }
        HEADER->stripNum = num;
    }
    return num;
}

int cMdb::getTexOffset(int stripNo)
{
    if (HEADER->combination == 0)
        return 0;
    cMdbStrip strip((MDB_STRIP *)getStripPtr(stripNo));
    return strip.getTextureNo();
}

/* The kind of the piece that has the strip. */
int cMdb::getPartsKindByStripNo(int stripNo) const
{
    int num = 0;
    cMdbStrip strip((MDB_STRIP *)field_0x00);
    s8 kind = 0;

    if (HEADER->combination) {
        for (kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            PMDL_HEADER *parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            for (u8 i = 0; i < parts->stripNum; i++) {
                if (num == stripNo) {
                    strip.strip = (MDB_STRIP *)parts->getStrip(i);
                    goto end; /* FAKE: goto, with a return the end of the function comes out twice */
                }
                num++;
            }
        }
    }
end:
    return kind;
}

int cMdb::getStripPtr(int stripNo) const
{
    int num = 0;
    cMdbStrip strip((MDB_STRIP *)field_0x00);

    if (HEADER->combination) {
        for (int kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            PMDL_HEADER *parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            for (u8 i = 0; i < parts->stripNum; i++) {
                if (num == stripNo) {
                    strip.strip = (MDB_STRIP *)parts->getStrip(i);
                    goto end; /* FAKE: goto, with a return the end of the function comes out twice */
                }
                num++;
            }
        }
    } else {
        strip.strip = (MDB_STRIP *)(HEADER->strip[stripNo] + (u32)field_0x00);
    }
end:
    return (int)strip.strip;
}

/* The same as getStripPtr(), but 0 when there is none. */
int cMdb::getStripAddr(int stripNo)
{
    int num = 0;
    u32 addr = 0;

    if (HEADER->combination) {
        for (int kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            PMDL_HEADER *parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            for (u8 i = 0; i < parts->stripNum; i++) {
                if (num == stripNo) {
                    addr = parts->getStrip(i);
                    goto end; /* FAKE: goto, with a return the end of the function comes out twice */
                }
                num++;
            }
        }
    } else {
        addr = HEADER->strip[stripNo] + (u32)field_0x00;
    }
end:
    return addr;
}

int cMdb::getMirrorTblPtr() const
{
    if (HEADER->mirrorTbl == 0)
        return 0;
    return HEADER->mirrorTbl + (u32)field_0x00;
}

int cMdb::getMirrorPartsNo(int no) const
{
    return *(int *)(HEADER->mirrorTbl + (u32)field_0x00 + no);
}

int cMdb::getMeshTblPtr() const
{
    return HEADER->meshTbl ? HEADER->meshTbl + (u32)field_0x00 : 0;
}

int cMdb::isExistMeshTbl() const
{
    return HEADER->meshTbl != 0;
}

/* The piece that has the strip. */
PMDL_HEADER *cMdb::getPMdlHeaderPointerbyStripNo(int stripNo) const
{
    PMDL_HEADER *parts = NULL;
    int num = 0;
    s8 kind = 0;
    cMdbStrip strip((MDB_STRIP *)field_0x00);

    if (HEADER->combination) {
        for (kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            for (u8 i = 0; i < parts->stripNum; i++) {
                if (num == stripNo) {
                    strip.strip = (MDB_STRIP *)parts->getStrip(i);
                    goto end; /* FAKE: goto, with a return the end of the function comes out twice */
                }
                num++;
            }
        }
    }
end:
    return parts;
}

int cMdb::getRefBoneNo(int stripNo, int no) const
{
    PMDL_HEADER *parts = getPMdlHeaderPointerbyStripNo(stripNo);
    return ((PMDL_REF_BONE *)((u32)parts + parts->refBone))->no[no];
}

int cMdb::getNumRefBone(int stripNo) const
{
    PMDL_HEADER *parts = getPMdlHeaderPointerbyStripNo(stripNo);
    return ((PMDL_REF_BONE *)((u32)parts + parts->refBone))->num;
}
