#ifndef SUB_VRAM_H
#define SUB_VRAM_H

#include "types.h"

struct VRAMVIEW_CONTROL
{
    u8 field_0x00; /* 0x000 */
    u8 field_0x01;         /* 0x001 */
    u8 field_0x02[0x6];    /* 0x002 */
    int field_0x08;        /* 0x008 */
    int field_0x0c;        /* 0x00C */
    u8 field_0x10[0x50];   /* 0x010 */
    int field_0x60[2];     /* 0x060 ? */
    int field_0x68[2];     /* 0x068 ? */
    u8 field_0x70[0x240];  /* 0x070 */
    int field_0x2b0;       /* 0x2B0 */
    int field_0x2b4;       /* 0x2B4 ? */
    int field_0x2b8;       /* 0x2B8 ? */
    u8 field_0x2bc[0x54];  /* 0x2BC */
    u8 field_0x310[672];   /* 0x310 ?: 3 of 0xe0 bytes, long first in each */
    int field_0x5b0[2];    /* 0x5B0 ? */
    u8 field_0x5b8[0x3F8]; /* 0x5B8 */
    int field_0x9b0;       /* 0x9B0 ? */
    int field_0x9b4;       /* 0x9B4 ? */
    u8 field_0x9b8[32];    /* 0x9B8 ?: 2 of 0x10 bytes, long first in each */
    u8 field_0x9d8[0x8];   /* 0x9D8 */
    s8 field_0x9e0;        /* 0x9E0 ? */
    u8 field_0x9e1;        /* 0x9E1 ? */
    u8 field_0x9e2[0x6];   /* 0x9E2 */
    int field_0x9e8;       /* 0x9E8 ? */
    int field_0x9ec;       /* 0x9EC ? */
    u8 field_0x9f0[32];    /* 0x9F0 ?: 2 of 0x10 bytes, long first in each */
    u8 field_0xa10[0x8];   /* 0xA10 */
    int field_0xa18;       /* 0xA18 ? */
    int field_0xa1c;       /* 0xA1C ? */
    int field_0xa20[2];    /* 0xA20 ? */
    u8 field_0xa28;        /* 0xA28 */
    u8 field_0xa29[0x3];   /* 0xA29 */
    int field_0xa2c;       /* 0xA2C */
    int field_0xa30;       /* 0xA30 */
    u8 field_0xa34;        /* 0xA34 ? */
    s8 field_0xa35;        /* 0xA35 ? */
    u8 field_0xa36;        /* 0xA36 */
    u8 field_0xa37[0x1];   /* 0xA37 */
    u16 field_0xa38;       /* 0xA38 ? */
    u8 field_0xa3a[0x2];   /* 0xA3A */
    int field_0xa3c;       /* 0xA3C ? */
    s8 field_0xa40;        /* 0xA40 ? */
    u8 field_0xa41;        /* 0xA41 */
    u8 field_0xa42;        /* 0xA42 */
    u8 field_0xa43;        /* 0xA43 */
    u8 field_0xa44;        /* 0xA44 */
    u8 field_0xa45;        /* 0xA45 */
    u8 field_0xa46[0x1];   /* 0xA46 */
    u8 field_0xa47;        /* 0xA47 */
    u8 field_0xa48;        /* 0xA48 */
    u8 field_0xa49;        /* 0xA49 */
    u8 field_0xa4a;        /* 0xA4A */
    u8 field_0xa4b[0x1];   /* 0xA4B */
    u8 field_0xa4c;        /* 0xA4C */
    u8 field_0xa4d[0x3];   /* 0xA4D */
    /* size 0xA50 or more */
};

struct VRAMVIEW_DISPLAY
{
    int field_0x00; /* 0x000 ? */
    int field_0x04;       /* 0x004 ? */
    int field_0x08;       /* 0x008 ? */
    int field_0x0c;       /* 0x00C ? */
    int field_0x10;       /* 0x010 ? */
    int field_0x14;       /* 0x014 ? */
    int field_0x18;       /* 0x018 ? */
    int field_0x1c;       /* 0x01C ? */
    int field_0x20;       /* 0x020 ? */
    int field_0x24;       /* 0x024 ? */
    int field_0x28;       /* 0x028 ? */
    int field_0x2c;       /* 0x02C ? */
    int field_0x30;       /* 0x030 ? */
    u8 field_0x34[56];    /* 0x034 ?: 2 of 0x1c bytes, int first in each */
    u8 field_0x6c[0xC];   /* 0x06C */
    int field_0x78;       /* 0x078 ? */
    u8 field_0x7c[0x10];  /* 0x07C */
    int field_0x8c;       /* 0x08C ? */
    int field_0x90;       /* 0x090 ? */
    int field_0x94;       /* 0x094 ? */
    int field_0x98;       /* 0x098 ? */
    int field_0x9c;       /* 0x09C ? */
    int field_0xa0;       /* 0x0A0 ? */
    int field_0xa4;       /* 0x0A4 ? */
    int field_0xa8;       /* 0x0A8 ? */
    int field_0xac;       /* 0x0AC ? */
    int field_0xb0;       /* 0x0B0 ? */
    int field_0xb4;       /* 0x0B4 ? */
    int field_0xb8;       /* 0x0B8 ? */
    int field_0xbc;       /* 0x0BC ? */
    int field_0xc0;       /* 0x0C0 ? */
    int field_0xc4;       /* 0x0C4 ? */
    int field_0xc8;       /* 0x0C8 ? */
    int field_0xcc;       /* 0x0CC ? */
    int field_0xd0;       /* 0x0D0 ? */
    int field_0xd4;       /* 0x0D4 ? */
    int field_0xd8;       /* 0x0D8 ? */
    int field_0xdc;       /* 0x0DC ? */
    int field_0xe0;       /* 0x0E0 ? */
    int field_0xe4;       /* 0x0E4 ? */
    int field_0xe8;       /* 0x0E8 ? */
    int field_0xec;       /* 0x0EC ? */
    int field_0xf0;       /* 0x0F0 ? */
    int field_0xf4;       /* 0x0F4 ? */
    u8 field_0xf8[0x38];  /* 0x0F8 */
    int field_0x130;      /* 0x130 ? */
    int field_0x134;      /* 0x134 ? */
    int field_0x138;      /* 0x138 ? */
    int field_0x13c;      /* 0x13C ? */
    int field_0x140;      /* 0x140 ? */
    int field_0x144;      /* 0x144 ? */
    int field_0x148;      /* 0x148 ? */
    u8 field_0x14c[0x38]; /* 0x14C */
    int field_0x184;      /* 0x184 ? */
    int field_0x188;      /* 0x188 ? */
    int field_0x18c;      /* 0x18C ? */
    int field_0x190;      /* 0x190 ? */
    int field_0x194;      /* 0x194 ? */
    int field_0x198;      /* 0x198 ? */
    int field_0x19c;      /* 0x19C ? */
    int field_0x1a0;      /* 0x1A0 ? */
    int field_0x1a4;      /* 0x1A4 ? */
    int field_0x1a8;      /* 0x1A8 ? */
    int field_0x1ac;      /* 0x1AC ? */
    int field_0x1b0;      /* 0x1B0 ? */
    u8 field_0x1b4[104];  /* 0x1B4 ?: 2 of 0x34 bytes, int first in each */
    u8 field_0x21c[0x4];  /* 0x21C */
    int field_0x220;      /* 0x220 ? */
    int field_0x224;      /* 0x224 ? */
    int field_0x228;      /* 0x228 ? */
    int field_0x22c;      /* 0x22C ? */
    int field_0x230;      /* 0x230 ? */
    int field_0x234;      /* 0x234 ? */
    int field_0x238;      /* 0x238 ? */
    int field_0x23c;      /* 0x23C ? */
    int field_0x240;      /* 0x240 ? */
    int field_0x244;      /* 0x244 ? */
    int field_0x248;      /* 0x248 ? */
    int field_0x24c;      /* 0x24C ? */
    u8 field_0x250[104];  /* 0x250 ?: 2 of 0x34 bytes, int first in each */
    u8 field_0x2b8[0x4];  /* 0x2B8 */
    int field_0x2bc;      /* 0x2BC ? */
    int field_0x2c0;      /* 0x2C0 */
    int field_0x2c4;      /* 0x2C4 ? */
    int field_0x2c8;      /* 0x2C8 ? */
    int field_0x2cc;      /* 0x2CC ? */
    int field_0x2d0;      /* 0x2D0 ? */
    int field_0x2d4;      /* 0x2D4 ? */
    int field_0x2d8;      /* 0x2D8 ? */
    int field_0x2dc;      /* 0x2DC ? */
    int field_0x2e0;      /* 0x2E0 ? */
    int field_0x2e4;      /* 0x2E4 ? */
    u8 field_0x2e8[0x58]; /* 0x2E8 */
    int field_0x340;      /* 0x340 ? */
    int field_0x344;      /* 0x344 ? */
    int field_0x348;      /* 0x348 ? */
    int field_0x34c;      /* 0x34C ? */
    int field_0x350;      /* 0x350 ? */
    int field_0x354;      /* 0x354 ? */
    int field_0x358;      /* 0x358 ? */
    int field_0x35c;      /* 0x35C ? */
    int field_0x360;      /* 0x360 ? */
    int field_0x364;      /* 0x364 ? */
    int field_0x368;      /* 0x368 ? */
    int field_0x36c;      /* 0x36C ? */
    int field_0x370;      /* 0x370 ? */
    u8 field_0x374[0x4];  /* 0x374 */
    int field_0x378;      /* 0x378 ? */
    u8 field_0x37c[220];  /* 0x37C ?: 5 of 0x2c bytes, int first in each */
    u8 field_0x458[0x1C]; /* 0x458 */
    int field_0x474;      /* 0x474 ? */
    int field_0x478;      /* 0x478 ? */
    int field_0x47c;      /* 0x47C ? */
    int field_0x480;      /* 0x480 ? */
    int field_0x484;      /* 0x484 ? */
    int field_0x488;      /* 0x488 ? */
    int field_0x48c;      /* 0x48C ? */
    int field_0x490;      /* 0x490 ? */
    int field_0x494;      /* 0x494 ? */
    int field_0x498;      /* 0x498 ? */
    int field_0x49c;      /* 0x49C ? */
    int field_0x4a0;      /* 0x4A0 ? */
    u8 field_0x4a4[104];  /* 0x4A4 ?: 2 of 0x34 bytes, int first in each */
    u8 field_0x50c[0x4];  /* 0x50C */
    int field_0x510;      /* 0x510 ? */
    int field_0x514;      /* 0x514 ? */
    int field_0x518;      /* 0x518 ? */
    int field_0x51c;      /* 0x51C ? */
    int field_0x520;      /* 0x520 ? */
    int field_0x524;      /* 0x524 ? */
    u8 field_0x528[84];   /* 0x528 ?: 3 of 0x1c bytes, int first in each */
    u8 field_0x57c[0x4];  /* 0x57C */
    int field_0x580;      /* 0x580 ? */
    int field_0x584;      /* 0x584 ? */
    int field_0x588;      /* 0x588 ? */
    int field_0x58c;      /* 0x58C ? */
    int field_0x590;      /* 0x590 ? */
    int field_0x594;      /* 0x594 ? */
    int field_0x598;      /* 0x598 ? */
    int field_0x59c;      /* 0x59C ? */
    int field_0x5a0;      /* 0x5A0 ? */
    int field_0x5a4;      /* 0x5A4 ? */
    int field_0x5a8;      /* 0x5A8 ? */
    int field_0x5ac;      /* 0x5AC ? */
    int field_0x5b0;      /* 0x5B0 ? */
    int field_0x5b4;      /* 0x5B4 ? */
    int field_0x5b8;      /* 0x5B8 ? */
    int field_0x5bc;      /* 0x5BC ? */
    int field_0x5c0;      /* 0x5C0 ? */
    int field_0x5c4;      /* 0x5C4 ? */
    int field_0x5c8;      /* 0x5C8 ? */
    int field_0x5cc;      /* 0x5CC ? */
    int field_0x5d0;      /* 0x5D0 ? */
    int field_0x5d4;      /* 0x5D4 ? */
    int field_0x5d8;      /* 0x5D8 ? */
    int field_0x5dc;      /* 0x5DC ? */
    int field_0x5e0;      /* 0x5E0 ? */
    int field_0x5e4;      /* 0x5E4 ? */
    int field_0x5e8;      /* 0x5E8 ? */
    int field_0x5ec;      /* 0x5EC ? */
    int field_0x5f0;      /* 0x5F0 ? */
    int field_0x5f4;      /* 0x5F4 ? */
    int field_0x5f8;      /* 0x5F8 ? */
    int field_0x5fc;      /* 0x5FC ? */
    int field_0x600;      /* 0x600 ? */
    int field_0x604;      /* 0x604 ? */
    int field_0x608;      /* 0x608 ? */
    int field_0x60c;      /* 0x60C ? */
    int field_0x610;      /* 0x610 ? */
    int field_0x614;      /* 0x614 ? */
    int field_0x618;      /* 0x618 ? */
    int field_0x61c;      /* 0x61C ? */
    int field_0x620;      /* 0x620 ? */
    int field_0x624;      /* 0x624 ? */
    int field_0x628;      /* 0x628 ? */
    int field_0x62c;      /* 0x62C ? */
    int field_0x630;      /* 0x630 ? */
    int field_0x634;      /* 0x634 ? */
    int field_0x638;      /* 0x638 ? */
    int field_0x63c;      /* 0x63C ? */
    int field_0x640;      /* 0x640 ? */
    int field_0x644;      /* 0x644 ? */
    int field_0x648;      /* 0x648 ? */
    int field_0x64c;      /* 0x64C ? */
    int field_0x650;      /* 0x650 ? */
    int field_0x654;      /* 0x654 ? */
    int field_0x658;      /* 0x658 ? */
    int field_0x65c;      /* 0x65C ? */
    int field_0x660;      /* 0x660 ? */
    int field_0x664;      /* 0x664 ? */
    int field_0x668;      /* 0x668 ? */
    int field_0x66c;      /* 0x66C ? */
    int field_0x670;      /* 0x670 ? */
    int field_0x674;      /* 0x674 ? */
    int field_0x678;      /* 0x678 ? */
    int field_0x67c;      /* 0x67C ? */
    int field_0x680;      /* 0x680 ? */
    int field_0x684;      /* 0x684 ? */
    int field_0x688;      /* 0x688 ? */
    int field_0x68c;      /* 0x68C ? */
    int field_0x690;      /* 0x690 ? */
    int field_0x694;      /* 0x694 ? */
    int field_0x698;      /* 0x698 ? */
    int field_0x69c;      /* 0x69C ? */
    int field_0x6a0;      /* 0x6A0 ? */
    int field_0x6a4;      /* 0x6A4 ? */
    int field_0x6a8;      /* 0x6A8 ? */
    int field_0x6ac;      /* 0x6AC ? */
    int field_0x6b0;      /* 0x6B0 ? */
    int field_0x6b4;      /* 0x6B4 ? */
    int field_0x6b8;      /* 0x6B8 ? */
    int field_0x6bc;      /* 0x6BC ? */
    int field_0x6c0;      /* 0x6C0 ? */
    int field_0x6c4;      /* 0x6C4 ? */
    /* size 0x6C8 or more */
};

struct VRAMVIEW2
{
    VRAMVIEW_CONTROL field_0x00; /* 0x000 */
    VRAMVIEW_DISPLAY field_0xa50; /* 0xA50 */
    int field_0x1118;             /* 0x1118 ? */
    int field_0x111c;             /* 0x111C ? */
    int field_0x1120;             /* 0x1120 ? */
    int field_0x1124;             /* 0x1124 ? */
    int field_0x1128;             /* 0x1128 ? */
    int field_0x112c;             /* 0x112C ? */
    int field_0x1130;             /* 0x1130 ? */
    int field_0x1134;             /* 0x1134 ? */
    int field_0x1138;             /* 0x1138 ? */
    int field_0x113c;             /* 0x113C ? */
    u32 field_0x1140;             /* 0x1140 */
    int field_0x1144;             /* 0x1144 ? */
    int field_0x1148;             /* 0x1148 ? */
    int field_0x114c;             /* 0x114C ? */
    int field_0x1150;             /* 0x1150 ? */
    int field_0x1154;             /* 0x1154 ? */
    int field_0x1158;             /* 0x1158 ? */
    u8 field_0x115c[0x4];         /* 0x115C */
    /* size 0x1160 or more */
};

extern u8 pix_ofs[0x18]; /* 0x2BBFF0 ? */
extern u8 scrlbar_ofs[0x34]; /* 0x2BC008 ? */
extern int U0; /* 0x6B5930 ? */
extern int V0; /* 0x6B5934 ? */
extern int U1; /* 0x6B5938 ? */
extern int V1; /* 0x6B593C ? */
extern int X0; /* 0x6B5940 ? */
extern int Y0; /* 0x6B5944 ? */
extern int X1; /* 0x6B5948 ? */
extern int Y1[3069]; /* 0x6B594C ? */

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
