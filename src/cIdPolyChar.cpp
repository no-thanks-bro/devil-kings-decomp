/* An image: a quad with one of several palettes of its texture, for letters. */
#include "cIdPolyChar.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cIdPacket.h"
#include "libgraph.h"
#include "otw.h"

cIdPolyChar::cIdPolyChar()
{
    kind = KIND_CHAR;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV);
}

cIdPolyChar::cIdPolyChar(f32 left, f32 top, f32 right, f32 bottom, f32 *rgba, f32 *uv, f32 *rot)
    : cIdPoly4FT(left, top, right, bottom, rgba, uv, rot)
{
    kind = KIND_CHAR;
    setUpdateFlag(UPDATE_XYWH | UPDATE_RGBA | UPDATE_ROT | UPDATE_UV);
    clutNo = 0;
    SetRealTimeFlag(0);
}

cIdPolyChar::~cIdPolyChar()
{
}

void cIdPolyChar::SetClutNo(int no)
{
    int clutNoTbl[4] = { 0, 2, 4, 8 };
    clutNo = clutNoTbl[no];
}

/* The longest packet, in units of 16 bytes: the one with the texture twice */
enum
{
    CHAR_PACKET_SIZE = 25
};

/* The packet has the GS registers, then a strip of two triangles with the letter, and at the end the depth buffer is
   switched on again. A texture with 16 colours sets TEX0 twice, so its packet is longer. */
int cIdPolyChar::Trans(u32 *packet_, u32 *end)
{
    if (packet_ + CHAR_PACKET_SIZE * 4 >= end) {
        return 0;
    }

    VEC leftTop, rightBottom, rightTop, leftBottom;
    VEC uvLeftTop, uvRightBottom, uvRightTop, uvLeftBottom;
    copyVec(leftTop, pos[LEFT_TOP]);

    u64 *p = (u64 *)packet_;
    u32 *vifTag = packet_ + 2;
    sceGsTex0 tex0 = vramInfo->tex0Field;
    if (tex0.PSM == SCE_GS_PSMT4) {
        *p++ = DMATAG_END | (CHAR_PACKET_SIZE - 1);
        *p++ = 0;
        *p++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 8);
        *p++ = GIF_REGS_AD8;
    } else {
        *p++ = DMATAG_END | (CHAR_PACKET_SIZE - 2);
        *p++ = 0;
        *p++ = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
        *p++ = GIF_REGS_AD7;
    }
    *p++ = SCE_GS_SET_TEXCLUT(4, 0, 0);
    *p++ = SCE_GS_TEXCLUT;
    *p++ = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, zMask);
    *p++ = SCE_GS_ZBUF_1;
    *p++ = SCE_GS_SET_CLAMP(SCE_GS_CLAMP, SCE_GS_CLAMP, 0, 0, 0, 0);
    *p++ = SCE_GS_CLAMP_1;
    *p++ = SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR_MIPMAP_LINEAR, 1, 0, -200);
    *p++ = SCE_GS_TEX1_1;
    if (tex0.PSM == SCE_GS_PSMT4) {
        /* loads all palettes at once, as if they were one with 256 colours */
        tex0.PSM = SCE_GS_PSMT8;
        tex0.CSA = 0;
        tex0.CLD = CLD_LOAD;
        *(sceGsTex0 *)p++ = tex0;
        *p++ = SCE_GS_TEX0_1;
        vramInfo->tex0Field.PSM = SCE_GS_PSMT4;
        vramInfo->tex0Field.CSA = clutNo;
        vramInfo->tex0Field.CLD = 0;
        *p++ = vramInfo->tex0;
        *p++ = SCE_GS_TEX0_1;
        vramInfo->tex0Field.CSA = 0;
    } else {
        *p++ = vramInfo->tex0;
        *p++ = SCE_GS_TEX0_1;
    }
    *p++ = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 1, 0, 0, 0, 1, zTest);
    *p++ = SCE_GS_TEST_1;
    *p++ = alpha;
    *p++ = SCE_GS_ALPHA_1;
    *p++ = SCE_GIF_SET_TAG(1, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 0, 1, 0, 1, 0, 0, 0, 0), 0, 12);
    *p++ = GIF_REGS_FT4;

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

    copyVec(p, uvLeftTop);
    p += 2;
    sceVu0FTOI0Vector((int *)p, rgba);
    p += 2;
    sceVu0FTOI4Vector((int *)p, leftTop);
    p += 2;
    copyVec(p, uvRightTop);
    p += 2;
    sceVu0FTOI0Vector((int *)p, rgba);
    p += 2;
    sceVu0FTOI4Vector((int *)p, rightTop);
    p += 2;
    copyVec(p, uvLeftBottom);
    p += 2;
    sceVu0FTOI0Vector((int *)p, rgba);
    p += 2;
    sceVu0FTOI4Vector((int *)p, leftBottom);
    p += 2;
    copyVec(p, uvRightBottom);
    p += 2;
    sceVu0FTOI0Vector((int *)p, rgba);
    p += 2;
    sceVu0FTOI4Vector((int *)p, rightBottom);
    p += 2;

    *p++ = SCE_GIF_SET_TAG(1, 1, 0, 0, 0, 1);
    *p++ = SCE_GIF_REG_AD;
    *p++ = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 0);
    *p++ = SCE_GS_ZBUF_1;

    u32 size = (u32)p - (u32)packet_;
    vifTag[0] = 0;
    vifTag[1] = VIF_DIRECT | (size - 16) >> 4;
    packet = packet_;
    return size;
}

int cIdPolyChar::SetOT()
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
