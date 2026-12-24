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

class cMdb
{
public:
    cMdb(u32);
    virtual ~cMdb();
    inline cMdb(); /* inline, not written yet */
    virtual void setMdb(u32 mdb) { field_0x00 = (void *)mdb; }
    virtual int getPartsNum() const;
    virtual cMdb *getPartsOffset(int) const;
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
    inline virtual int isWeightedModel() const; /* inline, not written yet */
    inline virtual int isVertexColorModel() const; /* inline, not written yet */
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
