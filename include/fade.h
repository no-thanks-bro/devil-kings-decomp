#ifndef FADE_H
#define FADE_H

#include <new>
#include "libgs.h"

/* A rectangle on the screen in GS units, with four fractional bits. */
struct RECT
{
    u16 x;
    u16 y;
    u16 w;
    u16 h;
};

/* A full-screen colour that fades slowly to another one. */
class classFADE
{
public:
    enum FLAG
    {
        FLAG_ACTIVE = 1,
        FLAG_KEEP = 2, /* the final colour stays */
        FLAG_END = 4,  /* the final colour is reached; only with FLAG_KEEP */
        FLAG_NO_Z = 8  /* drawn over everything that was drawn before */
    };
    enum KIND
    {
        KIND_NORMAL = 0,
        KIND_ADD = 1,
        KIND_SUB = 2
    };

    void start(u32 pri, u32 flag, u32 kind, u32 from, u32 to, u32 time);
    void rect_set(RECT *rect);
    void trans();
    void kill();
    int status();
    void init();

    PACKET_TILE tile;  /* 0x00 */
    PACKET_REG zbuf;   /* 0x20 */
    PACKET_REG test;   /* 0x30 */
    PACKET_REG alpha;  /* 0x40 */
    RECT rect;         /* 0x50 */
    union
    {
        u32 from;      /* 0x58 */
        u8 fromRgba[4];
    };
    union
    {
        u32 to;        /* 0x5C */
        u8 toRgba[4];
    };
    u16 time;          /* 0x60: duration in frames */
    u16 count;         /* 0x62 */
    u8 flag;           /* 0x64: FLAG */
    u8 pri;            /* 0x65: 0 = in front */
};

extern classFADE Fade;

#endif
