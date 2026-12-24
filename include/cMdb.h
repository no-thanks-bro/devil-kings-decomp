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

/* A strip of triangles. Its offsets are counted from its own start. */
struct MDB_STRIP
{
    u32 vertex;    /* 0x00 */
    u32 normal;    /* 0x04 */
    u32 st;        /* 0x08 */
    u32 color;     /* 0x0C: 0 = none */
    u32 weight;    /* 0x10 */
    u16 vertexNum; /* 0x14 */
    u8 textureNo;  /* 0x16 */
    u8 refMeshNo;  /* 0x17: MDB_MESH_TBL::mesh */
};

/* The joints that move each strip. boneNo is counted from the start of the table. */
struct MDB_MESH_TBL
{
    u32 num; /* GUESS */
    struct
    {
        u32 boneNo;
        u8 boneNum;
    } mesh[1];
};

/* GUESS: the name. What reads a strip. */
class cMdbStrip
{
public:
    cMdbStrip(MDB_STRIP *a) { strip = a; }
    ~cMdbStrip() {}
    u32 getVertexPtr() const { return strip->vertex + (u32)strip; }
    u32 getNormalPtr() const { return strip->normal + (u32)strip; }
    u32 getStPtr() const { return strip->st + (u32)strip; }
    u32 getColorPtr() const { return strip->color ? strip->color + (u32)strip : 0; }
    u32 getWeightPtr() const { return strip->weight + (u32)strip; }
    u32 getVertexNum() const { return strip->vertexNum; }
    int getTextureNo() const { return strip->textureNo; }
    int getRefMeshNo() const { return strip->refMeshNo; }
    /* How many tags send a part of it. */
    int getPacketSize() const
    {
        int size = 3;
        if (strip->vertex)
            size++;
        if (strip->normal)
            size++;
        if (strip->st)
            size++;
        if (strip->weight)
            size++;
        if (strip->color)
            size++;
        return size + 1;
    }

    MDB_STRIP *strip;
};

class cMdb
{
public:
    cMdb(u32);
    virtual ~cMdb();
    cMdb() {}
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
    virtual int getNumRefWeight() const { return ((MDB_HEADER *)field_0x00)->flag & 0x100 ? 2 : 3; }
    inline virtual void FLAG_ON(u8 *, int); /* inline, not written yet */
    inline virtual void FLAG_OFF(u8 *, int); /* inline, not written yet */
    inline virtual int FLAG_CK(u8 *, int) const; /* inline, not written yet */
    inline virtual void FLAG_XOR(u8 *, int); /* inline, not written yet */

    void *field_0x00; /* 0x000 */
    /* 0x004: virtual table */
    /* size 0x8 or more */
};

#endif
