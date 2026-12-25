/* Reads a model file: its joints, its strips of triangles, and the pieces of clothes and armour from which some models
   are assembled. */
#include "cObj.h"
#include "cEnemy.h"
#include "cEmCtrl.h"
#include "cMdb.h"
#include "cInstanceParts.h"
#include "cPartsMangager.h"

cMdb::cMdb(u32 mdb)
{
    header = (MDB_HEADER *)mdb;
}

cMdb::~cMdb()
{
}

int cMdb::getPartsNum() const
{
    return header->partsNum;
}

MDB_PARTS cMdb::getPartsOffset(int no) const
{
    return ((MDB_PARTS *)(header->parts + (u32)header))[no];
}

int cMdb::getStripNum() const
{
    return header->stripNum;
}

int cMdb::IsCombinationModel()
{
    isExistModel_b();
    return header->combination != 0;
}

void cMdb::setPartsNo(int kind, s8 no)
{
    if (header->combination)
        getCombination(header)->partsNo[kind] = no;
}

int cMdb::getPartsNo(int kind) const
{
    if (header->combination == 0)
        return 0;
    return getCombination(header)->partsNo[kind];
}

void cMdb::setClutNo(s8 kind, s8 no)
{
    if (header->combination)
        getCombination(header)->clutNo[kind] = no;
}

int cMdb::getClutNo(int kind) const
{
    if (header->combination == 0)
        return 0;
    return clutOffset[getCombination(header)->clutNo[kind]];
}

int cMdb::getClutNo_Direct(int kind) const
{
    if (header->combination == 0)
        return 0;
    return getCombination(header)->clutNo[kind];
}

void cMdb::setClutNo_Direct(s8 kind, s8 no)
{
    if (header->combination)
        getCombination(header)->clutNo[kind] = no;
}

void cMdb::setTransOffset(int kind, _VECTOR3 *offset)
{
    if (header->combination) {
        MDB_COMBINATION *combination = getCombination(header);
        combination->transOffset[kind].x = offset->x;
        combination->transOffset[kind].y = offset->y;
        combination->transOffset[kind].z = offset->z;
    }
}

int cMdb::getTransOffset(int kind) const
{
    if (header->combination == 0)
        return 0;
    return (int)&getCombination(header)->transOffset[kind];
}

void cMdb::setRotFactor(int kind, _VECTOR3 *factor)
{
    if (header->combination) {
        MDB_COMBINATION *combination = getCombination(header);
        combination->rotFactor[kind].x = factor->x;
        combination->rotFactor[kind].y = factor->y;
        combination->rotFactor[kind].z = factor->z;
    }
}

int cMdb::getRotFactor(int kind) const
{
    if (header->combination == 0)
        return 0;
    return (int)&getCombination(header)->rotFactor[kind];
}

/* Counts the strips of all pieces of a combined model again; for any other model it returns 0. */
int cMdb::RecalcNumStrip()
{
    u16 num = 0;

    if (header->combination) {
        for (int kind = 0; kind < MDB_COMBINATION::KIND_MAX; kind++) {
            int no = getPartsNo(kind);
            if (no == MDB_COMBINATION::PARTS_NONE)
                continue;
            PMDL_HEADER *parts = (PMDL_HEADER *)pPartsMdlTbl[kind][no];
            if (parts == NULL)
                continue;
            num += parts->stripNum;
        }
        header->stripNum = num;
    }
    return num;
}

int cMdb::getTexOffset(int stripNo)
{
    if (header->combination == 0)
        return 0;
    cMdbStrip strip((MDB_STRIP *)getStripPtr(stripNo));
    return strip.getTextureNo();
}

/* Returns the kind of the piece that contains the strip. */
int cMdb::getPartsKindByStripNo(int stripNo) const
{
    int num = 0;
    cMdbStrip strip((MDB_STRIP *)header);
    s8 kind = 0;

    if (header->combination) {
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
                    goto end; /* found: leaves both loops */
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
    cMdbStrip strip((MDB_STRIP *)header);

    if (header->combination) {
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
                    goto end; /* found: leaves both loops */
                }
                num++;
            }
        }
    } else {
        strip.strip = (MDB_STRIP *)(header->strip[stripNo] + (u32)header);
    }
end:
    return (int)strip.strip;
}

/* As getStripPtr(), but returns 0 if a combined model has no such strip. */
int cMdb::getStripAddr(int stripNo)
{
    int num = 0;
    u32 addr = 0;

    if (header->combination) {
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
                    goto end; /* found: leaves both loops */
                }
                num++;
            }
        }
    } else {
        addr = header->strip[stripNo] + (u32)header;
    }
end:
    return addr;
}

int cMdb::getMirrorTblPtr() const
{
    if (header->mirrorTbl == 0)
        return 0;
    return header->mirrorTbl + (u32)header;
}

int cMdb::getMirrorPartsNo(int no) const
{
    return *(int *)(header->mirrorTbl + (u32)header + no);
}

int cMdb::getMeshTblPtr() const
{
    return header->meshTbl ? header->meshTbl + (u32)header : 0;
}

int cMdb::isExistMeshTbl() const
{
    return header->meshTbl != 0;
}

/* Returns the piece that contains the strip. */
PMDL_HEADER *cMdb::getPMdlHeaderPointerbyStripNo(int stripNo) const
{
    PMDL_HEADER *parts = NULL;
    int num = 0;
    s8 kind = 0;
    cMdbStrip strip((MDB_STRIP *)header);

    if (header->combination) {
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
                    goto end; /* found: leaves both loops */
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
