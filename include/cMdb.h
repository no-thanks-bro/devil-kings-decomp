#ifndef CMDB_H
#define CMDB_H

#include "types.h"
#include "vec.h"

struct _VECTOR3;

struct _VECTOR3
{
    f32 x;
    f32 y;
    f32 z;
};

/* MDB_HEADER::flag */
enum MDB_FLAG
{
    MDB_TWO_WEIGHTS = 0x100,     /* two joints can move a vertex, else three */
    MDB_NO_WEIGHT_BIT = 9,       /* number of the bit: the vertices have no weights */
    MDB_NO_VERTEX_COLOR_BIT = 10 /* number of the bit */
};

/* The start of the file of a model. Its offsets are counted from here. */
struct MDB_HEADER
{
    u32 field_0x00;  /* 0x00: not used by any function */
    u32 parts;       /* 0x04: MDB_PARTS */
    u16 partsNum;    /* 0x08 */
    u16 stripNum;    /* 0x0A */
    u16 field_0x0c;  /* 0x0C: not used by any function */
    u16 combination; /* 0x0E: MDB_COMBINATION, 0 = an ordinary model */
    int flag;        /* 0x10: MDB_FLAG */
    u32 mirrorTbl;   /* 0x14: 0 = none */
    u32 meshTbl;     /* 0x18: MDB_MESH_TBL, 0 = none */
    u32 field_0x1c;  /* 0x1C: not used by any function */
    u32 strip[1];    /* 0x20: stripNum of them: MDB_STRIP */
};

/* A model that is put together from pieces of clothes and armour (pPartsMdlTbl), one of each kind. */
struct MDB_COMBINATION
{
    enum
    {
        KIND_MAX = 20,
        PARTS_NONE = -1
    };

    u8 field_0x000[0x204];    /* 0x000: not used by any function */
    s8 partsNo[32];           /* 0x204: which one of each kind */
    s8 clutNo[32];            /* 0x224: its palette */
    _VECTOR3 transOffset[32]; /* 0x244 */
    _VECTOR3 rotFactor[32];   /* 0x3C4 */
};

/* Only for a model with MDB_HEADER::combination. */
inline MDB_COMBINATION *getCombination(const MDB_HEADER *mdb)
{
    return (MDB_COMBINATION *)(mdb->combination + (u32)mdb);
}

/* The start of the file of such a piece. */
struct PMDL_HEADER
{
    u32 field_0x00;     /* 0x00: not used by any function */
    u8 stripNum;        /* 0x04 */
    u8 field_0x05[7];   /* 0x05: not used by any function */
    u32 stripTbl;       /* 0x0C: the offsets of its strips */
    u32 refBone;        /* 0x10: PMDL_REF_BONE */

    u32 getStrip(int no) const { return (u32)this + ((u32 *)(stripTbl + (u32)this))[no]; }
};

/* The joints of the whole model that move the piece. */
struct PMDL_REF_BONE
{
    int num;
    u8 no[1];
};

/* A joint as the file of a model has it. */
struct MDB_PARTS
{
    f32 pos[3];
    int parentNo; /* 0x0C: counted from 0; below 0 = the model itself */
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
    u32 num; /* of the entries in mesh */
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
    virtual void setMdb(u32 mdb) { header = (MDB_HEADER *)mdb; }
    virtual int getPartsNum() const;
    virtual MDB_PARTS getPartsOffset(int) const;
    virtual int getPartsKindByStripNo(int) const;
    virtual int getStripNum() const;
    virtual int getStripPtr(int) const;
    virtual int getStripAddr(int);
    virtual PMDL_HEADER *getPMdlHeaderPointerbyStripNo(int) const;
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
    virtual int isWeightedModel() const { return !(header->flag >> MDB_NO_WEIGHT_BIT & 1); }
    virtual int isVertexColorModel() const { return !(header->flag >> MDB_NO_VERTEX_COLOR_BIT & 1); }
    virtual bool isExistModel() const { return header != 0; }
    virtual int isExistModel_b() const
    {
        isExistModel();
        return 1;
    }
    virtual int isExistMeshTbl() const;
    virtual int getMeshTblPtr() const;
    virtual int getNumRefWeight() const { return header->flag & MDB_TWO_WEIGHTS ? 2 : 3; }
    virtual void FLAG_ON(u8 *flag, int no) { flag[no >> 3] |= 0x80 >> (no & 7); }
    virtual void FLAG_OFF(u8 *flag, int no) { flag[no >> 3] &= ~(0x80 >> (no & 7)); }
    virtual int FLAG_CK(u8 *flag, int no) const { return (flag[no >> 3] & (0x80 >> (no & 7))) != 0; }
    virtual void FLAG_XOR(u8 *flag, int no) { flag[no >> 3] ^= 0x80 >> (no & 7); }

    MDB_HEADER *header;     /* 0x000: the file of the model */
    /* 0x004: virtual table */
    /* size 0x8 or more */
};

#endif
