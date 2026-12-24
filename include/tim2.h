/* Files with pictures in Sony's format TIM2. */
#ifndef TIM2_H
#define TIM2_H

#include "types.h"

struct TIM2_FILEHEADER
{
    u8 FileId[4];     /* 0x00 */
    u8 FormatVersion; /* 0x04 */
    u8 FormatId;      /* 0x05: 0 = the pictures begin at 0x10, else at 0x80 */
    u16 Pictures;     /* 0x06 */
    u8 pad[8];        /* 0x08 */
};

struct TIM2_PICTUREHEADER
{
    u32 TotalSize;     /* 0x00: to the next picture */
    u32 ClutSize;      /* 0x04 */
    u32 ImageSize;     /* 0x08 */
    u16 HeaderSize;    /* 0x0C */
    u16 ClutColors;    /* 0x0E */
    u8 PictFormat;     /* 0x10 */
    u8 MipMapTextures; /* 0x11 */
    u8 ClutType;       /* 0x12 */
    u8 ImageType;      /* 0x13 */
    u16 ImageWidth;    /* 0x14 */
    u16 ImageHeight;   /* 0x16 */
    u64 GsTex0;        /* 0x18 */
    u64 GsTex1;        /* 0x20 */
    u32 GsTexaFbaPabe; /* 0x28 */
    u32 GsTexClut;     /* 0x2C */
};

/* Behind the picture header when there are smaller copies of the picture. */
struct TIM2_MIPMAPHEADER
{
    u64 GsMiptbp1;      /* 0x00 */
    u64 GsMiptbp2;      /* 0x08 */
    u32 MMImageSize[1]; /* 0x10 */
};

/* ClutType and ImageType */
enum
{
    TIM2_NONE = 0,
    TIM2_RGB16 = 1,
    TIM2_RGB24 = 2,
    TIM2_RGB32 = 3,
    TIM2_IDTEX4 = 4,
    TIM2_IDTEX8 = 5,
    TIM2_CLUT_COMPOUND = 0x40, /* the small palettes stand side by side */
    TIM2_CLUT_CSM2 = 0x80      /* the colours in one line */
};

#endif
