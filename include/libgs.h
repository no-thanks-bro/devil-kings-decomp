/* Drawing: chains of small packets, and the textures in the memory of the graphics synthesizer (GS). */
#ifndef LIBGS_H
#define LIBGS_H

#include <new>
#include "libgraph.h"
#include "types.h"

struct TIM2_PICTUREHEADER;

union QWORD
{
    u64 d[2];
    u32 w[4];
    f32 f[4];
};

/* A texture in the memory of the GS. */
struct VRAM_INFO
{
    u8 used;                /* 0x00 */
    u8 isT32;               /* 0x01: a file that is its own packet */
    u8 clutNum;             /* 0x02 */
    s8 fileFreed;           /* 0x03: the file in the main memory is gone */
    u16 clutNo;             /* 0x04: its first palette, for Get_clut_addr() */
    u16 width;              /* 0x06 */
    u16 height;             /* 0x08 */
    void *image;            /* 0x0C: what is sent to the GS */
    void *clut;             /* 0x10 */
    u16 num;                /* 0x14: textures in the same file */
    u16 size;               /* 0x16 */
    u16 totalSize;          /* 0x18 */
    QWORD *imageEnd;        /* 0x1C: the last tag of image */
    QWORD *clutEnd;         /* 0x20 */
    u16 imageNum;           /* 0x24 */
    u32 offset;             /* 0x28: of its address in that of the file */
    QWORD bitblt;           /* 0x30: the register BITBLTBUF as the file has it; the address is counted from the start */
    void *file;             /* 0x40 */
    int fileNo;             /* 0x44 */
    u32 clutTotal;          /* 0x48 */
    union
    {
        u64 tex0;           /* 0x50: the GS registers TEX0 and TEX1 */
        sceGsTex0 tex0Field;
    };
    u64 tex1;               /* 0x58 */
    QWORD callImage[4];     /* 0x60: for a chain that calls image: a tag that leads there, and the return */
    QWORD callClut[4];      /* 0xA0 */
};

/* A file with textures as packets (T32). In memory its offsets become addresses, once. */
struct T32_TEXTURE
{
    u32 no;      /* 0x00: place in Vinfo, counted from the first one of the file */
    u32 size;    /* 0x04: in bytes */
    u32 clutNum; /* 0x08 */
    u64 tex0;    /* 0x10 */
    u64 tex1;    /* 0x18 */
};

struct T32_FILE
{
    u32 num;                /* 0x00: textures; T32_IS_MAPPED */
    u32 first;              /* 0x04: the offset of the first packet */
    u32 image;              /* 0x08: offsets of the tags */
    u32 clut;               /* 0x0C */
    u16 imageNum;           /* 0x10 */
    u16 clutTagNum;         /* 0x12 */
    T32_TEXTURE texture[1]; /* 0x18: num of them */
};

enum
{
    T32_IS_MAPPED = 0x80000000,
    T32_NUM = 0x7FFFFFFF
};

/* mode of MappingT32(): when the GS loads the palette of a texture */
enum
{
    T32_CLUT_AUTO = 1,   /* whenever its address is another one than the last time */
    T32_CLUT_AS_FILE = 2 /* as the file says */
};

/* Who the textures and palettes belong to. */
enum
{
    VRAM_FRAME0 = 0,
    VRAM_FRAME1 = 1,
    VRAM_ZBUFF = 2,
    VRAM_STENCIL = 3,
    VRAM_BLUR = 4,
    VRAM_CLUT = 5,   /* the place of the palettes */
    VRAM_SYSTEM = 6, /* what the program itself brings */
    VRAM_RTRANS0 = 7, /* what is sent anew for each picture */
    VRAM_COMMON_MAX = 8, /* from here on a stage and the menus divide the memory in different ways */
    VRAM_EFF = 8,
    VRAM_SCR = 9,
    VRAM_PL = 10,
    VRAM_EM = 11,
    VRAM_COCKPIT = 12,
    VRAM_RESERVED = 13,
    VRAM_KIND_MAX = 14,
    VRAM_ID_TEX = 9,
    VRAM_ID_RESERVED = 10,
    VRAM_ID_KIND_MAX = 11
};

struct VRAM_INFO_SUB
{
    u32 texStart;  /* 0x00: its first entry in Vinfo */
    u32 texMax;    /* 0x04 */
    u32 texNo;     /* 0x08: the entry that is filled next */
    u32 addr;      /* 0x0C: its place in the memory of the GS */
    u32 size;      /* 0x10 */
    u32 texAddr;   /* 0x14: where the next texture goes */
    s32 clutNo;    /* 0x18: its first palette */
    u32 clutMax;   /* 0x1C */
    u32 loadClutNo; /* 0x20 */
};

/* Four tags of the drawing chain that call image and clut. */
struct VRAM_OT_SET_TAG
{
    QWORD tag[4];
};

enum
{
    VRAM_INFO_MAX = 350,
    CLUT_INFO_MAX = 255
};

extern VRAM_INFO Vinfo[VRAM_INFO_MAX];
extern u8 clutInfo[VRAM_KIND_MAX][CLUT_INFO_MAX]; /* the size of each palette, in units of 256 bytes */
extern VRAM_INFO_SUB VinfoSub[VRAM_KIND_MAX];
extern QWORD Ndc[3]; /* the packet of FlushTextureCache() */

/* The packets of the chain. Each begins with the address of the next one, and with a word made of the GS register
   PRIM (11 bits), the size (15 bits) and the kind (6 bits). */
#define PACKET_CODE(kind, size, prim) ((kind) << 26 | (size) << 11 | (prim))
#define PACKET_REG_CODE(reg) PACKET_CODE(PACKET_KIND_REG, 2, reg)

/* The kinds of packets: a place in CreatPacketTbl. */
enum
{
    PACKET_KIND_REG = 1,
    PACKET_KIND_POINT = 16,
    PACKET_KIND_LINE_F2 = 17,
    PACKET_KIND_LINE_F5 = 18,
    PACKET_KIND_LINE_FN = 19,
    PACKET_KIND_LINE_G2 = 20,
    PACKET_KIND_TILE = 23,
    PACKET_KIND_SPRT = 24,
    PACKET_KIND_SPRT_UV = 25,
    PACKET_KIND_POLY_F3 = 26,
    PACKET_KIND_POLY_F4 = 27,
    PACKET_KIND_POLY_FT3 = 28,
    PACKET_KIND_POLY_FT4 = 29,
    PACKET_KIND_POLY_G3 = 30,
    PACKET_KIND_POLY_G4 = 31,
    PACKET_KIND_POLY_GT3 = 32,
    PACKET_KIND_POLY_GT4 = 33,
    PACKET_KIND_POLY_FT4_UV = 34
};

struct GS_VERTEX
{
    u32 xy;
    u32 z;
};

struct GS_POINT
{
    union
    {
        u32 xy;
        struct
        {
            u16 x;
            u16 y;
        };
    };
    u32 z;
};

struct GS_ST
{
    f32 s;
    f32 t;
};

/* The parts of an entry of the chain: the address of the next one, and whether this one has something to draw. */
enum
{
    OT_ADDRESS = 0x7FFFFFFF,
    OT_IS_PACKET = 0x80000000
};

struct GS_COLOR
{
    u8 r, g, b, a;
};
/* The four parts of a colour as one word. */
#define RGBA_WORD(color) (*(u32 *)&(color))

struct PACKET
{
    u32 tag;
    u32 code;
};

struct PACKET_REG : PACKET
{
    u64 data;
};

struct PACKET_POINT : PACKET
{
    GS_COLOR rgba;
    GS_POINT pos;
};

struct PACKET_TILE : PACKET
{
    GS_COLOR rgba;
    GS_POINT pos[2];
};

struct PACKET_LINE_F2 : PACKET
{
    GS_COLOR rgba;
    GS_VERTEX pos[2];
};

struct PACKET_LINE_F5 : PACKET
{
    GS_COLOR rgba;
    GS_POINT pos[5];
};

struct PACKET_LINE_FN : PACKET
{
    GS_COLOR rgba;
    u32 *pos;
};

struct PACKET_LINE_G2 : PACKET
{
    struct
    {
        GS_COLOR rgba;
        GS_POINT pos;
    } vtx[2];
};

struct PACKET_SPRT : PACKET
{
    GS_COLOR rgba;
    VRAM_INFO *tex;
    u32 clut;
    struct
    {
        GS_ST st;
        GS_VERTEX pos;
    } vtx[2];
};

struct PACKET_SPRT_UV : PACKET
{
    VRAM_INFO *tex;
    u32 clut;
    GS_COLOR rgba;
    struct
    {
        u32 uv;
        GS_VERTEX pos;
    } vtx[2];
};

struct PACKET_POLY_F4 : PACKET /* also with three corners */
{
    GS_COLOR rgba;
    GS_VERTEX pos[4];
};

struct PACKET_POLY_FT4 : PACKET
{
    VRAM_INFO *tex;
    u32 clut;
    GS_COLOR rgba;
    struct
    {
        GS_ST st;
        GS_VERTEX pos;
    } vtx[4];
};

struct PACKET_POLY_FT4_UV : PACKET
{
    VRAM_INFO *tex;
    u32 clut;
    GS_COLOR rgba;
    struct
    {
        u32 uv;
        GS_VERTEX pos;
    } vtx[4];
};

struct PACKET_POLY_G4 : PACKET
{
    struct
    {
        GS_COLOR rgba;
        GS_VERTEX pos;
    } vtx[4];
};

struct PACKET_POLY_GT4 : PACKET
{
    VRAM_INFO *tex;
    u32 clut;
    struct
    {
        GS_COLOR rgba;
        GS_ST st;
        GS_VERTEX pos;
    } vtx[4];
};

void ClearOt(u32 *ot, u32 num);
void AddPrim(u32 *ot, u32 *packet);
void DrawOt(u32 *ot);
void DmaSendPacket(QWORD *end, QWORD *start);

void FlushTextureCache();
void StoreImage(void *to, u32 bp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h);
void MoveImage(u32 dbp, u32 sbp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h);
void MoveImage2(u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 sbp, u32 sbw, u32 spsm, u32 sx, u32 sy, u32 w, u32 h);
void ChangeTbpT32(u32 no, u32 bp);
void ResetTex(QWORD *file);
void SetEndTagVramInfo(VRAM_INFO *info);
void LoadImageT32s(u32 no);
void LoadImageTim2(int no, void *file, u32 addr, u32 clutNo);
u32 Tim2LoadImage(TIM2_PICTUREHEADER *picture, u32 addr);
u32 Tim2LoadClut(TIM2_PICTUREHEADER *picture, u32 clutNo);
void MappingT32(int fileNo, u32 kind, u32 no, u32 *file, u32 addr, u32 clutNo, u32 mode, int flag);
void OtSetImageT32s(VRAM_OT_SET_TAG *ot, u32 no);
int RegistClutInfo(int kind, int no, int psm, int num);
int CalcTotalClut();
int Tim2GetLog2(int n);
int Get_clut_addr(int kind, int no);
int Get_clut_addr16(int kind, u32 no, u32 page);
void Vram_clr();

#endif
