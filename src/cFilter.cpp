/* The effects over the whole screen: fog, blur, glare, brightness. */
#include "cCamera.h"
#include "cFilter.h"
#include "cIdDrawManager.h"
#include "cIdPacket.h"
#include "cIdPoly3F.h"
#include "cObj.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "caplib.h"
#include "eeregs.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "main.h"
#include "otw.h"
#include "sub.h"

cFILTER filter_sys;
u32 clut_fog[256] __attribute__((aligned(128)));

/* All of these packets draw with the second set of the registers. The image is around 2048: 512 pixels wide from
   SCREEN_LEFT on, 224 high from SCREEN_TOP on. The registers count in sixteenths of a pixel. */
#define OFS_X (SCREEN_LEFT * 16)
#define OFS_Y (SCREEN_TOP * 16)

/* Where the palette of an effect is stored in GS memory: the last slot for palettes. */
#define FILTER_CLUT_ADDR (VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4)

/* The small images in VRAM_STENCIL: the one of view_to_stencil(), followed by these two. */
#define BRIGHTNESS_ADDR (VinfoSub[VRAM_STENCIL].addr + 0x200)
#define GLARE_ADDR (VinfoSub[VRAM_STENCIL].addr + 0x400)

/* The tables on the scratchpad; make_clut() sorts the palette into the area in front of them. */
#define SCRATCH_CLUT (SCRATCHPAD + 0x400)
#define SCRATCH_LEVEL (SCRATCHPAD + 0x800)
#define SCRATCH_LEVEL_NO (SCRATCHPAD + 0x900)

/* A colour from its four bytes. */
#define PACK_RGBA(c) ((c)[0] | ((c)[1] << 8) | ((c)[2] << 16) | ((c)[3] << 24))

enum
{
    FOG_CLUT_MIDDLE = 146, /* clut_fog: this entry has the colour of the room; the entries before and after it get darker and brighter */
    BEHIND_OT_PRIORITY = 898, /* end_set(): far behind in the drawing order of the models, */
    FILTER_OT_PRIORITY = 4    /* or in the ordering table that is drawn over them */
};

/* Takes over the file of the room, and creates the palette of its fog, which nothing reads: fog() is empty. */
void cFILTER::init_game(u32 data)
{
    if (data == 0) {
        param.blurType = BLUR_TYPE_MIX;
        param.blurAlpha = 0x20;
    } else {
        param = *(FILTER_PARAM *)data;

        u8 rgba[4];
        u32 i;
        u8 r;
        u8 g;
        u8 b;
        u8 a;

        u32 *mid = &clut_fog[FOG_CLUT_MIDDLE];
        *mid = PACK_RGBA(param.fogColor);
        r = param.fogColor[0];
        g = param.fogColor[1];
        b = param.fogColor[2];
        a = param.fogColor[3];
        for (i = FOG_CLUT_MIDDLE - 1; i != -1; i--) {
            if ((i & 7) == 0) {
                rgba[0] = 0;
                rgba[1] = 0;
                rgba[2] = 0;
                rgba[3] = 0;
            } else {
                rgba[0] = r;
                rgba[1] = g;
                rgba[2] = b;
                /* Every eighth entry is transparent black. The colour goes on behind it as if it were not there. */
                rgba[3] = a;
                for (u32 j = 0; j < 4; j++) {
                    if (rgba[j] != 0)
                        rgba[j]--;
                }
                r = rgba[0];
                g = rgba[1];
                b = rgba[2];
                a = rgba[3];
            }
            clut_fog[i] = PACK_RGBA(rgba);
        }
        r = param.fogColor[0];
        g = param.fogColor[1];
        b = param.fogColor[2];
        a = param.fogColor[3];
        for (i = FOG_CLUT_MIDDLE + 1; i < 256; i++) {
            if ((i & 7) == 0) {
                rgba[0] = 0;
                rgba[1] = 0;
                rgba[2] = 0;
                rgba[3] = 0;
            } else {
                rgba[0] = r;
                rgba[1] = g;
                rgba[2] = b;
                rgba[3] = a;
                for (u32 j = 0; j < 4; j++) {
                    if (rgba[j] != 0xFF)
                        rgba[j]++;
                }
                r = rgba[0];
                g = rgba[1];
                b = rgba[2];
                a = rgba[3];
            }
            clut_fog[i] = PACK_RGBA(rgba);
        }
    }
    if (param.glareEnd == 0)
        param.glareEnd = 0x60;
    blurOn = 0;
    blurKind = BLUR_KIND_NONE;
    blurDir = BLUR_DIR_NONE;
    dirX1 = 0;
    dirY1 = 0;
    dirX2 = 0;
    dirY2 = 0;
    uvOfsX1 = 0;
    uvOfsY1 = 0;
    uvOfsX2 = 0;
    uvOfsY2 = 0;
    blurTime = 0;
    linesReady = 0;
    lineNum = 0;
    blurSize = 0;
    blurAlpha = 0;
    radiusX = 0;
    radiusY = 0;
    lineWidth = 0;
    lineWidthRand = 0;
    lineColor[0] = 255.0f;
    lineColor[1] = 255.0f;
    lineColor[2] = 255.0f;
    lineColor[3] = 128.0f;
    startAngle = 0;
    angleRange = 0;
    ofsX = 0;
    ofsY = 0;
    linesDisp = 1;
    linesMove = 1;
    on = 1;
}

void cFILTER::InitContener()
{
    lines.clear();
    lines.reserve(32);
}

/* The packet is written past the cache of the processor. */
void cFILTER::init_loop()
{
    packetPos = (u64 *)(((u32)packet | 0x20000000) + 0x10);
}

/* Builds the two packets with the effects of this frame. The first has the glare, and can be drawn early (behindOt).
   The second has the blur, the copy of the image for the blur of the next frame, and the blurred distance (zmap). Both set
   the registers back at their end. */
void cFILTER::main()
{
    u8 alpha = 0;
    u64 clr = 0;
    SYSTEM_WORK *sys = &Sys;

    if (!on)
        return;

    u32 frame = sys->bufferNo ? VinfoSub[VRAM_FRAME0].addr : VinfoSub[VRAM_FRAME1].addr;

    packetTop = (u32 *)(packetPos - 2);
    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_COLCLAMP, 1);
    view_to_stencil(frame, VinfoSub[VRAM_STENCIL].addr);
    if (Flg_ck(Sys.debugFlag, DBG_BRIGHTNESS_VIEW)) {
        brightness_level_make(frame);
        brightness_level_view(frame);
    } else if (param.glareA != 0) {
        brightness_level_make(frame);
        if (param.glareType == GLARE_TYPE_BLACK) {
            glare_clut_black();
            clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
            alpha = param.glareA;
        } else {
            glare_clut_white();
            clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
            alpha = param.glareA;
        }
        glare(frame, clr, alpha);
    }
    gif_tag_end();
    gif_tag_start(1, SCE_GIF_REG_AD);
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_XYOFFSET_2, *(u64 *)&sys->dbuff.draw12.xyoffset2);
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 0));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL));
    pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 511, 0, 223));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0));
    gif_tag_end();
    end_set(param.behindOt);

    packetTop = (u32 *)packetPos;
    packetPos += 2;
    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_COLCLAMP, 1);
    if (param.blurAlpha != 0) {
        if (blurOn == 0) {
            switch (param.blurType) {
                case BLUR_TYPE_ADD:
                    clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0);
                    alpha = param.blurAlpha;
                    break;
                case BLUR_TYPE_MIX:
                default:
                    if (on) { /* always true: without it main() has already returned */
                        clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CD, param.blurAlpha);
                        alpha = 0x80;
                    } else {
                        clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CD, 0);
                        alpha = 0;
                    }
                    break;
            }
        } else if (blurOn == 1) {
            clr = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CD, blurAlpha);
            alpha = 0x80;
        }
        blur(frame, clr, alpha);
    }
    view_to_stencil(frame, VinfoSub[VRAM_BLUR].texAddr);
    if (param.zmapOn) {
        zmap(frame);
        fog(frame);
    }
    gif_tag_end();
    gif_tag_start(1, SCE_GIF_REG_AD);
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_XYOFFSET_2, *(u64 *)&sys->dbuff.draw12.xyoffset2);
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 0));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL));
    pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 511, 0, 223));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0));
    gif_tag_end();
    end_set(0);
}

/* Adds one register to the packet. */
void cFILTER::pack(u64 reg, u64 data)
{
    packetPos[0] = data;
    packetPos[1] = reg;
    packetPos += 2;
    gifNum++;
}

/* Adds a register with two floats: ST. */
void cFILTER::pack_f(u64 reg, f32 a, f32 b)
{
    f32 *data = (f32 *)packetPos;

    data[0] = a;
    data[1] = b;
    packetPos[1] = reg;
    packetPos += 2;
    gifNum++;
}

void cFILTER::gif_tag_start(u8 eop, u64 reg)
{
    gifEop = eop;
    gifReg = reg;
    gifNum = 0;
    gifTag = packetPos;
    packetPos += 2;
}

void cFILTER::gif_tag_end()
{
    gifTag[0] = SCE_GIF_SET_TAG(gifNum, gifEop, 0, 0, 0, 1);
    gifTag[1] = gifReg;
}

/* The packet is complete and is added to the drawing order. */
void cFILTER::end_set(u8 behindOt)
{
    u32 *top = (u32 *)((u32)packetTop & 0xFFFFFFF);
    u32 size = ((((u32)packetPos & 0xFFFFFFF) - (u32)top) >> 4) - 1;

    u32 *vif = top + 2;

    *(u64 *)top = size | DMATAG_END;
    vif[0] = VIF_FLUSH;
    vif[1] = 0;
    if (size != 0)
        vif[1] = size | VIF_DIRECT;
    if (behindOt == 1)
        cOtw_tag.set_ot0(top, top, BEHIND_OT_PRIORITY);
    else
        cOtw_tag.set_fil_ot(top, top, FILTER_OT_PRIORITY);
}

/* Draws the blurred image of view_to_stencil() over what is far away: the depth is made into an alpha, which chooses the strength. */
void cFILTER::zmap(u32 frame)
{
    u32 i;
    u32 j;

    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_COLCLAMP, 1);
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(VinfoSub[VRAM_STENCIL].addr >> 5, 8, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 0));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 224));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_ZBUFF].addr, 8, SCE_GS_PSMZ16S, 9, 8, 1, SCE_GS_DECAL, 0, 0, 0, 0, 0));
    pack(SCE_GS_TEX1_2, 0);
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    for (j = 0; j < 8; j++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 9, 224 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, 0xFFFF));
    }
    conv_G2A(VinfoSub[VRAM_STENCIL].addr, VinfoSub[VRAM_STENCIL].addr);

    u32 *clut = (u32 *)SCRATCH_CLUT;
    u8 *level = (u8 *)SCRATCH_LEVEL;
    u8 *levelNo = (u8 *)SCRATCH_LEVEL_NO;
    j = 0;
    for (i = 0; i < 256; i++) {
        level[j] = i;
        levelNo[i] = j;
        if (i & 7)
            j++;
    }
    for (i = 0; i < 256; i++)
        clut[i] = level[(~i >> 3) & 0x1F] << 24;
    gif_tag_end();
    make_clut(FILTER_CLUT_ADDR, (u32 *)SCRATCH_CLUT);

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(VinfoSub[VRAM_STENCIL].addr >> 5, 8, SCE_GS_PSMCT32, 0xFFFFFF));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL));
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 224));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 511, 0, 223));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 8, SCE_GS_PSMT8H, 9, 8, 1, SCE_GS_DECAL,
                                        FILTER_CLUT_ADDR, 0, 0, 0, 1));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 1));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0));
    for (j = 0; j < 8; j++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0x1BFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 9, 224 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, 0x1BFF));
    }
    /* level has only 224 entries: the last colours are made of what lies behind them */
    for (i = 0; i < 256; i++)
        clut[i] = level[(u8)(levelNo[i] + 0x20)] << 24;
    gif_tag_end();
    make_clut(FILTER_CLUT_ADDR, (u32 *)SCRATCH_CLUT);

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 8, SCE_GS_PSMT8H, 9, 8, 1, SCE_GS_DECAL,
                                        FILTER_CLUT_ADDR, 0, 0, 0, 1));
    for (i = 1; i < 7; i++) {
        for (j = 0; j < 8; j++) {
            pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 223));
            pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
            pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, i * 1024 - 1));
            pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 9, 224 * 16 + 9));
            pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, i * 1024 - 1));
        }
    }
}

void cFILTER::fog(u32 frame)
{
}

/* Copies the image, half as wide and high. */
void cFILTER::view_to_stencil(u32 frame, u32 to)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(to >> 5, 4, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 0));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 1, 511, 0, 223));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, 8, SCE_GS_PSMCT32, 9, 8, 1, SCE_GS_DECAL, 0, 0, 0, 0, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 1));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    for (u32 i = 0; i < 4; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 127));
        pack(SCE_GS_UV, SCE_GS_SET_UV(16, 16));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 18, 224 * 16 + 18));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 256 * 16, OFS_Y + 128 * 16, 0xFFFF));
    }
}

/* How far each edge of the previous frame is moved before blur() draws it over the new one: X1 and Y1 the left and
   upper edge, X2 and Y2 the right and lower one. It is twice as far in x, because a line of the frame buffer is as high as
   two pixels are wide. */
void cFILTER::SetBlurDirType(int dir)
{
    blurDir = dir;
    switch (dir) {
        case BLUR_DIR_REV_SPREAD:
            dirX1 = blurSize * 2;
            dirY1 = blurSize;
            dirX2 = -(blurSize * 2);
            dirY2 = -blurSize;
            uvOfsX1 = 0;
            uvOfsY1 = 0;
            uvOfsX2 = 0;
            uvOfsY2 = 0;
            break;
        case BLUR_DIR_SPREAD:
            dirX1 = -(blurSize * 2);
            dirY1 = -blurSize;
            dirX2 = blurSize * 2;
            dirY2 = blurSize;
            uvOfsX1 = 0;
            uvOfsY1 = 0;
            uvOfsX2 = 0;
            uvOfsY2 = 0;
            break;
        case BLUR_DIR_RIGHT:
            dirX1 = blurSize * 2;
            dirY1 = 0;
            dirX2 = blurSize;
            dirY2 = 0;
            uvOfsX1 = 0;
            uvOfsY1 = 0;
            uvOfsX2 = 0;
            uvOfsY2 = 0;
            break;
        case BLUR_DIR_LEFT:
            dirX1 = -(blurSize * 2);
            dirY1 = 0;
            dirX2 = -blurSize;
            dirY2 = 0;
            uvOfsX1 = 0;
            uvOfsY1 = 0;
            uvOfsX2 = 0;
            uvOfsY2 = 0;
            break;
        case BLUR_DIR_NONE:
        case BLUR_DIR_ROLING:
            dirX1 = 0;
            dirY1 = 0;
            dirX2 = 0;
            dirY2 = 0;
            uvOfsX1 = 0;
            uvOfsY1 = 0;
            uvOfsX2 = 0;
            uvOfsY2 = 0;
            break;
    }
}

void cFILTER::SetBlurParamCommon(int time, int size, int alpha)
{
    blurSize = size;
    blurAlpha = alpha;
    blurTime = time;
}

void cFILTER::ReqBlurEffLines(int time, int size, int alpha, int num, int radiusX, int radiusY, int ofsX, int ofsY, int width,
                              int widthRand, int startAngle, int angleRange, f32 *color)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_SPREAD);
    if (linesReady == 1) {
        for (vector<cIdObject *>::iterator it = lines.begin(); it != lines.end(); it++)
            grIdDrawManager->ReturnIdObject(*it);
        lines.clear();
        linesReady = 0;
    }
    if (num <= LINE_MAX)
        lineNum = num;
    else
        lineNum = LINE_MAX;
    this->radiusX = radiusX;
    this->radiusY = radiusY;
    this->ofsX = ofsX;
    this->ofsY = ofsY;
    lineWidth = width;
    lineWidthRand = widthRand;
    this->startAngle = startAngle;
    this->angleRange = angleRange;
    copyVec(lineColor, color);
}

/* This one and those below ask for the kind BLUR_KIND_LINES too, so MoveSpread() and the others like it never run. */
void cFILTER::ReqBlurEffSpread(int time, int size, int alpha)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_SPREAD);
}

void cFILTER::ReqBlurEffRevSpread(int time, int size, int alpha)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_REV_SPREAD);
}

void cFILTER::ReqBlurEffRight(int time, int size, int alpha)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_RIGHT);
}

void cFILTER::ReqBlurEffLeft(int time, int size, int alpha)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_LEFT);
}

void cFILTER::ReqBlurEffRoling(int time, int size, int alpha)
{
    blurOn = 1;
    blurKind = BLUR_KIND_LINES;
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_ROLING);
}

void cFILTER::SetBlurEffLinesParam(int time, int size, int alpha, int num, int radiusX, int radiusY, int ofsX, int ofsY,
                                   int width, int widthRand, int startAngle, int angleRange, f32 *color)
{
    SetBlurParamCommon(time, size, alpha);
    SetBlurDirType(BLUR_DIR_SPREAD);
    if (num <= LINE_MAX)
        lineNum = num;
    else
        lineNum = LINE_MAX;
    this->radiusX = radiusX;
    this->radiusY = radiusY;
    this->ofsX = ofsX;
    this->ofsY = ofsY;
    lineWidth = width;
    lineWidthRand = widthRand;
    this->startAngle = startAngle;
    this->angleRange = angleRange;
    copyVec(lineColor, color);
}

void cFILTER::BlurEffEnd()
{
    if (blurKind == BLUR_KIND_LINES) {
        for (vector<cIdObject *>::iterator it = lines.begin(); it != lines.end(); it++)
            grIdDrawManager->ReturnIdObject(*it);
        lines.clear();
        linesReady = 0;
    }
    blurOn = 0;
    blurKind = BLUR_KIND_NONE;
    SetBlurDirType(BLUR_DIR_NONE);
}

void cFILTER::MoveBlurCommon()
{
    if (blurTime != -1) {
        blurTime--;
        if (blurTime == 0)
            BlurEffEnd();
    }
}

/* Thin triangles from outside the screen towards the player, from the angles startAngle to startAngle + angleRange; made again every frame. */
void cFILTER::MoveLinesBlur()
{
    f32 angle = 0.0f;

    if (Flg_ck(Sys.stopFlag, STOP_36))
        return;

    int rnd = Rnd();
    cPl *pl = PlCtrl.pPl;
    MTX rot;
    VEC dir = {1.0f, 0.0f, 0.0f, 1.0f};
    VEC corner[4];

    memset(corner, 0, sizeof(corner));
    if (linesReady == 1) {
        for (vector<cIdObject *>::iterator it = lines.begin(); it != lines.end(); it++)
            grIdDrawManager->ReturnIdObject(*it);
        lines.clear();
        linesReady = 0;
    }
    if (linesReady == 0) {
        for (int i = 0; i < lineNum; i++) {
            cIdPoly3F *line = grIdDrawManager->ReqIdPoly3F();
            if (line != NULL) {
                line->SetPriority(5);
                lines.push_back(line);
                line->otType = cIdObject::OT_TYPE_GAME;
                if (linesDisp == 1)
                    line->DrawOn();
                else
                    line->DrawOff();
            }
        }
        linesReady = 1;
    }

    VEC center;

    sceVu0ApplyMatrix(center, CamWork.worldScreen[0], pl->pos);
    angle = startAngle;
    center[0] = center[0] / center[3] - SCREEN_LEFT;
    center[1] = center[1] / center[3] - SCREEN_TOP;
    if (linesMove == 1) {
        for (vector<cIdObject *>::iterator it = lines.begin(); it != lines.end(); it++) {
            f32 w;
            f32 h;

            angle += angleRange / lineNum + rnd % 16;
            if (startAngle + angleRange < angle)
                angle -= angleRange;
            dir[0] = 1.0f;
            dir[1] = 0.0f;
            dir[2] = 0.0f;
            dir[3] = 1.0f;
            f32 theta = Adjust_theta(angle * (3.1415927f / 180.0f));
            sceVu0UnitMatrix(rot);
            sceVu0RotMatrixZ(rot, rot, theta);
            sceVu0ApplyMatrix(dir, rot[0], dir);
            corner[2][0] = center[0] + dir[0] * radiusX + ofsX;
            corner[2][1] = center[1] + dir[1] * radiusY + ofsY;
            /* a line begins 400 points from the middle of the screen, outside of it */
            dir[0] = dir[0] * 400.0f + 256.0f;
            dir[1] = dir[1] * 400.0f + 224.0f;
            if (angle >= 45.0f && angle < 135.0f) {
                w = lineWidth + rnd % lineWidthRand;
                h = 0.0f;
            } else if (angle >= 135.0f && angle < 225.0f) {
                w = 0.0f;
                h = lineWidth + rnd % lineWidthRand;
            } else if (angle >= 225.0f && angle < 315.0f) {
                w = lineWidth + rnd % lineWidthRand;
                h = 0.0f;
            } else {
                w = 0.0f;
                h = lineWidth + rnd % lineWidthRand;
            }
            corner[0][0] = dir[0] + w;
            corner[0][1] = dir[1] + h;
            corner[1][0] = dir[0] - w;
            corner[1][1] = dir[1] - h;
            (*it)->SetRect(corner[0], corner[1], corner[2], corner[3]);
            (*it)->SetRgba(lineColor);
        }
    }
    MoveBlurCommon();
}

void cFILTER::MoveSpread()
{
    MoveBlurCommon();
}

void cFILTER::MoveRevSpread()
{
    MoveBlurCommon();
}

void cFILTER::MoveRight()
{
    MoveBlurCommon();
}

void cFILTER::MoveLeft()
{
    MoveBlurCommon();
}

void cFILTER::MoveRoling()
{
    MoveBlurCommon();
}

void cFILTER::Move()
{
    switch (blurKind) {
        case BLUR_KIND_NONE:
            break;
        case BLUR_KIND_LINES:
            MoveLinesBlur();
            break;
        case BLUR_KIND_SPREAD:
            MoveSpread();
            break;
        case BLUR_KIND_REV_SPREAD:
            MoveRevSpread();
            break;
        case BLUR_KIND_RIGHT:
            MoveRight();
            break;
        case BLUR_KIND_LEFT:
            MoveLeft();
            break;
        case BLUR_KIND_ROLING:
            MoveRoling();
            break;
        case BLUR_KIND_7:
            break;
    }
}

/* Draws the previous frame over the new one. */
void cFILTER::blur(u32 frame, u64 blend, u8 alpha)
{
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0xFF000000));
    pack(SCE_GS_ALPHA_2, blend);
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 1));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_BLUR].texAddr, 4, SCE_GS_PSMCT32, 8, 7, 0, SCE_GS_DECAL,
                                        0, 0, 0, 0, 0));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 223));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0));
    for (u32 i = 0; i < 8; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(uvOfsX1, uvOfsY1));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + dirX1 * 16, OFS_Y + dirY1 * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV((512 - uvOfsX2) / 2 * 16, 128 * 16 + uvOfsY2 * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ((dirX2 + SCREEN_LEFT + 512) * 16, (dirY2 + SCREEN_TOP + 224) * 16, 0xFFFF));
    }
}

/* The brightness of the image as an alpha, from the green of view_to_stencil(). */
void cFILTER::brightness_level_make(u32 frame)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(BRIGHTNESS_ADDR >> 5, 4, SCE_GS_PSMCT16, 0x3FFF));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 255, 0, 256));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 4, SCE_GS_PSMCT16, 8, 8, 1, SCE_GS_DECAL,
                                        0, 0, 0, 0, 0));
    for (u32 i = 0; i < 8; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 255));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + 8 * 16, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16 + 9, 256 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 264 * 16, OFS_Y + 256 * 16, 0xFFFF));
    }
}

/* Shows it in place of the image, for the developers. */
void cFILTER::brightness_level_view(u32 frame)
{
    u32 i;

    gif_tag_end();
    u32 *clut = (u32 *)SCRATCH_CLUT;
    for (i = 0; i < 256; i++) {
        u8 level = i;
        clut[i] = level | (level << 8) | (level << 16) | (level << 24);
    }
    make_clut(FILTER_CLUT_ADDR, (u32 *)SCRATCH_CLUT);

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 1));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(BRIGHTNESS_ADDR, 4, SCE_GS_PSMT8H, 8, 7, 0, SCE_GS_DECAL,
                                        FILTER_CLUT_ADDR, 0, 0, 0, 1));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 223));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    pack(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    for (i = 0; i < 8; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16, 128 * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, 0xFFFF));
    }
}

/* The palette of the glare: it grows from glareStart to glareEnd. The steps are made for the way up to 257, so the full
   colour of the room is reached only when glareEnd is at the end too. */
void cFILTER::glare_clut_white()
{
    u8 rgba[4] = {0, 0, 0, 0};
    f32 now[4];
    f32 step[4];

    step[0] = (f32)param.glareR / (f32)(257 - param.glareStart);
    step[1] = (f32)param.glareG / (f32)(257 - param.glareStart);
    step[2] = (f32)param.glareB / (f32)(257 - param.glareStart);
    step[3] = (f32)param.glareA / (f32)(257 - param.glareStart);
    now[0] = 0.0f;
    now[1] = 0.0f;
    now[2] = 0.0f;
    now[3] = 0.0f;
    u32 *clut = (u32 *)SCRATCH_CLUT;
    for (u32 i = 0; i < 256; i++) {
        if (i < param.glareEnd) {
            if (i > param.glareStart) {
                now[0] += step[0];
                now[1] += step[1];
                now[2] += step[2];
                now[3] += step[3];
                rgba[0] = (int)now[0];
                rgba[1] = (int)now[1];
                rgba[2] = (int)now[2];
                rgba[3] = (int)now[3];
                clut[i] = PACK_RGBA(rgba);
            } else {
                clut[i] = 0;
            }
        } else {
            clut[i] = PACK_RGBA(rgba);
        }
    }
    gif_tag_end();
    make_clut(FILTER_CLUT_ADDR, (u32 *)SCRATCH_CLUT);
    gif_tag_start(0, SCE_GIF_REG_AD);
}

void cFILTER::glare_clut_black()
{
    glare_clut_white();
}

/* Draws the bright parts of the image over it, blurred. */
void cFILTER::glare(u32 frame, u64 blend, u8 alpha)
{
    u32 i;
    u32 j;

    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, SCE_GS_LINEAR, SCE_GS_LINEAR, 0, 0, 0));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(GLARE_ADDR >> 5, 4, SCE_GS_PSMCT32, 0xFF000000));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0, 1));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(BRIGHTNESS_ADDR, 4, SCE_GS_PSMT8H, 8, 7, 0, SCE_GS_DECAL,
                                        FILTER_CLUT_ADDR, 0, 0, 0, 1));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 223));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0));
    pack(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    for (j = 0; j < 4; j++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 127));
        pack(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16, 128 * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 256 * 16, OFS_Y + 128 * 16, 0xFFFF));
    }

    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(BRIGHTNESS_ADDR, 4, SCE_GS_PSMT8H, 8, 7, 0, SCE_GS_MODULATE,
                                        FILTER_CLUT_ADDR, 0, 0, 0, 1));
    pack(SCE_GS_ALPHA_2, blend);
    int ofs[4][2] = {{-1, -2}, {1, 2}, {-2, -2}, {-2, -2}}; /* only two are used */
    int texel = 2;
    for (i = 0; i < 2; i++) {
        pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x10, 1));
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 256, 0, 127));
        pack(SCE_GS_UV, SCE_GS_SET_UV(texel, 0));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + ofs[i][0] * 16, OFS_Y + ofs[i][1] * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16 + texel * 16, 128 * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ((ofs[i][0] + SCREEN_LEFT + 256) * 16, (ofs[i][1] + SCREEN_TOP + 128) * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(0, texel));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + ofs[i][0] * 16, OFS_Y + ofs[i][1] * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16, 128 * 16 + texel * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ((ofs[i][0] + SCREEN_LEFT + 256) * 16, (ofs[i][1] + SCREEN_TOP + 128) * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(texel, texel));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + ofs[i][0] * 16, OFS_Y + ofs[i][1] * 16, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16 + texel * 16, 128 * 16 + texel * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ((ofs[i][0] + SCREEN_LEFT + 256) * 16, (ofs[i][1] + SCREEN_TOP + 128) * 16, 0xFFFF));
    }

    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0xFF000000));
    pack(SCE_GS_ALPHA_2, blend);
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, alpha, 1));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(GLARE_ADDR, 4, SCE_GS_PSMCT32, 8, 7, 0, SCE_GS_DECAL, 0, 0, 0, 0, 0));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 223));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0));
    for (j = 0; j < 8; j++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16, 128 * 16));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, 0xFFFF));
    }
}

/* Makes the green of an image into its alpha. */
void cFILTER::conv_G2A(u32 to, u32 from)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(to >> 5, 8, SCE_GS_PSMCT16, 0x3FFF));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(SCE_GS_REGION_CLAMP, SCE_GS_REGION_CLAMP, 0, 511, 0, 448));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(from, 8, SCE_GS_PSMCT16, 9, 9, 1, SCE_GS_DECAL, 0, 0, 0, 0, 0));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 1));
    for (u32 i = 0; i < 16; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, 448));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + 8 * 16, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 9, 448 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 520 * 16, OFS_Y + 448 * 16, 0xFFFF));
    }
}

/* Loads a palette with 256 colours; the GS expects its rows of 8 in another order. */
void cFILTER::make_clut(u32 addr, u32 *clut)
{
    u32 i;

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, 1, SCE_GS_PSMCT32));
    pack(SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
    pack(SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));
    pack(SCE_GS_TRXDIR, 0);
    gif_tag_end();
    packetPos[0] = SCE_GIF_SET_TAG(256 * sizeof(u32) / 16, 0, 0, 0, 2, 0);
    packetPos[1] = 0;
    packetPos += 2;

    u32 *out = (u32 *)SCRATCHPAD;
    for (i = 0; i < 256; i++) {
        u32 no = i & 0x1F;
        if (no < 8)
            out[i] = clut[i];
        else if (no < 16)
            out[i] = clut[i + 8];
        else if (no < 24)
            out[i] = clut[i - 8];
        else
            out[i] = clut[i];
    }
    for (i = 0; i < 128; i++) {
        *packetPos = ((u64 *)out)[i];
        packetPos++;
    }
    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_TEXFLUSH, 0);
    gif_tag_end();
}
