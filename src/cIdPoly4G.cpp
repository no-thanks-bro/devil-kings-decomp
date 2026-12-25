/* An image: a quad with a colour for each vertex. */
#include "cIdPoly4G.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdPacket.h"
#include "libgraph.h"
#include "otw.h"

cIdPoly4G::cIdPoly4G()
{
    kind = KIND_4G;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_RGBA_EX);
}

cIdPoly4G::cIdPoly4G(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot)
    : cIdObject(left, top, right, bottom, rgba, uv, rot)
{
    kind = KIND_4G;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_RGBA_EX);
}

cIdPoly4G::~cIdPoly4G()
{
}

void cIdPoly4G::SetRgba1(const f32 *rgba)
{
    copyVec(rgba1, rgba);
}

void cIdPoly4G::SetRgba2(const f32 *rgba)
{
    copyVec(rgba2, rgba);
}

void cIdPoly4G::SetRgba3(const f32 *rgba)
{
    copyVec(rgba3, rgba);
}

/* The packet has the GS registers, then a strip of two triangles. The colours: rgba left top, rgba2 right top, rgba3
   left bottom, rgba1 right bottom. */
int cIdPoly4G::Trans(u32 *packet_, u32 *end)
{
    ID_PACKET<4> *p = (ID_PACKET<4> *)packet_;
    ID_PACKET<4> *next = p + 1;
    if ((u32 *)next >= end) {
        return 0;
    }

    VEC leftTop, rightBottom, rightTop, leftBottom;
    copyVec(leftTop, pos[LEFT_TOP]);

    p->dmaTag.d[0] = DMATAG_END | (sizeof(*p) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 4);
    p->regTag[1] = GIF_REGS_AD4;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, zMask);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->clamp.DATA = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    p->clamp.ADDR = SCE_GS_CLAMP_1;
    p->test.DATA = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, zTest);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = alpha;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 0, 0, 1, 0, 0, 0, 0), 0, 8);
    p->polyTag[1] = GIF_REGS_F4;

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

    sceVu0FTOI0Vector(p->vertex[0].rgba, rgba);
    sceVu0FTOI4Vector(p->vertex[0].pos, leftTop);
    sceVu0FTOI0Vector(p->vertex[1].rgba, rgba2);
    sceVu0FTOI4Vector(p->vertex[1].pos, rightTop);
    sceVu0FTOI0Vector(p->vertex[2].rgba, rgba3);
    sceVu0FTOI4Vector(p->vertex[2].pos, leftBottom);
    sceVu0FTOI0Vector(p->vertex[3].rgba, rgba1);
    sceVu0FTOI4Vector(p->vertex[3].pos, rightBottom);

    u32 size = (u32)next - (u32)p;
    p->dmaTag.w[2] = 0;
    p->dmaTag.w[3] = VIF_DIRECT | (size - 16) >> 4;
    packet = (u32 *)p;
    return size;
}

int cIdPoly4G::SetOT()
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

void cIdPoly4G::getPoly(PolyData *data) const
{
    get_XYWH(data->xywh, data->rgba, data->rot, &data->priority, &data->center, &data->blendType);
    copyVec(data->g.rgba1, rgba1);
    copyVec(data->g.rgba2, rgba2);
    copyVec(data->g.rgba3, rgba3);
}

void cIdPoly4G::setPoly(const PolyData *data)
{
    set_XYWH_rapid(data->xywh, data->rgba, data->rot, data->priority, data->center, data->blendType);
    if (getUpdateFlag() & UPDATE_RGBA_EX) {
        SetRgba1(data->g.rgba1);
        SetRgba2(data->g.rgba2);
        SetRgba3(data->g.rgba3);
    }
}
