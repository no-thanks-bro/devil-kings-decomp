#ifndef CEFFCOM_H
#define CEFFCOM_H

#include "types.h"
#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "vec.h"

struct EMI_DATA;
class cObj;
class cParts;

/* The packets of the effects for the GS. All but the corners is written once, when the game begins. */
struct EFF_VERTEX
{
    int rgba[4];
    int pos[4];
};

struct EFF_VERTEX_TEX
{
    VEC uv;
    int rgba[4];
    int pos[4];
};

/* What stands before the corners of a packet with a texture. */
struct EFF_PACKET_HEAD
{
    QWORD dmaTag;         /* 0x00 */
    u64 regTag[2];        /* 0x10 */
    sceGifPackAd texclut; /* 0x20 */
    sceGifPackAd zbuf;    /* 0x30 */
    sceGifPackAd clamp;   /* 0x40 */
    sceGifPackAd tex1;    /* 0x50 */
    sceGifPackAd tex0;    /* 0x60 */
    sceGifPackAd test;    /* 0x70 */
    sceGifPackAd alpha;   /* 0x80 */
    u64 polyTag[2];       /* 0x90 */
};

struct EFF_PACKET_ESP
{
    EFF_PACKET_HEAD head;
    EFF_VERTEX_TEX vertex[4]; /* 0xA0 */
    QWORD field_0x160[2];     /* 0x160 */
};

/* A band with a texture: a long one, and a short one for what needs less. */
struct EFF_PACKET_SRP
{
    EFF_PACKET_HEAD head;
    EFF_VERTEX_TEX vertex[128]; /* 0xA0 */
};

struct EFF_PACKET_TND
{
    EFF_PACKET_HEAD head;
    EFF_VERTEX_TEX vertex[64]; /* 0xA0 */
};

struct EFF_PACKET_LINE
{
    QWORD dmaTag;         /* 0x00 */
    u64 regTag[2];        /* 0x10 */
    sceGifPackAd zbuf;    /* 0x20 */
    sceGifPackAd test;    /* 0x30 */
    sceGifPackAd alpha;   /* 0x40 */
    u64 polyTag[2];       /* 0x50 */
    EFF_VERTEX vertex[4]; /* 0x60 */
};

/* A packet with a texture: a band of triangles, four corners for each step. TEX0 and ALPHA are set with each picture. */
template <int GOURAUD, class T>
inline void initEffPacket(T *packet)
{
    EFF_PACKET_HEAD *p = &packet->head;

    p->dmaTag.d[0] = DMATAG_END | ((sizeof(packet->head) + sizeof(packet->vertex)) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    p->regTag[1] = 0xEEEEEEE;
    p->texclut.DATA = SCE_GS_SET_TEXCLUT(4, 0, 0);
    p->texclut.ADDR = SCE_GS_TEXCLUT;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->clamp.DATA = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    p->clamp.ADDR = SCE_GS_CLAMP_1;
    p->tex1.DATA = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
    p->tex1.ADDR = SCE_GS_TEX1_1;
    p->tex0.DATA = 0;
    p->tex0.ADDR = SCE_GS_TEX0_1;
    p->test.DATA = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = 0;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(sizeof(packet->vertex) / sizeof(packet->vertex[0]) / 4, 1, 1,
        SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, GOURAUD, 1, 0, 1, 0, 0, 0, 0), 0, 12);
    p->polyTag[1] = 0x412412412412L;
}

/* The packet of a line. */
inline void initEffPacketLine(EFF_PACKET_LINE *p)
{
    p->dmaTag.d[0] = DMATAG_END | (sizeof(*p) / 16 - 1);
    p->dmaTag.d[1] = 0;
    p->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p->regTag[1] = 0xEEE;
    p->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p->zbuf.ADDR = SCE_GS_ZBUF_1;
    p->test.DATA = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    p->test.ADDR = SCE_GS_TEST_1;
    p->alpha.DATA = 0;
    p->alpha.ADDR = SCE_GS_ALPHA_1;
    p->polyTag[0] = SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_LINESTRIP, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    p->polyTag[1] = 0x4141;
}

/* The packets of one effect, one for each picture. Those without a user are in a list of cEFF_SYSTEM. */
struct EFF_ESP_3D_TAG
{
    EFF_PACKET_ESP packet[2];
    EFF_ESP_3D_TAG *prev; /* 0x300 */
    EFF_ESP_3D_TAG *next; /* 0x304 */
    u8 field_0x308[8];
};

struct EFF_LINE_TAG
{
    EFF_PACKET_LINE packet[2];
    EFF_LINE_TAG *prev; /* 0x1C0 */
    EFF_LINE_TAG *next; /* 0x1C4 */
    u8 field_0x1c8[8];
};

struct EFF_SRP_TAG
{
    EFF_PACKET_SRP packet[2];
    EFF_SRP_TAG *prev; /* 0x3140 */
    EFF_SRP_TAG *next; /* 0x3144 */
    u8 field_0x3148[8];
};

struct EFF_TND_TAG
{
    EFF_PACKET_TND packet[2];
    EFF_TND_TAG *prev; /* 0x1940 */
    EFF_TND_TAG *next; /* 0x1944 */
    u8 field_0x1948[8];
};

/* cEFF_COM::coreFlg */
enum
{
    EFF_CORE_PRIORITY = 0x8, /* when all places are taken, an effect without it ends */
    EFF_CORE_10 = 0x10,      /* always in the group 2 */
    EFF_CORE_40 = 0x40,
    EFF_CORE_ID = 0x80       /* belongs to the menus and displays */
};

class cEFF_COM
{
public:
    void dieCk();
    void eff_def_init();
    void eff_param_set(EMI_DATA *);
    void eff_rotMatrix(MTX &, MTX &, VEC &);
    MTX *getMyMat();
    int getMyMatUniq();
    MTX *getMyMatOld();
    int getMyMatOldPos();
    cEFF_COM() {}
    virtual ~cEFF_COM() {}
    virtual void eff_common_member_set(u32, u8, cObj *, u16, u16, f32 *, MTX *, f32 *, u8);
    int ckEffBeFlg(u32 a) { return field_0x138 & a; }
    void onEffBeFlg(u32 a) { field_0x138 |= a; }
    inline void offEffBeFlg(u32); /* inline, not written yet */
    void setRno01(u8 a, u8 b)
    {
        rno0 = a;
        rno1 = b;
        rno2 = 0;
        rno3 = 0;
    }
    void setRno0123(u8 a, u8 b, u8 c, u8 d)
    {
        rno0 = a;
        rno1 = b;
        rno2 = c;
        rno3 = d;
    }
    void setRno12(u8 a, u8)
    {
        rno1 = a;
        rno2 = 0;
    }
    u16 getCoreFlg() { return coreFlg; }

    u32 packetSize[2];     /* 0x000: in bytes, one for each picture; 0 = nothing to draw */
    u32 otPri[2];          /* 0x008: the place in the order of drawing, one for each picture */
    u32 no;                /* 0x010: cEFF_SYSTEM::emiTbl */
    u8 field_0x14[0x8];    /* 0x014 */
    f32 field_0x1c;        /* 0x01C ? */
    f32 field_0x20;        /* 0x020 */
    f32 field_0x24;        /* 0x024 */
    f32 field_0x28;        /* 0x028 */
    f32 field_0x2c;        /* 0x02C */
    f32 field_0x30;        /* 0x030 */
    f32 field_0x34;        /* 0x034 */
    f32 field_0x38;        /* 0x038 */
    f32 field_0x3c;        /* 0x03C */
    f32 field_0x40;        /* 0x040 */
    f32 field_0x44;        /* 0x044 ? */
    f32 field_0x48;        /* 0x048 */
    f32 field_0x4c;        /* 0x04C */
    f32 field_0x50;        /* 0x050 */
    f32 field_0x54;        /* 0x054 */
    f32 field_0x58;        /* 0x058 */
    f32 field_0x5c;        /* 0x05C ? */
    f32 field_0x60;        /* 0x060 */
    f32 field_0x64;        /* 0x064 */
    f32 field_0x68;        /* 0x068 */
    f32 field_0x6c;        /* 0x06C */
    f32 field_0x70;        /* 0x070 */
    f32 field_0x74;        /* 0x074 */
    f32 field_0x78;        /* 0x078 */
    f32 field_0x7c;        /* 0x07C */
    VEC field_0x80;        /* 0x080 ? */
    MTX mat[2];            /* 0x090: one for each picture */
    VEC field_0x110;       /* 0x110 */
    f32 field_0x120;       /* 0x120 */
    f32 field_0x124;       /* 0x124 */
    f32 field_0x128;       /* 0x128 */
    f32 field_0x12c;       /* 0x12C */
    f32 field_0x130;       /* 0x130 */
    u16 field_0x134;       /* 0x134 ? */
    u16 field_0x136;       /* 0x136 */
    int field_0x138;       /* 0x138 */
    u16 coreFlg;           /* 0x13C */
    u8 rno0;              /* 0x13E */
    u8 rno1;              /* 0x13F ? */
    u8 rno2;              /* 0x140 ? */
    u8 rno3;              /* 0x141 ? */
    u8 field_0x142[0x1];   /* 0x142 */
    u8 field_0x143;        /* 0x143 */
    u8 field_0x144;        /* 0x144 */
    u8 field_0x145;        /* 0x145 */
    s16 field_0x146;       /* 0x146 ? */
    EMI_DATA *field_0x148; /* 0x148 */
    u8 field_0x14c;        /* 0x14C */
    s8 field_0x14d;        /* 0x14D ? */
    u8 field_0x14e;        /* 0x14E */
    u8 field_0x14f;        /* 0x14F */
    cObj *field_0x150;     /* 0x150 */
    cParts *field_0x154;   /* 0x154 */
    u8 field_0x158;        /* 0x158 */
    u8 field_0x159;        /* 0x159 ? */
    u16 field_0x15a;       /* 0x15A ? */
    /* 0x15C: virtual table */
    /* size 0x160 */
};

#endif
