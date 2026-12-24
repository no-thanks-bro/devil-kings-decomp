#include "cIdDrawManager.h"
#include "cFilter.h"
#include "eeregs.h"
#include "global.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "otw.h"
#include "sub.h"
#include "include_asm.h"

cFILTER filter_sys;

/* All of these packets draw with the second set of the registers. The picture lies around 2048, 1792 to 2304 and 1936 to 2160. */
#define OFS_X (1792 * 16)
#define OFS_Y (1936 * 16)

INCLUDE_ASM(init_game__7cFILTERUi);

void cFILTER::InitContener()
{
    lines.clear();
    lines.reserve(32);
}

/* The packet goes past the cache of the processor. */
void cFILTER::init_loop()
{
    packetPos = (u64 *)(((u32)packet | 0x20000000) + 0x10);
}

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
        if (param.glareType == 1) {
            glare_clut_black();
            clr = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0);
            alpha = param.glareA;
        } else {
            glare_clut_white();
            clr = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
            alpha = param.glareA;
        }
        glare(frame, clr, alpha);
    }
    gif_tag_end();
    gif_tag_start(1, SCE_GIF_REG_AD);
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_XYOFFSET_2, *(u64 *)&sys->dbuff.draw12.xyoffset2);
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 0));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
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
                case 1:
                    clr = SCE_GS_SET_ALPHA(0, 2, 0, 1, 0);
                    alpha = param.blurAlpha;
                    break;
                case 0:
                default:
                    if (on) {
                        clr = SCE_GS_SET_ALPHA(0, 1, 2, 1, param.blurAlpha);
                        alpha = 0x80;
                    } else {
                        clr = SCE_GS_SET_ALPHA(0, 1, 2, 1, 0);
                        alpha = 0;
                    }
                    break;
            }
        } else if (blurOn == 1) {
            clr = SCE_GS_SET_ALPHA(0, 1, 2, 1, blurAlpha);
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
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
    pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 511, 0, 223));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0));
    gif_tag_end();
    end_set(0);
}

/* One register. */
void cFILTER::pack(u64 reg, u64 data)
{
    packetPos[0] = data;
    packetPos[1] = reg;
    packetPos += 2;
    gifNum++;
}

/* A register with two numbers: ST. */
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

/* The packet is complete and goes into the order of drawing. */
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
        cOtw_tag.set_ot0(top, top, 0x382);
    else
        cOtw_tag.set_fil_ot(top, top, 4);
}

/* What is far away gets the picture of view_to_stencil(): the depth is made into an alpha, and that chooses the strength. */
void cFILTER::zmap(u32 frame)
{
    u32 i;
    u32 j;

    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_COLCLAMP, 1);
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(VinfoSub[VRAM_STENCIL].addr >> 5, 8, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 224));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_ZBUFF].addr, 8, SCE_GS_PSMZ16S, 9, 8, 1, 1, 0, 0, 0, 0, 0));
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

    u32 *clut = (u32 *)(SCRATCHPAD + 0x400);
    u8 *level = (u8 *)(SCRATCHPAD + 0x800);
    u8 *levelNo = (u8 *)(SCRATCHPAD + 0x900);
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
    make_clut(VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, (u32 *)(SCRATCHPAD + 0x400));

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(VinfoSub[VRAM_STENCIL].addr >> 5, 8, SCE_GS_PSMCT32, 0xFFFFFF));
    pack(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 224));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 511, 0, 223));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 8, SCE_GS_PSMT8H, 9, 8, 1, 1,
                                        VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, 0, 0, 0, 1));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0x80, 1));
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 1, 1, 0));
    for (j = 0; j < 8; j++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(j * 64, j * 64 + 63, 0, 223));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X, OFS_Y, 0x1BFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(512 * 16 + 9, 224 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 512 * 16, OFS_Y + 224 * 16, 0x1BFF));
    }
    for (i = 0; i < 256; i++)
        clut[i] = level[(u8)(levelNo[i] + 0x20)] << 24;
    gif_tag_end();
    make_clut(VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, (u32 *)(SCRATCHPAD + 0x400));

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 8, SCE_GS_PSMT8H, 9, 8, 1, 1,
                                        VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, 0, 0, 0, 1));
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

/* The picture, half as wide and high. */
void cFILTER::view_to_stencil(u32 frame, u32 to)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(to >> 5, 4, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 1, 511, 0, 223));
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, 8, SCE_GS_PSMCT32, 9, 8, 1, 1, 0, 0, 0, 0, 0));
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

void cFILTER::SetBlurDirType(int dir)
{
    blurDir = dir;
    switch (dir) {
        case BLUR_DIR_REV_SPREAD:
            dirX1 = blurSize * 2;
            dirY1 = blurSize;
            dirX2 = -(blurSize * 2);
            dirY2 = -blurSize;
            field_0x44 = 0;
            field_0x48 = 0;
            field_0x4c = 0;
            field_0x50 = 0;
            break;
        case BLUR_DIR_SPREAD:
            dirX1 = -(blurSize * 2);
            dirY1 = -blurSize;
            dirX2 = blurSize * 2;
            dirY2 = blurSize;
            field_0x44 = 0;
            field_0x48 = 0;
            field_0x4c = 0;
            field_0x50 = 0;
            break;
        case BLUR_DIR_RIGHT:
            dirX1 = blurSize * 2;
            dirY1 = 0;
            dirX2 = blurSize;
            dirY2 = 0;
            field_0x44 = 0;
            field_0x48 = 0;
            field_0x4c = 0;
            field_0x50 = 0;
            break;
        case BLUR_DIR_LEFT:
            dirX1 = -(blurSize * 2);
            dirY1 = 0;
            dirX2 = -blurSize;
            dirY2 = 0;
            field_0x44 = 0;
            field_0x48 = 0;
            field_0x4c = 0;
            field_0x50 = 0;
            break;
        case BLUR_DIR_NONE:
        case BLUR_DIR_ROLING:
            dirX1 = 0;
            dirY1 = 0;
            dirX2 = 0;
            dirY2 = 0;
            field_0x44 = 0;
            field_0x48 = 0;
            field_0x4c = 0;
            field_0x50 = 0;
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

INCLUDE_ASM(MoveLinesBlur__7cFILTER);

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

INCLUDE_ASM(blur__7cFILTERUiUlUc);

/* The brightness of the picture as an alpha, from the green of view_to_stencil(). */
void cFILTER::brightness_level_make(u32 frame)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_PRIM, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 0, 0, 1, 1, 0));
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((VinfoSub[VRAM_STENCIL].addr + 0x200) >> 5, 4, SCE_GS_PSMCT16, 0x3FFF));
    pack(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET(OFS_X, OFS_Y));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, 255, 0, 256));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr, 4, SCE_GS_PSMCT16, 8, 8, 1, 1, 0, 0, 0, 0, 0));
    for (u32 i = 0; i < 8; i++) {
        pack(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, 255));
        pack(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        pack(SCE_GS_XYZ3, SCE_GS_SET_XYZ(OFS_X + 8 * 16, OFS_Y, 0xFFFF));
        pack(SCE_GS_UV, SCE_GS_SET_UV(256 * 16 + 9, 256 * 16 + 9));
        pack(SCE_GS_XYZ2, SCE_GS_SET_XYZ(OFS_X + 264 * 16, OFS_Y + 256 * 16, 0xFFFF));
    }
}

/* Shows it in place of the picture, for the developers. */
void cFILTER::brightness_level_view(u32 frame)
{
    u32 i;

    gif_tag_end();
    u32 *clut = (u32 *)(SCRATCHPAD + 0x400);
    for (i = 0; i < 256; i++) {
        u8 level = i;
        clut[i] = level | (level << 8) | (level << 16) | (level << 24);
    }
    make_clut(VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, (u32 *)(SCRATCHPAD + 0x400));

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1));
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame >> 5, 8, SCE_GS_PSMCT32, 0));
    pack(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0));
    pack(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0x80, 0x80, 0x80, 0x80, 1));
    pack(SCE_GS_TEST_2, 0);
    pack(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(VinfoSub[VRAM_STENCIL].addr + 0x200, 4, SCE_GS_PSMT8H, 8, 7, 0, 1,
                                        VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, 0, 0, 0, 1));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 223));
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

/* The palette of the glare: from glareStart to glareEnd it grows up to the colour of the room. */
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
    u32 *clut = (u32 *)(SCRATCHPAD + 0x400);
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
                clut[i] = rgba[0] | (rgba[1] << 8) | (rgba[2] << 16) | (rgba[3] << 24);
            } else {
                clut[i] = 0;
            }
        } else {
            clut[i] = rgba[0] | (rgba[1] << 8) | (rgba[2] << 16) | (rgba[3] << 24);
        }
    }
    gif_tag_end();
    make_clut(VinfoSub[VRAM_CLUT].addr + VinfoSub[VRAM_CLUT].size - 4, (u32 *)(SCRATCHPAD + 0x400));
    gif_tag_start(0, SCE_GIF_REG_AD);
}

void cFILTER::glare_clut_black()
{
    glare_clut_white();
}

INCLUDE_ASM(glare__7cFILTERUiUlUc);

/* Makes the green of a picture into its alpha. */
void cFILTER::conv_G2A(u32 to, u32 from)
{
    pack(SCE_GS_TEXFLUSH, 0);
    pack(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(to >> 5, 8, SCE_GS_PSMCT16, 0x3FFF));
    pack(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, 511, 0, 448));
    pack(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(from, 8, SCE_GS_PSMCT16, 9, 9, 1, 1, 0, 0, 0, 0, 0));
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

INCLUDE_ASM(make_clut__7cFILTERUiPUi);
