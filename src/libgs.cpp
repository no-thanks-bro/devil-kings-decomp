#include "libgs.h"
#include "cVram.h"
#include "eekernel.h"
#include "eeregs.h"
#include "global.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "otw.h"
#include "tim2.h"

/* The first half of a GIF tag: loops, format, registers in one loop; with it the packet ends.
   The second half names the registers, SCE_GIF_REG_..., one digit for each, the first one is the lowest. */
#define GIF_TAG(loops, format, registers) ((u64)(registers) << 60 | (u64)(format) << 58 | 1 << 15 | (loops))

/* The register TRXDIR: from where to where a picture is sent. */
enum
{
    TRXDIR_HOST_TO_LOCAL = 0,
    TRXDIR_LOCAL_TO_LOCAL = 2
};

enum
{
    GIF_PACKED = 0,
    GIF_REGLIST = 1,
    GIF_IMAGE = 2
};

/* The parts of the GS register TEX0. */
#define TEX0_TBP0 0x3FFF
#define TEX0_PSM(tex0) ((tex0) >> 20 & 0x3F)
#define TEX0_TW(tex0) ((tex0) >> 26 & 0xF)
#define TEX0_TH(tex0) ((tex0) >> 30 & 0xF)
#define TEX0_TCC ((u64)1 << 34) /* the texture has its own alpha */
#define TEX0_CBP(tex0) ((u16)((tex0) >> 37) & 0x3FFF)
#define TEX0_SET_CBP(tex0, cbp) (((tex0) & ~((u64)0x3FFF << 37)) | ((cbp) & 0x3FFF) << 37)
#define TEX0_SET_CLD(tex0, cld) (((tex0) & ~((u64)7 << 61)) | (u64)(cld) << 61)

/* Its part CLD: when the palette is loaded. */
enum
{
    CLD_LOAD = 1, /* always */
    CLD_CBP0 = 4, /* when its address is not the one in the register CBP0 */
    CLD_CBP1 = 5
};

/* The address in a DMA tag. */
#define DMATAG_ADDR(address) ((u64)((u32)(address) & 0x0FFFFFFF) << 32)

/* The parts of the second word of a packet. */
#define PACKET_PRIM(code) ((code) & 0x7FF)
#define PACKET_SIZE(code) ((code) >> 11 & 0x7FFF)
#define PACKET_KIND(code) ((code) >> 26)

#define SPR ((QWORD *)SCRATCHPAD)

enum
{
    PACKET_BUFFER_MAX = 32 /* DrawOt() sends at most so many quadwords at once */
};

#define GS_XYZ(pos) ((u64)(pos).x | (u64)(pos).y << 16 | (u64)(pos).z << 32)

typedef QWORD *(*CREAT_PACKET)(u32 *packet, QWORD *gif);

VRAM_INFO Vinfo[VRAM_INFO_MAX];
u8 clutInfo[VRAM_KIND_MAX][CLUT_INFO_MAX];
VRAM_INFO_SUB VinfoSub[VRAM_KIND_MAX];

void Tim2LoadTexture(int psm, u32 addr, int bw, int w, int h, u32 image);
static int Tim2CalcBufWidth(int psm, int w);
int Tim2CalcBufSize(int psm, int w, int h);

QWORD *CreatPacketNop(u32 *packet, QWORD *gif);
QWORD *CreatPacketReg(u32 *packet, QWORD *gif);
QWORD *CreatPacketPoint(u32 *packet, QWORD *gif);
QWORD *CreatPacketTile(u32 *packet, QWORD *gif);
QWORD *CreatPacketLineF5(u32 *packet, QWORD *gif);
QWORD *CreatPacketLineFn(u32 *packet, QWORD *gif);
QWORD *CreatPacketLineG2(u32 *packet, QWORD *gif);
QWORD *CreatPacketSprt(u32 *packet, QWORD *gif);
QWORD *CreatPacketSprtUV(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyF3(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyF4(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyFT3(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyFT4(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyG3(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyG4(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyGT3(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyGT4(u32 *packet, QWORD *gif);
QWORD *CreatPacketPolyFT4UV(u32 *packet, QWORD *gif);

/* Makes the packet of each kind. */
CREAT_PACKET CreatPacketTbl[] = {
    CreatPacketNop,
    CreatPacketReg,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketPoint,
    CreatPacketTile,
    CreatPacketLineF5,
    CreatPacketLineFn,
    CreatPacketLineG2,
    CreatPacketNop,
    CreatPacketNop,
    CreatPacketTile,
    CreatPacketSprt,
    CreatPacketSprtUV,
    CreatPacketPolyF3,
    CreatPacketPolyF4,
    CreatPacketPolyFT3,
    CreatPacketPolyFT4,
    CreatPacketPolyG3,
    CreatPacketPolyG4,
    CreatPacketPolyGT3,
    CreatPacketPolyGT4,
    CreatPacketPolyFT4UV,
};

/* Links the entries from the last to the first. */
void ClearOt(u32 *ot, u32 num)
{
    if (num == 0)
        return;
    u32 *p = ot + num - 1;
    while (p != ot) {
        *p = (u32)(p - 1);
        p--;
    }
    *p = 0;
}

void AddPrim(u32 *ot, u32 *packet)
{
    u32 next = *ot;
    u32 flag = *packet;
    *ot = (next & OT_IS_PACKET) | (u32)packet;
    *packet = (next & OT_ADDRESS) | (flag & OT_IS_PACKET);
}

/* Turns the chain into packets for the GS. They are made in one half of the scratchpad while the other is sent. */
void DrawOt(u32 *ot)
{
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    u32 no = Sys.scratchNo;
    if ((*ot & OT_ADDRESS) == 0)
        return;

    QWORD *start = no ? (QWORD *)(SCRATCHPAD + 0x2000) : (QWORD *)SCRATCHPAD;
    no ^= 1;
    QWORD *gif = start + 1;
    u32 next;
    do {
        next = *ot;
        if (next & OT_IS_PACKET) {
            u32 code = ot[1];
            if (gif + PACKET_SIZE(code) > start + PACKET_BUFFER_MAX) {
                DmaSendPacket(gif, start);
                start = no ? (QWORD *)(SCRATCHPAD + 0x2000) : (QWORD *)SCRATCHPAD;
                no ^= 1;
                gif = start + 1;
            }
            gif = CreatPacketTbl[PACKET_KIND(code)](ot, gif);
            next &= OT_ADDRESS;
        }
        ot = (u32 *)next;
    } while (next != 0);
    if (gif != start + 1)
        DmaSendPacket(gif, start);
    Sys.scratchNo = no;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
}

void DmaSendPacket(QWORD *end, QWORD *start)
{
    end--;
    start->d[1] = 0;
    start->d[0] = ((u32)end - (u32)start) / 16 | DMATAG_END;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)((u32)start | SCRATCHPAD_DMA));
}

QWORD *CreatPacketReg(u32 *packet, QWORD *gif)
{
    PACKET_REG *p = (PACKET_REG *)packet;

    gif->d[0] = GIF_TAG(1, GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_AD;
    gif++;
    gif->d[0] = p->data;
    gif->d[1] = (u8)p->code;
    return gif + 1;
}

QWORD *CreatPacketPoint(u32 *packet, QWORD *gif)
{
    PACKET_POINT *p = (PACKET_POINT *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 3);
    gif->d[1] = 0x410; /* PRIM, RGBAQ, XYZF2 */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->pos);
    gif->d[1] = 0;
    return gif + 1;
}

QWORD *CreatPacketTile(u32 *packet, QWORD *gif)
{
    PACKET_TILE *p = (PACKET_TILE *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 4);
    gif->d[1] = 0x4410; /* PRIM, RGBAQ, 2 * XYZF2 */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->pos[0]);
    gif->d[1] = GS_XYZ(p->pos[1]);
    return gif + 1;
}

QWORD *CreatPacketLineF5(u32 *packet, QWORD *gif)
{
    PACKET_LINE_F5 *p = (PACKET_LINE_F5 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 7);
    gif->d[1] = 0x4444410; /* PRIM, RGBAQ, 5 * XYZF2 */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->pos[0]);
    gif->d[1] = GS_XYZ(p->pos[1]);
    gif++;
    gif->d[0] = GS_XYZ(p->pos[2]);
    gif->d[1] = GS_XYZ(p->pos[3]);
    gif++;
    gif->d[0] = GS_XYZ(p->pos[4]);
    return gif + 1;
}

QWORD *CreatPacketLineFn(u32 *packet, QWORD *gif)
{
    PACKET_LINE_FN *p = (PACKET_LINE_FN *)packet;

    gif->d[0] = SCE_GIF_SET_TAG(1, 0, 1, PACKET_PRIM(p->code), GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_RGBAQ;
    gif++;
    gif->w[0] = p->rgba.r;
    gif->w[1] = p->rgba.g;
    gif->w[2] = p->rgba.b;
    gif->w[3] = p->rgba.a;
    gif++;
    u32 num = PACKET_SIZE(p->code) - 3;
    gif->d[0] = SCE_GIF_SET_TAG(num, 1, 0, 0, GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_XYZ2;
    gif++;
    u32 *pos = p->pos;
    while (num--) {
        u32 xy = *pos++;
        gif->w[0] = xy & 0xFFFF;
        gif->w[1] = (xy & 0xFFFF0000) >> 16;
        u32 zf = *pos++;
        gif->w[2] = zf & 0xFFFFFF;
        gif->w[3] = (zf & 0xFF000000) >> 16;
        gif++;
    }
    return gif;
}

QWORD *CreatPacketLineG2(u32 *packet, QWORD *gif)
{
    PACKET_LINE_G2 *p = (PACKET_LINE_G2 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 5);
    gif->d[1] = 0x41410; /* PRIM, 2 * (RGBAQ, XYZF2) */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->vtx[0].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->vtx[0].pos);
    gif->w[2] = RGBA_WORD(p->vtx[1].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->vtx[1].pos);
    return gif + 1;
}

QWORD *CreatPacketSprt(u32 *packet, QWORD *gif)
{
    PACKET_SPRT *p = (PACKET_SPRT *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 7);
    gif->d[1] = 0x4242710; /* PRIM, RGBAQ, TEX0_2, 2 * (ST, XYZF2) */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    if (p->clut != 0) {
        u64 tex0 = p->tex->tex0;
        gif->w[0] = (int)tex0;
        gif->w[1] = (int)(tex0 >> 32 & 0x1F) | p->clut;
    } else {
        gif->d[0] = p->tex->tex0;
    }
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->f[2] = p->vtx[1].st.s;
    gif->f[3] = p->vtx[1].st.t;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    return gif + 1;
}

QWORD *CreatPacketSprtUV(u32 *packet, QWORD *gif)
{
    PACKET_SPRT_UV *p = (PACKET_SPRT_UV *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 7);
    gif->d[1] = 0x4343710; /* PRIM, RGBAQ, TEX0_2, 2 * (UV, XYZF2) */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    if (p->clut != 0) {
        u64 tex0 = p->tex->tex0;
        gif->w[0] = (int)tex0;
        gif->w[1] = (int)(tex0 >> 32 & 0x1F) | p->clut;
    } else {
        gif->d[0] = p->tex->tex0;
    }
    gif->w[2] = p->vtx[0].uv;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].uv;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyF3(u32 *packet, QWORD *gif)
{
    PACKET_POLY_F4 *p = (PACKET_POLY_F4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 5);
    gif->w[2] = 0x44410; /* PRIM, RGBAQ, 3 * XYZF2 */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->pos[0].xy;
    gif->w[1] = p->pos[0].z;
    gif->w[2] = p->pos[1].xy;
    gif->w[3] = p->pos[1].z;
    gif++;
    gif->w[0] = p->pos[2].xy;
    gif->w[1] = p->pos[2].z;
    return gif + 1;
}

QWORD *CreatPacketPolyF4(u32 *packet, QWORD *gif)
{
    PACKET_POLY_F4 *p = (PACKET_POLY_F4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 6);
    gif->w[2] = 0x444410; /* PRIM, RGBAQ, 4 * XYZF2 */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->pos[0].xy;
    gif->w[1] = p->pos[0].z;
    gif->w[2] = p->pos[1].xy;
    gif->w[3] = p->pos[1].z;
    gif++;
    gif->w[0] = p->pos[2].xy;
    gif->w[1] = p->pos[2].z;
    gif->w[2] = p->pos[3].xy;
    gif->w[3] = p->pos[3].z;
    return gif + 1;
}

QWORD *CreatPacketPolyFT3(u32 *packet, QWORD *gif)
{
    PACKET_POLY_FT4 *p = (PACKET_POLY_FT4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 9);
    gif->w[2] = 0x24242170; /* PRIM, TEX0_2, RGBAQ, 3 * (ST, XYZF2) */
    gif->w[3] = 0x4;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = RGBA_WORD(p->rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->f[2] = p->vtx[1].st.s;
    gif->f[3] = p->vtx[1].st.t;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->f[2] = p->vtx[2].st.s;
    gif->f[3] = p->vtx[2].st.t;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyFT4(u32 *packet, QWORD *gif)
{
    PACKET_POLY_FT4 *p = (PACKET_POLY_FT4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 11);
    gif->w[2] = 0x24242170; /* PRIM, TEX0_2, RGBAQ, 4 * (ST, XYZF2) */
    gif->w[3] = 0x424;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = RGBA_WORD(p->rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->f[2] = p->vtx[1].st.s;
    gif->f[3] = p->vtx[1].st.t;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->f[2] = p->vtx[2].st.s;
    gif->f[3] = p->vtx[2].st.t;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->f[2] = p->vtx[3].st.s;
    gif->f[3] = p->vtx[3].st.t;
    gif++;
    gif->w[0] = p->vtx[3].pos.xy;
    gif->w[1] = p->vtx[3].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyFT4UV(u32 *packet, QWORD *gif)
{
    PACKET_POLY_FT4_UV *p = (PACKET_POLY_FT4_UV *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 11);
    gif->w[2] = 0x34343170; /* PRIM, TEX0_2, RGBAQ, 4 * (UV, XYZF2) */
    gif->w[3] = 0x434;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = RGBA_WORD(p->rgba);
    gif->f[1] = 1.0f;
    gif->w[2] = p->vtx[0].uv;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].uv;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->w[2] = p->vtx[2].uv;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->w[2] = p->vtx[3].uv;
    gif++;
    gif->w[0] = p->vtx[3].pos.xy;
    gif->w[1] = p->vtx[3].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyG3(u32 *packet, QWORD *gif)
{
    PACKET_POLY_G4 *p = (PACKET_POLY_G4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 7);
    gif->w[2] = 0x4141410; /* PRIM, 3 * (RGBAQ, XYZF2) */
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->vtx[0].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[1].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[2].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyG4(u32 *packet, QWORD *gif)
{
    PACKET_POLY_G4 *p = (PACKET_POLY_G4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 9);
    gif->w[2] = 0x14141410; /* PRIM, 4 * (RGBAQ, XYZF2) */
    gif->w[3] = 0x4;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = RGBA_WORD(p->vtx[0].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[1].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[2].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[3].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[3].pos.xy;
    gif->w[1] = p->vtx[3].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyGT3(u32 *packet, QWORD *gif)
{
    PACKET_POLY_GT4 *p = (PACKET_POLY_GT4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 11);
    gif->w[2] = 0x42142170; /* PRIM, TEX0_2, 3 * (RGBAQ, ST, XYZF2) */
    gif->w[3] = 0x421;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = RGBA_WORD(p->vtx[0].rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[1].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->f[0] = p->vtx[1].st.s;
    gif->f[1] = p->vtx[1].st.t;
    gif->w[2] = p->vtx[1].pos.xy;
    gif->w[3] = p->vtx[1].pos.z;
    gif++;
    gif->w[0] = RGBA_WORD(p->vtx[2].rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[2].st.s;
    gif->f[3] = p->vtx[2].st.t;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    return gif + 1;
}

QWORD *CreatPacketPolyGT4(u32 *packet, QWORD *gif)
{
    PACKET_POLY_GT4 *p = (PACKET_POLY_GT4 *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 14);
    gif->w[2] = 0x42142170; /* PRIM, TEX0_2, 4 * (RGBAQ, ST, XYZF2) */
    gif->w[3] = 0x421421;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = RGBA_WORD(p->vtx[0].rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[1].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->f[0] = p->vtx[1].st.s;
    gif->f[1] = p->vtx[1].st.t;
    gif->w[2] = p->vtx[1].pos.xy;
    gif->w[3] = p->vtx[1].pos.z;
    gif++;
    gif->w[0] = RGBA_WORD(p->vtx[2].rgba);
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[2].st.s;
    gif->f[3] = p->vtx[2].st.t;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->w[2] = RGBA_WORD(p->vtx[3].rgba);
    gif->f[3] = 1.0f;
    gif++;
    gif->f[0] = p->vtx[3].st.s;
    gif->f[1] = p->vtx[3].st.t;
    gif->w[2] = p->vtx[3].pos.xy;
    gif->w[3] = p->vtx[3].pos.z;
    return gif + 1;
}

/* Kinds of packets that are not used. */
QWORD *CreatPacketNop(u32 *packet, QWORD *gif)
{
    return gif;
}

void LoadImageTim2(int no, void *file, u32 addr, u32 clutNo)
{
    TIM2_FILEHEADER *header = (TIM2_FILEHEADER *)file;
    TIM2_PICTUREHEADER *picture;
    if (header->FormatId == 0)
        picture = (TIM2_PICTUREHEADER *)((u8 *)file + 0x10);
    else
        picture = (TIM2_PICTUREHEADER *)((u8 *)file + 0x80);
    for (u32 i = 0; i < header->Pictures; i++, no++) {
        u32 start = addr;
        addr = Tim2LoadImage(picture, start);
        Vinfo[no].clutNo = clutNo;
        Vinfo[no].clutTotal = 0;
        if (picture->ClutColors != 0) {
            switch (picture->ImageType) {
            case TIM2_IDTEX4:
                Vinfo[no].clutTotal = Vinfo[no].clutNum = (picture->ClutColors + 15) / 16;
                for (u32 j = 0; j < Vinfo[no].clutTotal; j++)
                    RegistClutInfo(VRAM_SYSTEM, clutNo + j, SCE_GS_PSMT4, 1);
                break;
            case TIM2_IDTEX8:
                Vinfo[no].clutTotal = Vinfo[no].clutNum = (picture->ClutColors + 255) / 256;
                for (u32 j = 0; j < Vinfo[no].clutTotal; j++)
                    RegistClutInfo(VRAM_SYSTEM, clutNo + j, SCE_GS_PSMT8, 1);
                break;
            }
        }
        Tim2LoadClut(picture, clutNo);
        Vinfo[no].used = 1;
        Vinfo[no].isT32 = 0;
        Vinfo[no].clutNum = 0;
        Vinfo[no].image = picture;
        Vinfo[no].totalSize = Vinfo[no].size = addr - start;
        Vinfo[no].num = 1;
        Vinfo[no].width = picture->ImageWidth;
        Vinfo[no].height = picture->ImageHeight;
        Vinfo[no].file = file;
        Vinfo[no].tex0 = picture->GsTex0;
        Vinfo[no].tex1 = picture->GsTex1;
        picture = (TIM2_PICTUREHEADER *)((u8 *)picture + picture->TotalSize);
    }
}

/* Sends a picture and its smaller copies to addr, and returns the address behind them. */
u32 Tim2LoadImage(TIM2_PICTUREHEADER *picture, u32 addr)
{
    if (picture->MipMapTextures > 0) {
        /* by ImageType */
        static const int psmTbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };

        int psm = psmTbl[picture->ImageType - 1];
        ((sceGsTex0 *)&picture->GsTex0)->PSM = psm;
        int w = picture->ImageWidth;
        int h = picture->ImageHeight;
        u8 *image = (u8 *)picture + picture->HeaderSize;
        int bw = Tim2CalcBufWidth(psm, w);
        ((sceGsTex0 *)&picture->GsTex0)->TBP0 = addr;
        ((sceGsTex0 *)&picture->GsTex0)->TBW = bw;
        ((sceGsTex0 *)&picture->GsTex0)->TCC = 1;
        Tim2LoadTexture(psm, addr, bw, w, h, (u32)image);
        addr += Tim2CalcBufSize(psm, w, h);
        if (picture->MipMapTextures > 1) {
            TIM2_MIPMAPHEADER *mipmap = (TIM2_MIPMAPHEADER *)(picture + 1);
            image = (u8 *)picture + picture->HeaderSize;
            for (int i = 1; i < picture->MipMapTextures; i++) {
                w /= 2;
                h /= 2;
                image += mipmap->MMImageSize[i - 1];
                bw = Tim2CalcBufWidth(psm, w);
                if (i < 4) {
                    mipmap->GsMiptbp1 |= (u64)addr << (i - 1) * 20;
                    mipmap->GsMiptbp1 |= (u64)bw << (i - 1) * 20 + 14;
                } else {
                    mipmap->GsMiptbp2 |= (u64)addr << (i - 4) * 20;
                    mipmap->GsMiptbp2 |= (u64)bw << (i - 4) * 20 + 14;
                }
                Tim2LoadTexture(psm, addr, bw, w, h, (u32)image);
                addr += Tim2CalcBufSize(psm, w, h);
            }
        }
    }
    return addr;
}

/* Sends the palettes of a picture to the places from clutNo on, and returns the number behind them. */
u32 Tim2LoadClut(TIM2_PICTUREHEADER *picture, u32 clutNo)
{
    sceGsLoadImage packet;
    int psm;

    if (picture->ClutType == TIM2_NONE)
        return clutNo;
    if ((picture->ClutType & 0x3f) == TIM2_RGB16)
        psm = SCE_GS_PSMCT16;
    else if ((picture->ClutType & 0x3f) == TIM2_RGB24)
        psm = SCE_GS_PSMCT24;
    else
        psm = SCE_GS_PSMCT32;
    ((sceGsTex0 *)&picture->GsTex0)->CPSM = psm;
    ((sceGsTex0 *)&picture->GsTex0)->CSM = 0;
    ((sceGsTex0 *)&picture->GsTex0)->CSA = 0;
    ((sceGsTex0 *)&picture->GsTex0)->CLD = CLD_LOAD;
    ((sceGsTex0 *)&picture->GsTex0)->CBP = Get_clut_addr(VRAM_SYSTEM, clutNo);
    QWORD *clut = (QWORD *)((u8 *)picture + picture->HeaderSize + picture->ImageSize);

    switch (picture->ClutType << 8 | picture->ImageType) {
    case (TIM2_CLUT_COMPOUND | TIM2_RGB16) << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_COMPOUND | TIM2_RGB24) << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_COMPOUND | TIM2_RGB32) << 8 | TIM2_IDTEX4:
    case TIM2_RGB16 << 8 | TIM2_IDTEX8:
    case TIM2_RGB24 << 8 | TIM2_IDTEX8:
    case TIM2_RGB32 << 8 | TIM2_IDTEX8: {
        int size;
        switch (psm) {
        case SCE_GS_PSMCT32:
            size = 256 * 4;
            break;
        case SCE_GS_PSMCT16:
        case SCE_GS_PSMCT16S:
            size = 256 * 2;
            break;
        default:
            return clutNo;
        }
        for (int i = 0; i < picture->ClutColors; i += 256) {
            int h;
            if (picture->ClutColors - i < 256)
                h = (picture->ClutColors - i) / 16;
            else
                h = 16;
            sceGsSetDefLoadImage(&packet, Get_clut_addr(VRAM_SYSTEM, clutNo), 1, psm, 0, 0, 16, h);
            clutNo++;
            FlushCache(WRITEBACK_DCACHE);
            sceGsExecLoadImage(&packet, clut);
            clut += size / sizeof(QWORD);
            sceGsSyncPath(0, 0);
        }
        break;
    }
    case TIM2_RGB16 << 8 | TIM2_IDTEX4:
    case TIM2_RGB24 << 8 | TIM2_IDTEX4:
    case TIM2_RGB32 << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_CSM2 | TIM2_RGB16) << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_CSM2 | TIM2_RGB24) << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_CSM2 | TIM2_RGB32) << 8 | TIM2_IDTEX4:
    case (TIM2_CLUT_CSM2 | TIM2_RGB16) << 8 | TIM2_IDTEX8:
    case (TIM2_CLUT_CSM2 | TIM2_RGB24) << 8 | TIM2_IDTEX8:
    case (TIM2_CLUT_CSM2 | TIM2_RGB32) << 8 | TIM2_IDTEX8:
        return clutNo;
    }
    return clutNo;
}

/* Sends a picture in pieces: one transfer has 512 KB at most. */
void Tim2LoadTexture(int psm, u32 addr, int bw, int w, int h, u32 image)
{
    u32 line;
    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        line = w * 4;
        break;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        line = w * 2;
        break;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT8H:
        line = w;
        break;
    case SCE_GS_PSMT4:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
        line = w / 2;
        break;
    default:
        line = 0;
        return;
    }

    u32 rest = line * h;
    u32 max = (0x80000 - line) / line * line;
    u32 y = 0;
    while (rest != 0) {
        u32 size;
        u32 lines;
        sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
        if (rest < max) {
            lines = (rest + line - 1) / line;
            size = rest;
            rest = 0;
        } else {
            lines = (max + line - 1) / line;
            size = max;
            rest -= size;
        }
        register QWORD *gif = SPR;
        gif->d[0] = DMATAG_CNT | 6;
        gif->d[1] = 0;
        gif = SPR + 1;
        gif->d[0] = SCE_GIF_SET_TAG(4, 0, 0, 0, GIF_PACKED, 1);
        gif->d[1] = SCE_GIF_REG_AD;
        gif = SPR + 2;
        gif->d[0] = SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, bw, psm);
        gif->d[1] = SCE_GS_BITBLTBUF;
        gif = SPR + 3;
        gif->d[0] = SCE_GS_SET_TRXPOS(0, 0, 0, y, 0);
        gif->d[1] = SCE_GS_TRXPOS;
        gif = SPR + 4;
        gif->d[0] = SCE_GS_SET_TRXREG(w, lines);
        gif->d[1] = SCE_GS_TRXREG;
        gif = SPR + 5;
        gif->d[0] = TRXDIR_HOST_TO_LOCAL;
        gif->d[1] = SCE_GS_TRXDIR;
        gif = SPR + 6;
        gif->d[0] = SCE_GIF_SET_TAG((size + 15) / 16, 1, 0, 0, GIF_IMAGE, 0);
        gif->d[1] = 0;
        gif = SPR + 7;
        gif->d[0] = (u64)image << 32 | (u64)(DMATAG_REFE | (size + 15) / 16);
        gif->d[1] = 0;
        sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
        image += size;
        y += lines;
    }
}

/* In units of 64 pixels, as the GS counts it. */
static int Tim2CalcBufWidth(int psm, int w)
{
    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        return (w + 63) / 64;
    case SCE_GS_PSMT8:
    case SCE_GS_PSMT4:
        w = (w + 63) / 64;
        if (w & 1)
            w++;
        return w;
    }
    return 0;
}

/* In units of 256 bytes. */
int Tim2CalcBufSize(int psm, int w, int h)
{
    switch (psm) {
    case SCE_GS_PSMCT32:
    case SCE_GS_PSMCT24:
    case SCE_GS_PSMT8H:
    case SCE_GS_PSMT4HL:
    case SCE_GS_PSMT4HH:
    case SCE_GS_PSMZ32:
    case SCE_GS_PSMZ24:
        return w * h / 64;
    case SCE_GS_PSMCT16:
    case SCE_GS_PSMCT16S:
    case SCE_GS_PSMZ16:
    case SCE_GS_PSMZ16S:
        return w * h / 128;
    case SCE_GS_PSMT8:
        return w * h / 256;
    case SCE_GS_PSMT4:
        return w * h / 512;
    }
    return 0;
}

/* The power of two that is not smaller than n. */
int Tim2GetLog2(int n)
{
    int i;
    for (i = 31; i > 0; i--) {
        if (n >> i & 1)
            break;
    }
    if (1 << i < n)
        i++;
    return i;
}

void FlushTextureCache()
{
    QWORD *gif = (QWORD *)((u32)Ndc | UNCACHED);
    gif->d[0] = DMATAG_END | 2;
    gif->d[1] = 0;
    gif++;
    gif->d[0] = GIF_TAG(1, GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_AD;
    gif++;
    gif->d[0] = 0;
    gif->d[1] = SCE_GS_TEXFLUSH;
    FlushCache(WRITEBACK_DCACHE);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)Ndc[0].w[0]); /* a slip: the first word of the packet, not its address */
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
}

void StoreImage(void *to, u32 bp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h)
{
    bool enabled = false;
    if (*D_STAT & 0x10000 << DMAC_VIF1)
        enabled = true;
    if (enabled)
        DisableDmac(DMAC_VIF1);
    sceGsSetDefStoreImage((sceGsStoreImage *)SCRATCHPAD, bp, bw, psm, x, y, w, h);
    sceGsExecStoreImage((sceGsStoreImage *)SCRATCHPAD, to);
    sceGsSyncPath(0, 0);
    *D_STAT = 1 << DMAC_VIF1;
    if (enabled)
        EnableDmac(DMAC_VIF1);
}

void MoveImage(u32 dbp, u32 sbp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h)
{
    register QWORD *gif = SPR + 2;
    gif->d[0] = SCE_GS_SET_BITBLTBUF(sbp, bw, psm, dbp, bw, psm);
    gif->d[1] = SCE_GS_BITBLTBUF;
    gif = SPR + 3;
    gif->d[0] = SCE_GS_SET_TRXPOS(x, y, x, y, 0);
    gif->d[1] = SCE_GS_TRXPOS;
    gif = SPR + 4;
    gif->d[0] = SCE_GS_SET_TRXREG(w, h);
    gif->d[1] = SCE_GS_TRXREG;
    gif = SPR + 5;
    gif->d[0] = TRXDIR_LOCAL_TO_LOCAL;
    gif->d[1] = SCE_GS_TRXDIR;
    gif = SPR;
    gif->d[0] = DMATAG_END | 5;
    gif->d[1] = 0;
    gif = SPR + 1;
    gif->d[0] = GIF_TAG(4, GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_AD;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
}

void MoveImage2(u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 sbp, u32 sbw, u32 spsm, u32 sx, u32 sy, u32 w, u32 h)
{
    register QWORD *gif = SPR + 2;
    gif->d[0] = SCE_GS_SET_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm);
    gif->d[1] = SCE_GS_BITBLTBUF;
    gif = SPR + 3;
    gif->d[0] = SCE_GS_SET_TRXPOS(sx, sy, dx, dy, 0);
    gif->d[1] = SCE_GS_TRXPOS;
    gif = SPR + 4;
    gif->d[0] = SCE_GS_SET_TRXREG(w, h);
    gif->d[1] = SCE_GS_TRXREG;
    gif = SPR + 5;
    gif->d[0] = TRXDIR_LOCAL_TO_LOCAL;
    gif->d[1] = SCE_GS_TRXDIR;
    gif = SPR;
    gif->d[0] = DMATAG_END | 5;
    gif->d[1] = 0;
    gif = SPR + 1;
    gif->d[0] = GIF_TAG(4, GIF_PACKED, 1);
    gif->d[1] = SCE_GIF_REG_AD;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
}

/* Moves a file that is loaded to another place in the memory of the GS. */
void ChangeTbpT32(u32 no, u32 bp)
{
    VRAM_INFO *info = &Vinfo[no];
    QWORD *tag = (QWORD *)info->image;
    VRAM_INFO *last = NULL;
    for (int i = 0; i < info->num; i++) {
        last = &info[i];
        last->tex0 = (last->tex0 & ~(u64)TEX0_TBP0) | ((bp + last->offset) & TEX0_TBP0);
    }
    SetEndTagVramInfo(last);
    for (u32 i = 0; i < info->imageNum; i++) {
        ((QWORD *)tag->w[1])[1].w[1] = info->bitblt.w[1] + bp;
        tag++;
    }
    FlushCache(WRITEBACK_DCACHE);
}

void ResetTex(QWORD *file)
{
    QWORD *gif = (QWORD *)((u8 *)file + file->w[1]);
    gif[2].d[0] = SCE_GS_SET_TRXPOS(0, 0, 32, 0, 0);
    gif[2].d[1] = SCE_GS_TRXPOS;
}

/* Lets image and clut end with a jump to the tag that returns to the drawing chain. */
void SetEndTagVramInfo(VRAM_INFO *info)
{
    info->imageEnd->d[0] = DMATAG_ADDR(&info->callImage[1]) | DMATAG_NEXT;
    info->imageEnd->w[2] = 0;
    info->imageEnd->w[3] = 0;
    info->clutEnd->d[0] = DMATAG_ADDR(&info->callClut[1]) | DMATAG_NEXT;
    info->clutEnd->w[2] = 0;
    info->clutEnd->w[3] = 0;
}

/* Registers the textures of a file from Vinfo[no] on and makes a chain of its packets that the drawing chain can call.
   kind: VRAM_...; mode: T32_CLUT_...; flag: classVRAM::SEND_AGAIN makes the chain again. */
void MappingT32(int fileNo, u32 kind, u32 no, u32 *file, u32 addr, u32 clutNo, u32 mode, int flag)
{
    u32 i;
    T32_FILE *t32 = (T32_FILE *)file;
    VRAM_INFO *first = &Vinfo[no];
    T32_TEXTURE *texture = t32->texture;
    QWORD *image = (QWORD *)((u8 *)file + t32->image);
    QWORD *clut = (QWORD *)((u8 *)file + t32->clut);
    u32 num = t32->num & T32_NUM;
    u32 clutNow = clutNo;
    u32 clutTotal = 0;
    QWORD *gif;
    VRAM_INFO *info;
    u64 tex0;

    for (i = 0; i < num; i++, texture++) {
        info = &Vinfo[no + texture->no];
        info->used = 1;
        info->isT32 = 1;
        tex0 = texture->tex0;
        if (texture->clutNum) {
            switch (TEX0_PSM(tex0)) {
            case SCE_GS_PSMT8:
                for (u32 j = 0; j < texture->clutNum; j++)
                    clutTotal += 4;
                break;
            case SCE_GS_PSMT4:
                for (u32 j = 0; j < texture->clutNum; j++) {
                    if (kind == VRAM_EFF)
                        clutTotal += 4;
                    else
                        clutTotal += 1;
                }
                break;
            }
        }
    }

    texture = t32->texture;
    for (i = 0; i < num; i++, texture++) {
        info = &Vinfo[no + texture->no];
        info->used = 1;
        info->isT32 = 1;
        tex0 = texture->tex0;
        u64 org = tex0;
        u64 rest;
        info->clutTotal = clutTotal;
        if (texture->clutNum) {
            switch (TEX0_PSM(tex0)) {
            case SCE_GS_PSMT8:
                info->clutNum = texture->clutNum;
                break;
            case SCE_GS_PSMT4:
                info->clutNum = texture->clutNum;
                break;
            default:
                info->clutNum = 0;
                info->clutTotal = 0;
                break;
            }
        }
        u32 size = texture->size >> 8;
        info->size = size;
        first->totalSize += size;
        tex0 = 0; /* put together anew: the address of the file comes on top of its own */
        info->width = 1 << (int)TEX0_TW(org);
        info->height = 1 << (int)TEX0_TH(org);
        int offset = org & TEX0_TBP0;
        rest = org & ~(u64)TEX0_TBP0;
        tex0 |= rest | (((org & TEX0_TBP0) + addr) & TEX0_TBP0);
        info->num = num;
        info->image = image;
        info->clut = clut;
        info->imageNum = t32->imageNum;
        info->offset = offset;
        info->clutNo = clutNo + TEX0_CBP(tex0);
        rest = tex0;
        for (u32 j = 0; j < texture->clutNum; j++) {
            if (kind == VRAM_EFF)
                RegistClutInfo(VRAM_EFF, clutNow + j, SCE_GS_PSMT8, 1);
            else
                RegistClutInfo(kind, clutNow + j, TEX0_PSM(tex0), 1);
        }
        clutNow += texture->clutNum;
        info->file = file;
        info->fileNo = fileNo;
        tex0 = Get_clut_addr(kind, info->clutNo);
        tex0 = TEX0_SET_CBP(rest, tex0);
        switch ((mode ^ T32_CLUT_AUTO) == 0) {
        case 1:
            tex0 = TEX0_SET_CLD(tex0, CLD_CBP0);
            break;
        case 2: /* never */
            tex0 = TEX0_SET_CLD(tex0, CLD_CBP1);
            break;
        }
        if (kind == VRAM_RTRANS0)
            tex0 = TEX0_SET_CLD(tex0, CLD_LOAD);
        tex0 |= TEX0_TCC;
        info->tex0 = tex0;
        info->tex1 = texture->tex1;
    }

    if (!(t32->num & T32_IS_MAPPED) || (flag & classVRAM::SEND_AGAIN)) {
        u32 base;
        first->callImage[0].d[0] = DMATAG_ADDR(image) | DMATAG_NEXT;
        first->callImage[0].w[2] = 0;
        first->callImage[0].w[3] = 0;
        base = (u32)image;
        for (i = 0; i < t32->imageNum; i++) {
            image->w[1] += base;
            image->w[2] = VIF_FLUSH;
            image->w[3] = VIF_DIRECT | (u16)image->w[0];
            gif = (QWORD *)image->w[1] + 1;
            copyVec(&first->bitblt, gif);
            gif->w[1] += addr;
            image++;
        }
        image->d[0] = DMATAG_ADDR(&first->callImage[1]) | DMATAG_NEXT;
        image->w[2] = 0;
        image->w[3] = 0;
        first->imageEnd = image;
        first->callImage[1].d[0] = DMATAG_END | 2;
        first->callImage[1].w[2] = 0;
        first->callImage[1].w[3] = VIF_DIRECT | 2;
        first->callImage[2].d[0] = GIF_TAG(1, GIF_PACKED, 1);
        first->callImage[2].d[1] = SCE_GIF_REG_AD;
        first->callImage[3].d[0] = 0xFF;
        first->callImage[3].d[1] = SCE_GS_TEXFLUSH;

        first->callClut[0].d[0] = DMATAG_ADDR(clut) | DMATAG_NEXT;
        first->callClut[0].w[2] = 0;
        first->callClut[0].w[3] = 0;
        base = (u32)clut;
        for (i = 0; i < t32->clutTagNum; i++) {
            clut->w[1] += base;
            clut->w[2] = VIF_FLUSH;
            clut->w[3] = VIF_DIRECT | (u16)clut->w[0];
            gif = (QWORD *)clut->w[1] + 1;
            *(u16 *)&gif->w[1] = Get_clut_addr(kind, clutNo + i);
            clut++;
        }
        clut->d[0] = DMATAG_ADDR(&first->callClut[1]) | DMATAG_NEXT;
        clut->w[2] = 0;
        clut->w[3] = 0;
        first->clutEnd = clut;
        first->callClut[1].d[0] = DMATAG_END | 2;
        first->callClut[1].w[3] = VIF_DIRECT | 2;
        first->callClut[2].d[0] = GIF_TAG(1, GIF_PACKED, 1);
        first->callClut[2].d[1] = SCE_GIF_REG_AD;
        first->callClut[3].d[0] = 0xFF;
        first->callClut[3].d[1] = SCE_GS_TEXFLUSH;
        first->callClut[1].w[2] = 0;
        t32->num |= T32_IS_MAPPED;
    }
    FlushCache(WRITEBACK_DCACHE);
}

void LoadImageT32s(u32 no)
{
    VRAM_INFO *info = &Vinfo[no];
    if (info->isT32 == 1) {
        sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
        sceDmaSend((sceDmaChan *)D2_CHCR, info->image);
        sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
        sceDmaSend((sceDmaChan *)D2_CHCR, info->clut);
    }
}

/* The same from the drawing chain. */
void OtSetImageT32s(VRAM_OT_SET_TAG *ot, u32 no)
{
    VRAM_INFO *info = &Vinfo[no];
    ot->tag[0].d[0] = DMATAG_ADDR(&info->callImage[0]) | DMATAG_CALL;
    ot->tag[0].d[1] = 0;
    ot->tag[1].d[0] = DMATAG_END;
    ot->tag[1].d[1] = 0;
    ot->tag[2].d[0] = DMATAG_ADDR(&info->callClut[0]) | DMATAG_CALL;
    ot->tag[2].d[1] = 0;
    ot->tag[3].d[0] = DMATAG_END;
    ot->tag[3].d[1] = 0;
    info->callImage[1].d[0] = DMATAG_RET | 2;
    info->callClut[1].d[0] = DMATAG_RET | 2;
    cOtw_tag.set_ot0((u32 *)&ot->tag[2], (u32 *)&ot->tag[3], OT_NUM - 2);
    cOtw_tag.set_ot0((u32 *)&ot->tag[0], (u32 *)&ot->tag[1], OT_NUM - 2);
}

/* Notes the size of num palettes for textures of a format, and returns it. */
int RegistClutInfo(int kind, int no, int psm, int num)
{
    int size = 0;
    no -= VinfoSub[kind].clutNo;
    switch (psm) {
    case SCE_GS_PSMT4:
        size = num;
        break;
    case SCE_GS_PSMT8:
        size = num * 4;
        break;
    }
    clutInfo[kind][no] = size;
    return size;
}

int CalcTotalClut()
{
    int size[VRAM_KIND_MAX];
    memset(size, 0, sizeof(size));
    int total = 0;
    for (int kind = 0; kind < VRAM_KIND_MAX; kind++) {
        for (int i = 0; i < CLUT_INFO_MAX; i++)
            size[kind] += clutInfo[kind][i];
        total += size[kind];
    }
    return total;
}

/* The address of a palette: those before it take the place that clutInfo says. */
int Get_clut_addr(int kind, int no)
{
    no -= VinfoSub[kind].clutNo;
    int size = VinfoSub[kind].clutNo;
    for (no--; no >= 0; no--)
        size += clutInfo[kind][no];
    return VinfoSub[VRAM_CLUT].addr + size;
}

/* The same for one of the four blocks of a palette with 256 colours; page: 0 to 3. */
int Get_clut_addr16(int kind, u32 no, u32 page)
{
    page &= 3;
    return Get_clut_addr(kind, no) + page;
}

/* A free place in the main memory for a black picture. */
#define CLEAR_BUFFER ((u128 *)0x1000000)

/* Makes the whole memory of the GS black, in 16 pieces. */
void Vram_clr()
{
    sceGsLoadImage image;
    u128 *p = CLEAR_BUFFER;
    u32 i;
    for (i = 256 * 256 * 4 / sizeof(u128); i != 0; i--)
        *p++ = 0;
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&image, i * 0x400, 4, SCE_GS_PSMCT32, 0, 0, 256, 256);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&image, CLEAR_BUFFER);
        sceGsSyncPath(0, 0);
    }
    FlushCache(WRITEBACK_DCACHE);
}
