/* An image of the menus or the display: position, colour, rotation, parent. Also the properties of an image in a file
   (PolyData) and the textures (cTexManager). */
#include "cIdObject.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cMemory.h"
#include "cVram.h"
#include "caplib.h"
#include "hdd.h"
#include "libc.h"
#include "libgraph.h"
#include "libgs.h"
#include "sub_mori.h"

#define SOURCE_FILE "D:/muhon/prog/cIdObject.cpp"

cIdObject::cIdObject()
{
    underUse = 0;
    draw = 0;
    drawKeep = 0;
    blendType = BLEND_ALPHA;
    otType = OT_TYPE_ID;
    center = 0;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT);
    alpha = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    priority = PRIORITY_BACK;
    DrawZOff();
    ZWriteOff();
    DmaMemoryOK();
    setParent(NULL);
    SetZTest(Z_TEST_GEQUAL);
}

cIdObject::cIdObject(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot)
{
    ZWriteOff();
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT);
    priority = PRIORITY_BACK;
    SetZTest(Z_TEST_GEQUAL);
    underUse = 0;
    draw = 0;
    drawKeep = 0;
    otType = OT_TYPE_ID;
}

void cIdObject::SetPriority(int priority_)
{
    priority = priority_;
    if (priority <= 0) {
        priority = PRIORITY_FRONT;
    }
    if (priority >= PRIORITY_NUM) {
        priority = PRIORITY_BACK;
    }
}

void cIdObject::SetPriorityNoCheck(int priority_)
{
    priority = priority_;
}

int cIdObject::IsUnderUse() const
{
    return underUse;
}

int cIdObject::IsDraw() const
{
    return draw;
}

void cIdObject::DrawOn()
{
    draw = 1;
    drawKeep = 1;
}

void cIdObject::DrawOff()
{
    draw = 0;
    drawKeep = 0;
    packet = NULL;
}

void cIdObject::hide()
{
    draw = 0;
}

void cIdObject::resume()
{
    draw = drawKeep;
}

void cIdObject::PrepareUse()
{
    Init();
    underUse = 1;
    draw = 1;
    drawKeep = 1;
    otType = OT_TYPE_ID;
    SetZTest(Z_TEST_GEQUAL);
    ZWriteOff();
    packet = NULL;
}

void cIdObject::Reset()
{
    ZWriteOff();
    priority = PRIORITY_BACK;
    underUse = 0;
    draw = 0;
    drawKeep = 0;
    packet = NULL;
    otType = OT_TYPE_ID;
}

void cIdObject::Init()
{
    underUse = 0;
    draw = 0;
    drawKeep = 0;
    blendType = BLEND_ALPHA;
    otType = OT_TYPE_ID;
    center = 0;
    priority = PRIORITY_BACK;
    alpha = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV | UPDATE_RGBA_EX);
    DrawZOff();
    DmaMemoryOK();
    ZWriteOff();
    setParent(NULL);
    SetZTest(Z_TEST_GEQUAL);
}

void cIdObject::SetSquareRect(f32 left, f32 top, f32 right, f32 bottom)
{
    VEC v;
    v[0] = left;
    v[1] = top;
    v[2] = z;
    v[3] = 1.0f;
    copyVec(pos[LEFT_TOP], v);
    v[0] = right;
    copyVec(pos[RIGHT_TOP], v);
    v[0] = left;
    v[1] = bottom;
    copyVec(pos[LEFT_BOTTOM], v);
    v[0] = right;
    copyVec(pos[RIGHT_BOTTOM], v);
}

void cIdObject::SetSquareRect(const f32 *rect)
{
    SetSquareRect(rect[0], rect[1], rect[2], rect[3]);
}

void cIdObject::SetCenterXYWH(u32 center_)
{
    center = center_;
}

void cIdObject::SetSquareXYWH(const f32 *xywh)
{
    VEC rect;
    XYWHToRect(rect, xywh, center);
    SetSquareRect(rect);
}

void cIdObject::SetRect(f32 *leftTop, f32 *rightTop, f32 *leftBottom, f32 *rightBottom)
{
    pos[LEFT_TOP][0] = leftTop[0];
    pos[LEFT_TOP][1] = leftTop[1];
    pos[LEFT_TOP][2] = 65535.0f;
    pos[LEFT_TOP][3] = 1.0f;
    pos[RIGHT_TOP][0] = rightTop[0];
    pos[RIGHT_TOP][1] = rightTop[1];
    pos[RIGHT_TOP][2] = 65535.0f;
    pos[RIGHT_TOP][3] = 1.0f;
    pos[LEFT_BOTTOM][0] = leftBottom[0];
    pos[LEFT_BOTTOM][1] = leftBottom[1];
    pos[LEFT_BOTTOM][2] = 65535.0f;
    pos[LEFT_BOTTOM][3] = 1.0f;
    pos[RIGHT_BOTTOM][0] = rightBottom[0];
    pos[RIGHT_BOTTOM][1] = rightBottom[1];
    pos[RIGHT_BOTTOM][2] = 65535.0f;
    pos[RIGHT_BOTTOM][3] = 1.0f;
}

void cIdObject::SetRectZUse(f32 *leftTop, f32 *rightTop, f32 *leftBottom, f32 *rightBottom)
{
    pos[LEFT_TOP][0] = leftTop[0];
    pos[LEFT_TOP][1] = leftTop[1];
    pos[LEFT_TOP][2] = leftTop[2];
    pos[LEFT_TOP][3] = 1.0f;
    pos[RIGHT_TOP][0] = rightTop[0];
    pos[RIGHT_TOP][1] = rightTop[1];
    pos[RIGHT_TOP][2] = rightTop[2];
    pos[RIGHT_TOP][3] = 1.0f;
    pos[LEFT_BOTTOM][0] = leftBottom[0];
    pos[LEFT_BOTTOM][1] = leftBottom[1];
    pos[LEFT_BOTTOM][2] = leftBottom[2];
    pos[LEFT_BOTTOM][3] = 1.0f;
    pos[RIGHT_BOTTOM][0] = rightBottom[0];
    pos[RIGHT_BOTTOM][1] = rightBottom[1];
    pos[RIGHT_BOTTOM][2] = rightBottom[2];
    pos[RIGHT_BOTTOM][3] = 1.0f;
}

void cIdObject::SetTrans(f32 *trans)
{
    pos[LEFT_TOP][0] += trans[0];
    pos[LEFT_TOP][1] += trans[1];
    pos[RIGHT_TOP][0] += trans[0];
    pos[RIGHT_TOP][1] += trans[1];
    pos[LEFT_BOTTOM][0] += trans[0];
    pos[LEFT_BOTTOM][1] += trans[1];
    pos[RIGHT_BOTTOM][0] += trans[0];
    pos[RIGHT_BOTTOM][1] += trans[1];
}

/* Rotates the image around the point 0, 0. */
void cIdObject::SetRot(f32 angle)
{
    MTX mat;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixZ(mat, mat, angle);
    sceVu0ApplyMatrix(pos[LEFT_TOP], mat[0], pos[LEFT_TOP]);
    sceVu0ApplyMatrix(pos[RIGHT_TOP], mat[0], pos[RIGHT_TOP]);
    sceVu0ApplyMatrix(pos[LEFT_BOTTOM], mat[0], pos[LEFT_BOTTOM]);
    sceVu0ApplyMatrix(pos[RIGHT_BOTTOM], mat[0], pos[RIGHT_BOTTOM]);
}

/* Rotates the image around its centre. Angles that add up to nearly 0 (less than 0.03) count as no rotation. */
void cIdObject::SetRotation(f32 *rot)
{
    f32 sum = rot[0] + rot[1] + rot[2];
    bool isRotated = sum * sum > 0.001f;
    if (isRotated) {
        MTX mat;
        VEC v;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixX(mat, mat, rot[0]);
        sceVu0RotMatrixY(mat, mat, rot[1]);
        sceVu0RotMatrixZ(mat, mat, rot[2]);
        f32 centerX = pos[LEFT_TOP][0] + (pos[RIGHT_BOTTOM][0] - pos[LEFT_TOP][0]) * 0.5f;
        f32 centerY = pos[LEFT_TOP][1] + (pos[RIGHT_BOTTOM][1] - pos[LEFT_TOP][1]) * 0.5f;
        for (u32 i = 0; i < 4; i++) {
            v[0] = pos[i][0] - centerX;
            v[1] = pos[i][1] - centerY;
            v[2] = 0.0f;
            v[3] = 0.0f;
            sceVu0ApplyMatrix(v, mat[0], v);
            pos[i][0] = v[0] + centerX;
            pos[i][1] = v[1] + centerY;
        }
    }
}

void cIdObject::SetAddXL(f32 add)
{
    pos[LEFT_TOP][0] += add;
    pos[LEFT_BOTTOM][0] += add;
}

void cIdObject::SetAddXR(f32 add)
{
    pos[RIGHT_TOP][0] += add;
    pos[RIGHT_BOTTOM][0] += add;
}

void cIdObject::SetAddYT(f32 add)
{
    pos[LEFT_TOP][1] += add;
    pos[RIGHT_TOP][1] += add;
}

void cIdObject::SetAddYB(f32 add)
{
    pos[LEFT_BOTTOM][1] += add;
    pos[RIGHT_BOTTOM][1] += add;
}

void cIdObject::SetRgba(f32 *rgba_)
{
    copyVec(rgba, rgba_);
}

void cIdObject::GetRgba(f32 *rgba_)
{
    copyVec(rgba_, rgba);
}

void cIdObject::SetAlpha(f32 alpha_)
{
    rgba[3] = alpha_;
}

f32 cIdObject::GetAlpha()
{
    return rgba[3];
}

void cIdObject::SetBlendType(int blendType_)
{
    blendType = blendType_;
    switch (blendType_) {
    case BLEND_ALPHA:
        alpha = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
        break;
    case BLEND_ADD:
        alpha = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CD, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 128);
        break;
    }
}

void SetRectFromVertexs(f32 *rect, const f32 *leftTop, const f32 *rightTop, const f32 *leftBottom, const f32 *rightBottom)
{
    rect[0] = leftTop[0];
    rect[1] = leftTop[1];
    rect[2] = rightBottom[0];
    rect[3] = rightBottom[1];
}

void cIdObject::set(const f32 *rect, const f32 *rgba_, const f32 *rot_, int priority_, u32 center_, int blendType_)
{
    SetCenterXYWH(center_);
    SetPriority(priority_);
    SetBlendType(blendType_);
    if (isUpdate_XYWH() && rect) {
        SetSquareRect(rect);
    }
    if (isUpdate_RGBA() && rgba_) {
        SetRgba((f32 *)rgba_);
    }
    if (isUpdate_ROT() && rot_) {
        SetRotation((f32 *)rot_);
    }
}

/* -1, or 0 for a pointer, leaves a value unchanged */
void cIdObject::set_XYWH(const f32 *xywh, const f32 *rgba_, const f32 *rot_, int priority_, u32 center_, int blendType_)
{
    if (center_ != 0xFFFFFFFF) {
        SetCenterXYWH(center_);
    }
    if (priority_ != -1) {
        SetPriority(priority_);
    }
    if (blendType_ != -1) {
        SetBlendType(blendType_);
    }
    if (isUpdate_XYWH() && xywh) {
        SetSquareXYWH(xywh);
    }
    if (isUpdate_RGBA() && rgba_) {
        SetRgba((f32 *)rgba_);
    }
    if (isUpdate_ROT() && rot_) {
        SetRotation((f32 *)rot_);
    }
}

void cIdObject::set_XYWH_rapid(const f32 *xywh, const f32 *rgba_, const f32 *rot_, int priority_, u32 center_, int blendType_)
{
    SetCenterXYWH(center_);
    SetPriority(priority_);
    SetBlendType(blendType_);
    if (isUpdate_XYWH()) {
        SetSquareXYWH(xywh);
    }
    if (isUpdate_RGBA()) {
        SetRgba((f32 *)rgba_);
    }
    if (isUpdate_ROT()) {
        SetRotation((f32 *)rot_);
    }
}

/* The values of the image; position and rotation are relative to the parent. In all four functions a pointer can be
   0, and blendType is not returned. */
void cIdObject::get(f32 *rect, f32 *rgba_, f32 *rot_, int *priority_, u32 *center_, int *blendType_) const
{
    if (rect) {
        SetRectFromVertexs(rect, pos[LEFT_TOP], pos[RIGHT_TOP], pos[LEFT_BOTTOM], pos[RIGHT_BOTTOM]);
        if (parent) {
            VEC parentRect;
            parent->get_global(parentRect, NULL, NULL, NULL, NULL, NULL);
            rect[0] -= parentRect[0];
            rect[1] -= parentRect[1];
            rect[2] -= parentRect[0];
            rect[3] -= parentRect[1];
        }
    }
    if (rgba_) {
        copyVec(rgba_, rgba);
    }
    if (priority_) {
        *priority_ = priority;
    }
    if (center_) {
        *center_ = center;
    }
    if (rot_) {
        if (parent) {
            VEC parentRot;
            parent->get_global(NULL, NULL, parentRot, NULL, NULL, NULL);
            capVu0SubVectorXYZ(rot_, (f32 *)rot, parentRot);
        } else {
            copyVec(rot_, rot);
        }
    }
}

void cIdObject::get_XYWH(f32 *xywh, f32 *rgba_, f32 *rot_, int *priority_, u32 *center_, int *blendType_) const
{
    if (xywh) {
        VEC rect;
        SetRectFromVertexs(rect, pos[LEFT_TOP], pos[RIGHT_TOP], pos[LEFT_BOTTOM], pos[RIGHT_BOTTOM]);
        RectToXYWH(xywh, rect, center);
        if (parent) {
            VEC parentXywh;
            parent->get_XYWH_global(parentXywh, NULL, NULL, NULL, NULL, NULL);
            xywh[0] -= parentXywh[0];
            xywh[1] -= parentXywh[1];
        }
    }
    if (rgba_) {
        copyVec(rgba_, rgba);
    }
    if (priority_) {
        *priority_ = priority;
    }
    if (center_) {
        *center_ = center;
    }
    if (rot_) {
        if (parent) {
            VEC parentRot;
            parent->get_global(NULL, NULL, parentRot, NULL, NULL, NULL);
            capVu0SubVectorXYZ(rot_, (f32 *)rot, parentRot);
        } else {
            copyVec(rot_, rot);
        }
    }
}

/* As get(), but in screen coordinates, not relative to the parent. */
void cIdObject::get_global(f32 *rect, f32 *rgba_, f32 *rot_, int *priority_, u32 *center_, int *blendType_) const
{
    if (rect) {
        SetRectFromVertexs(rect, pos[LEFT_TOP], pos[RIGHT_TOP], pos[LEFT_BOTTOM], pos[RIGHT_BOTTOM]);
    }
    if (rgba_) {
        copyVec(rgba_, rgba);
    }
    if (priority_) {
        *priority_ = priority;
    }
    if (center_) {
        *center_ = center;
    }
    if (rot_) {
        copyVec(rot_, rot);
    }
}

void cIdObject::get_XYWH_global(f32 *xywh, f32 *rgba_, f32 *rot_, int *priority_, u32 *center_, int *blendType_) const
{
    if (xywh) {
        VEC rect;
        SetRectFromVertexs(rect, pos[LEFT_TOP], pos[RIGHT_TOP], pos[LEFT_BOTTOM], pos[RIGHT_BOTTOM]);
        RectToXYWH(xywh, rect, center);
    }
    if (rgba_) {
        copyVec(rgba_, rgba);
    }
    if (priority_) {
        *priority_ = priority;
    }
    if (center_) {
        *center_ = center;
    }
    if (rot_) {
        copyVec(rot_, rot);
    }
}

void cIdObject::setParent(cIdObject *parent_)
{
    parent = parent_;
}

void cIdObject::getParent(cIdObject **parent_)
{
    *parent_ = parent;
}

/* Converts the position relative to the parent to the position on the screen. */
void cIdObject::update()
{
    if (parent && isUpdate_XYWH()) {
        VEC parentRect;
        parent->get_global(parentRect, NULL, NULL, NULL, NULL, NULL);
        SetTrans(parentRect);
    }
}

void initPolyF(PolyData *data)
{
    VEC xywh = { 0.0f, 0.0f, 50.0f, 50.0f };
    VEC rot = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC rgba = { 128.0f, 128.0f, 128.0f, 128.0f };
    data->priority = cIdObject::PRIORITY_BACK;
    data->kind = PolyData::KIND_F;
    copyVec(data->xywh, xywh);
    copyVec(data->rot, rot);
    data->center = 0;
    data->blendType = cIdObject::BLEND_ALPHA;
    copyVec(data->rgba, rgba);
}

void initPolyFT(PolyData *data)
{
    VEC xywh = { 0.0f, 0.0f, 50.0f, 50.0f };
    VEC rot = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC rgba = { 128.0f, 128.0f, 128.0f, 128.0f };
    VEC uv = { 0.0f, 0.0f, 1.0f, 1.0f };
    data->priority = cIdObject::PRIORITY_BACK;
    data->kind = PolyData::KIND_FT;
    copyVec(data->xywh, xywh);
    copyVec(data->rot, rot);
    data->center = 0;
    data->blendType = cIdObject::BLEND_ALPHA;
    copyVec(data->rgba, rgba);
    copyVec(data->ft.uv, uv);
    data->ft.texNo = 0;
}

void initPolyG(PolyData *data)
{
    VEC xywh = { 0.0f, 0.0f, 50.0f, 50.0f };
    VEC rot = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC rgba = { 128.0f, 128.0f, 128.0f, 128.0f };
    data->priority = cIdObject::PRIORITY_BACK;
    data->kind = PolyData::KIND_G;
    copyVec(data->xywh, xywh);
    copyVec(data->rot, rot);
    data->center = 0;
    data->blendType = cIdObject::BLEND_ALPHA;
    copyVec(data->rgba, rgba);
    copyVec(data->g.rgba1, rgba);
    copyVec(data->g.rgba2, rgba);
    copyVec(data->g.rgba3, rgba);
}

void initPolyGT(PolyData *data)
{
    VEC xywh = { 0.0f, 0.0f, 50.0f, 50.0f };
    VEC rot = { 0.0f, 0.0f, 0.0f, 0.0f };
    VEC rgba = { 128.0f, 128.0f, 128.0f, 128.0f };
    VEC uv = { 0.0f, 0.0f, 1.0f, 1.0f };
    data->priority = cIdObject::PRIORITY_BACK;
    data->kind = PolyData::KIND_GT;
    copyVec(data->xywh, xywh);
    copyVec(data->rot, rot);
    data->center = 0;
    data->blendType = cIdObject::BLEND_ALPHA;
    copyVec(data->rgba, rgba);
    copyVec(data->g.rgba1, rgba);
    copyVec(data->g.rgba2, rgba);
    copyVec(data->g.rgba3, rgba);
    copyVec(data->g.tex.uv, uv);
    data->g.tex.texNo = 0;
}

f32 *RectToXYWH(f32 *out, const f32 *rect, u32 center)
{
    f32 x, y;
    f32 w = rect[2] - rect[0];
    out[2] = w;
    f32 h = rect[3] - rect[1];
    out[3] = h;
    if (center & cIdObject::CENTER_X) {
        x = w * 0.5f;
    } else if (center & cIdObject::CENTER_RIGHT) {
        x = w;
    } else {
        x = 0.0f;
    }
    if (center & cIdObject::CENTER_Y) {
        y = h * 0.5f;
    } else if (center & cIdObject::CENTER_BOTTOM) {
        y = h;
    } else {
        y = 0.0f;
    }
    out[0] = rect[0] + x;
    out[1] = rect[1] + y;
    return out;
}

f32 *XYWHToRect(f32 *out, const f32 *xywh, u32 center)
{
    f32 w = xywh[2];
    f32 h = xywh[3];
    if (center & cIdObject::CENTER_X) {
        out[0] = xywh[0] - w * 0.5f;
        out[2] = xywh[0] + w * 0.5f;
    } else if (center & cIdObject::CENTER_RIGHT) {
        out[0] = xywh[0] - w;
        out[2] = xywh[0];
    } else {
        out[0] = xywh[0];
        out[2] = xywh[0] + w;
    }
    if (center & cIdObject::CENTER_Y) {
        out[1] = xywh[1] - h * 0.5f;
        out[3] = xywh[1] + h * 0.5f;
    } else if (center & cIdObject::CENTER_BOTTOM) {
        out[1] = xywh[1] - h;
        out[3] = xywh[1];
    } else {
        out[1] = xywh[1];
        out[3] = xywh[1] + h;
    }
    return out;
}

f32 *addXYWH_XY_dir(f32 *xywh, f32 *add, u32 center)
{
    if (center & cIdObject::CENTER_X) {
        xywh[0] += add[0];
    } else if (center & cIdObject::CENTER_RIGHT) {
        xywh[0] -= add[0];
    }
    if (center & cIdObject::CENTER_Y) {
        xywh[1] += add[1];
    } else if (center & cIdObject::CENTER_BOTTOM) {
        xywh[1] -= add[1];
    }
    return xywh;
}

cLoadID::cLoadID()
{
    file = NULL;
    header = NULL;
    texHeader = NULL;
    texData = NULL;
    polyHeader = NULL;
    polyData = NULL;
    isLoaded = 0;
    noLoadNum = 0;
}

cLoadID::~cLoadID()
{
    unload();
}

void cLoadID::set(void *file_)
{
    file = file_;
    header = (ID_FILE *)file_;
    texHeader = (ID_TEX_HEADER *)((u8 *)file_ + ((ID_FILE *)file_)->texHeader);
    texData = (ID_TEX_DATA *)((u8 *)file_ + ((ID_FILE *)file_)->texData);
    polyHeader = (ID_POLY_HEADER *)((u8 *)file_ + ((ID_FILE *)file_)->polyHeader);
    polyData = (ID_POLY_DATA *)((u8 *)file_ + ((ID_FILE *)file_)->polyData);
}

int cLoadID::load(u32 fileNo)
{
    unload();
    file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    set(file);
    isLoaded = 1;
    packNo = fileNo + 1;
    return 1;
}

void cLoadID::unload()
{
    if (isLoaded == 1) {
        Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1044);
        file = NULL;
        isLoaded = 0;
    }
}

ID_FILE *cLoadID::getHeader() const
{
    return header;
}

ID_TEX_HEADER *cLoadID::getTexHeader() const
{
    return texHeader;
}

ID_POLY_HEADER *cLoadID::getPolyHeader() const
{
    return polyHeader;
}

ID_TEX_DATA *cLoadID::getTexData(u32 no) const
{
    if (no >= texHeader->num) {
        return NULL;
    }
    return &texData[no];
}

int cLoadID::setNoLoadTexture(u32 fileNo)
{
    if (noLoadNum >= NO_LOAD_MAX) {
        return 0;
    }
    for (u32 i = 0; i < texHeader->num; i++) {
        ID_TEX_DATA *data = getTexData(i);
        if (data->fileNo == fileNo - FILE_ID_TEX) {
            noLoad[noLoadNum].data = *data;
            noLoad[noLoadNum].texNo = i;
            noLoadNum++;
            return 1;
        }
    }
    return 0;
}

int cLoadID::loadReplaceTexture(u32 fileNo, u32 newFileNo, cTexManager *texManager)
{
    NO_LOAD_TEX *tex = searchNoLoadFilecode(fileNo - FILE_ID_TEX);
    if (tex) {
        texManager->registTexure((int)newFileNo, tex->texNo, tex->data.vramKind);
        return 1;
    }
    return 0;
}

cLoadID::NO_LOAD_TEX *cLoadID::searchNoLoadFilecode(u32 fileNo)
{
    for (u32 i = 0; i < noLoadNum; i++) {
        if (noLoad[i].data.fileNo == fileNo) {
            return &noLoad[i];
        }
    }
    return NULL;
}

void cLoadID::settingTexManager(cTexManager *texManager, bool toRoomHeap)
{
    cLoadPack pack;
    pack.load(packNo, toRoomHeap);
    for (u32 i = 0; i < texHeader->num; i++) {
        ID_TEX_DATA *tex = getTexData(i);
        if (!searchNoLoadFilecode(tex->fileNo)) {
            if (pack.data == NULL) {
                texManager->registTexure((int)(tex->fileNo + FILE_ID_TEX), i, tex->vramKind);
            } else {
                texManager->registTexure(pack.get(i), i, tex->vramKind);
            }
        }
    }
    pack.release();
}

ID_POLY_DATA *cLoadID::getPolyData(u32 no) const
{
    if (no >= polyHeader->num) {
        return NULL;
    }
    return &polyData[no];
}

int cmpIDPoly(const void *a, const void *b)
{
    const ID_POLY_DATA *polyA = (const ID_POLY_DATA *)a;
    const ID_POLY_DATA *polyB = (const ID_POLY_DATA *)b;
    if (polyA->id == polyB->id) {
        return 0;
    } else if (polyA->id < polyB->id) {
        return -1;
    } else {
        return 1;
    }
}

ID_POLY_DATA *cLoadID::getPolyDataID(u32 id) const
{
    ID_POLY_DATA key;
    key.id = id;
    return (ID_POLY_DATA *)bsearch(&key, polyData, polyHeader->num, sizeof(ID_POLY_DATA), cmpIDPoly);
}

int RTItem::loadTex(const char *name)
{
    unloadTex();
    file = FileReadAlloc(name, cMemory::HEAP_DEFAULT, NULL);
    return file != NULL;
}

int RTItem::loadTex(int fileNo)
{
    unloadTex();
    file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    return file != NULL;
}

int RTItem::loadTex(void *file_)
{
    unloadTex();
    file = file_;
    isShared = 1;
    return 1;
}

void RTItem::unloadTex()
{
    if (isShared == 1) {
        file = NULL;
        isShared = 0;
    }
    if (file) {
        Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1321);
    }
    file = NULL;
}

cTexManager::cTexManager()
{
    vinfoNo = NULL;
    max = 0;
    registNum = 0;
    lastFileNo = -1;
}

cTexManager::~cTexManager()
{
    release();
}

void cTexManager::init(u16 max_)
{
    release();
    max = max_;
    if (max != 0) {
        vinfoNo = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1360) u32[max];
    }
    clear();
    lastFileNo = -1;
}

void cTexManager::release()
{
    clear();
    if (vinfoNo) {
        Memory.set_heapKindCheckFlag(0);
        delete[] vinfoNo;
    }
    vinfoNo = NULL;
    max = 0;
    releaseRTTex();
    lastFileNo = -1;
}

void cTexManager::releaseRTTex()
{
    realTimeTex.unloadTex();
}

void cTexManager::clear()
{
    for (int i = 0; i < max; i++) {
        vinfoNo[i] = VINFO_NO_NONE;
    }
    registNum = 0;
    lastFileNo = -1;
}

int cTexManager::registTexure(const char *name, u32 texNo, int vramKind)
{
    if (vinfoNo[texNo] == VINFO_NO_NONE) {
        if (max <= registNum) {
            return 0;
        }
        registNum++;
    }
    void *file = FileReadAlloc(name, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    vinfoNo[texNo] = cVram_work.Mem2vram_addr_id(-1, (u32 *)file, classVRAM::VRAM_SEND_T32, VinfoSub[vramKind].texAddr,
                                                 VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1459);
    lastFileNo = -1;
    return 1;
}

int cTexManager::registTexureTM2(const char *name, u32 texNo, int vramKind)
{
    if (vinfoNo[texNo] == VINFO_NO_NONE) {
        if (max <= registNum) {
            return 0;
        }
        registNum++;
    }
    void *file = FileReadAlloc(name, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    vinfoNo[texNo] = cVram_work.Mem2vram_addr_id(-1, (u32 *)file, classVRAM::VRAM_SEND_TIM2, VinfoSub[vramKind].texAddr,
                                                 VinfoSub[vramKind].loadClutNo, vramKind, 0);
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1515);
    lastFileNo = -1;
    return 1;
}

int cTexManager::registTexureT32(const char *name, u32 texNo, int vramKind, bool sendAgain)
{
    if (vinfoNo[texNo] == VINFO_NO_NONE) {
        if (max <= registNum) {
            return 0;
        }
        registNum++;
    }
    void *file = FileReadAlloc(name, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    vinfoNo[texNo] = cVram_work.Mem2vram_addr_id(-1, (u32 *)file, classVRAM::VRAM_SEND_T32, VinfoSub[vramKind].texAddr,
                                                 VinfoSub[vramKind].loadClutNo, vramKind, sendAgain == true ? classVRAM::SEND_AGAIN : 0);
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1576);
    lastFileNo = -1;
    return 1;
}

int cTexManager::registTexure(int fileNo, u32 texNo, int vramKind)
{
    if (vinfoNo[texNo] == VINFO_NO_NONE) {
        if (max <= registNum) {
            return 0;
        }
        registNum++;
    }
    void *file = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    if (!file) {
        return 0;
    }
    vinfoNo[texNo] = cVram_work.Mem2vram_addr_id(fileNo, (u32 *)file, classVRAM::VRAM_SEND_T32, VinfoSub[vramKind].texAddr,
                                                 VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1634);
    lastFileNo = fileNo;
    return 1;
}

int cTexManager::registTexure(void *file, u32 texNo, int vramKind)
{
    if (vinfoNo[texNo] == VINFO_NO_NONE) {
        if (max <= registNum) {
            return 0;
        }
        registNum++;
    }
    vinfoNo[texNo] = cVram_work.Mem2vram_addr_id(-1, (u32 *)file, classVRAM::VRAM_SEND_T32, VinfoSub[vramKind].texAddr,
                                                 VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    lastFileNo = -1;
    return 1;
}

int cTexManager::registTexureRealTimeSend(const char *name, int vramKind)
{
    if (!realTimeTex.loadTex(name)) {
        return 0;
    }
    realTimeTex.vinfoNo = cVram_work.Mem2vram_addr_id(-1, (u32 *)realTimeTex.file, classVRAM::VRAM_SEND_T32_OT, VinfoSub[vramKind].texAddr,
                                                      VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    lastFileNo = -1;
    return 1;
}

int cTexManager::registTexureRealTimeSend(int fileNo, int vramKind)
{
    if (!realTimeTex.loadTex(fileNo)) {
        return 0;
    }
    realTimeTex.vinfoNo = cVram_work.Mem2vram_addr_id(fileNo, (u32 *)realTimeTex.file, classVRAM::VRAM_SEND_T32_OT, VinfoSub[vramKind].texAddr,
                                                      VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    lastFileNo = fileNo;
    return 1;
}

int cTexManager::registTexureRealTimeSend(void *file, u32 fileNo, int vramKind)
{
    if (!realTimeTex.loadTex(file)) {
        return 0;
    }
    realTimeTex.vinfoNo = cVram_work.Mem2vram_addr_id(fileNo, (u32 *)realTimeTex.file, classVRAM::VRAM_SEND_T32_OT, VinfoSub[vramKind].texAddr,
                                                      VinfoSub[vramKind].loadClutNo, vramKind, classVRAM::SEND_AGAIN);
    lastFileNo = fileNo;
    return 1;
}

u32 cTexManager::getVinfoNo(u32 texNo)
{
    if (max < texNo) { /* a slip: max itself is let through, but has no slot */
        return 0;
    }
    return vinfoNo[texNo];
}

/* Returns the no-th texture (from 1) that is registered; *texNo gets its index. Searches only the first getRegistNum() slots, not all max. */
u32 cTexManager::getVinfoNoExist(u32 no, u32 *texNo)
{
    u32 count = 0;
    if (getRegistNum() < no || no == 0) {
        return 0;
    }
    for (u32 i = 0; i < getRegistNum(); i++) {
        if (getVinfoNo(i) != VINFO_NO_NONE) {
            count++;
        }
        if (no == count) {
            if (texNo) {
                *texNo = i;
            }
            return getVinfoNo(i);
        }
    }
    return 0;
}

int cTexManager::getRegistNum()
{
    return registNum;
}
