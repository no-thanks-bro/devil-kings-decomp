#include "sub_vram.h"
#include "eekernel.h"
#include "eprintf.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "multitask.h"
#include "tim2.h"

/* A place on the screen, for a packet. */
#define SCREEN_XY(x, y) (((((x) << 4) + (1792 << 4)) & 0xFFFF) | (((y) << 3) + (1936 << 4)) << 16)
/* FAKE: a word of a packet in an array, written through a pointer: the plain member gives other addresses */
#define WORD(member) (*(u32 *)&(member))
/* FAKE: the same for a register */
#define REGISTER(member) (*(u64 *)&(member))
#define TEXTURE_UV(u, v) ((u) << 4 | (v) << 20)
#define RGBA(r, g, b, a) ((r) | (g) << 8 | (b) << 16 | (a) << 24)

enum
{
    PRIM_LINE_F5 = PACKET_CODE(18, 5, 0x202),
    PRIM_TILE = PACKET_CODE(23, 3, 0x206),
    PRIM_SPRT = PACKET_CODE(25, 5, 0x316),
    PRIM_BLEND = 0x40, /* bit of the code: transparent */
    REG_TEXA = 0x3B,
    CLUT_WIDTH = 16,
    CLUT_LINES = 32,
    CLUT_X = 450, /* where the palettes stand */
    CLUT_Y = 200
};

int pix_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][2] = {{20, 100}, {306, 100}, {306, 248}};
int scrlbar_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][4] = {{276, 100, 20, 356}, {434, 100, 306, 228}, {370, 248, 306, 312}};

static u32 clutBuffer[CLUT_WIDTH * CLUT_LINES] __attribute__((aligned(64)));
static VRAM_INFO colorTex;
static PACKET_SPRT_UV colorSprite;
static VRAMVIEW2 Vview;
/* The part of the texture that is shown, and its place in the window. */
u32 U0;
u32 V0;
u32 U1;
u32 V1;
u32 X0;
u32 Y0;
u32 X1;
u32 Y1;

void Mem_win_disp(VRAMVIEW2 *view)
{
}

void Mem_win_ctrl(VRAMVIEW_CONTROL *ctrl)
{
}

void Vramview2()
{
    VRAMVIEW2 *view = &Vview;
    Vramview_init(view);
    Task_sleep(1);
    while (1) {
        Vramview_ctrl(&view->ctrl);
        Vramview_disp(view);
        Task_sleep(1);
    }
}

void Vramview_init(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;
    Set_bg_mode(1, 0, 0, 0);
    Vramview_ctrl_init(ctrl);
    Vramview_disp_init(disp);
}

void alignment(u32 size, void **p)
{
    *p = (void *)((u32)*p + (size - 1));
    *p = (void *)((u32)*p - (u32)*p % size);
}

void Vramview_exit(VRAMVIEW2 *view)
{
    Flg_off(Sys.debugFlag, DBG_VRAM_VIEW_MODE);
    Print_page = PAGE_COMMON;
    Task_signal(0);
    Task_exit();
}

void Vramview_ctrl_init(VRAMVIEW_CONTROL *ctrl)
{
    for (u32 i = 0; i < 4; i++)
        ctrl->routine[i] = 0;
    ctrl->clutNo = 0;
    ctrl->scrollX = 0;
    ctrl->scrollY = 0;
    ctrl->zoomX = VRAMVIEW_CONTROL::ZOOM_NORMAL;
    ctrl->zoomY = VRAMVIEW_CONTROL::ZOOM_NORMAL;
    ctrl->infoDisp = 0;
    ctrl->clutPageNo = 0;
    ctrl->field_0x9e1 = 0;
    ctrl->levelMax = 0;
    ctrl->colorX = 0;
    ctrl->colorY = 0;
    ctrl->rgbaNo = 0;
    ctrl->colorAdd = 0;
    ctrl->usageDisp = 1;
}

void Vramview_disp_init(VRAMVIEW_DISPLAY *disp)
{
    Main_win_init(disp);
    Color_edit_win_init(disp);
}

void Main_win_init(VRAMVIEW_DISPLAY *disp)
{
    u32 scale = 1;
    for (u32 i = 0; i < VRAMVIEW_CONTROL::LEVEL_MAX; i++) {
        WORD(disp->pixelFrame[i].tag) = OT_IS_PACKET;
        WORD(disp->pixelFrame[i].code) = PRIM_LINE_F5;
        WORD(disp->pixelFrame[i].rgba) = 0xFF808080;
        WORD(disp->pixelFrame[i].pos[0].xy) = SCREEN_XY(pix_ofs[i][0] - 1, pix_ofs[i][1] - 2);
        WORD(disp->pixelFrame[i].pos[0].z) = 0xFFF8;
        WORD(disp->pixelFrame[i].pos[1].xy) = SCREEN_XY(pix_ofs[i][0] + 256 / scale, pix_ofs[i][1] - 2);
        WORD(disp->pixelFrame[i].pos[1].z) = 0xFFF8;
        WORD(disp->pixelFrame[i].pos[2].xy) = SCREEN_XY(pix_ofs[i][0] + 256 / scale, pix_ofs[i][1] + 256 / scale);
        WORD(disp->pixelFrame[i].pos[2].z) = 0xFFF8;
        WORD(disp->pixelFrame[i].pos[3].xy) = SCREEN_XY(pix_ofs[i][0] - 1, pix_ofs[i][1] + 256 / scale);
        WORD(disp->pixelFrame[i].pos[3].z) = 0xFFF8;
        WORD(disp->pixelFrame[i].pos[4].xy) = SCREEN_XY(pix_ofs[i][0] - 1, pix_ofs[i][1] - 2);
        WORD(disp->pixelFrame[i].pos[4].z) = 0xFFF8;

        WORD(disp->pixelBack[i].tag) = OT_IS_PACKET;
        WORD(disp->pixelBack[i].code) = PRIM_TILE;
        WORD(disp->pixelBack[i].rgba) = 0x80000000;
        WORD(disp->pixelBack[i].pos[0].xy) = SCREEN_XY(pix_ofs[i][0], pix_ofs[i][1]);
        WORD(disp->pixelBack[i].pos[0].z) = 0xFFF8;
        WORD(disp->pixelBack[i].pos[1].xy) = SCREEN_XY(pix_ofs[i][0] + 256 / scale, pix_ofs[i][1] + 256 / scale);
        WORD(disp->pixelBack[i].pos[1].z) = 0xFFF8;

        WORD(disp->barFrameY[i].tag) = OT_IS_PACKET;
        WORD(disp->barFrameY[i].code) = PRIM_LINE_F5;
        WORD(disp->barFrameY[i].rgba) = 0xFF404040;
        WORD(disp->barFrameY[i].pos[0].xy) = SCREEN_XY(scrlbar_ofs[i][0], scrlbar_ofs[i][1] - 2);
        WORD(disp->barFrameY[i].pos[0].z) = 0xFFF8;
        WORD(disp->barFrameY[i].pos[1].xy) = SCREEN_XY(scrlbar_ofs[i][0] + 20 / scale, scrlbar_ofs[i][1] - 2);
        WORD(disp->barFrameY[i].pos[1].z) = 0xFFF8;
        WORD(disp->barFrameY[i].pos[2].xy) = SCREEN_XY(scrlbar_ofs[i][0] + 20 / scale, scrlbar_ofs[i][1] + 256 / scale);
        WORD(disp->barFrameY[i].pos[2].z) = 0xFFF8;
        WORD(disp->barFrameY[i].pos[3].xy) = SCREEN_XY(scrlbar_ofs[i][0], scrlbar_ofs[i][1] + 256 / scale);
        WORD(disp->barFrameY[i].pos[3].z) = 0xFFF8;
        WORD(disp->barFrameY[i].pos[4].xy) = SCREEN_XY(scrlbar_ofs[i][0], scrlbar_ofs[i][1] - 2);
        WORD(disp->barFrameY[i].pos[4].z) = 0xFFF8;

        WORD(disp->barFrameX[i].tag) = OT_IS_PACKET;
        WORD(disp->barFrameX[i].code) = PRIM_LINE_F5;
        WORD(disp->barFrameX[i].rgba) = 0xFF404040;
        WORD(disp->barFrameX[i].pos[0].xy) = SCREEN_XY(scrlbar_ofs[i][2] - 1, scrlbar_ofs[i][3]);
        WORD(disp->barFrameX[i].pos[0].z) = 0xFFF8;
        WORD(disp->barFrameX[i].pos[1].xy) = SCREEN_XY(scrlbar_ofs[i][2] + 256 / scale, scrlbar_ofs[i][3]);
        WORD(disp->barFrameX[i].pos[1].z) = 0xFFF8;
        WORD(disp->barFrameX[i].pos[2].xy) = SCREEN_XY(scrlbar_ofs[i][2] + 256 / scale, scrlbar_ofs[i][3] + 20 / scale);
        WORD(disp->barFrameX[i].pos[2].z) = 0xFFF8;
        WORD(disp->barFrameX[i].pos[3].xy) = SCREEN_XY(scrlbar_ofs[i][2] - 1, scrlbar_ofs[i][3] + 20 / scale);
        WORD(disp->barFrameX[i].pos[3].z) = 0xFFF8;
        WORD(disp->barFrameX[i].pos[4].xy) = SCREEN_XY(scrlbar_ofs[i][2] - 1, scrlbar_ofs[i][3]);
        WORD(disp->barFrameX[i].pos[4].z) = 0xFFF8;
        scale *= 2;
    }

    disp->titleBack.tag = OT_IS_PACKET;
    disp->titleBack.code = PRIM_TILE;
    disp->titleBack.rgba = 0xFF606060;
    disp->titleBack.pos[0].xy = SCREEN_XY(26, 9);
    disp->titleBack.pos[0].z = 0xFFF8;
    disp->titleBack.pos[1].xy = SCREEN_XY(361, 71);
    disp->titleBack.pos[1].z = 0xFFF8;

    disp->titleFrame.tag = OT_IS_PACKET;
    disp->titleFrame.code = PRIM_LINE_F5;
    disp->titleFrame.rgba = 0xFFFFFFFF;
    disp->titleFrame.pos[0].xy = SCREEN_XY(25, 7);
    disp->titleFrame.pos[0].z = 0xFFF8;
    disp->titleFrame.pos[1].xy = SCREEN_XY(361, 7);
    disp->titleFrame.pos[1].z = 0xFFF8;
    disp->titleFrame.pos[2].xy = SCREEN_XY(361, 71);
    disp->titleFrame.pos[2].z = 0xFFF8;
    disp->titleFrame.pos[3].xy = SCREEN_XY(25, 71);
    disp->titleFrame.pos[3].z = 0xFFF8;
    disp->titleFrame.pos[4].xy = SCREEN_XY(25, 7);
    disp->titleFrame.pos[4].z = 0xFFF8;

    disp->infoBack.tag = OT_IS_PACKET;
    disp->infoBack.code = PRIM_TILE;
    disp->infoBack.rgba = 0xFF606060;
    disp->infoBack.pos[0].xy = SCREEN_XY(177, 130);
    disp->infoBack.pos[0].z = 0xFFFD;
    disp->infoBack.pos[1].xy = SCREEN_XY(408, 352);
    disp->infoBack.pos[1].z = 0xFFFD;

    disp->infoFrame.tag = OT_IS_PACKET;
    disp->infoFrame.code = PRIM_LINE_F5;
    disp->infoFrame.rgba = 0xFFFFFFFF;
    disp->infoFrame.pos[0].xy = SCREEN_XY(176, 128);
    disp->infoFrame.pos[0].z = 0xFFFD;
    disp->infoFrame.pos[1].xy = SCREEN_XY(408, 128);
    disp->infoFrame.pos[1].z = 0xFFFD;
    disp->infoFrame.pos[2].xy = SCREEN_XY(408, 352);
    disp->infoFrame.pos[2].z = 0xFFFD;
    disp->infoFrame.pos[3].xy = SCREEN_XY(176, 352);
    disp->infoFrame.pos[3].z = 0xFFFD;
    disp->infoFrame.pos[4].xy = SCREEN_XY(176, 128);
    disp->infoFrame.pos[4].z = 0xFFFD;
}

void Color_edit_win_init(VRAMVIEW_DISPLAY *disp)
{
    disp->colorCursor.tag = OT_IS_PACKET;
    disp->colorCursor.code = PRIM_LINE_F5;
    disp->colorCursor.rgba = 0xFFFF;

    disp->rgbaCursor.tag = OT_IS_PACKET;
    disp->rgbaCursor.code = PRIM_LINE_F5;
    disp->rgbaCursor.rgba = 0xFFFF;

    disp->color[0].tag = OT_IS_PACKET;
    disp->color[0].code = PRIM_TILE;
    disp->color[0].pos[0].xy = SCREEN_XY(344, 258);
    disp->color[0].pos[0].z = 0xFFFB;
    disp->color[0].pos[1].xy = SCREEN_XY(384, 298);
    disp->color[0].pos[1].z = 0xFFFB;

    disp->colorBack.tag = OT_IS_PACKET;
    disp->colorBack.code = PRIM_TILE;
    disp->colorBack.rgba = 0xFF606060;
    disp->colorBack.pos[0].xy = SCREEN_XY(200, 250);
    disp->colorBack.pos[0].z = 0xFFFA;
    disp->colorBack.pos[1].xy = SCREEN_XY(432, 394);
    disp->colorBack.pos[1].z = 0xFFFA;

    disp->colorFrame.tag = OT_IS_PACKET;
    disp->colorFrame.code = PRIM_LINE_F5;
    disp->colorFrame.rgba = 0xFFFFFFFF;
    disp->colorFrame.pos[0].xy = SCREEN_XY(199, 248);
    disp->colorFrame.pos[0].z = 0xFFFA;
    disp->colorFrame.pos[1].xy = SCREEN_XY(432, 248);
    disp->colorFrame.pos[1].z = 0xFFFA;
    disp->colorFrame.pos[2].xy = SCREEN_XY(432, 394);
    disp->colorFrame.pos[2].z = 0xFFFA;
    disp->colorFrame.pos[3].xy = SCREEN_XY(199, 394);
    disp->colorFrame.pos[3].z = 0xFFFA;
    disp->colorFrame.pos[4].xy = SCREEN_XY(199, 248);
    disp->colorFrame.pos[4].z = 0xFFFA;
}

void Vramview_ctrl(VRAMVIEW_CONTROL *ctrl)
{
    switch (ctrl->routine[0]) {
    case VRAMVIEW_CONTROL::WINDOW_MAIN:
        Main_win_ctrl(ctrl);
        break;
    case VRAMVIEW_CONTROL::WINDOW_MEMORY:
        Mem_win_ctrl(ctrl);
        break;
    }
}

void Main_win_ctrl(VRAMVIEW_CONTROL *ctrl)
{
    switch (ctrl->routine[1]) {
    case VRAMVIEW_CONTROL::MODE_PIXEL_CLUT:
        Pixel_CLUT_ctrl(ctrl);
        break;
    case VRAMVIEW_CONTROL::MODE_COLOR_EDIT:
        Color_edit_ctrl(ctrl);
        break;
    }
}

void Pixel_CLUT_ctrl(VRAMVIEW_CONTROL *ctrl)
{
    int step = 1;
    if (Sys.pad[1].repeatSlow & SCE_PADLleft) {
        ctrl->page--;
        ctrl->clutPage = ctrl->page;
        ctrl->zoomX = VRAMVIEW_CONTROL::ZOOM_NORMAL;
        ctrl->zoomY = VRAMVIEW_CONTROL::ZOOM_NORMAL;
        ctrl->clutNo = 0;
        ctrl->clutPageNo = 0;
        step = -1;
    }
    if (Sys.pad[1].repeatSlow & SCE_PADLright) {
        ctrl->page++;
        ctrl->clutPage = ctrl->page;
        ctrl->zoomX = VRAMVIEW_CONTROL::ZOOM_NORMAL;
        ctrl->zoomY = VRAMVIEW_CONTROL::ZOOM_NORMAL;
        ctrl->clutNo = 0;
        ctrl->clutPageNo = 0;
        step = 1;
    }
    if (!Vinfo[ctrl->page].used) {
        do {
            ctrl->page = (ctrl->page + step + VRAM_INFO_MAX) % VRAM_INFO_MAX;
        } while (!Vinfo[ctrl->page].used);
        ctrl->clutPage = ctrl->page;
    }

    if (Sys.pad[1].rawLeftY < 0x40)
        ctrl->scrollY += 8;
    if (Sys.pad[1].rawLeftY > 0xC0)
        ctrl->scrollY -= 8;
    if (Sys.pad[1].rawLeftX < 0x40)
        ctrl->scrollX += 8;
    if (Sys.pad[1].rawLeftX > 0xC0)
        ctrl->scrollX -= 8;
    int x = ctrl->scrollX >= 0 ? ctrl->scrollX : 0;
    int y = ctrl->scrollY >= 0 ? ctrl->scrollY : 0;
    ctrl->scrollX = ctrl->zoomX * 32 + x < (int)ctrl->width ? x : ctrl->width - ctrl->zoomX * 32;
    ctrl->scrollY = ctrl->zoomY * 32 + y < (int)ctrl->height ? y : ctrl->height - ctrl->zoomY * 32;

    if (Sys.pad[1].repeatSlow & SCE_PADRdown)
        ctrl->clutNo++;
    if (Sys.pad[1].repeatSlow & SCE_PADRup)
        ctrl->clutNo--;
    if (!ctrl->is8bit && ctrl->clutNo >= VRAMVIEW_CONTROL::CLUT4_NUM) {
        ctrl->clutNo = 0;
        ctrl->clutPageNo++;
    }
    if (ctrl->clutNo < 0) {
        ctrl->clutNo = 0;
        if (!ctrl->is8bit && ctrl->clutPageNo > 0) {
            ctrl->clutPageNo--;
            ctrl->clutNo = VRAMVIEW_CONTROL::CLUT4_NUM - 1;
        }
    }

    if (Sys.pad[1].trg & SCE_PADLup) {
        if (ctrl->zoomX >> 1)
            ctrl->zoomX >>= 1;
        if (ctrl->zoomY >> 1)
            ctrl->zoomY >>= 1;
        ctrl->scrollX = 0;
        ctrl->scrollY = 0;
    }
    if (Sys.pad[1].trg & SCE_PADLdown) {
        if (ctrl->zoomX << 1 <= VRAMVIEW_CONTROL::ZOOM_MAX)
            ctrl->zoomX <<= 1;
        if (ctrl->zoomY << 1 <= VRAMVIEW_CONTROL::ZOOM_MAX)
            ctrl->zoomY <<= 1;
        ctrl->scrollX = 0;
        ctrl->scrollY = 0;
    }
    if (Sys.pad[1].trg & SCE_PADR2)
        ctrl->infoDisp = !ctrl->infoDisp;
    if (Sys.pad[1].trg & SCE_PADR1) {
        if (ctrl->isIndex) {
            ctrl->routine[1] = VRAMVIEW_CONTROL::MODE_COLOR_EDIT;
            ctrl->colorY = 0;
            ctrl->colorX = 0;
        }
    }
    if (Sys.pad[1].trg & SCE_PADL1) {
        ctrl->zoomX = VRAMVIEW_CONTROL::ZOOM_NORMAL;
        ctrl->zoomY = VRAMVIEW_CONTROL::ZOOM_NORMAL;
    }
    if (Sys.pad[1].trg & SCE_PADL2)
        ctrl->alphaDisp = !ctrl->alphaDisp;

    if (Sys.pad[1].trg & SCE_PADRright) {
        do {
            ctrl->clutPage = (ctrl->clutPage + 1 + VRAM_INFO_MAX) % VRAM_INFO_MAX;
        } while (Vinfo[ctrl->clutPage].tex0Field.PSM != Vinfo[ctrl->page].tex0Field.PSM);
    }
    if (Sys.pad[1].trg & SCE_PADRleft) {
        do {
            ctrl->clutPage = (ctrl->clutPage - 1 + VRAM_INFO_MAX) % VRAM_INFO_MAX;
        } while (Vinfo[ctrl->clutPage].tex0Field.PSM != Vinfo[ctrl->page].tex0Field.PSM);
    }
    if (Sys.pad[1].trg & SCE_PADstart) {
        if (!Vinfo[ctrl->page].isT32) {
            TIM2_PICTUREHEADER *picture = (TIM2_PICTUREHEADER *)Vinfo[ctrl->page].image;
            Tim2LoadImage(picture, ((sceGsTex0 *)&picture->GsTex0)->TBP0);
            Tim2LoadClut(picture, Vinfo[ctrl->page].clutAddr);
        } else if (Vinfo[ctrl->page].isT32 == 1) {
            LoadImageT32s(ctrl->page);
        }
    }
    if (Sys.pad[1].trg & SCE_PADselect)
        ctrl->usageDisp = !ctrl->usageDisp;
}

void Color_edit_ctrl(VRAMVIEW_CONTROL *ctrl)
{
    if (Sys.pad[1].repeatSlow & SCE_PADLright)
        ctrl->colorX++;
    if (Sys.pad[1].repeatSlow & SCE_PADLleft)
        ctrl->colorX--;
    if (Sys.pad[1].repeatSlow & SCE_PADLup)
        ctrl->colorY--;
    if (Sys.pad[1].repeatSlow & SCE_PADLdown)
        ctrl->colorY++;
    if (Sys.pad[1].trg & SCE_PADR1)
        ctrl->routine[1] = VRAMVIEW_CONTROL::MODE_PIXEL_CLUT;
    if (Sys.pad[1].trg & SCE_PADR2)
        ctrl->infoDisp = !ctrl->infoDisp;
    ctrl->colorAdd = 0;
    if (Sys.pad[1].repeat & SCE_PADRright)
        ctrl->colorAdd = 1;
    if (Sys.pad[1].repeat & SCE_PADRleft)
        ctrl->colorAdd--;
    if (Sys.pad[1].repeatSlow & SCE_PADRup) {
        ctrl->rgbaNo--;
        ctrl->colorAdd = 0;
    }
    if (Sys.pad[1].repeatSlow & SCE_PADRdown) {
        ctrl->rgbaNo++;
        ctrl->colorAdd = 0;
    }
    if (ctrl->is8bit) {
        if (ctrl->colorX < 0)
            ctrl->colorX = 0;
        if (ctrl->colorX >= 16)
            ctrl->colorX = 15;
        if (ctrl->colorY < 0)
            ctrl->colorY = 0;
        if (ctrl->colorY >= 16)
            ctrl->colorY = 15;
    } else {
        if (ctrl->colorX < 0)
            ctrl->colorX = 0;
        if (ctrl->colorX >= 8)
            ctrl->colorX = 7;
        if (ctrl->colorY < 0)
            ctrl->colorY = 0;
        if (ctrl->colorY >= 2)
            ctrl->colorY = 1;
    }
    if (ctrl->rgbaNo >= 3)
        ctrl->rgbaNo = 3;
    if (ctrl->rgbaNo <= 0)
        ctrl->rgbaNo = 0;
}

void Vramview_disp(VRAMVIEW2 *view)
{
    switch (view->ctrl.routine[0]) {
    case VRAMVIEW_CONTROL::WINDOW_MAIN:
        Main_win_disp(view);
        break;
    case VRAMVIEW_CONTROL::WINDOW_MEMORY:
        Mem_win_disp(view);
        break;
    }
}

void Main_win_disp(VRAMVIEW2 *view)
{
    Pixel_disp(view);
    Scrollbar_disp(view);
    if (view->ctrl.levelMax)
        MIPMAP_disp(view);
    if (view->ctrl.isIndex)
        CLUT_disp(view);
    if (view->ctrl.infoDisp)
        Information_disp(view);
    if (view->ctrl.usageDisp)
        Usage_disp(view);
}

void Usage_disp(VRAMVIEW2 *view)
{
    switch (view->ctrl.routine[1]) {
    case VRAMVIEW_CONTROL::MODE_PIXEL_CLUT:
        Pixel_CLUT_ctrl_Usage();
        break;
    case VRAMVIEW_CONTROL::MODE_COLOR_EDIT:
        Color_edit_ctrl_Usage();
        break;
    }
}

void Pixel_CLUT_ctrl_Usage()
{
    eprintf(16, 184, 6, PAGE_VVIEW, 0, "-- Control --");
    eprintf(16, 192, 0, PAGE_VVIEW, 0, "L-R:Page Cheng");
    eprintf(16, 200, 0, PAGE_VVIEW, 0, "U-D:Zoom UpDwn");
    eprintf(16, 208, 0, PAGE_VVIEW, 0, "L1 :Zoom Reset");
    eprintf(144, 192, 0, PAGE_VVIEW, 0, "L2 :Alph OnOff");
    eprintf(144, 200, 4, PAGE_VVIEW, 0, "\x03");
    eprintf(160, 200, 5, PAGE_VVIEW, 0, "\x02");
    eprintf(144, 200, 0, PAGE_VVIEW, 0, " - :CLUT Cheng");
    eprintf(144, 208, 6, PAGE_VVIEW, 0, "\x04");
    eprintf(160, 208, 2, PAGE_VVIEW, 0, "\x01");
    eprintf(144, 208, 0, PAGE_VVIEW, 0, " - :AnotherCBP");
    eprintf(272, 192, 0, PAGE_VVIEW, 0, "R1 :CLUT Edit ");
    eprintf(272, 208, 0, PAGE_VVIEW, 0, "R2 :Text Info ");
    eprintf(272, 200, 0, PAGE_VVIEW, 0, "STA:Load Text ");
}

void Color_edit_ctrl_Usage()
{
    eprintf(16, 184, 6, PAGE_VVIEW, 0, "-- Control --");
    eprintf(16, 192, 0, PAGE_VVIEW, 0, " U :          ");
    eprintf(16, 200, 0, PAGE_VVIEW, 0, "L+R:Color Slct");
    eprintf(16, 208, 0, PAGE_VVIEW, 0, " D :          ");
    eprintf(144, 192, 4, PAGE_VVIEW, 0, "\x03");
    eprintf(160, 192, 5, PAGE_VVIEW, 0, "\x02");
    eprintf(144, 192, 0, PAGE_VVIEW, 0, " - :RGBA Slct");
    eprintf(144, 200, 6, PAGE_VVIEW, 0, "\x04");
    eprintf(160, 200, 2, PAGE_VVIEW, 0, "\x01");
    eprintf(144, 200, 0, PAGE_VVIEW, 0, " - :UpDwn Val");
    eprintf(144, 208, 0, PAGE_VVIEW, 0, "R1 :Exit     ");
}

void Pixel_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;

    ctrl->tex[0].tex0 = REGISTER(Vinfo[ctrl->page].tex0);
    ctrl->tex[0].tex1 = REGISTER(Vinfo[ctrl->page].tex1);
    disp->pixel[0].tag = OT_IS_PACKET;
    disp->pixel[0].code = PRIM_SPRT;
    disp->pixel[0].clut = 0;
    ctrl->height = 1 << ctrl->tex[0].tex0Field.TH;
    ctrl->width = ctrl->tex[0].tex0Field.TBW * 64;
    ctrl->levelMax = ((sceGsTex1 *)&ctrl->tex[0].tex1)->MXL;
    switch (ctrl->tex[0].tex0Field.PSM) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        ctrl->size = ctrl->height * ctrl->width / 64;
        break;
    case SCE_GS_PSMCT16:
        ctrl->size = ctrl->height * ctrl->width / 128;
        break;
    case SCE_GS_PSMT8:
        ctrl->size = ctrl->height * ctrl->width / 256;
        break;
    case SCE_GS_PSMT4:
        ctrl->size = ctrl->height * ctrl->width / 512;
        break;
    }

    ctrl->scrollBar = 0;
    if (ctrl->width > (ctrl->zoomX << 8) / 8.0f) {
        ctrl->scrollBar += VRAMVIEW_CONTROL::SCROLL_BAR_X;
        U0 = ctrl->scrollX;
        U1 = ctrl->zoomX * 32 + ctrl->scrollX;
        X0 = 0;
        X1 = VRAMVIEW_CONTROL::VIEW_SIZE;
    } else {
        U0 = 0;
        U1 = ctrl->width;
        X0 = 0;
        X1 = ctrl->width * 8 / ctrl->zoomX;
    }
    if (ctrl->height > (ctrl->zoomY << 8) / 8.0f) {
        ctrl->scrollBar += VRAMVIEW_CONTROL::SCROLL_BAR_Y;
        V0 = ctrl->scrollY;
        V1 = ctrl->zoomY * 32 + ctrl->scrollY;
        Y0 = 0;
        Y1 = VRAMVIEW_CONTROL::VIEW_SIZE;
    } else {
        V0 = 0;
        V1 = ctrl->height;
        Y0 = 0;
        Y1 = ctrl->height * 8 / ctrl->zoomY;
    }
    if (V1 >= 1024)
        V1 = 1023;

    disp->pixel[0].vtx[0].uv = TEXTURE_UV(U0, V0);
    disp->pixel[0].vtx[1].uv = TEXTURE_UV(U1, V1);
    disp->pixel[0].rgba = 0x80808080;
    disp->pixel[0].vtx[0].pos.xy = SCREEN_XY(X0 + 20, Y0 + 100);
    disp->pixel[0].vtx[0].pos.z = 0xFFF8;
    disp->pixel[0].vtx[1].pos.xy = SCREEN_XY(X1 + 20, Y1 + 100);
    disp->pixel[0].vtx[1].pos.z = 0xFFF8;

    ctrl->isIndex = (u8)(ctrl->tex[0].tex0Field.PSM >> 5) ^ ((u8)(ctrl->tex[0].tex0Field.PSM >> 4) & 1);
    if (ctrl->isIndex) {
        ctrl->is8bit = ctrl->tex[0].tex0Field.PSM & 1;
        if (ctrl->is8bit) {
            ctrl->tex[0].tex0Field.CBP = Vinfo[ctrl->clutPage].tex0Field.CBP + ctrl->clutNo * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
        } else {
            ctrl->tex[0].tex0Field.PSM = SCE_GS_PSMT8;
            ctrl->tex[0].tex0Field.CBP = Vinfo[ctrl->clutPage].tex0Field.CBP + ctrl->clutPageNo * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
            ctrl->tex[0].tex0Field.CSA = 0;
            ctrl->tex[0].tex0Field.CLD = 1;
            ctrl->clutLoad[0].tag = OT_IS_PACKET;
            ctrl->clutLoad[0].code = PACKET_REG_CODE(SCE_GS_TEX0_2);
            ctrl->clutLoad[0].data = ctrl->tex[0].tex0;
            ctrl->tex[0].tex0Field.PSM = Vinfo[ctrl->page].tex0Field.PSM;
            ctrl->tex[0].tex0Field.CLD = 0;
            ctrl->tex[0].tex0Field.CSA = ctrl->clutNo;
        }
    }
    if (ctrl->alphaDisp) {
        disp->alphaBack[0].tag = OT_IS_PACKET;
        disp->alphaBack[0].code = PRIM_TILE;
        disp->alphaBack[0].rgba = 0x80808080;
        disp->alphaBack[0].pos[0].xy = SCREEN_XY(X0 + 20, Y0 + 100);
        disp->alphaBack[0].pos[0].z = 0xFFF8;
        disp->alphaBack[0].pos[1].xy = SCREEN_XY(X1 + 20, Y1 + 100);
        disp->alphaBack[0].pos[1].z = 0xFFF8;
        disp->pixel[0].code |= PRIM_BLEND;
        ctrl->tex[0].tex0Field.TCC = 1;
        ctrl->tex[0].tex0Field.TFX = 0;
        ctrl->texA.tag = OT_IS_PACKET;
        ctrl->texA.code = PACKET_REG_CODE(REG_TEXA);
        ctrl->texA.data = (u64)0x80 << 32;
        ctrl->alpha[0].tag = OT_IS_PACKET;
        ctrl->alpha[0].code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
        ctrl->alpha[0].data = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
    }

    disp->pixel[0].tex = &ctrl->tex[0];
    AddPrim(Sys.ot, &disp->pixel[0].tag);
    if (ctrl->isIndex && !ctrl->is8bit)
        AddPrim(Sys.ot, &ctrl->clutLoad[0].tag);
    if (ctrl->alphaDisp) {
        AddPrim(Sys.ot, &disp->alphaBack[0].tag);
        AddPrim(Sys.ot, &ctrl->alpha[0].tag);
        AddPrim(Sys.ot, &ctrl->texA.tag);
    }
    AddPrim(Sys.ot, &disp->pixelFrame[0].tag);
    AddPrim(Sys.ot, &disp->pixelBack[0].tag);
    AddPrim(Sys.ot, &disp->titleBack.tag);
    AddPrim(Sys.ot, &disp->titleFrame.tag);
    eprintf(32, 8, 8, PAGE_VVIEW, 7, "Page 0x%02X", ctrl->page);
    eprintf(112, 8, 8, PAGE_VVIEW, 7, "TBP0 0x%04X", ctrl->tex[0].tex0Field.TBP0);
    eprintf(32, 16, 8, PAGE_VVIEW, 7, "Clut 0x%02X", Vinfo[ctrl->page].clutAddr);
    eprintf(32, 24, 8, PAGE_VVIEW, 7, "Type %1d", Vinfo[ctrl->page].isT32);
}

void Scrollbar_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;

    if (ctrl->scrollBar & VRAMVIEW_CONTROL::SCROLL_BAR_X) {
        disp->barX[0].tag = OT_IS_PACKET;
        disp->barX[0].code = PRIM_TILE;
        disp->barX[0].rgba = 0xFF404040;
        disp->barX[0].pos[0].xy = SCREEN_XY((int)(ctrl->scrollX * (256.0 / ctrl->width)) + 20, 356);
        disp->barX[0].pos[0].z = 0xFFF8;
        disp->barX[0].pos[1].xy = SCREEN_XY((int)((ctrl->scrollX + ctrl->zoomX * 32) * (256.0 / ctrl->width)) + 20, 376);
        disp->barX[0].pos[1].z = 0xFFF8;
        AddPrim(Sys.ot, &disp->barX[0].tag);
        AddPrim(Sys.ot, &disp->barFrameX[0].tag);
    }
    if (ctrl->scrollBar & VRAMVIEW_CONTROL::SCROLL_BAR_Y) {
        disp->barY[0].tag = OT_IS_PACKET;
        disp->barY[0].code = PRIM_TILE;
        disp->barY[0].rgba = 0xFF404040;
        disp->barY[0].pos[0].xy = SCREEN_XY(276, (int)(ctrl->scrollY * (256.0 / ctrl->height)) + 100);
        disp->barY[0].pos[0].z = 0xFFF8;
        disp->barY[0].pos[1].xy = SCREEN_XY(296, (int)((ctrl->scrollY + ctrl->zoomY * 32) * (256.0 / ctrl->height)) + 100);
        disp->barY[0].pos[1].z = 0xFFF8;
        AddPrim(Sys.ot, &disp->barY[0].tag);
        AddPrim(Sys.ot, &disp->barFrameY[0].tag);
    }
}

void MIPMAP_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;
    u32 scale;
    u32 i;

    scale = 1;
    for (i = 1; i <= ctrl->levelMax; i++) {
        REGISTER(ctrl->tex[i].tex0) = REGISTER(ctrl->tex[i - 1].tex0);
        REGISTER(ctrl->tex[i].tex1) = REGISTER(ctrl->tex[i - 1].tex1);
        ctrl->tex[i].tex0Field.TBP0 = ctrl->tex[i - 1].tex0Field.TBP0 + ctrl->size / (scale * scale);
        ctrl->tex[i].tex0Field.TBW = ctrl->tex[i - 1].tex0Field.TBW >> 1;
        ctrl->tex[i].tex0Field.TW = ctrl->tex[i - 1].tex0Field.TW - 1;
        ctrl->tex[i].tex0Field.TH = ctrl->tex[i - 1].tex0Field.TH - 1;
        scale *= 2;
        eprintf(112, (i + 1) * 8, 8, PAGE_VVIEW, 7, "LVL%1d 0x%04X", i, ctrl->tex[i].tex0Field.TBP0);

        /* FAKE: (&a)->b for a.b, for the same reason */
        (&disp->pixel[i])->tag = OT_IS_PACKET;
        (&disp->pixel[i])->code = PRIM_SPRT;
        (&disp->pixel[i])->clut = 0;
        WORD(disp->pixel[i].vtx[0].uv) = TEXTURE_UV(U0 / scale, V0 / scale);
        WORD(disp->pixel[i].vtx[1].uv) = TEXTURE_UV(U1 / scale, V1 / scale);
        WORD(disp->pixel[i].rgba) = 0x80808080;
        WORD(disp->pixel[i].vtx[0].pos.xy) = SCREEN_XY(pix_ofs[i][0] + X0 / scale, pix_ofs[i][1] + Y0 / scale);
        WORD(disp->pixel[i].vtx[0].pos.z) = 0xFFF8;
        WORD(disp->pixel[i].vtx[1].pos.xy) = SCREEN_XY(pix_ofs[i][0] + X1 / scale, pix_ofs[i][1] + Y1 / scale);
        WORD(disp->pixel[i].vtx[1].pos.z) = 0xFFF8;

        if (ctrl->isIndex && !ctrl->is8bit) {
            ctrl->tex[i].tex0Field.PSM = SCE_GS_PSMT8;
            ctrl->tex[i].tex0Field.CBP = Vinfo[ctrl->clutPage].tex0Field.CBP + ctrl->clutPageNo * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
            ctrl->tex[i].tex0Field.CSA = 0;
            ctrl->tex[i].tex0Field.CLD = 1;
            WORD(ctrl->clutLoad[i].tag) = OT_IS_PACKET;
            WORD(ctrl->clutLoad[i].code) = PACKET_REG_CODE(SCE_GS_TEX0_2);
            ctrl->clutLoad[i].data = REGISTER(ctrl->tex[i].tex0);
            ctrl->tex[i].tex0Field.PSM = Vinfo[ctrl->page].tex0Field.PSM;
            ctrl->tex[i].tex0Field.CLD = 0;
            ctrl->tex[i].tex0Field.CSA = ctrl->clutNo;
        }
        if (ctrl->alphaDisp) {
            WORD(disp->alphaBack[i].tag) = OT_IS_PACKET;
            WORD(disp->alphaBack[i].code) = PRIM_TILE;
            WORD(disp->alphaBack[i].rgba) = 0x80808080;
            WORD(disp->alphaBack[i].pos[0].xy) = SCREEN_XY(pix_ofs[i][0] + X0 / scale, pix_ofs[i][1] + Y0 / scale);
            WORD(disp->alphaBack[i].pos[0].z) = 0xFFF8;
            WORD(disp->alphaBack[i].pos[1].xy) = SCREEN_XY(pix_ofs[i][0] + X1 / scale, pix_ofs[i][1] + Y1 / scale);
            WORD(disp->alphaBack[i].pos[1].z) = 0xFFF8;
            disp->pixel[i].code |= PRIM_BLEND;
            ctrl->tex[i].tex0Field.TCC = 1;
            ctrl->tex[i].tex0Field.TFX = 0;
            WORD(ctrl->alpha[i].tag) = OT_IS_PACKET;
            WORD(ctrl->alpha[i].code) = PACKET_REG_CODE(SCE_GS_ALPHA_2);
            ctrl->alpha[i].data = SCE_GS_SET_ALPHA(1, 2, 0, 2, 0);
        }

        disp->pixel[i].tex = &ctrl->tex[i];
        AddPrim(Sys.ot, &disp->pixel[i].tag);
        if (ctrl->isIndex && !ctrl->is8bit)
            AddPrim(Sys.ot, &ctrl->clutLoad[i].tag);
        if (ctrl->alphaDisp) {
            AddPrim(Sys.ot, &disp->alphaBack[i].tag);
            AddPrim(Sys.ot, &ctrl->alpha[i].tag);
        }
        AddPrim(Sys.ot, &disp->pixelFrame[i].tag);
        AddPrim(Sys.ot, &disp->pixelBack[i].tag);
    }

    scale = 2;
    for (i = 1; i <= ctrl->levelMax; i++) {
        if (ctrl->scrollBar & VRAMVIEW_CONTROL::SCROLL_BAR_X) {
            WORD(disp->barX[i].tag) = OT_IS_PACKET;
            WORD(disp->barX[i].code) = PRIM_TILE;
            WORD(disp->barX[i].rgba) = 0xFF404040;
            WORD(disp->barX[i].pos[0].xy) = SCREEN_XY(scrlbar_ofs[i][2] + (u32)(ctrl->scrollX / scale * (256.0 / ctrl->width)), scrlbar_ofs[i][3]);
            WORD(disp->barX[i].pos[0].z) = 0xFFF8;
            WORD(disp->barX[i].pos[1].xy) = SCREEN_XY(scrlbar_ofs[i][2] + (u32)((ctrl->scrollX + ctrl->zoomX * 32) / scale * (256.0 / ctrl->width)),
                                                      scrlbar_ofs[i][3] + 20 / scale);
            WORD(disp->barX[i].pos[1].z) = 0xFFF8;
            AddPrim(Sys.ot, &disp->barX[i].tag);
            AddPrim(Sys.ot, &disp->barFrameX[i].tag);
        }
        if (ctrl->scrollBar & VRAMVIEW_CONTROL::SCROLL_BAR_Y) {
            WORD(disp->barY[i].tag) = OT_IS_PACKET;
            WORD(disp->barY[i].code) = PRIM_TILE;
            WORD(disp->barY[i].rgba) = 0xFF404040;
            WORD(disp->barY[i].pos[0].xy) = SCREEN_XY(scrlbar_ofs[i][0], scrlbar_ofs[i][1] + (u32)(ctrl->scrollY / scale * (256.0 / ctrl->height)));
            WORD(disp->barY[i].pos[0].z) = 0xFFF8;
            WORD(disp->barY[i].pos[1].xy) = SCREEN_XY(scrlbar_ofs[i][0] + 20 / scale,
                                                      scrlbar_ofs[i][1] + (u32)((ctrl->scrollY + ctrl->zoomY * 32) / scale * (256.0 / ctrl->height)));
            WORD(disp->barY[i].pos[1].z) = 0xFFF8;
            AddPrim(Sys.ot, &disp->barY[i].tag);
            AddPrim(Sys.ot, &disp->barFrameY[i].tag);
        }
        scale *= 2;
    }
}

void CLUT_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;

    for (int i = -3; i < 4; i++) {
        PACKET_SPRT_UV *sprite = &disp->clut[i + 3];
        WORD(disp->clut[i + 3].tag) = OT_IS_PACKET;
        WORD(disp->clut[i + 3].code) = PRIM_SPRT;
        WORD(disp->clut[i + 3].clut) = 0;
        WORD(disp->clut[i + 3].rgba) = 0x80808080;
        if (ctrl->is8bit)
            ctrl->clutTex[i + 3].tex0Field.TBP0 = Vinfo[ctrl->clutPage].tex0Field.CBP + (ctrl->clutNo + i) * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
        else if (ctrl->clutNo + i < 0)
            ctrl->clutTex[i + 3].tex0Field.TBP0 = Vinfo[ctrl->clutPage].tex0Field.CBP + (ctrl->clutPageNo - 1) * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
        else if (ctrl->clutNo + i >= VRAMVIEW_CONTROL::CLUT4_NUM)
            ctrl->clutTex[i + 3].tex0Field.TBP0 = Vinfo[ctrl->clutPage].tex0Field.CBP + (ctrl->clutPageNo + 1) * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
        else
            ctrl->clutTex[i + 3].tex0Field.TBP0 = Vinfo[ctrl->clutPage].tex0Field.CBP + ctrl->clutPageNo * (4 - (Vinfo[ctrl->clutPage].tex0Field.CPSM & 3));
        ctrl->clutTex[i + 3].tex0Field.TBW = 1;
        ctrl->clutTex[i + 3].tex0Field.PSM = ctrl->tex[0].tex0Field.CPSM;
        ctrl->clutTex[i + 3].tex0Field.TW = ctrl->is8bit ? 4 : 3;
        ctrl->clutTex[i + 3].tex0Field.TH = ctrl->is8bit ? 4 : 1;
        ctrl->clutTex[i + 3].tex0Field.TCC = 0;
        ctrl->clutTex[i + 3].tex0Field.TFX = 0;
        ctrl->clutTex[i + 3].tex0Field.CBP = 0;
        ctrl->clutTex[i + 3].tex0Field.CPSM = 0;
        ctrl->clutTex[i + 3].tex0Field.CSM = 0;
        ctrl->clutTex[i + 3].tex0Field.CSA = 0;
        ctrl->clutTex[i + 3].tex0Field.CLD = 2;
        ctrl->clutWidth = 1 << ctrl->clutTex[i + 3].tex0Field.TW;
        ctrl->clutHeight = 1 << ctrl->clutTex[i + 3].tex0Field.TH;
        if (ctrl->is8bit) {
            WORD(disp->clut[i + 3].vtx[0].uv) = 0;
            WORD(disp->clut[i + 3].vtx[1].uv) = TEXTURE_UV(ctrl->clutWidth, ctrl->clutHeight);
        } else {
            ctrl->clutTex[i + 3].tex0Field.TW += 1;
            ctrl->clutTex[i + 3].tex0Field.TH += 8;
            int sum = ctrl->clutNo + i;
            u32 no;
            if (sum < 0)
                no = sum + VRAMVIEW_CONTROL::CLUT4_NUM;
            else if (sum >= VRAMVIEW_CONTROL::CLUT4_NUM)
                no = sum - VRAMVIEW_CONTROL::CLUT4_NUM;
            else
                no = sum;
            WORD(disp->clut[i + 3].vtx[0].uv) = TEXTURE_UV(no % 2 * 8, no / 2 * 2);
            WORD(disp->clut[i + 3].vtx[1].uv) = TEXTURE_UV(no % 2 * 8 + ctrl->clutWidth, no / 2 * 2 + ctrl->clutHeight);
        }
        WORD(disp->clut[i + 3].vtx[0].pos.xy) = SCREEN_XY(CLUT_X, i * ctrl->clutHeight * 3 + CLUT_Y);
        WORD(disp->clut[i + 3].vtx[0].pos.z) = 0xFFF8;
        WORD(disp->clut[i + 3].vtx[1].pos.xy) = SCREEN_XY(ctrl->clutWidth * 3 + CLUT_X, i * ctrl->clutHeight * 3 + CLUT_Y + ctrl->clutHeight * 3);
        WORD(disp->clut[i + 3].vtx[1].pos.z) = 0xFFF8;
        disp->clut[i + 3].tex = &ctrl->clutTex[i + 3];
        AddPrim(Sys.ot, &sprite->tag);
    }

    disp->clutFrame.tag = OT_IS_PACKET;
    disp->clutFrame.code = PRIM_LINE_F5;
    disp->clutFrame.rgba = 0xFF808080;
    disp->clutFrame.pos[0].xy = SCREEN_XY(CLUT_X - 1, CLUT_Y - 2 - ctrl->clutHeight * 9);
    disp->clutFrame.pos[0].z = 0xFFF8;
    disp->clutFrame.pos[1].xy = SCREEN_XY(ctrl->clutWidth * 3 + CLUT_X, CLUT_Y - 2 - ctrl->clutHeight * 9);
    disp->clutFrame.pos[1].z = 0xFFF8;
    disp->clutFrame.pos[2].xy = SCREEN_XY(ctrl->clutWidth * 3 + CLUT_X, ctrl->clutHeight * 12 + CLUT_Y);
    disp->clutFrame.pos[2].z = 0xFFF8;
    disp->clutFrame.pos[3].xy = SCREEN_XY(CLUT_X - 1, ctrl->clutHeight * 12 + CLUT_Y);
    disp->clutFrame.pos[3].z = 0xFFF8;
    disp->clutFrame.pos[4].xy = SCREEN_XY(CLUT_X - 1, CLUT_Y - 2 - ctrl->clutHeight * 9);
    disp->clutFrame.pos[4].z = 0xFFF8;
    AddPrim(Sys.ot, &disp->clutFrame.tag);

    disp->clutCursor.tag = OT_IS_PACKET;
    disp->clutCursor.code = PRIM_LINE_F5;
    disp->clutCursor.rgba = 0xFFFF;
    disp->clutCursor.pos[0].xy = SCREEN_XY(CLUT_X - 1, CLUT_Y - 2);
    disp->clutCursor.pos[0].z = 0xFFF9;
    disp->clutCursor.pos[1].xy = SCREEN_XY(ctrl->clutWidth * 3 + CLUT_X, CLUT_Y - 2);
    disp->clutCursor.pos[1].z = 0xFFF9;
    disp->clutCursor.pos[2].xy = SCREEN_XY(ctrl->clutWidth * 3 + CLUT_X, ctrl->clutHeight * 3 + CLUT_Y);
    disp->clutCursor.pos[2].z = 0xFFF9;
    disp->clutCursor.pos[3].xy = SCREEN_XY(CLUT_X - 1, ctrl->clutHeight * 3 + CLUT_Y);
    disp->clutCursor.pos[3].z = 0xFFF9;
    disp->clutCursor.pos[4].xy = SCREEN_XY(CLUT_X - 1, CLUT_Y - 2);
    disp->clutCursor.pos[4].z = 0xFFF9;
    AddPrim(Sys.ot, &disp->clutCursor.tag);

    eprintf(208, 8, 8, PAGE_VVIEW, 7, "CBP 0x%04X", ctrl->tex[0].tex0Field.CBP);
    if (!ctrl->is8bit)
        eprintf(304, 8, 8, PAGE_VVIEW, 7, "CSA %d", ctrl->tex[0].tex0Field.CSA);
    if (ctrl->routine[1])
        Color_edit_disp(view);
}

void Color_edit_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;

    AddPrim(Sys.ot, &disp->colorBack.tag);
    AddPrim(Sys.ot, &disp->colorFrame.tag);

    colorSprite.tag = OT_IS_PACKET;
    colorSprite.code = PRIM_SPRT;
    colorSprite.clut = 0;
    colorSprite.rgba = 0x80808080;
    colorTex.tex0Field.TBP0 = ctrl->tex[0].tex0Field.CBP;
    colorTex.tex0Field.TBW = 1;
    colorTex.tex0Field.PSM = ctrl->tex[0].tex0Field.CPSM;
    colorTex.tex0Field.TW = ctrl->is8bit ? 4 : 3;
    colorTex.tex0Field.TH = ctrl->is8bit ? 4 : 1;
    colorTex.tex0Field.TCC = 0;
    colorTex.tex0Field.TFX = 0;
    colorTex.tex0Field.CBP = 0;
    colorTex.tex0Field.CPSM = 0;
    colorTex.tex0Field.CSM = 0;
    colorTex.tex0Field.CSA = 0;
    colorTex.tex0Field.CLD = 2;
    int width = 1 << colorTex.tex0Field.TW;
    int height = 1 << colorTex.tex0Field.TH;
    if (ctrl->is8bit) {
        colorSprite.vtx[0].uv = 0;
        colorSprite.vtx[1].uv = TEXTURE_UV(width, height);
    } else {
        colorTex.tex0Field.TW += 1;
        colorTex.tex0Field.TH += 3;
        colorSprite.vtx[0].uv = TEXTURE_UV(ctrl->clutNo % 2 * 8, ctrl->clutNo / 2 * 2);
        colorSprite.vtx[1].uv = TEXTURE_UV(ctrl->clutNo % 2 * 8 + ctrl->clutWidth, ctrl->clutNo / 2 * 2 + height);
    }
    WORD(colorSprite.vtx[0].pos.xy) = SCREEN_XY(208, 258);
    WORD(colorSprite.vtx[0].pos.z) = 0xFFFB;
    WORD(colorSprite.vtx[1].pos.xy) = SCREEN_XY(width * 8 + 208, height * 8 + 258);
    WORD(colorSprite.vtx[1].pos.z) = 0xFFFB;
    colorSprite.tex = &colorTex;
    AddPrim(Sys.ot, &colorSprite.tag);
    Color_edit_cursol_disp(view);

    int x;
    int y;
    if (ctrl->is8bit) {
        x = 0;
        y = 0;
    } else {
        x = ctrl->clutNo % 2 * 8;
        y = ctrl->clutNo / 2 * 2;
    }
    sceGsSetDefStoreImage(&ctrl->storeImage, ctrl->clutTex[VRAMVIEW_CONTROL::CLUT_SELECT].tex0Field.TBP0, 1,
                          ctrl->clutTex[VRAMVIEW_CONTROL::CLUT_SELECT].tex0Field.PSM, x, y, ctrl->clutWidth, CLUT_LINES);
    FlushCache(0);
    sceGsExecStoreImage(&ctrl->storeImage, clutBuffer);
    sceGsSyncPath(0, 0);
    if (ctrl->clutTex[VRAMVIEW_CONTROL::CLUT_SELECT].tex0Field.PSM != SCE_GS_PSMCT32)
        Color_edit_win_disp((u8 *)((u16 *)clutBuffer + ctrl->colorNo), 1, view);
    else
        Color_edit_win_disp((u8 *)(clutBuffer + ctrl->colorNo), 0, view);
    sceGsSetDefLoadImage(&ctrl->loadImage, ctrl->clutTex[VRAMVIEW_CONTROL::CLUT_SELECT].tex0Field.TBP0, 1,
                         ctrl->clutTex[VRAMVIEW_CONTROL::CLUT_SELECT].tex0Field.PSM, x, y, ctrl->clutWidth, ctrl->clutHeight);
    FlushCache(0);
    sceGsExecLoadImage(&ctrl->loadImage, clutBuffer);
    sceGsSyncPath(0, 0);
}

/* The frames around the chosen colour and around the chosen part of it. */
void Color_edit_cursol_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;
    int x;
    int y;

    if (ctrl->is8bit) {
        s16 row = ctrl->colorY * 16; /* its first colour */
        x = ctrl->colorX * 8 + 208;
        y = ctrl->colorY * 8 + 258;
        ctrl->colorNo = ctrl->colorX + row;
    } else {
        s16 row = ctrl->colorY * 8; /* its first colour */
        x = ctrl->colorX * 8 + 208;
        y = ctrl->colorY * 8 + 258;
        ctrl->colorNo = ctrl->colorX + row;
    }
    disp->colorCursor.pos[0].xy = SCREEN_XY(x - 1, y - 2);
    disp->colorCursor.pos[0].z = 0xFFFC;
    disp->colorCursor.pos[1].xy = SCREEN_XY(x + 8, y - 2);
    disp->colorCursor.pos[1].z = 0xFFFC;
    disp->colorCursor.pos[2].xy = SCREEN_XY(x + 8, y + 8);
    disp->colorCursor.pos[2].z = 0xFFFC;
    disp->colorCursor.pos[3].xy = SCREEN_XY(x - 1, y + 8);
    disp->colorCursor.pos[3].z = 0xFFFC;
    disp->colorCursor.pos[4].xy = SCREEN_XY(x - 1, y - 2);
    disp->colorCursor.pos[4].z = 0xFFFC;
    int rgbaY = (ctrl->rgbaNo * 2 + 10) * 8;
    disp->rgbaCursor.pos[0].xy = SCREEN_XY(343, rgbaY + 244);
    disp->rgbaCursor.pos[0].z = 0xFFFC;
    disp->rgbaCursor.pos[1].xy = SCREEN_XY(384, rgbaY + 244);
    disp->rgbaCursor.pos[1].z = 0xFFFC;
    disp->rgbaCursor.pos[2].xy = SCREEN_XY(384, rgbaY + 254);
    disp->rgbaCursor.pos[2].z = 0xFFFC;
    disp->rgbaCursor.pos[3].xy = SCREEN_XY(343, rgbaY + 254);
    disp->rgbaCursor.pos[3].z = 0xFFFC;
    disp->rgbaCursor.pos[4].xy = SCREEN_XY(343, rgbaY + 244);
    disp->rgbaCursor.pos[4].z = 0xFFFC;
    AddPrim(Sys.ot, &disp->colorCursor.tag);
    AddPrim(Sys.ot, &disp->rgbaCursor.tag);
}

/* A colour in the memory of the GS. */
struct COLOR16
{
    u16 r : 5;
    u16 g : 5;
    u16 b : 5;
    u16 a : 1;
};

struct COLOR32
{
    u8 r;
    u8 g;
    u8 b;
    u8 a;
};

void Color_edit_win_disp(u8 *data, u8 is16bit, VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;
    int color[4];
    int part[4];
    u16 *data16 = 0;
    u32 *data32 = 0;
    u32 i;

    if (is16bit) {
        data16 = (u16 *)data;
        color[0] = ((COLOR16 *)data16)->r;
        color[1] = ((COLOR16 *)data16)->g;
        color[2] = ((COLOR16 *)data16)->b;
        color[3] = ((COLOR16 *)data16)->a;
    } else {
        data32 = (u32 *)data;
        color[0] = ((COLOR32 *)data32)->r;
        color[1] = ((COLOR32 *)data32)->g;
        color[2] = ((COLOR32 *)data32)->b;
        color[3] = ((COLOR32 *)data32)->a;
    }
    color[ctrl->rgbaNo] += ctrl->colorAdd;
    if (is16bit) {
        eprintf(344, 152, 8, PAGE_VVIEW, 5, "0x%08X", *data16);
        color[0] <<= 3;
        color[1] <<= 3;
        color[2] <<= 3;
        color[3] = color[3] > 0;
        color[3] <<= 7;
    } else {
        eprintf(344, 152, 8, PAGE_VVIEW, 5, "0x%08X", *data32);
    }
    for (i = 0; i < 4; i++) {
        if (color[i] >= 255)
            color[i] = 255;
        if (color[i] <= 0)
            color[i] = 0;
    }
    disp->color[0].rgba = RGBA(color[0], color[1], color[2], color[3]);
    AddPrim(Sys.ot, &disp->color[0].tag);

    for (i = 0; i < 4; i++) {
        if (is16bit) {
            if (i != 3)
                eprintf(392, i * 8 + 160, 8, PAGE_VVIEW, 5, "0x%02X", color[i] >> 3);
            else
                eprintf(392, 184, 8, PAGE_VVIEW, 5, "0x%02X", color[3] / 128);
        } else {
            eprintf(392, i * 8 + 160, 8, PAGE_VVIEW, 5, "0x%02X", color[i]);
        }
        part[0] = part[1] = part[2] = part[3] = 0;
        part[i] = color[i];
        WORD(disp->color[i + 1].tag) = OT_IS_PACKET;
        WORD(disp->color[i + 1].code) = PRIM_TILE;
        if (i != 3)
            WORD(disp->color[i + 1].rgba) = RGBA(part[0], part[1], part[2], part[3]);
        else
            disp->color[4].rgba = RGBA(part[3], part[3], part[3], part[3]);
        WORD(disp->color[i + 1].pos[0].xy) = SCREEN_XY(344, i * 16 + 326);
        WORD(disp->color[i + 1].pos[0].z) = 0xFFFB;
        WORD(disp->color[i + 1].pos[1].xy) = SCREEN_XY(color[i] * 40 / 255 + 344, i * 16 + 334);
        WORD(disp->color[i + 1].pos[1].z) = 0xFFFB;
        AddPrim(Sys.ot, &disp->color[i + 1].tag);
    }

    if (is16bit) {
        color[0] = color[0] >> 3 & 0x1F;
        color[1] = color[1] >> 3 & 0x1F;
        color[2] = color[2] >> 3 & 0x1F;
        color[3] = color[3] / 128;
        *data16 = color[0] | color[1] << 5 | color[2] << 10 | color[3] << 15;
    } else {
        *data32 = RGBA(color[0], color[1], color[2], color[3]);
    }
}

void Information_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;

    AddPrim(Sys.ot, &disp->infoBack.tag);
    AddPrim(Sys.ot, &disp->infoFrame.tag);
    eprintf(192, 72, 8, PAGE_VVIEW, 2, "TBP0 : 0x%04X * 64", ctrl->tex[0].tex0Field.TBP0);
    eprintf(192, 80, 8, PAGE_VVIEW, 2, "TBW  : 0x%04X * 64", ctrl->tex[0].tex0Field.TBW);
    eprintf(192, 88, 8, PAGE_VVIEW, 2, "PSM  : %d", ctrl->tex[0].tex0Field.PSM);
    eprintf(192, 96, 8, PAGE_VVIEW, 2, "TW   : %d", ctrl->tex[0].tex0Field.TW);
    eprintf(192, 104, 8, PAGE_VVIEW, 2, "TH   : %d", ctrl->tex[0].tex0Field.TH);
    eprintf(192, 112, 8, PAGE_VVIEW, 2, "TCC  : %d", ctrl->tex[0].tex0Field.TCC);
    eprintf(192, 120, 8, PAGE_VVIEW, 2, "TFX  : %d", ctrl->tex[0].tex0Field.TFX);
    eprintf(192, 128, 8, PAGE_VVIEW, 2, "CBP  : 0x%X * 64", ctrl->tex[0].tex0Field.CBP);
    eprintf(192, 136, 8, PAGE_VVIEW, 2, "CPSM : %d", ctrl->tex[0].tex0Field.CPSM);
    eprintf(192, 144, 8, PAGE_VVIEW, 2, "CSM  : %d", ctrl->tex[0].tex0Field.CPSM == 0 ? (u8)ctrl->tex[0].tex0Field.CSM : 0);
    eprintf(192, 152, 8, PAGE_VVIEW, 2, "CSA  : %d", ctrl->tex[0].tex0Field.CSA);
    eprintf(192, 160, 8, PAGE_VVIEW, 2, "CLD  : %d", Vinfo[ctrl->page].tex0Field.CLD);
    eprintf(272, 96, 8, PAGE_VVIEW, 2, "(Width  = %4d)", 1 << ctrl->tex[0].tex0Field.TW);
    eprintf(272, 104, 8, PAGE_VVIEW, 2, "(Height = %4d)", 1 << ctrl->tex[0].tex0Field.TH);
    if (ctrl->isIndex) {
        eprintf(288, 88, 8, PAGE_VVIEW, 2, "(%1d bit Index)", ctrl->is8bit ? 8 : 4);
        eprintf(280, 136, 8, PAGE_VVIEW, 2, "(%2d bit Color)", ctrl->tex[0].tex0Field.CPSM == 0 ? 32 : 16);
    }
}
