#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cInstanceParts.h"
#include "cOriginParts.h"
#include "include_asm.h"

s8 clutOffset[16] = { 0, 2, 4, 6, 1, 3, 5, 7, 8, 10, 12, 14, 9, 11, 13, 15 };

cInstanceParts::cInstanceParts()
{
    Init();
}

void cInstanceParts::Init()
{
    obj = NULL;
    originParts = NULL;
}

int cInstanceParts::GetClutNo()
{
    return clutOffset[obj->GetClutNo()];
}

INCLUDE_ASM(PrepareTrans__14cInstancePartsPA3_A3_fP6G_MATS);
