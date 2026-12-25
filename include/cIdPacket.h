/* The GS packets of the menu images, one packet layout for each class of image. */
#ifndef CIDPACKET_H
#define CIDPACKET_H

#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "vec.h"

/* The upper left corner of the screen in GS coordinates. Each of the two fields has half the lines. */
#define ID_FIELD_SCALE 0.5f

/* Three or four vertices with one colour, or a colour for each */
template <int VERTEX_NUM>
struct ID_PACKET
{
    QWORD dmaTag; /* 0x00: the second half contains commands for the VIF */
    u64 regTag[2]; /* 0x10 */
    sceGifPackAd zbuf; /* 0x20 */
    sceGifPackAd clamp; /* 0x30 */
    sceGifPackAd test; /* 0x40 */
    sceGifPackAd alpha; /* 0x50 */
    u64 polyTag[2]; /* 0x60 */
    struct
    {
        int rgba[4];
        int pos[4];
    } vertex[VERTEX_NUM]; /* 0x70 */
};

/* The same with a texture */
struct ID_PACKET_TEX
{
    QWORD dmaTag; /* 0x00 */
    u64 regTag[2]; /* 0x10 */
    sceGifPackAd texclut; /* 0x20 */
    sceGifPackAd zbuf; /* 0x30 */
    sceGifPackAd clamp; /* 0x40 */
    sceGifPackAd tex1; /* 0x50 */
    sceGifPackAd tex0; /* 0x60 */
    sceGifPackAd test; /* 0x70 */
    sceGifPackAd alpha; /* 0x80 */
    u64 polyTag[2]; /* 0x90 */
    struct
    {
        VEC uv;
        int rgba[4];
        int pos[4];
    } vertex[4]; /* 0xA0 */
    /* size 0x160 */
};

#endif
