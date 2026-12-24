#ifndef CEFFLINE_H
#define CEFFLINE_H

#include "types.h"
#include "cEffCom.h"
#include "vec.h"

struct EMI_DATA;
class cObj;

class cEFF_LINE : public cEFF_COM
{
public:
    cEFF_LINE *lineSet(EMI_DATA *, f32 *, f32 *, MTX *, cObj *, u16, u16, u8);
    void lineDel(u32, u32, MTX *, cObj *, s8);
    void lineDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void end();
    void common_move();
    void sat_move();
    void common_move2();
    void calc_pos();
    void com_init();
    void init_spd();
    void init_common();
    int draw(u32 *, u32 *);
    int line_draw(cEFF_LINE *, u32 *, u32 *);
    virtual ~cEFF_LINE() {}

    void *field_0x160;      /* 0x160 */
    cEFF_LINE *field_0x164; /* 0x164 */
    u8 field_0x168[0x8];    /* 0x168 */
    VEC field_0x170;        /* 0x170 ? */
    VEC field_0x180[3];     /* 0x180 ? */
    VEC field_0x1b0;        /* 0x1B0 ? */
    u8 field_0x1c0;         /* 0x1C0 */
    u8 field_0x1c1;         /* 0x1C1 */
    u16 field_0x1c2;        /* 0x1C2 */
    int field_0x1c4;        /* 0x1C4 */
    u8 field_0x1c8;         /* 0x1C8 */
    u8 field_0x1c9[0x3];    /* 0x1C9 */
    void *field_0x1cc;      /* 0x1CC */
    /* size 0x1D0 or more */
};

#endif
