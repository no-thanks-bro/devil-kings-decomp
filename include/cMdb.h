#ifndef CMDB_H
#define CMDB_H

#include "types.h"
#include "vec.h"

struct _PLAYER_PARAM;
struct _VECTOR3;

struct _VECTOR3
{
    VEC field_0x00; /* 0x000 ? */
    /* size 0x10 or more */
};

/* The start of the file of a model. */
struct MDB_HEADER
{
    u32 field_0x00[4];
    int flag; /* 0x10 */
};

/* A joint as the file of a model has it. */
struct MDB_PARTS
{
    f32 pos[3];
    int parentNo; /* 0x0C: counted from 1; below 0 = the model itself. GUESS */
};

class cMdb
{
public:
    cMdb(u32);
    virtual ~cMdb();
    inline cMdb(); /* inline, not written yet */
    virtual void setMdb(u32 mdb) { field_0x00 = (void *)mdb; }
    virtual int getPartsNum() const;
    virtual MDB_PARTS getPartsOffset(int) const;
    virtual int getPartsKindByStripNo(int) const;
    virtual int getStripNum() const;
    virtual int getStripPtr(int) const;
    virtual int getStripAddr(int);
    virtual _PLAYER_PARAM *getPMdlHeaderPointerbyStripNo(int) const;
    virtual int getRefBoneNo(int, int) const;
    virtual int getNumRefBone(int) const;
    virtual int IsCombinationModel();
    virtual void setPartsNo(int, s8);
    virtual int getPartsNo(int) const;
    virtual void setClutNo(s8, s8);
    virtual int getClutNo(int) const;
    virtual int getClutNo_Direct(int) const;
    virtual void setClutNo_Direct(s8, s8);
    virtual int RecalcNumStrip();
    virtual int getTexOffset(int);
    virtual void setTransOffset(int, _VECTOR3 *);
    virtual void setRotFactor(int, _VECTOR3 *);
    virtual int getTransOffset(int) const;
    virtual int getRotFactor(int) const;
    virtual int getMirrorTblPtr() const;
    virtual int getMirrorPartsNo(int) const;
    virtual int isWeightedModel() const { return !(((MDB_HEADER *)field_0x00)->flag >> 9 & 1); }
    virtual int isVertexColorModel() const { return !(((MDB_HEADER *)field_0x00)->flag >> 10 & 1); }
    virtual bool isExistModel() const { return field_0x00 != 0; }
    inline virtual int isExistModel_b() const; /* inline, not written yet */
    virtual int isExistMeshTbl() const;
    virtual int getMeshTblPtr() const;
    inline virtual int getNumRefWeight() const; /* inline, not written yet */
    inline virtual void FLAG_ON(u8 *, int); /* inline, not written yet */
    inline virtual void FLAG_OFF(u8 *, int); /* inline, not written yet */
    inline virtual int FLAG_CK(u8 *, int) const; /* inline, not written yet */
    inline virtual void FLAG_XOR(u8 *, int); /* inline, not written yet */

    void *field_0x00; /* 0x000 */
    /* 0x004: virtual table */
    /* size 0x8 or more */
};

#endif
