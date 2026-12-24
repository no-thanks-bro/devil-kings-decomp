#include "cIdDrawManager.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdStrManager.h"
#include "cMemory.h"
#include "global.h"

#define SOURCE_FILE "D:/muhon/prog/cIdDrawManager.cpp"

cIdDrawManager gIdDrawManager;
cIdDrawManager *grIdDrawManager = &gIdDrawManager;

cIdDrawManager::cIdDrawManager()
{
    num3F = 0;
    num4F = 0;
    num4G = 0;
    num4FT = 0;
    num4GT = 0;
    numChar = 0;
    num4FTM = 0;
    num4FTI = 0;
    poly3F = NULL;
    poly4F = NULL;
    poly4G = NULL;
    poly4FT = NULL;
    poly4GT = NULL;
    polyChar = NULL;
    poly4FTM = NULL;
    poly4FTI = NULL;
    isInitialized = 0;
}

cIdDrawManager::~cIdDrawManager()
{
}

void cIdDrawManager::SetWriteBuffToGame()
{
    bufferNow[0] = bufferTop[0] = gameBuffer[0];
    bufferNow[1] = bufferTop[1] = gameBuffer[1];
    bufferEnd[0] = &gameBuffer[0][GAME_BUFFER_SIZE - 1];
    bufferEnd[1] = &gameBuffer[1][GAME_BUFFER_SIZE - 1];
}

void cIdDrawManager::SetWriteBuffToID()
{
    bufferTop[0] = (u32 *)Sys.work;
    bufferTop[1] = (u32 *)Sys.work + ID_BUFFER_STEP;
    bufferNow[0] = bufferTop[0];
    bufferNow[1] = bufferTop[1];
    bufferEnd[0] = bufferTop[0] + ID_BUFFER_SIZE;
    bufferEnd[1] = bufferTop[1] + ID_BUFFER_SIZE;
}

void cIdDrawManager::Initialize(int max3F_, int max4F_, int max4G_, int max4FT_, int max4GT_, int maxChar_)
{
    if (isInitialized)
    {
        return;
    }
    isInitialized = 1;
    num3F = 0;
    num4F = 0;
    num4G = 0;
    num4FT = 0;
    num4GT = 0;
    numChar = 0;
    num4FTM = 0;
    num4FTI = 0;
    max3F = max3F_;
    max4F = max4F_;
    max4G = max4G_;
    max4FT = max4FT_;
    max4GT = max4GT_;
    maxChar = maxChar_;
    max4FTM = POLY_4FTM_MAX;
    max4FTI = POLY_4FTI_MAX;
    polyChar = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 124) cIdPolyChar[maxChar];
    poly3F = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 125) cIdPoly3F[max3F];
    poly4F = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 126) cIdPoly4F[max4F];
    poly4G = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 127) cIdPoly4G[max4G];
    poly4FT = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 128) cIdPoly4FT[max4FT];
    poly4GT = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 129) cIdPoly4GT[max4GT];
    poly4FTM = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 130) cIdPoly4FTM[max4FTM];
    poly4FTI = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 131) cIdPoly4FTi[max4FTI];
    for (int i = 0; i < maxChar; i++)
    {
        polyChar[i].Reset();
    }
    for (int i = 0; i < max3F; i++)
    {
        poly3F[i].Reset();
    }
    for (int i = 0; i < max4F; i++)
    {
        poly4F[i].Reset();
    }
    for (int i = 0; i < max4G; i++)
    {
        poly4G[i].Reset();
    }
    for (int i = 0; i < max4FT; i++)
    {
        poly4FT[i].Reset();
    }
    for (int i = 0; i < max4GT; i++)
    {
        poly4GT[i].Reset();
    }
    for (int i = 0; i < max4FTM; i++)
    {
        poly4FTM[i].Reset();
    }
    for (int i = 0; i < max4FTI; i++)
    {
        poly4FTI[i].Reset();
    }
    drawList.clear();
    drawList.reserve(max3F + max4F + max4FT + max4G + max4GT);
    charList.clear();
    charList.reserve(maxChar);
}

void cIdDrawManager::InitializeWork()
{
}

void cIdDrawManager::Release()
{
    if (!isInitialized)
    {
        return;
    }
    isInitialized = 0;
    num3F = 0;
    num4F = 0;
    num4G = 0;
    num4FT = 0;
    num4GT = 0;
    numChar = 0;
    num4FTM = 0;
    num4FTI = 0;
    if (polyChar)
    {
        for (int i = 0; i < maxChar; i++)
        {
            polyChar[i].Reset();
        }
    }
    if (poly3F)
    {
        for (int i = 0; i < max3F; i++)
        {
            poly3F[i].Reset();
        }
    }
    if (poly4F)
    {
        for (int i = 0; i < max4F; i++)
        {
            poly4F[i].Reset();
        }
    }
    if (poly4G)
    {
        for (int i = 0; i < max4G; i++)
        {
            poly4G[i].Reset();
        }
    }
    if (poly4FT)
    {
        for (int i = 0; i < max4FT; i++)
        {
            poly4FT[i].Reset();
        }
    }
    if (poly4GT)
    {
        for (int i = 0; i < max4GT; i++)
        {
            poly4GT[i].Reset();
        }
    }
    if (poly4FTM)
    {
        for (int i = 0; i < max4FTM; i++)
        {
            poly4FTM[i].Reset();
        }
    }
    if (poly4FTI)
    {
        for (int i = 0; i < max4FTI; i++)
        {
            poly4FTI[i].Reset();
        }
    }
    if (polyChar)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] polyChar;
    }
    if (poly3F)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly3F;
    }
    if (poly4F)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4F;
    }
    if (poly4G)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4G;
    }
    if (poly4FT)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4FT;
    }
    if (poly4GT)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4GT;
    }
    if (poly4FTM)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4FTM;
    }
    if (poly4FTI)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] poly4FTI;
    }
    polyChar = NULL;
    poly3F = NULL;
    poly4F = NULL;
    poly4G = NULL;
    poly4FT = NULL;
    poly4GT = NULL;
    poly4FTM = NULL;
    poly4FTI = NULL;
    maxChar = 0;
    max3F = 0;
    max4F = 0;
    max4G = 0;
    max4FT = 0;
    max4GT = 0;
    max4FTM = 0;
    max4FTI = 0;
    drawList.clear();
}

void cIdDrawManager::Reset()
{
    num3F = 0;
    num4F = 0;
    num4G = 0;
    num4FT = 0;
    num4GT = 0;
    numChar = 0;
    num4FTM = 0;
    num4FTI = 0;
    if (polyChar)
    {
        for (int i = 0; i < maxChar; i++)
        {
            polyChar[i].Reset();
        }
    }
    if (poly3F)
    {
        for (int i = 0; i < max3F; i++)
        {
            poly3F[i].Reset();
        }
    }
    if (poly4F)
    {
        for (int i = 0; i < max4F; i++)
        {
            poly4F[i].Reset();
        }
    }
    if (poly4G)
    {
        for (int i = 0; i < max4G; i++)
        {
            poly4G[i].Reset();
        }
    }
    if (poly4FT)
    {
        for (int i = 0; i < max4FT; i++)
        {
            poly4FT[i].Reset();
        }
    }
    if (poly4GT)
    {
        for (int i = 0; i < max4GT; i++)
        {
            poly4GT[i].Reset();
        }
    }
    if (poly4FTM)
    {
        for (int i = 0; i < max4FTM; i++)
        {
            poly4FTM[i].Reset();
        }
    }
    if (poly4FTI)
    {
        for (int i = 0; i < max4FTI; i++)
        {
            poly4FTI[i].Reset();
        }
    }
    drawList.clear();
}

void cIdDrawManager::ReleaseWork()
{
}

cIdPoly3F *cIdDrawManager::ReqIdPoly3F()
{
    cIdPoly3F *poly = NULL;
    if (num3F >= max3F - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max3F; i++)
    {
        if (poly3F[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly3F[i];
        poly->PrepareUse();
        break;
    }
    num3F++;
    drawList.push_back(poly);
    return poly;
}

cIdPoly4F *cIdDrawManager::ReqIdPoly4F()
{
    cIdPoly4F *poly = NULL;
    if (num4F >= max4F - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4F; i++)
    {
        if (poly4F[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4F[i];
        poly->PrepareUse();
        break;
    }
    num4F++;
    drawList.push_back(poly);
    return poly;
}

cIdPoly4G *cIdDrawManager::ReqIdPoly4G()
{
    cIdPoly4G *poly = NULL;
    if (num4G >= max4G - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4G; i++)
    {
        if (poly4G[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4G[i];
        poly->PrepareUse();
        break;
    }
    num4G++;
    drawList.push_back(poly);
    return poly;
}

cIdPoly4FT *cIdDrawManager::ReqIdPoly4FT()
{
    cIdPoly4FT *poly = NULL;
    if (num4FT >= max4FT - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4FT; i++)
    {
        if (poly4FT[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4FT[i];
        poly->PrepareUse();
        break;
    }
    num4FT++;
    drawList.push_back(poly);
    return poly;
}

cIdPoly4GT *cIdDrawManager::ReqIdPoly4GT()
{
    cIdPoly4GT *poly = NULL;
    if (num4GT >= max4GT - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4GT; i++)
    {
        if (poly4GT[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4GT[i];
        poly->PrepareUse();
        break;
    }
    num4GT++;
    drawList.push_back(poly);
    return poly;
}

cIdPolyChar *cIdDrawManager::ReqIdPolyChar()
{
    cIdPolyChar *poly = NULL;
    if (numChar >= maxChar - 1)
    {
        return NULL;
    }
    for (int i = 0; i < maxChar; i++)
    {
        if (polyChar[i].IsUnderUse())
        {
            continue;
        }
        poly = &polyChar[i];
        poly->PrepareUse();
        break;
    }
    numChar++;
    return poly;
}

cIdPoly4FTM *cIdDrawManager::ReqIdPoly4FTM()
{
    cIdPoly4FTM *poly = NULL;
    if (num4FTM >= max4FTM - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4FTM; i++)
    {
        if (poly4FTM[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4FTM[i];
        poly->PrepareUse();
        break;
    }
    num4FTM++;
    drawList.push_back(poly);
    return poly;
}

/* It looks for a free one in the wrong list. */
cIdPoly4FTi *cIdDrawManager::ReqIdPoly4FTI()
{
    cIdPoly4FTi *poly = NULL;
    if (num4FTI >= max4FTI - 1)
    {
        return NULL;
    }
    for (int i = 0; i < max4FTI; i++)
    {
        if (poly4FTM[i].IsUnderUse())
        {
            continue;
        }
        poly = &poly4FTI[i];
        poly->PrepareUse();
        break;
    }
    num4FTI++;
    drawList.push_back(poly);
    return poly;
}

void cIdDrawManager::ReturnIdObject(cIdObject *object)
{
    if (!object)
    {
        return;
    }
    switch (object->GetKind())
    {
    case cIdObject::KIND_3F:
        for (int i = 0; i < max3F; i++)
        {
            if (object == &poly3F[i])
            {
                object->Reset();
                num3F--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4F:
        for (int i = 0; i < max4F; i++)
        {
            if (object == &poly4F[i])
            {
                object->Reset();
                num4F--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4FT:
        for (int i = 0; i < max4FT; i++)
        {
            if (object == &poly4FT[i])
            {
                object->Reset();
                num4FT--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4FTM:
        for (int i = 0; i < max4FTM; i++)
        {
            if (object == &poly4FTM[i])
            {
                object->Reset();
                num4FTM--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4FTI:
        for (int i = 0; i < max4FTI; i++)
        {
            if (object == &poly4FTI[i])
            {
                object->Reset();
                num4FTI--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4G:
        for (int i = 0; i < max4G; i++)
        {
            if (object == &poly4G[i])
            {
                object->Reset();
                num4G--;
                break;
            }
        }
        break;
    case cIdObject::KIND_4GT:
        for (int i = 0; i < max4GT; i++)
        {
            if (object == &poly4GT[i])
            {
                object->Reset();
                num4GT--;
                break;
            }
        }
        break;
    case cIdObject::KIND_CHAR:
        for (int i = 0; i < maxChar; i++)
        {
            if (object == &polyChar[i])
            {
                object->Reset();
                numChar--;
                break;
            }
        }
        break;
    }

    for (vector<cIdObject *>::iterator it = drawList.begin(); it != drawList.end(); ++it)
    {
        if (*it == object)
        {
            drawList.erase(it);
            break;
        }
    }
}

void cIdDrawManager::Trans()
{
    u8 bufferNo = Sys.bufferNo;
    u32 *packet = bufferNow[bufferNo];
    u32 *end = bufferEnd[bufferNo];
    for (vector<cIdObject *>::iterator it = drawList.begin(); it != drawList.end(); ++it)
    {
        if ((*it)->IsUnderUse() && (*it)->IsDraw())
        {
            int size = (*it)->Trans(packet, end);
            if (size == 0)
            {
                (*it)->DmaMemoryNone();
            }
            else
            {
                (*it)->DmaMemoryOK();
            }
            packet = (u32 *)((u8 *)packet + size);
        }
    }
    grIdStrManager->Trans(packet, end);
}

void cIdDrawManager::SetOT()
{
    for (vector<cIdObject *>::iterator it = drawList.begin(); it != drawList.end(); ++it)
    {
        if ((*it)->IsUnderUse() && (*it)->IsDraw() && (*it)->IsDmaMemory())
        {
            (*it)->SetOT();
        }
    }
    grIdStrManager->SetOT();
}
