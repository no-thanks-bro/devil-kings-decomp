#ifndef CEFFEMI_H
#define CEFFEMI_H

#include "types.h"
#include "cEffCom.h"
#include "vec.h"

struct EMI_DATA;
class cObj;

class cEFF_ANM : public cEFF_COM
{
public:
    /* size 0x160 or more */
};

class cEFF_EMI : public cEFF_ANM
{
public:
    virtual void eff_common_member_set(u32, u8, cObj *, u16, u16, f32 *, MTX *, f32 *, u8);
    cEFF_EMI *emiSet(u32, f32 *, f32 *, MTX *, cObj *, u16, u16, u16, u8, f32 *, MTX *);
    void emiDel(u32, u32, MTX *, cObj *, s8);
    void emiDisp(u8, u32, u32, MTX *, cObj *);
    int move();
    void emitter_data_main();
    void emi_main();
    int end_ck();
    void end();
    void emitter_dt_init();
    void emitter_dt_move();
    void emitter_ck_set();
    void emi_init();
    void emi_move();
    void emi_ck_set();
    void esp_one_set();
    inline cEFF_EMI(); /* inline, not written yet */
    virtual ~cEFF_EMI() {}

    u8 field_0x160[0x10];  /* 0x160 */
    void *field_0x170;     /* 0x170 */
    cEFF_EMI *field_0x174; /* 0x174 */
    void *field_0x178;     /* 0x178 */
    EMI_DATA *field_0x17c; /* 0x17C */
    int field_0x180;       /* 0x180 */
    int field_0x184;       /* 0x184 */
    int field_0x188;       /* 0x188 */
    int field_0x18c;       /* 0x18C */
    int field_0x190;       /* 0x190 */
    u8 field_0x194[0xC];   /* 0x194 */
    f32 field_0x1a0;       /* 0x1A0 */
    u8 field_0x1a4[0xC];   /* 0x1A4 */
    /* size 0x1B0 */
};

#endif
