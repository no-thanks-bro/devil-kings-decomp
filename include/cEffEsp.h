#ifndef CEFFESP_H
#define CEFFESP_H

#include "types.h"
#include "cEffEmi.h"
#include "vec.h"

class EFF_ESP_3D_TAG;
struct EMI_DATA;
class cObj;

struct EFF_ESP_3D_TAG;

class cEFF_ESP : public cEFF_ANM
{
public:
    cEFF_ESP *espSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void espDel(u32, u32, MTX *, cObj *, s8);
    void espDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void esp_move06();
    void esp_move01();
    void esp_move07();
    void esp_move02();
    void esp_move03();
    void esp_move04();
    void esp_move05();
    void calc_pos();
    virtual void animation();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    int sprite_draw(cEFF_ESP *, u32 *, u32 *);
    int poly2d_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_bunkatu_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_draw(cEFF_ESP *, u32 *, u32 *);
    int polyline_draw(cEFF_ESP *, u32 *, u32 *);
    int poly2d_blur_draw(cEFF_ESP *, u32 *, u32 *);
    int poly3d_blur_draw(cEFF_ESP *, u32 *, u32 *);
    inline cEFF_ESP(); /* inline, not written yet */
    virtual ~cEFF_ESP() {}
    void setTagPtr(EFF_ESP_3D_TAG *a) { tagPtr = (void *)a; }
    void *getTagPtr() { return tagPtr; }

    void *field_0x160;     /* 0x160 */
    u8 field_0x164;        /* 0x164 */
    u8 field_0x165;        /* 0x165 */
    u8 field_0x166;        /* 0x166 */
    u8 field_0x167[0x9];   /* 0x167 */
    VEC field_0x170;       /* 0x170 ? */
    MTX field_0x180;       /* 0x180 */
    void *field_0x1c0;     /* 0x1C0 */
    cEFF_ESP *field_0x1c4; /* 0x1C4 */
    int field_0x1c8;       /* 0x1C8 */
    f32 field_0x1cc;       /* 0x1CC */
    f32 field_0x1d0;       /* 0x1D0 */
    f32 field_0x1d4;       /* 0x1D4 */
    f32 field_0x1d8;       /* 0x1D8 */
    f32 field_0x1dc;       /* 0x1DC */
    f32 field_0x1e0;       /* 0x1E0 */
    u8 field_0x1e4;        /* 0x1E4 */
    u8 field_0x1e5;        /* 0x1E5 */
    u16 field_0x1e6;       /* 0x1E6 ? */
    f32 field_0x1e8;       /* 0x1E8 */
    void *tagPtr;          /* 0x1EC */
    /* size 0x1F0 or more */
};

#endif
