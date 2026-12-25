/* The base class of a mode of the program (a menu or a battle), and the files with the images of a screen. */
#include "cIdBase.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEffSys.h"
#include "cIdDrawManager.h"
#include "cIdStrManager.h"
#include "cMemory.h"
#include "cSndSE.h"
#include "hdd.h"
#include "libc.h"
#include "sub_mori.h"

#define SOURCE_FILE "D:/muhon/prog/cIdBase.cpp"

cIdBase::cIdBase()
{
}

cIdBase::~cIdBase()
{
}

void cIdBase::init()
{
}

void cIdBase::main()
{
}

void cIdBase::release()
{
}

void cIdBase::playSE(u32 no, int kind)
{
    SndSE.seReq2D(seBankNo, no, kind);
}

/* pos: in pixels of a screen of 512 x 448 */
void cIdBase::playEffectID(u32 no, f32 *pos, s8 priority, u32 kind)
{
    VEC effPos;
    copyVec(effPos, pos);
    effPos[1] *= 0.5f;
    effPos[2] = 0.0f;
    effPos[3] = 0.0f;
    effect_sys.emi_set_cockpit(no, effPos, NULL, NULL, NULL, priority, 0, (cEFF_SYSTEM::EFF_KIND)kind, 0, 0);
}

void cIdBase::hideEffectID(u32 no, u32 kind)
{
    effect_sys.eff_disp(0, no, kind, NULL, NULL);
}

void cIdBase::resumeEffectID(u32 no, u32 kind)
{
    effect_sys.eff_disp(1, no, kind, NULL, NULL);
}

void cIdBase::deleteEffectID(u32 no, u32 kind)
{
    effect_sys.eff_del(no, kind, NULL, NULL, 0);
}

void cIdBase::trans()
{
    grIdDrawManager->Trans();
}

void cIdBase::commonInit()
{
    grIdDrawManager->Reset();
}

void cIdBase::commonMove()
{
}

void cIdBase::commonRelease()
{
    grIdStrManager->ReleaseTextureALL();
}

int IDSave_LoadOpen(int fileNo, void **file)
{
    *file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    return *file != NULL;
}

void IDSave_LoadClose(void **file)
{
    Memory.freeHeap(*file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 369);
}

int IDSave_ReadIDPartsData(void *file, u8 no, void *poly, u8 polyNum, void *work, int workSize)
{
    IDPARTS_HEADER *header = (IDPARTS_HEADER *)file;
    if (!file) {
        return 0;
    }

    IDPARTS_ENTRY *table = (IDPARTS_ENTRY *)GetPtrAddOffset(file, sizeof(IDPARTS_HEADER));
    if (no >= header->num) {
        return 0;
    }

    u32 num = polyNum < table[no].polyNum ? polyNum : table[no].polyNum;
    memcpy(poly, GetPtrAddOffset(file, table[no].polyOffset), num * sizeof(PolyData));

    if (workSize >= table[no].workSize) {
        workSize = table[no].workSize;
    }
    memcpy(work, GetPtrAddOffset(file, table[no].workOffset), workSize);
    return 1;
}
