/* An image: a textured quad. */
#include "cIdPoly4FT.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdPacket.h"
#include "libgraph.h"
#include "otw.h"

cIdPoly4FT::cIdPoly4FT()
{
    kind = KIND_4FT;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV);
}

cIdPoly4FT::cIdPoly4FT(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot)
    : cIdObject(left, top, right, bottom, rgba, uv, rot)
{
    kind = KIND_4FT;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV);
}

cIdPoly4FT::~cIdPoly4FT()
{
}

void cIdPoly4FT::SetUV(f32 left, f32 top, f32 right, f32 bottom)
{
    uv[0] = left;
    uv[1] = top;
    uv[2] = right;
    uv[3] = bottom;
}

void cIdPoly4FT::SetUV(f32 *uv)
{
    SetUV(uv[0], uv[1], uv[2], uv[3]);
}

void cIdPoly4FT::GetUV(f32 *uv_)
{
    uv_[0] = uv[0];
    uv_[1] = uv[1];
    uv_[2] = uv[2];
    uv_[3] = uv[3];
}

void cIdPoly4FT::Reset()
{
    cIdObject::Reset();
    texManager = NULL;
    vramInfo = NULL;
}

void cIdPoly4FT::SetVramInfo(u32 texNo_)
{
    texNo = texNo_;
    if (realTimeFlag != 1) {
        if (texManager->getVinfoNo(texNo) != VINFO_NO_NONE) {
            vramInfo = &Vinfo[texManager->getVinfoNo(texNo)];
        } else {
            vramInfo = &Vinfo[texManager->getVinfoNo(0)];
        }
    } else if (texManager->realTimeTex.vinfoNo != VINFO_NO_NONE) {
        vramInfo = &Vinfo[texManager->realTimeTex.vinfoNo];
    } else {
        vramInfo = &Vinfo[texManager->getVinfoNo(0)];
    }
}

void cIdPoly4FT::SetTexManager(cTexManager *texManager_)
{
    texManager = texManager_;
}

void cIdPoly4FT::SetVramInfo(VRAM_INFO *vramInfo_)
{
    vramInfo = vramInfo_;
}

/* The packet has the GS registers, then a strip of two triangles: left top, right top, left bottom, right bottom.
   ID_FIELD_SCALE: the frame buffer has half as many lines as the screen coordinates. */
int cIdPoly4FT::Trans(u32 *packet_, u32 *end)
{
    ID_PACKET_TEX *p = (ID_PACKET_TEX *)packet_;
    ID_PACKET_TEX *next = p + 1;
    if ((u32 *)next >= end) {
        return 0;
    }

    VEC leftTop, rightBottom, rightTop, leftBottom;
    VEC uvLeftTop, uvRightBottom, uvRightTop, uvLeftBottom;
    copyVec(leftTop, pos[LEFT_TOP]);

    p->dmaTag.d[0] = DMATAG_END | (sizeof(*p) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    p->regTag[1] = GIF_REGS_AD7;
    p->texclut.DATA = SCE_GS_SET_TEXCLUT(4, 0, 0);
    p->texclut.ADDR = SCE_GS_TEXCLUT;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, zMask);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->clamp.DATA = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    p->clamp.ADDR = SCE_GS_CLAMP_1;
    p->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    p->tex1.ADDR = SCE_GS_TEX1_1;
    vramInfo->tex0Field.CLD = CLD_LOAD;
    p->tex0.DATA = vramInfo->tex0;
    p->tex0.ADDR = SCE_GS_TEX0_1;
    vramInfo->tex0Field.CSA = 0;
    p->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, zTest);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = alpha;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 1, 0, 1, 0, 0, 0, 0), 0, 12);
    p->polyTag[1] = GIF_REGS_FT4;

    uvLeftTop[2] = 1.0f;
    uvRightBottom[2] = 1.0f;
    uvLeftTop[3] = 1.0f;
    uvRightBottom[3] = 1.0f;
    leftTop[0] = pos[LEFT_TOP][0] + SCREEN_LEFT;
    leftTop[1] = pos[LEFT_TOP][1] * ID_FIELD_SCALE + SCREEN_TOP;
    leftTop[2] = pos[LEFT_TOP][2];
    leftTop[3] = 1.0f;
    rightBottom[0] = pos[RIGHT_BOTTOM][0] + SCREEN_LEFT;
    rightBottom[1] = pos[RIGHT_BOTTOM][1] * ID_FIELD_SCALE + SCREEN_TOP;
    rightBottom[2] = pos[RIGHT_BOTTOM][2];
    rightBottom[3] = 1.0f;
    rightTop[0] = pos[RIGHT_TOP][0] + SCREEN_LEFT;
    rightTop[1] = pos[RIGHT_TOP][1] * ID_FIELD_SCALE + SCREEN_TOP;
    rightTop[2] = pos[RIGHT_TOP][2];
    rightTop[3] = 1.0f;
    leftBottom[0] = pos[LEFT_BOTTOM][0] + SCREEN_LEFT;
    leftBottom[1] = pos[LEFT_BOTTOM][1] * ID_FIELD_SCALE + SCREEN_TOP;
    leftBottom[2] = pos[LEFT_BOTTOM][2];
    leftBottom[3] = 1.0f;
    uvLeftTop[0] = uv[0];
    uvLeftTop[1] = uv[1];
    uvRightBottom[0] = uv[2];
    uvRightBottom[1] = uv[3];
    uvRightTop[0] = uv[2];
    uvRightTop[1] = uv[1];
    uvRightTop[2] = 1.0f;
    uvLeftBottom[0] = uv[0];
    uvLeftBottom[1] = uv[3];
    uvLeftBottom[2] = 1.0f;

    copyVec(p->vertex[0].uv, uvLeftTop);
    sceVu0FTOI0Vector(p->vertex[0].rgba, rgba);
    sceVu0FTOI4Vector(p->vertex[0].pos, leftTop);
    copyVec(p->vertex[1].uv, uvRightTop);
    sceVu0FTOI0Vector(p->vertex[1].rgba, rgba);
    sceVu0FTOI4Vector(p->vertex[1].pos, rightTop);
    copyVec(p->vertex[2].uv, uvLeftBottom);
    sceVu0FTOI0Vector(p->vertex[2].rgba, rgba);
    sceVu0FTOI4Vector(p->vertex[2].pos, leftBottom);
    copyVec(p->vertex[3].uv, uvRightBottom);
    sceVu0FTOI0Vector(p->vertex[3].rgba, rgba);
    sceVu0FTOI4Vector(p->vertex[3].pos, rightBottom);

    u32 size = (u32)next - (u32)p;
    p->dmaTag.w[2] = 0;
    p->dmaTag.w[3] = VIF_DIRECT | (size - 16) >> 4;
    packet = (u32 *)p;
    return size;
}

int cIdPoly4FT::SetOT()
{
    if (packet) {
        if (otType == OT_TYPE_ID) {
            cOtw_tag.set_ot_id(packet, packet, priority);
        } else {
            cOtw_tag.set_ot0(packet, packet, priority);
        }
    }
    return 0;
}

void cIdPoly4FT::getPoly(PolyData *data) const
{
    get_XYWH(data->xywh, data->rgba, data->rot, &data->priority, &data->center, &data->blendType);
    data->ft.uv[0] = uv[0];
    data->ft.uv[1] = uv[1];
    data->ft.uv[2] = uv[2];
    data->ft.uv[3] = uv[3];
    data->ft.texNo = texNo;
}

void cIdPoly4FT::setPoly(const PolyData *data)
{
    set_XYWH_rapid(data->xywh, data->rgba, data->rot, data->priority, data->center, data->blendType);
    if (getUpdateFlag() & UPDATE_UV) {
        SetUV((f32 *)data->ft.uv);
        SetVramInfo(data->ft.texNo);
    }
}

cIdPoly4FTi::cIdPoly4FTi()
{
    kind = KIND_4FTI;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV);
}

void cIdPoly4FTi::Reset()
{
    cIdObject::Reset();
    texManager = NULL;
    vramInfo = NULL;
}

/* As cIdPoly4FT::Trans(), but with integers: uvi in texels, posi in pixels. The GS counts both in sixteenths. */
int cIdPoly4FTi::Trans(u32 *packet_, u32 *end)
{
    ID_PACKET_TEX *p = (ID_PACKET_TEX *)packet_;
    ID_PACKET_TEX *next = p + 1;
    if ((u32 *)next >= end) {
        return 0;
    }

    IVEC uvLeftTop, uvRightBottom, uvRightTop, uvLeftBottom;
    IVEC leftTop, rightBottom, rightTop, leftBottom;
    copyVec(leftTop, posi[LEFT_TOP]);

    p->dmaTag.d[0] = DMATAG_END | (sizeof(*p) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    p->regTag[1] = GIF_REGS_AD7;
    p->texclut.DATA = SCE_GS_SET_TEXCLUT(4, 0, 0);
    p->texclut.ADDR = SCE_GS_TEXCLUT;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->clamp.DATA = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    p->clamp.ADDR = SCE_GS_CLAMP_1;
    p->tex1.DATA = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    p->tex1.ADDR = SCE_GS_TEX1_1;
    p->tex0.DATA = vramInfo->tex0;
    p->tex0.ADDR = SCE_GS_TEX0_1;
    vramInfo->tex0Field.CSA = 0;
    p->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, zTest);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = alpha;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 1, 0, 1, 0, 1, 0, 0), 0, 12);
    p->polyTag[1] = GIF_REGS_FT4_UV;

    uvLeftTop[2] = 1;
    uvRightBottom[2] = 1;
    uvLeftTop[3] = 1;
    uvRightBottom[3] = 1;
    leftTop[0] = (posi[LEFT_TOP][0] + SCREEN_LEFT) << 4;
    leftTop[1] = (posi[LEFT_TOP][1] / 2 + SCREEN_TOP) << 4;
    leftTop[2] = posi[LEFT_TOP][2] << 4;
    leftTop[3] = 1 << 4;
    rightBottom[0] = (posi[RIGHT_BOTTOM][0] + SCREEN_LEFT) << 4;
    rightBottom[1] = (posi[RIGHT_BOTTOM][1] / 2 + SCREEN_TOP) << 4;
    rightBottom[2] = posi[RIGHT_BOTTOM][2] << 4;
    rightBottom[3] = 1 << 4;
    rightTop[0] = (posi[RIGHT_TOP][0] + SCREEN_LEFT) << 4;
    rightTop[1] = (posi[RIGHT_TOP][1] / 2 + SCREEN_TOP) << 4;
    rightTop[2] = posi[RIGHT_TOP][2] << 4;
    rightTop[3] = 1 << 4;
    leftBottom[0] = (posi[LEFT_BOTTOM][0] + SCREEN_LEFT) << 4;
    leftBottom[1] = (posi[LEFT_BOTTOM][1] / 2 + SCREEN_TOP) << 4;
    leftBottom[2] = posi[LEFT_BOTTOM][2] << 4;
    leftBottom[3] = 1 << 4;
    uvLeftTop[0] = uvi[0] << 4;
    uvLeftTop[1] = uvi[1] << 4;
    uvRightBottom[0] = uvi[2] << 4;
    uvRightBottom[1] = uvi[3] << 4;
    uvRightTop[0] = uvi[2] << 4;
    uvRightTop[1] = uvi[1] << 4;
    uvRightTop[2] = 1;
    uvLeftBottom[0] = uvi[0] << 4;
    uvLeftBottom[1] = uvi[3] << 4;
    uvLeftBottom[2] = 1;

    copyVec(p->vertex[0].uv, uvLeftTop);
    copyVec(p->vertex[0].rgba, rgbai);
    copyVec(p->vertex[0].pos, leftTop);
    copyVec(p->vertex[1].uv, uvRightTop);
    copyVec(p->vertex[1].rgba, rgbai);
    copyVec(p->vertex[1].pos, rightTop);
    copyVec(p->vertex[2].uv, uvLeftBottom);
    copyVec(p->vertex[2].rgba, rgbai);
    copyVec(p->vertex[2].pos, leftBottom);
    copyVec(p->vertex[3].uv, uvRightBottom);
    copyVec(p->vertex[3].rgba, rgbai);
    copyVec(p->vertex[3].pos, rightBottom);

    u32 size = (u32)next - (u32)p;
    p->dmaTag.w[2] = 0;
    p->dmaTag.w[3] = VIF_DIRECT | (size - 16) >> 4;
    packet = (u32 *)p;
    return size;
}

void cIdPoly4FTi::SetVramInfo(u32 texNo_)
{
    texNo = texNo_;
    if (texManager->getVinfoNo(texNo) != VINFO_NO_NONE) {
        vramInfo = &Vinfo[texManager->getVinfoNo(texNo)];
    } else {
        vramInfo = &Vinfo[texManager->getVinfoNo(0)];
    }
}

void cIdPoly4FTi::SetTexManager(cTexManager *texManager_)
{
    texManager = texManager_;
}

void cIdPoly4FTi::SetVramInfo(VRAM_INFO *vramInfo_)
{
    vramInfo = vramInfo_;
}

int cIdPoly4FTi::SetOT()
{
    if (packet) {
        if (otType == OT_TYPE_ID) {
            cOtw_tag.set_ot_id(packet, packet, priority);
        } else {
            cOtw_tag.set_ot0(packet, packet, priority);
        }
    }
    return 0;
}

void cIdPoly4FTi::getPoly(PolyData *data) const
{
}

void cIdPoly4FTi::setPoly(const PolyData *data)
{
}
