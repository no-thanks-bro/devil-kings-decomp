/* A model: its joints, textures, pieces, light and transparency. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "_model.h"
#include "cCamera.h"
#include "cOriginParts.h"
#include "cPartsMangager.h"
#include "cVram.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "libc.h"
#include "quaternion.h"

#define SOURCE_FILE "D:/muhon/prog/cObj.cpp"

static VEC originVec = { 0.0f, 0.0f, 0.0f, 1.0f };

MTX T_Wc;
MTX T_Iwc;

void Trans_Clipmatrix_set()
{
    MTX view;
    cCamera *cam = &CamWork;
    copyMtx(view, cam->worldView);
    f32 dist = 224.0f / tanf(cam->fov * PI / 360.0f);
    f32 aspectX = 0.8f;
    f32 aspectY = 224.0f / 480.0f;
    f32 center = 2048.0f;
    f32 size = center / dist;

    sceVu0UnitMatrix(T_Wc);
    f32 nearZ = 2.0f;
    f32 farZ = 4096.0f;
    T_Wc[0][0] = T_Wc[1][1] = 2.0f * nearZ / (size + size);
    T_Wc[2][2] = (farZ + nearZ) / (farZ - nearZ);
    T_Wc[2][3] = 1.0f;
    T_Wc[3][2] = -(2.0f * farZ * nearZ) / (farZ - nearZ);
    T_Wc[3][3] = 0.0f;
    capVu0MulMatrix2(T_Wc, T_Wc, view);
    sceVu0InversMatrix(T_Iwc, T_Wc); /* not used: the next lines overwrite it */

    sceVu0UnitMatrix(T_Iwc);
    T_Iwc[0][0] = dist * aspectX * size / nearZ;
    T_Iwc[1][1] = dist * aspectY * size / nearZ;
    T_Iwc[2][2] = -32767.0f;
    T_Iwc[3][0] = center;
    T_Iwc[3][1] = center;
    T_Iwc[3][2] = 32768.0f;
    T_Iwc[3][3] = 1.0f;
}

cObj::cObj()
{
    numParts = 0;
    state = 0;
    atariData = NULL;
    motionPtr = 0;
    sequencePtr = 0;
    cameraHitState = CAMERA_HIT_NONE;
    memset(originParts, 0, sizeof(originParts));
    numOriginParts = 0;
    alpha = ALPHA_OPAQUE;
    alphaType = 0;
    clutNo = 0;
    useMaterialNo = 0;
    clutChange = 0;
    fogUse = 1;
    atariCheckNo = 0;
    alphaSort = 0;
}

cObj::~cObj()
{
    cParts *next = child;
    while (next) {
        cParts *parts = next;
        next = next->child;
        Memory.set_heapKindCheckFlag(1);
        Memory.freeHeapKindCheck(parts, cMemory::HEAP_PARTS, 0, SOURCE_FILE, 122);
        Memory.set_heapKindCheckFlag(0);
        delete parts;
    }
}

int cObj::GetAlphaState()
{
    return alpha == ALPHA_OPAQUE;
}

void cObj::CameraHitAlphaMove()
{
    switch (cameraHitState) {
    case CAMERA_HIT_FADED:
        break;
    case CAMERA_HIT_FADE_OUT:
        alpha -= ALPHA_CAMERA_HIT_STEP;
        if (alpha < ALPHA_CAMERA_HIT) {
            alpha = ALPHA_CAMERA_HIT;
            cameraHitState = CAMERA_HIT_FADED;
        }
        break;
    case CAMERA_HIT_FADE_IN:
        alpha += ALPHA_CAMERA_HIT_STEP;
        if (alpha > ALPHA_OPAQUE) {
            alpha = ALPHA_OPAQUE;
            cameraHitState = CAMERA_HIT_NONE;
        }
        break;
    }
}

void cObj::CalcEtcMat(MTX mat)
{
    f32 (*world)[4] = getWMat2();
    if (worldScreenMat)
        capVu0MulMatrix2(*worldScreenMat, mat, world);
    if (worldClipMat)
        capVu0MulMatrix2(*worldClipMat, T_Wc, world);
}

void cObj::CalcOtZ()
{
    VEC screen;
    sceVu0ApplyMatrix(screen, CamWork.worldScreen[0], pos);
    otZ = (int)screen[3];
    if (otZ < OTZ_MIN)
        otZ = OTZ_MIN;
    if (otZ > OTZ_MAX)
        otZ = OTZ_MAX;
    if (!GetAlphaState())
        otZ = OTZ_ALPHA;
}

void cObj::CalcOtZPartsModel()
{
}

void cObj::CalcWorldLight()
{
    VEC color;
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
    f32 (*world)[4] = getWMat2();
    WorldLight.LightMatSet(*lightDirMat, *lightColorMat, world, pos, color);
}

void cObj::SetOriginParts(cOriginParts *parts)
{
    originParts[numOriginParts] = parts;
    numOriginParts++;
}

void cObj::setupModel_MdbT(u32 data, int partsNum)
{
    createPartsList_Mdb(this, data, partsNum);
    mdbData = data;
    cMdb model(data);
    mdb = model;
}

void cObj::setupModel_MdbTCopy(cObj *from, int copyParts)
{
    CopyModelData(from);
    if (copyParts) {
        cParts *fromParts = from->child;
        cParts *parts = child;
        for (int i = 0; i < numParts; i++) {
            cParts *next = parts->child;
            *parts = *fromParts;
            parts->child = next;
            MDB_PARTS offset = mdb.getPartsOffset(i);
            if (offset.parentNo < 0)
                parts->parent = this;
            else
                parts->parent = getPartsPtr(offset.parentNo);
            parts = parts->child;
            fromParts = fromParts->child;
        }
    }
}

void cObj::FreeT32(int data)
{
    cMdb model(data);
    int num = model.getStripNum();
    cOriginParts *parts = NULL;
    if (model.IsCombinationModel() == 1) {
        for (int i = 0; i < num; i++) {
            parts = GetOriginPartsPointer(i);
            cVram_work.FreeTexture(parts->texFile, parts->texFileNo);
        }
    } else {
        for (int i = 0; i < num; i++) {
            parts = GetOriginPartsPointer(i);
            cVram_work.FreeTexture(parts->texFile, parts->texFileNo);
        }
    }
}

/* Sends the textures of the model to the GS and gives one to each piece. A combined model has a texture for each kind
   of part (cPartsManager), any other model has one, texFile. addr, clutNo: where they go in GS memory, or
   classVRAM::NEXT_FREE; kind: the area, VRAM_... */
void cObj::setupModel_T32T(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind)
{
    cMdb model(data);
    int fileNo = 0;
    int num = model.getStripNum();
    cOriginParts *parts = NULL;
    int itemNo = 0;
    int texNo = 0;
    u32 vramNo;
    if (model.IsCombinationModel() == 1) {
        for (int i = 0; i < num; i++) {
            parts = GetOriginPartsPointer(i);
            int partsKind = parts->partsKind;
            int partsNo = model.getPartsNo(partsKind);
            if (texFileNo != -1) {
                grPartsManager->GetPartsTexNo(partsKind, partsNo, &itemNo, &texNo);
                if (texNo != -1) {
                    if (itemNo == i && texNo == partsNo)
                        fileNo = partsTexOfs[i] + partsNo;
                    else
                        fileNo = partsTexOfs[itemNo] + texNo;
                }
                vramNo = cVram_work.Mem2vram_addr_id(fileNo, pPartsTexTbl[partsKind][partsNo], classVRAM::VRAM_SEND_T32, addr, clutNo, kind, 0);
            } else {
                vramNo = cVram_work.Mem2vram_addr_id(-1, pPartsTexTbl[partsKind][partsNo], classVRAM::VRAM_SEND_T32, addr, clutNo, kind, 0);
            }
            if (objId != OBJ_ID_EFM)
                parts->drawPriorityOffset = 0;
            else
                parts->drawPriorityOffset = -3;
            parts->vramNo = vramNo;
            parts->texEachFrame = 0;
            parts->texFileNo = fileNo;
            parts->texFile = pPartsTexTbl[partsKind][partsNo];
        }
    } else {
        vramNo = cVram_work.Mem2vram_addr_id(texFileNo, (u32 *)texFile, classVRAM::VRAM_SEND_T32, addr, clutNo, kind, 0);
        for (int i = 0; i < num; i++) {
            parts = GetOriginPartsPointer(i);
            parts->vramNo = vramNo;
            parts->texEachFrame = 0;
            parts->texFileNo = texFileNo;
            parts->texFile = (u32 *)texFile;
            if (objId != OBJ_ID_EFM)
                parts->drawPriorityOffset = 0;
            else
                parts->drawPriorityOffset = -3;
        }
    }
}

void cObj::setupModel_T32TScroll(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind)
{
    cMdb model(data);
    cOriginParts *parts = NULL;
    u32 vramNo = cVram_work.Mem2vram_addr_id(texFileNo, (u32 *)texFile, classVRAM::VRAM_SEND_T32, addr, clutNo, kind, 0);
    parts = GetOriginPartsPointer(0);
    parts->texFileNo = texFileNo;
    parts->texFile = (u32 *)texFile;
    parts->vramNo = vramNo;
    parts->texEachFrame = 0;
    parts->drawPriorityOffset = 0;
}

void cObj::setupModel_T32T_NoLoad(int texFileNo, u32 data, u32 texFile, u32 addr, u32 clutNo, int kind)
{
    cMdb model(data);
    int num = model.getStripNum();
    cOriginParts *parts = NULL;
    if (model.IsCombinationModel() == 1) {
        for (int i = 0; i < num; i++) {
            parts = GetOriginPartsPointer(i);
            int partsKind = parts->partsKind;
            int partsNo = model.getPartsNo(partsKind);
            parts->vramNo = cVram_work.Mem2vram_addr_id(texFileNo, pPartsTexTbl[partsKind][partsNo], classVRAM::VRAM_SEND_T32_OT, addr,
                                                        clutNo, kind, classVRAM::SEND_AGAIN);
            parts->texEachFrame = 1;
        }
    } else {
        parts = GetOriginPartsPointer(0);
        if (parts->vramNo == 0) {
            u32 vramNo = cVram_work.Mem2vram_addr_id(texFileNo, (u32 *)texFile, classVRAM::VRAM_SEND_T32_OT, addr, clutNo, kind,
                                                     classVRAM::SEND_AGAIN);
            for (int i = 0; i < num; i++) {
                parts = GetOriginPartsPointer(i);
                parts->vramNo = vramNo;
                parts->texEachFrame = 0;
            }
            parts->texEachFrame = 1;
        }
    }
}

void cObj::SetDrawPriorityOffset(int offset)
{
    cMdb model(mdbData);
    int num = model.getStripNum();
    for (int i = 0; i < num; i++)
        GetOriginPartsPointer(i)->drawPriorityOffset = offset;
}

void cObj::PauseProcessing()
{
    cParts *parts = child;
    for (int i = 0; i < numParts; i++) {
        copyMtx(parts->getLMat2(), parts->get_oldLMat());
        copyMtx(parts->getWMat2(), parts->get_oldWMat());
        parts = parts->child;
    }
    copyMtx(getWMat2(), get_oldWMat());
}

void cObj::PartsInit()
{
    cParts *parts = child;
    int i = 0;
    PartsWorldCalc();
    for (; i < numParts; i++) {
        copyMtx(parts->get_oldLMat(), parts->getLMat2());
        copyMtx(parts->get_oldWMat(), parts->getWMat2());
        parts = parts->child;
    }
    copyMtx(get_oldWMat(), getWMat2());
}

void cObj::NullWorldCalc()
{
    f32 (*world)[4] = getWMat2();
    sceVu0UnitMatrix(world);
    sceVu0RotMatrixX(world, world, ang[0]);
    sceVu0RotMatrixY(world, world, ang[1]);
    sceVu0RotMatrixZ(world, world, ang[2]);
    capVu0AddVectorXYZ(world[3], world[3], pos);
    MTX scaleMat;
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = scale[0];
    scaleMat[1][1] = scale[1];
    scaleMat[2][2] = scale[2];
    capVu0MulMatrix2(world, world, scaleMat);
    if (parentFlag & PARENT_ATTACHED)
        capVu0MulMatrix2(world, parentObj->getPartsPtr(parentPartsNo)->getWMat2(), world);
}

void cObj::PartsWorldCalc()
{
    PartsWorldCalcCore();
}

void cObj::PartsWorldCalcCore()
{
    cParts *parts = child;
    f32 (*world)[4] = getWMat2();
    sceVu0UnitMatrix(world);
    sceVu0RotMatrixX(world, world, ang[0]);
    sceVu0RotMatrixY(world, world, ang[1]);
    sceVu0RotMatrixZ(world, world, ang[2]);
    capVu0AddVectorXYZ(world[3], world[3], pos);
    MTX scaleMat;
    sceVu0UnitMatrix(scaleMat);
    scaleMat[0][0] = scale[0];
    scaleMat[1][1] = scale[1];
    scaleMat[2][2] = scale[2];
    capVu0MulMatrix2(world, world, scaleMat);
    if (parentFlag & PARENT_ATTACHED) {
        cParts *joint = parentObj->getPartsPtr(parentPartsNo);
        capVu0MulMatrix2(world, joint->getWMat2(), world);
    }
    for (int i = 0; i < numParts; i++) {
        f32 (*mat)[4];
        cParts *parent = parts->parent;
        if (parent) {
            capVu0MulMatrix2(parts->getGMat2(), parent->getGMat2(), parts->getLMat2());
            mat = parts->getGMat2();
        } else {
            mat = parts->getGMat2();
            copyMtx(parts->getWMat2(), world);
        }
        capVu0MulMatrix2(parts->getWMat2(), world, mat);
        capVu0MulMatrix2(parts->skinMat, mat, parts->bindMat);
        parts = parts->child;
    }
}

/* Blends the local matrices of all joints with those of the new pose; rate: the share of the new one. */
void cObj::l_mat_blend(f32 rate)
{
    cParts *parts = child;
    f32 rest = 1.0f - rate;
    for (int i = 0; i < numParts; i++) {
        MTX mat;
        MTX out;
        VEC trans;
        VEC size;
        VEC axis[3];
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixX(mat, mat, parts->ang[0]);
        sceVu0RotMatrixY(mat, mat, parts->ang[1]);
        sceVu0RotMatrixZ(mat, mat, parts->ang[2]);
        copyVec(mat[3], parts->pos);
        f32 (*local)[4] = parts->getLMat2();
        copyVec(axis[0], local[0]);
        copyVec(axis[1], local[1]);
        copyVec(axis[2], local[2]);
        size[0] = capVu0Length(axis[0]);
        size[1] = capVu0Length(axis[1]);
        size[2] = capVu0Length(axis[2]);
        sceVu0ScaleVector(size, size, rest);
        sceVu0ScaleVector(parts->scale, parts->scale, rate);
        sceVu0AddVector(parts->scale, parts->scale, size);
        trans[0] = mat[3][0] * rate + local[3][0] * rest;
        trans[1] = mat[3][1] * rate + local[3][1] * rest;
        trans[2] = mat[3][2] * rate + local[3][2] * rest;
        trans[3] = 1.0f;
        copyVec(parts->pos, trans);
        parts->pos[3] = 1.0f;
        matrix_blend(mat, rate, local, rest, out);
        copyMtx(local, out);
        parts = parts->child;
    }
}

/* Blends two matrices, rateA of a and rateB of b, which add up to 1: the positions as a sum, the rotations with
   quaternions. The result has no scale. */
void cObj::matrix_blend(const f32 (*a)[4], f32 rateA, const f32 (*b)[4], f32 rateB, MTX out)
{
    VEC trans;
    MTX from;
    MTX to;
    VEC axis[3];
    cQUATERNION q;
    trans[0] = b[3][0] * rateB + a[3][0] * rateA;
    trans[1] = b[3][1] * rateB + a[3][1] * rateA;
    trans[2] = b[3][2] * rateB + a[3][2] * rateA;
    trans[3] = 1.0f;

    copyVec(axis[0], b[0]);
    copyVec(axis[1], b[1]);
    copyVec(axis[2], b[2]);
    f32 lengthX = capVu0Length(axis[0]);
    f32 lengthY = capVu0Length(axis[1]);
    f32 lengthZ = capVu0Length(axis[2]);
    if (lengthX != 0.0f)
        sceVu0ScaleVector(axis[0], axis[0], 1.0f / lengthX);
    if (lengthY != 0.0f)
        sceVu0ScaleVector(axis[1], axis[1], 1.0f / lengthY);
    if (lengthZ != 0.0f)
        sceVu0ScaleVector(axis[2], axis[2], 1.0f / lengthZ);
    copyVec(from[0], axis[0]);
    copyVec(from[1], axis[1]);
    copyVec(from[2], axis[2]);
    copyVec(from[3], originVec);

    copyVec(axis[0], a[0]);
    copyVec(axis[1], a[1]);
    copyVec(axis[2], a[2]);
    lengthX = capVu0Length(axis[0]);
    lengthY = capVu0Length(axis[1]);
    lengthZ = capVu0Length(axis[2]);
    if (lengthX != 0.0f)
        sceVu0ScaleVector(axis[0], axis[0], 1.0f / lengthX);
    if (lengthY != 0.0f)
        sceVu0ScaleVector(axis[1], axis[1], 1.0f / lengthY);
    if (lengthZ != 0.0f)
        sceVu0ScaleVector(axis[2], axis[2], 1.0f / lengthZ);
    copyVec(to[0], axis[0]);
    copyVec(to[1], axis[1]);
    copyVec(to[2], axis[2]);
    copyVec(to[3], originVec);

    q.Slerp_m(out, from, to, rateA);
    copyVec(out[3], trans);
}
