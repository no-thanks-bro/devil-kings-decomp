/* A debug window that shows the textures in GS memory. */
#ifndef SUB_VRAM_H
#define SUB_VRAM_H

#include "libgs.h"

/* The settings of the window, changed with the second controller, and the textures that are shown. */
struct VRAMVIEW_CONTROL
{
    enum
    {
        LEVEL_MAX = 3,   /* a texture and its mipmaps */
        CLUT_NUM = 7,    /* number of palettes side by side */
        CLUT_SELECT = 3, /* the middle palette */
        ZOOM_NORMAL = 8,
        ZOOM_MAX = 64,
        VIEW_SIZE = 256, /* size of the texture window */
        CLUT4_NUM = 16   /* number of 16-colour palettes that fit in the space of a 256-colour one */
    };

    /* rgbaNo */
    enum
    {
        RGBA_R = 0,
        RGBA_G = 1,
        RGBA_B = 2,
        RGBA_A = 3
    };

    /* routine[0] */
    enum
    {
        WINDOW_MAIN = 0,
        WINDOW_MEMORY = 1
    };

    /* routine[1] */
    enum
    {
        MODE_PIXEL_CLUT = 0,
        MODE_COLOR_EDIT = 1
    };

    /* scrollBar */
    enum
    {
        SCROLL_BAR_X = 1,
        SCROLL_BAR_Y = 2
    };

    u8 routine[4];                   /* 0x000: the window and its current operation */
    u32 field_0x04;                  /* 0x004: not used */
    u32 width;                       /* 0x008: width of the texture */
    u32 height;                      /* 0x00C */
    VRAM_INFO tex[LEVEL_MAX];        /* 0x010 */
    u32 size;                        /* 0x2B0: size of the texture in GS memory, in units of 256 bytes */
    u32 clutWidth;                   /* 0x2B4 */
    u32 clutHeight;                  /* 0x2B8 */
    VRAM_INFO clutTex[CLUT_NUM];     /* 0x2C0: the palettes as textures */
    sceGsStoreImage storeImage;      /* 0x8E0 */
    sceGsLoadImage loadImage;        /* 0x950 */
    PACKET_REG clutLoad[LEVEL_MAX];  /* 0x9B0 */
    s8 clutPageNo;                   /* 0x9E0: counts groups of 16 palettes with 16 colours */
    u8 field_0x9e1;                  /* 0x9E1: only cleared */
    PACKET_REG alpha[LEVEL_MAX];     /* 0x9E8 */
    PACKET_REG texA;                 /* 0xA18 */
    u8 levelMax;                     /* 0xA28: number of mipmaps */
    int scrollX;                     /* 0xA2C */
    int scrollY;                     /* 0xA30 */
    s8 colorX;                       /* 0xA34: the selected colour */
    s8 colorY;                       /* 0xA35 */
    u8 rgbaNo;                       /* 0xA36: RGBA_R ...: the component that is being changed */
    s16 colorAdd;                    /* 0xA38 */
    u32 page;                        /* 0xA3C: index in Vinfo */
    s8 clutNo;                       /* 0xA40 */
    u8 zoomX;                        /* 0xA41 */
    u8 zoomY;                        /* 0xA42 */
    u8 colorNo;                      /* 0xA43 */
    u8 scrollBar;                    /* 0xA44 */
    u8 isIndex;                      /* 0xA45: 1 = the texture has a palette */
    u8 field_0xa46;                  /* 0xA46: not used */
    u8 is8bit;                       /* 0xA47: 1 = its palette has 256 colours */
    u8 infoDisp;                     /* 0xA48 */
    u8 usageDisp;                    /* 0xA49 */
    u8 alphaDisp;                    /* 0xA4A */
    u8 field_0xa4b;                  /* 0xA4B: not used */
    u8 clutPage;                     /* 0xA4C: index in Vinfo of the texture whose palette is used */
};

/* The GS packets of the window. */
struct VRAMVIEW_DISPLAY
{
    PACKET_TILE color[5];                                       /* 0x000: the colour, then its four components */
    PACKET_TILE colorBack;                                      /* 0x08C */
    PACKET_LINE_F5 colorFrame;                                  /* 0x0A8 */
    PACKET_TILE barY[VRAMVIEW_CONTROL::LEVEL_MAX];              /* 0x0DC */
    PACKET_TILE barX[VRAMVIEW_CONTROL::LEVEL_MAX];              /* 0x130 */
    PACKET_LINE_F5 barFrameY[VRAMVIEW_CONTROL::LEVEL_MAX];      /* 0x184 */
    PACKET_LINE_F5 barFrameX[VRAMVIEW_CONTROL::LEVEL_MAX];      /* 0x220 */
    PACKET_SPRT_UV pixel[VRAMVIEW_CONTROL::LEVEL_MAX];          /* 0x2BC */
    PACKET_SPRT_UV clut[VRAMVIEW_CONTROL::CLUT_NUM];            /* 0x340 */
    PACKET_LINE_F5 pixelFrame[VRAMVIEW_CONTROL::LEVEL_MAX];     /* 0x474 */
    PACKET_TILE pixelBack[VRAMVIEW_CONTROL::LEVEL_MAX];         /* 0x510 */
    PACKET_TILE field_0x564;                                    /* 0x564: not used */
    PACKET_LINE_F5 clutCursor;                                  /* 0x580 */
    PACKET_LINE_F5 clutFrame;                                   /* 0x5B4 */
    PACKET_TILE titleBack;                                      /* 0x5E8 */
    PACKET_LINE_F5 titleFrame;                                  /* 0x604 */
    PACKET_TILE infoBack;                                       /* 0x638 */
    PACKET_LINE_F5 infoFrame;                                   /* 0x654 */
    PACKET_LINE_F5 colorCursor;                                 /* 0x688 */
    PACKET_LINE_F5 rgbaCursor;                                  /* 0x6BC */
    PACKET_TILE alphaBack[VRAMVIEW_CONTROL::LEVEL_MAX];         /* 0x6F0 */
};

struct VRAMVIEW2
{
    VRAMVIEW_CONTROL ctrl; /* 0x000 */
    VRAMVIEW_DISPLAY disp; /* 0xA50 */
};

/* The screen positions of the texture and its mipmaps. */
extern int pix_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][2];
/* The positions of their scroll bars: the vertical one, then the horizontal one. */
extern int scrlbar_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][4];

void Mem_win_disp(VRAMVIEW2 *);
void Mem_win_ctrl(VRAMVIEW_CONTROL *);
void Vramview2();
void Vramview_init(VRAMVIEW2 *);
void alignment(u32, void **);
void Vramview_exit(VRAMVIEW2 *);
void Vramview_ctrl_init(VRAMVIEW_CONTROL *);
void Vramview_disp_init(VRAMVIEW_DISPLAY *);
void Main_win_init(VRAMVIEW_DISPLAY *);
void Color_edit_win_init(VRAMVIEW_DISPLAY *);
void Vramview_ctrl(VRAMVIEW_CONTROL *);
void Main_win_ctrl(VRAMVIEW_CONTROL *);
void Pixel_CLUT_ctrl(VRAMVIEW_CONTROL *);
void Color_edit_ctrl(VRAMVIEW_CONTROL *);
void Vramview_disp(VRAMVIEW2 *);
void Main_win_disp(VRAMVIEW2 *);
void Usage_disp(VRAMVIEW2 *);
void Pixel_CLUT_ctrl_Usage();
void Color_edit_ctrl_Usage();
void Pixel_disp(VRAMVIEW2 *);
void Scrollbar_disp(VRAMVIEW2 *);
void MIPMAP_disp(VRAMVIEW2 *);
void CLUT_disp(VRAMVIEW2 *);
void Color_edit_disp(VRAMVIEW2 *);
void Color_edit_cursol_disp(VRAMVIEW2 *);
void Color_edit_win_disp(u8 *, u8, VRAMVIEW2 *);
void Information_disp(VRAMVIEW2 *);

#endif
