#include "cIdStrManager.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cMemory.h"
#include "cVram.h"
#include "global.h"
#include "otw.h"

#define SOURCE_FILE "D:/muhon/prog/cIdStrManager.cpp"

cIdStrManager gIdStrManager;
cIdStrManager *grIdStrManager = &gIdStrManager;

cIdStrManager::cIdStrManager()
{
    texture = NULL;
}

cIdStrManager::~cIdStrManager()
{
}

void cIdStrManager::Initialize(int unused)
{
    if (texture)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] texture;
        texture = NULL;
    }
    texture = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 51) TEXTURE[TEXTURE_MAX];
    if (texture)
    {
        for (int i = 0; i < TEXTURE_MAX; i++)
        {
            texture[i].polyNum = 0;
            texture[i].isUsed = 0;
        }
    }
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        texture[i].texManager.init(1);
    }
    textureNum = 0;
    polyNum = 0;
}

void cIdStrManager::ReleaseTexture(u32 no)
{
    if (no > TEXTURE_MAX)
    {
        return;
    }
    if (!texture[no].isUsed)
    {
        return;
    }
    cVram_work.ResetVramInfo(VRAM_RTRANS0, texture[no].texManager.realTimeNo);
    texture[no].texManager.clear();
    texture[no].texManager.releaseRTTex();
    if (texture[no].polyNum != 0)
    {
        for (int i = 0; i < texture[no].polyNum; i++)
        {
            grIdDrawManager->ReturnIdObject(texture[no].poly[i]);
        }
    }
    texture[no].polyNum = 0;
    textureNum--;
    texture[no].isUsed = 0;
}

void cIdStrManager::ReleaseTextureALL()
{
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        ReleaseTexture(i);
    }
}

void cIdStrManager::Release()
{
    if (!texture)
    {
        return;
    }
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        texture[i].texManager.clear();
        texture[i].texManager.release();
        texture[i].isUsed = 0;
    }
    InitFrame();
    if (texture)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] texture;
        texture = NULL;
    }
}

void cIdStrManager::InitFrame()
{
    if (texture)
    {
        for (int i = 0; i < TEXTURE_MAX; i++)
        {
            if (texture[i].polyNum != 0)
            {
                for (int j = 0; j < texture[i].polyNum; j++)
                {
                    grIdDrawManager->ReturnIdObject(texture[i].poly[j]);
                }
            }
            texture[i].polyNum = 0;
        }
    }
    polyNum = 0;
}

int cIdStrManager::RegistTexture(int fileNo, u32 no, int vramKind, int priority)
{
    if (textureNum == TEXTURE_MAX)
    {
        return 0;
    }
    if (texture[no].isUsed == 1)
    {
        return 0;
    }
    texture[no].texManager.registTexureRealTimeSend(fileNo, vramKind);
    texture[no].priority = priority;
    texture[no].isUsed = 1;
    textureNum++;
    return 1;
}

int cIdStrManager::RegistTexture(const char *name, u32 no, int vramKind, int priority)
{
    if (textureNum == TEXTURE_MAX)
    {
        return 0;
    }
    if (texture[no].isUsed == 1)
    {
        return 0;
    }
    texture[no].texManager.registTexureRealTimeSend(name, vramKind);
    texture[no].priority = priority;
    texture[no].isUsed = 1;
    textureNum++;
    return 1;
}

int cIdStrManager::RegistTexture(void *file, u32 fileNo, u32 no, int vramKind, int priority)
{
    if (textureNum == TEXTURE_MAX)
    {
        return 0;
    }
    if (texture[no].isUsed == 1)
    {
        return 0;
    }
    texture[no].texManager.registTexureRealTimeSend(file, fileNo, vramKind);
    texture[no].priority = priority;
    texture[no].isUsed = 1;
    textureNum++;
    return 1;
}

int cIdStrManager::RegistCharacter(f32 *xywh, f32 *uv, f32 *rgba, int no, int clutNo, u32 center, u32 blendType)
{
    if (polyNum == grIdDrawManager->maxChar)
    {
        return 0;
    }
    cIdPolyChar *poly;
    if (no < TEXTURE_MAX)
    {
        if (!texture[no].isUsed)
        {
            return 0;
        }
        poly = grIdDrawManager->ReqIdPolyChar();
        if (!poly)
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
    poly->DrawZOff();
    poly->SetZTest(2);
    poly->SetOTType(cIdObject::OT_TYPE_ID);
    poly->SetTexManager(&texture[no].texManager);
    poly->set_XYWH(xywh, rgba, NULL, texture[no].priority, center, blendType);
    poly->SetRealTimeFlag(1);
    poly->SetVramInfo((u32)0);
    poly->SetUV(uv);
    poly->SetClutNo(clutNo);
    poly->SetPriority(texture[no].priority);
    texture[no].poly[texture[no].polyNum] = poly;
    texture[no].polyNum++;
    polyNum++;
    return 1;
}

int cIdStrManager::RegistCharacter(PolyData *data, int no, int clutNo)
{
    return RegistCharacter(data->xywh, data->ft.uv, data->rgba, no, clutNo, data->center, data->blendType);
}

int cIdStrManager::RegistEventBG(f32 *xywh, f32 *uv, f32 *rgba, int no, int clutNo, u32 center)
{
    if (polyNum == grIdDrawManager->maxChar)
    {
        return 0;
    }
    cIdPolyChar *poly;
    if (no < TEXTURE_MAX)
    {
        if (!texture[no].isUsed)
        {
            return 0;
        }
        poly = grIdDrawManager->ReqIdPolyChar();
        if (!poly)
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }
    poly->DrawZOn(0.0f);
    poly->SetZTest(1);
    poly->SetOTType(cIdObject::OT_TYPE_GAME);
    poly->SetTexManager(&texture[no].texManager);
    poly->set_XYWH(xywh, rgba, NULL, texture[no].priority, center, cIdObject::BLEND_ALPHA);
    poly->SetRealTimeFlag(1);
    poly->SetVramInfo((u32)0);
    poly->SetUV(uv);
    poly->SetClutNo(clutNo);
    poly->SetPriorityNoCheck(PRIORITY_EVENT_BG);
    texture[no].poly[texture[no].polyNum] = poly;
    texture[no].polyNum++;
    polyNum++;
    return 1;
}

int cIdStrManager::RegistEventBG(PolyData *data, int no, int clutNo)
{
    return RegistEventBG(data->xywh, data->ft.uv, data->rgba, no, clutNo, data->center);
}

int cIdStrManager::Trans(u32 *packet, u32 *end)
{
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        if (texture[i].polyNum != 0)
        {
            for (int j = 0; j < texture[i].polyNum; j++)
            {
                cIdPolyChar *poly = texture[i].poly[j];
                if (poly->IsUnderUse() && poly->IsDraw())
                {
                    int size = poly->Trans(packet, end);
                    if (size == 0)
                    {
                        poly->DmaMemoryNone();
                    }
                    else
                    {
                        poly->DmaMemoryOK();
                    }
                    packet = (u32 *)((u8 *)packet + size);
                }
            }
        }
    }
    return (int)packet;
}

void cIdStrManager::SetOT()
{
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        if (texture[i].polyNum != 0)
        {
            VRAM_INFO *vramInfo = &Vinfo[texture[i].texManager.realTimeTex.vinfoNo];
            if (vramInfo->callImage[0].w[0] && !texture[i].poly[0]->GetOTType())
            {
                ChangeTbpT32(texture[i].texManager.realTimeTex.vinfoNo, VinfoSub[VRAM_RTRANS0].addr);
                for (int j = 0; j < texture[i].polyNum; j++)
                {
                    cIdPolyChar *poly = texture[i].poly[j];
                    if (poly->IsUnderUse() && poly->IsDraw() && poly->IsDmaMemory())
                    {
                        poly->SetOT();
                    }
                }
                cOtw_tag.set_ot_id((u32 *)&vramInfo->callImage[0], (u32 *)&vramInfo->callImage[1], texture[i].priority);
                cOtw_tag.set_ot_id((u32 *)&vramInfo->callClut[0], (u32 *)&vramInfo->callClut[1], texture[i].priority);
            }
        }
    }
}

void cIdStrManager::SetOTUnderFilter()
{
    for (int i = 0; i < TEXTURE_MAX; i++)
    {
        if (texture[i].polyNum != 0)
        {
            VRAM_INFO *vramInfo = &Vinfo[texture[i].texManager.realTimeTex.vinfoNo];
            if (vramInfo->callImage[0].w[0] && texture[i].poly[0]->GetOTType())
            {
                ChangeTbpT32(texture[i].texManager.realTimeTex.vinfoNo, VinfoSub[VRAM_RTRANS0].addr);
                for (int j = 0; j < texture[i].polyNum; j++)
                {
                    cIdPolyChar *poly = texture[i].poly[j];
                    if (poly->IsUnderUse() && poly->IsDraw() && poly->IsDmaMemory())
                    {
                        poly->SetOT();
                    }
                }
                cOtw_tag.set_ot0((u32 *)&vramInfo->callImage[0], (u32 *)&vramInfo->callImage[1], texture[i].priority);
                cOtw_tag.set_ot0((u32 *)&vramInfo->callClut[0], (u32 *)&vramInfo->callClut[1], texture[i].priority);
            }
        }
    }
}

cAsyncLoadRTManager::cAsyncLoadRTManager()
{
}

cAsyncLoadRTManager::~cAsyncLoadRTManager()
{
    release();
}

void cAsyncLoadRTManager::init()
{
    release();
}

int cAsyncLoadRTManager::release()
{
    for (u32 i = 0; i < cIdStrManager::TEXTURE_MAX; i++)
    {
        if (isLoadStart(i) == 1 && !isLoadEnd(i))
        {
            loading();
            return 0;
        }
    }
    for (u32 i = 0; i < cIdStrManager::TEXTURE_MAX; i++)
    {
        releaseTexture(i);
    }
    return 1;
}

int cAsyncLoadRTManager::registTexture(u32 fileNo, u32 no, int priority)
{
    load[no].file.unload();
    load[no].priority = priority;
    return load[no].file.load(fileNo);
}

void cAsyncLoadRTManager::releaseTexture(u32 no)
{
    if (load[no].file.isEndLoad() == 1)
    {
        load[no].file.unload();
        grIdStrManager->ReleaseTexture(no);
    }
}

int cAsyncLoadRTManager::isLoadStart(u32 no)
{
    return load[no].file.isStartLoad();
}

int cAsyncLoadRTManager::isLoadEnd(u32 no)
{
    return load[no].file.isEndLoad();
}

void cAsyncLoadRTManager::loading()
{
    for (u32 i = 0; i < cIdStrManager::TEXTURE_MAX; i++)
    {
        if (load[i].file.isEndLoad() != 1 && load[i].file.isStartLoad() && load[i].file.loading() == 1)
        {
            void *data = load[i].file.getDataPtr();
            int fileNo = load[i].file.getFilecode();
            grIdStrManager->RegistTexture(data, fileNo, i, VRAM_RTRANS0, load[i].priority);
        }
    }
}

int cAsyncLoadRTManager::RegistPoly(int no, f32 *xywh, f32 *uv, f32 *rgba, u32 center)
{
    if (!load[no].file.isEndLoad())
    {
        return 0;
    }
    return grIdStrManager->RegistCharacter(xywh, uv, rgba, no, 0, center, cIdObject::BLEND_ALPHA);
}

int cAsyncLoadRTManager::RegistPoly(int no, PolyData *data)
{
    if (!load[no].file.isEndLoad())
    {
        return 0;
    }
    return grIdStrManager->RegistCharacter(data, no, 0);
}

int cAsyncLoadRTManager::RegistPolyEv(int no, f32 *xywh, f32 *uv, f32 *rgba, u32 center)
{
    if (!load[no].file.isEndLoad())
    {
        return 0;
    }
    return grIdStrManager->RegistEventBG(xywh, uv, rgba, no, 0, center);
}

int cAsyncLoadRTManager::RegistPolyEv(int no, PolyData *data)
{
    if (!load[no].file.isEndLoad())
    {
        return 0;
    }
    return grIdStrManager->RegistEventBG(data, no, 0);
}
