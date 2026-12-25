/* A joint of a model. */
#include "cParts.h"
#include "cMemory.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "vec.h"

#define SOURCE_FILE "D:/muhon/prog/cParts.cpp"

cParts::cParts()
{
    child = NULL;
    parent = NULL;
    cloth = NULL;
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 1.0f;
    scale[3] = 1.0f;
    capVu0UnitVector(pos);
    capVu0UnitVector(ang);
    sceVu0UnitMatrix(localMat[0]);
    sceVu0UnitMatrix(localMat[1]);
    sceVu0UnitMatrix(modelMat);
    sceVu0UnitMatrix(worldMat[0]);
    sceVu0UnitMatrix(worldMat[1]);
    sceVu0UnitMatrix(bindMat);
    sceVu0UnitMatrix(skinMat);
}

void cParts::Init()
{
    scale[0] = 1.0f;
    scale[1] = 1.0f;
    scale[2] = 1.0f;
    scale[3] = 1.0f;
    capVu0UnitVector(pos);
    capVu0UnitVector(ang);
    sceVu0UnitMatrix(localMat[0]);
    sceVu0UnitMatrix(localMat[1]);
    sceVu0UnitMatrix(modelMat);
    sceVu0UnitMatrix(worldMat[0]);
    sceVu0UnitMatrix(worldMat[1]);
    sceVu0UnitMatrix(bindMat);
    sceVu0UnitMatrix(skinMat);
}

cParts::~cParts()
{
    if (cloth) {
        Memory.set_heapKindCheckFlag(1);
        Memory.freeHeapKindCheck(cloth, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 91);
        Memory.set_heapKindCheckFlag(0);
        delete cloth;
    }
}
