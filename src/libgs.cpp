#include "libgs.h"
#include "eekernel.h"
#include "eeregs.h"
#include "global.h"
#include "include_asm.h"
#include "libc.h"
#include "libdma.h"
#include "libgraph.h"
#include "otw.h"

/* The first half of a GIF tag: loops, format, registers in one loop; with it the packet ends. */
#define GIF_TAG(loops, format, registers) ((u64)(registers) << 60 | (u64)(format) << 58 | 1 << 15 | (loops))

enum
{
    GIF_PACKED = 0,
    GIF_REGLIST = 1,
    GIF_IMAGE = 2
};

/* The parts of the second word of a packet. */
#define PACKET_PRIM(code) ((code) & 0x7FF)
#define PACKET_SIZE(code) ((code) >> 11 & 0x7FFF)
#define PACKET_KIND(code) ((code) >> 26)

#define SPR ((QWORD *)SCRATCHPAD)

#define GS_XYZ(pos) ((u64)(pos).x | (u64)(pos).y << 16 | (u64)(pos).z << 32)

typedef QWORD *(*CREAT_PACKET)(u32 *packet, QWORD *gif);

VRAM_INFO Vinfo[VRAM_INFO_MAX];
u8 clutInfo[VRAM_KIND_MAX][CLUT_INFO_MAX];
VRAM_INFO_SUB VinfoSub[VRAM_KIND_MAX];
QWORD Ndc[3];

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

INCLUDE_ASM(DrawOt__FPUi);

void DmaSendPacket(QWORD *end, QWORD *start)
{
    end--;
    start->d[1] = 0;
    start->d[0] = ((u32)end - (u32)start) / 16 | DMATAG_END;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)((u32)start | 0x80000000));
}

QWORD *CreatPacketReg(u32 *packet, QWORD *gif)
{
    PACKET_REG *p = (PACKET_REG *)packet;

    gif->d[0] = GIF_TAG(1, GIF_PACKED, 1);
    gif->d[1] = 0xE;
    gif++;
    gif->d[0] = p->data;
    gif->d[1] = (u8)p->code;
    return gif + 1;
}

QWORD *CreatPacketPoint(u32 *packet, QWORD *gif)
{
    PACKET_POINT *p = (PACKET_POINT *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 3);
    gif->d[1] = 0x410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->d[1] = 0x4410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->d[1] = 0x4444410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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

    gif->d[0] = (u64)1 << 60 | (u64)1 << 46 | 1 | (u64)PACKET_PRIM(p->code) << 47;
    gif->d[1] = 1;
    gif++;
    gif->w[0] = p->r;
    gif->w[1] = p->g;
    gif->w[2] = p->b;
    gif->w[3] = p->a;
    gif++;
    u32 num = PACKET_SIZE(p->code) - 3;
    gif->d[0] = (u64)1 << 60 | (num | 0x8000);
    gif->d[1] = 5;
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
    gif->d[1] = 0x41410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->vtx[0].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->vtx[0].pos);
    gif->w[2] = p->vtx[1].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->d[0] = GS_XYZ(p->vtx[1].pos);
    return gif + 1;
}

QWORD *CreatPacketSprt(u32 *packet, QWORD *gif)
{
    PACKET_SPRT *p = (PACKET_SPRT *)packet;

    gif->d[0] = GIF_TAG(1, GIF_REGLIST, 7);
    gif->d[1] = 0x4242710;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->d[1] = 0x4343710;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->w[2] = 0x44410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->w[2] = 0x444410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->rgba;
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
    gif->w[2] = 0x24242170;
    gif->w[3] = 0x4;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = p->rgba;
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
    gif->w[2] = 0x24242170;
    gif->w[3] = 0x424;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = p->rgba;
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
    gif->w[2] = 0x34343170;
    gif->w[3] = 0x434;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = p->rgba;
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
    gif->w[2] = 0x4141410;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->vtx[0].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->w[2] = p->vtx[2].rgba;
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
    gif->w[2] = 0x14141410;
    gif->w[3] = 0x4;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->w[2] = p->vtx[0].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[1].pos.xy;
    gif->w[1] = p->vtx[1].pos.z;
    gif->w[2] = p->vtx[2].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->w[2] = p->vtx[3].rgba;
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
    gif->w[2] = 0x42142170;
    gif->w[3] = 0x421;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = p->vtx[0].rgba;
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->f[0] = p->vtx[1].st.s;
    gif->f[1] = p->vtx[1].st.t;
    gif->w[2] = p->vtx[1].pos.xy;
    gif->w[3] = p->vtx[1].pos.z;
    gif++;
    gif->w[0] = p->vtx[2].rgba;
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
    gif->w[2] = 0x42142170;
    gif->w[3] = 0x421421;
    gif++;
    gif->d[0] = PACKET_PRIM(p->code);
    gif->d[1] = p->tex->tex0;
    gif++;
    gif->w[0] = p->vtx[0].rgba;
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[0].st.s;
    gif->f[3] = p->vtx[0].st.t;
    gif++;
    gif->w[0] = p->vtx[0].pos.xy;
    gif->w[1] = p->vtx[0].pos.z;
    gif->w[2] = p->vtx[1].rgba;
    gif->f[3] = 1.0f;
    gif++;
    gif->f[0] = p->vtx[1].st.s;
    gif->f[1] = p->vtx[1].st.t;
    gif->w[2] = p->vtx[1].pos.xy;
    gif->w[3] = p->vtx[1].pos.z;
    gif++;
    gif->w[0] = p->vtx[2].rgba;
    gif->f[1] = 1.0f;
    gif->f[2] = p->vtx[2].st.s;
    gif->f[3] = p->vtx[2].st.t;
    gif++;
    gif->w[0] = p->vtx[2].pos.xy;
    gif->w[1] = p->vtx[2].pos.z;
    gif->w[2] = p->vtx[3].rgba;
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

INCLUDE_ASM(LoadImageTim2__FiPvUiUi);

INCLUDE_ASM(Tim2LoadImage__FP18TIM2_PICTUREHEADERUi);

INCLUDE_ASM(Tim2LoadClut__FP18TIM2_PICTUREHEADERUi);

INCLUDE_ASM(Tim2LoadTexture__FiUiiiiUi);

INCLUDE_ASM(func_001F78F8);

INCLUDE_ASM(Tim2CalcBufSize__Fiii);

INCLUDE_ASM(Tim2GetLog2__Fi);

void FlushTextureCache()
{
    QWORD *gif = (QWORD *)((u32)Ndc | 0x30000000);
    gif->d[0] = DMATAG_END | 2;
    gif->d[1] = 0;
    gif++;
    gif->d[0] = GIF_TAG(1, GIF_PACKED, 1);
    gif->d[1] = 0xE;
    gif++;
    gif->d[0] = 0;
    gif->d[1] = SCE_GS_TEXFLUSH;
    FlushCache(0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)Ndc[0].w[0]);
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
}

void StoreImage(void *to, u32 bp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h)
{
    bool enabled = false;
    if (*D_STAT & 0x20000)
        enabled = true;
    if (enabled)
        DisableDmac(1);
    sceGsSetDefStoreImage((sceGsStoreImage *)SCRATCHPAD, bp, bw, psm, x, y, w, h);
    sceGsExecStoreImage((sceGsStoreImage *)SCRATCHPAD, to);
    sceGsSyncPath(0, 0);
    *D_STAT = 2;
    if (enabled)
        EnableDmac(1);
}

void MoveImage(u32 dbp, u32 sbp, u32 bw, u32 psm, u32 x, u32 y, u32 w, u32 h)
{
    register QWORD *gif = SPR + 2;
    gif->d[0] = (u64)sbp | (u64)bw << 16 | (u64)psm << 24 | (u64)dbp << 32 | (u64)bw << 48 | (u64)psm << 56;
    gif->d[1] = SCE_GS_BITBLTBUF;
    gif = SPR + 3;
    gif->d[0] = (u64)x | (u64)y << 16 | (u64)x << 32 | (u64)y << 48;
    gif->d[1] = SCE_GS_TRXPOS;
    gif = SPR + 4;
    gif->d[0] = (u64)w | (u64)h << 32;
    gif->d[1] = SCE_GS_TRXREG;
    gif = SPR + 5;
    gif->d[0] = 2;
    gif->d[1] = SCE_GS_TRXDIR;
    gif = SPR;
    gif->d[0] = DMATAG_END | 5;
    gif->d[1] = 0;
    gif = SPR + 1;
    gif->d[0] = GIF_TAG(4, GIF_PACKED, 1);
    gif->d[1] = 0xE;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    sceDmaSend((sceDmaChan *)D2_CHCR, (void *)(SCRATCHPAD | SCRATCHPAD_DMA));
}

void MoveImage2(u32 dbp, u32 dbw, u32 dpsm, u32 dx, u32 dy, u32 sbp, u32 sbw, u32 spsm, u32 sx, u32 sy, u32 w, u32 h)
{
    register QWORD *gif = SPR + 2;
    gif->d[0] = (u64)sbp | (u64)sbw << 16 | (u64)spsm << 24 | (u64)dbp << 32 | (u64)dbw << 48 | (u64)dpsm << 56;
    gif->d[1] = SCE_GS_BITBLTBUF;
    gif = SPR + 3;
    gif->d[0] = (u64)sx | (u64)sy << 16 | (u64)dx << 32 | (u64)dy << 48;
    gif->d[1] = SCE_GS_TRXPOS;
    gif = SPR + 4;
    gif->d[0] = (u64)w | (u64)h << 32;
    gif->d[1] = SCE_GS_TRXREG;
    gif = SPR + 5;
    gif->d[0] = 2;
    gif->d[1] = SCE_GS_TRXDIR;
    gif = SPR;
    gif->d[0] = DMATAG_END | 5;
    gif->d[1] = 0;
    gif = SPR + 1;
    gif->d[0] = GIF_TAG(4, GIF_PACKED, 1);
    gif->d[1] = 0xE;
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
        last->tex0 = (last->tex0 & ~(u64)0x3FFF) | ((bp + last->offset) & 0x3FFF);
    }
    SetEndTagVramInfo(last);
    for (u32 i = 0; i < info->imageNum; i++) {
        ((QWORD *)tag->w[1])[1].w[1] = info->field_0x34 + bp;
        tag++;
    }
    FlushCache(0);
}

void ResetTex(QWORD *file)
{
    QWORD *gif = (QWORD *)((u8 *)file + file->w[1]);
    gif[2].d[0] = (u64)32 << 32;
    gif[2].d[1] = SCE_GS_TRXPOS;
}

/* Lets image and clut end with a jump to the tag that returns to the drawing chain. */
void SetEndTagVramInfo(VRAM_INFO *info)
{
    info->imageEnd->d[0] = (u64)((u32)&info->callImage[1] & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
    info->imageEnd->w[2] = 0;
    info->imageEnd->w[3] = 0;
    info->clutEnd->d[0] = (u64)((u32)&info->callClut[1] & 0x0FFFFFFF) << 32 | DMATAG_NEXT;
    info->clutEnd->w[2] = 0;
    info->clutEnd->w[3] = 0;
}

INCLUDE_ASM(MappingT32__FiUiUiPUiUiUiUii);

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
    ot->tag[0].d[0] = (u64)((u32)&info->callImage[0] & 0x0FFFFFFF) << 32 | DMATAG_CALL;
    ot->tag[0].d[1] = 0;
    ot->tag[1].d[0] = DMATAG_END;
    ot->tag[1].d[1] = 0;
    ot->tag[2].d[0] = (u64)((u32)&info->callClut[0] & 0x0FFFFFFF) << 32 | DMATAG_CALL;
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

/* FAKE: the sum is kept in the parameter; a variable of its own takes another register. */
int Get_clut_addr(int kind, int no)
{
    int owner = kind;
    kind = VinfoSub[owner].clutNo;
    no -= kind;
    for (no--; no >= 0; no--)
        kind += clutInfo[owner][no];
    return VinfoSub[VRAM_CLUT].addr + kind;
}

int Get_clut_addr16(int kind, u32 no, u32 page)
{
    page &= 3;
    return Get_clut_addr(kind, no) + page;
}

void Vram_clr()
{
    sceGsLoadImage image;
    u128 *p = (u128 *)0x1000000;
    u32 i;
    for (i = 0x4000; i != 0; i--)
        *p++ = 0;
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&image, i * 0x400, 4, SCE_GS_PSMCT32, 0, 0, 256, 256);
        FlushCache(0);
        sceGsExecLoadImage(&image, (void *)0x1000000);
        sceGsSyncPath(0, 0);
    }
    FlushCache(0);
}
