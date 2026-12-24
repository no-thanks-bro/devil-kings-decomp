/* The packets of the pictures of the menus, one class of picture = one form of packet. */
#ifndef CIDPACKET_H
#define CIDPACKET_H

#include "libdma.h"
#include "libgraph.h"
#include "libgs.h"
#include "vec.h"

/* The left upper corner of the screen in the coordinates of the GS. Each of the two fields has half the lines. */
#define ID_SCREEN_LEFT 1792.0f
#define ID_SCREEN_TOP 1936.0f
#define ID_FIELD_SCALE 0.5f

/* Three or four corners in one colour or in a colour each */
template <int VERTEX_NUM>
struct ID_PACKET
{
    QWORD dmaTag; /* 0x00: the second half is for the vector unit's interface */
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
