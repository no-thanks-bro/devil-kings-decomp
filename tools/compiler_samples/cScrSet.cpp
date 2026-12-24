//@ createScrSet__7cScrSet createScrSetWait__7cScrSet
#include "sample.h"

class cParts
{
public:
    cParts();
    virtual ~cParts(); /* the pointer to the table: 0x200 */

    u8 field_0x000[0x200];
};

class cObj : public cParts
{
public:
    cObj();
    virtual ~cObj();

    u8 field_0x204[0x60];
    u8 priority; /* 0x264 */
    u8 field_0x265[0x23];
    int hit; /* 0x288 */
    u8 field_0x28C[0x340 - 0x28C];
};

class cMotion2
{
public:
    cMotion2();
    u64 field_0x000[0x1E0 / 8];
};

class cScrSetMdl : public cObj
{
public:
    cScrSetMdl()
    {
        attr = 0x8000000044;
        drawOn = 1;
        priority = 0x80;
        field_0x354 = 0;
        field_0x358 = 0;
        hit = 0;
        field_0x348 = 0;
        field_0x34C = 0;
        field_0x360 = 0;
    }
    virtual ~cScrSetMdl();

    u8 field_0x340[8];
    int field_0x348;
    int field_0x34C;
    int drawOn; /* 0x350 */
    int field_0x354;
    int field_0x358;
    u8 field_0x35C[4];
    int field_0x360;
    u64 attr; /* 0x368 */
};

class cScrSetMdlWait : public cScrSetMdl
{
public:
    cScrSetMdlWait() {}
    virtual ~cScrSetMdlWait();

    cMotion2 motion; /* 0x370 */
};

class cScrSet
{
public:
    cScrSetMdl *createScrSet();
    cScrSetMdlWait *createScrSetWait();
};

cScrSetMdl *cScrSet::createScrSet()
{
    return new (cMemory::HEAP_0, 0, "D:/muhon/prog/cScrSet.cpp", 1857) cScrSetMdl;
}

cScrSetMdlWait *cScrSet::createScrSetWait()
{
    return new (cMemory::HEAP_0, 0, "D:/muhon/prog/cScrSet.cpp", 1871) cScrSetMdlWait;
}
