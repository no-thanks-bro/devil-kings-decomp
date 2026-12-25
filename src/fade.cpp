/* A colour over the whole screen that fades slowly to another one. */
#include "fade.h"
#include "libgraph.h"

/* a rectangle in one colour, blended with the image behind it */
#define TILE_CODE PACKET_CODE(PACKET_KIND_TILE, 3, (u32)SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 0, 0, 1, 0, 0, 1, 0))

enum
{
    Z_MAX = 0xFFFF
};

classFADE Fade;
u32 Fade_ot[1];

void classFADE::start(u32 pri, u32 flag, u32 kind, u32 from, u32 to, u32 time)
{
    this->from = from;
    this->to = to;
    this->pri = pri;
    this->flag = flag | FLAG_ACTIVE;
    this->time = time;
    count = 0;
    rect.x = SCREEN_LEFT << 4;
    rect.y = SCREEN_TOP << 4;
    rect.w = SCREEN_WIDTH << 4;
    rect.h = SCREEN_HEIGHT << 4;
    switch (kind) {
    case KIND_NORMAL:
        alpha.data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128);
        break;
    case KIND_ADD:
        alpha.data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CD, SCE_GS_ALPHA_ZERO, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_CS, 128);
        break;
    case KIND_SUB:
        alpha.data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CD, SCE_GS_ALPHA_CS, SCE_GS_ALPHA_FIX, SCE_GS_ALPHA_ZERO, 128);
        break;
    }
}

void classFADE::rect_set(RECT *rect)
{
    this->rect.x = rect->x;
    this->rect.y = rect->y;
    this->rect.w = rect->w;
    this->rect.h = rect->h;
}

/* Once per frame, from Main_draw_ot(): draws the rectangle in the colour between from and to. The packets are drawn in
   the opposite order of the calls of AddPrim(): first the registers, then the rectangle. */
void classFADE::trans()
{
    ClearOt(Fade_ot, 1);
    bool off = !(flag & FLAG_ACTIVE);
    if (!off) {
        u8 r, g, b, a;

        if (time == count) {
            if (!(flag & FLAG_KEEP))
                flag = 0;
            else
                flag |= FLAG_END;
            r = toRgba[0];
            g = toRgba[1];
            b = toRgba[2];
            a = toRgba[3];
        } else {
            int diff;

            count++;
            r = fromRgba[0];
            diff = toRgba[0] - r;
            r += diff * count / time;
            g = fromRgba[1];
            diff = toRgba[1] - g;
            g += diff * count / time;
            b = fromRgba[2];
            diff = toRgba[2] - b;
            b += diff * count / time;
            a = fromRgba[3];
            diff = toRgba[3] - a;
            a += diff * count / time;
        }

        tile.tag = OT_IS_PACKET;
        tile.code = TILE_CODE;
        RGBA_WORD(tile.rgba) = r | g << 8 | b << 16 | a << 24;
        tile.pos[0].x = rect.x;
        tile.pos[0].y = rect.y;
        tile.pos[0].z = Z_MAX - pri;
        tile.pos[1].x = rect.x + rect.w;
        tile.pos[1].y = rect.y + rect.h;
        tile.pos[1].z = Z_MAX - pri;
        AddPrim(Fade_ot, &tile.tag);
        AddPrim(Fade_ot, &alpha.tag);

        test.tag = OT_IS_PACKET;
        test.code = PACKET_REG_CODE(SCE_GS_TEST_2);
        if (flag & FLAG_NO_Z)
            test.data = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_ALWAYS); /* every point is drawn, whatever is in front of it */
        else
            test.data = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, SCE_GS_DEPTH_GREATER); /* only where nothing is in front */
        AddPrim(Fade_ot, &test.tag);

        /* the depth buffer does not change */
        zbuf.tag = OT_IS_PACKET;
        zbuf.code = PACKET_REG_CODE(SCE_GS_ZBUF_2);
        zbuf.data = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
        AddPrim(Fade_ot, &zbuf.tag);
    }
    DrawOt(Fade_ot);
}

void classFADE::kill()
{
    flag = 0;
}

int classFADE::status()
{
    return flag;
}

void classFADE::init()
{
    tile.tag = OT_IS_PACKET;
    tile.code = TILE_CODE;
    alpha.tag = OT_IS_PACKET;
    alpha.code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
}
