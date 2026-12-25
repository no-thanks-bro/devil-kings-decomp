/* Creates the joints of a model from its file, or resets those of an existing model to the values of the file. */
#include "cObj.h"
#include "_model.h"
#include "caplib.h"
#include "cMdb.h"
#include "cMemory.h"
#include "cParts.h"

#define SOURCE_FILE "D:/muhon/prog/_model.cpp"

void createPartsList_Mdb(cObj *obj, u32 mdb, int num)
{
    cMdb model(mdb);
    obj->numParts = model.getPartsNum();
    int partsNum = num ? num : obj->numParts;

    cParts *last = obj;
    for (int i = 0; i < partsNum; i++) {
        last->child = new (cMemory::HEAP_PARTS, 0, SOURCE_FILE, 39) cParts;
        last = last->child;
    }

    cParts *parts = obj->child;
    for (int i = 0; i < obj->numParts; i++) {
        MDB_PARTS offset = model.getPartsOffset(i);
        parts->pos[0] = offset.pos[0];
        parts->pos[1] = offset.pos[1];
        parts->pos[2] = offset.pos[2];
        if (offset.parentNo < 0)
            parts->setParent(obj);
        else
            parts->setParent(obj->getPartsPtr(offset.parentNo));
        parts = parts->child;
    }

    cParts *joint = obj->child;
    for (int i = 0; i < obj->numParts; i++, joint = joint->child) {
        MTX rot;
        MTX trans;

        sceVu0UnitMatrix(rot);
        sceVu0UnitMatrix(trans);
        capVu0MakeRotMatrix(rot, joint->ang, ROT_ORDER_XYZ);
        capVu0MakeTransMatrix(trans, joint->pos);
        capVu0MulMatrix2(joint->getLMat2(), trans, rot);
        capVu0MulMatrix2(joint->get_oldLMat(), trans, rot);
        cParts *parent = joint->parent;
        if (parent)
            capVu0MulMatrix2(joint->modelMat, parent->modelMat, joint->getLMat2());
        else
            copyMtx(joint->modelMat, joint->getLMat2());
        joint->bindMat[3][0] = -joint->modelMat[3][0];
        joint->bindMat[3][1] = -joint->modelMat[3][1];
        joint->bindMat[3][2] = -joint->modelMat[3][2];
    }
}

void copyPartsList_Mdb(cObj *obj, u32 mdb)
{
    cMdb model(mdb);

    cParts *parts = obj->child;
    for (int i = 0; i < obj->numParts; i++) {
        MDB_PARTS offset = model.getPartsOffset(i);
        parts->Init();
        parts->pos[0] = offset.pos[0];
        parts->pos[1] = offset.pos[1];
        parts->pos[2] = offset.pos[2];
        if (offset.parentNo < 0)
            parts->setParent(obj);
        else
            parts->setParent(obj->getPartsPtr(offset.parentNo));
        parts = parts->child;
    }

    cParts *joint = obj->child;
    for (int i = 0; i < obj->numParts; i++, joint = joint->child) {
        MTX rot;
        MTX trans;

        sceVu0UnitMatrix(rot);
        sceVu0UnitMatrix(trans);
        capVu0MakeRotMatrix(rot, joint->ang, ROT_ORDER_XYZ);
        capVu0MakeTransMatrix(trans, joint->pos);
        capVu0MulMatrix2(joint->getLMat2(), trans, rot);
        capVu0MulMatrix2(joint->get_oldLMat(), trans, rot);
        cParts *parent = joint->parent;
        if (parent)
            capVu0MulMatrix2(joint->modelMat, parent->modelMat, joint->getLMat2());
        else
            copyMtx(joint->modelMat, joint->getLMat2());
        joint->bindMat[3][0] = -joint->modelMat[3][0];
        joint->bindMat[3][1] = -joint->modelMat[3][1];
        joint->bindMat[3][2] = -joint->modelMat[3][2];
    }
}
