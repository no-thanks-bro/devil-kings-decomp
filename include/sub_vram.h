/* The developers' window that shows the textures in the memory of the GS. */
#ifndef SUB_VRAM_H
#define SUB_VRAM_H

#include "libgs.h"

/* What the second controller does, and the textures that are shown. */
struct VRAMVIEW_CONTROL
{
    enum
    {
        LEVEL_MAX = 3,   /* a texture and its smaller copies */
        CLUT_NUM = 7,    /* palettes side by side */
        CLUT_SELECT = 3, /* the one in the middle */
        ZOOM_NORMAL = 8,
        ZOOM_MAX = 64,
        VIEW_SIZE = 256, /* of the window with the texture */
        CLUT4_NUM = 16   /* palettes with 16 colours in the place of one with 256 */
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

    u8 routine[4];                   /* 0x000: the window, and what is done in it */
    u32 field_0x04;                  /* 0x004: not used */
    u32 width;                       /* 0x008: of the texture */
    u32 height;                      /* 0x00C */
    VRAM_INFO tex[LEVEL_MAX];        /* 0x010 */
    u32 size;                        /* 0x2B0: of the texture in the memory of the GS */
    u32 clutWidth;                   /* 0x2B4 */
    u32 clutHeight;                  /* 0x2B8 */
    VRAM_INFO clutTex[CLUT_NUM];     /* 0x2C0: the palettes as textures */
    sceGsStoreImage storeImage;      /* 0x8E0 */
    sceGsLoadImage loadImage;        /* 0x950 */
    PACKET_REG clutLoad[LEVEL_MAX];  /* 0x9B0 */
    s8 clutPageNo;                   /* 0x9E0: counts groups of 16 small palettes */
    u8 field_0x9e1;                  /* 0x9E1: only cleared */
    PACKET_REG alpha[LEVEL_MAX];     /* 0x9E8 */
    PACKET_REG texA;                 /* 0xA18 */
    u8 levelMax;                     /* 0xA28: number of smaller copies */
    int scrollX;                     /* 0xA2C */
    int scrollY;                     /* 0xA30 */
    s8 colorX;                       /* 0xA34: the colour that is chosen */
    s8 colorY;                       /* 0xA35 */
    u8 rgbaNo;                       /* 0xA36: red, green, blue or alpha */
    s16 colorAdd;                    /* 0xA38 */
    u32 page;                        /* 0xA3C: place in Vinfo */
    s8 clutNo;                       /* 0xA40 */
    u8 zoomX;                        /* 0xA41 */
    u8 zoomY;                        /* 0xA42 */
    u8 colorNo;                      /* 0xA43 */
    u8 scrollBar;                    /* 0xA44 */
    u8 isIndex;                      /* 0xA45: the texture has a palette */
    u8 field_0xa46;                  /* 0xA46: not used */
    u8 is8bit;                       /* 0xA47: its palette has 256 colours */
    u8 infoDisp;                     /* 0xA48 */
    u8 usageDisp;                    /* 0xA49 */
    u8 alphaDisp;                    /* 0xA4A */
    u8 field_0xa4b;                  /* 0xA4B: not used */
    u8 clutPage;                     /* 0xA4C: whose palette is used, place in Vinfo */
};

/* The packets of the window. */
struct VRAMVIEW_DISPLAY
{
    PACKET_TILE color[5];                                       /* 0x000: the colour, then its four parts */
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
    PACKET_TILE field_0x564;                                    /* 0x564: never used */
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

/* Where the texture and its smaller copies stand on the screen. */
extern int pix_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][2];
/* Where their scroll bars stand: the upright one, then the other. */
extern int scrlbar_ofs[VRAMVIEW_CONTROL::LEVEL_MAX][4];

/* The part of the texture that is shown, and its place in the window. */
extern u32 U0;
extern u32 V0;
extern u32 U1;
extern u32 V1;
extern u32 X0;
extern u32 Y0;
extern u32 X1;
extern u32 Y1;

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
