#ifndef CEFFEMI_H
#define CEFFEMI_H

#include "types.h"
#include "cEffCom.h"
#include "vec.h"

struct EMI_DATA;
struct EMI_HEAD;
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
    cEFF_EMI() {}
    virtual ~cEFF_EMI() {}

    u8 field_0x160[0x10];  /* 0x160 */
    cEFF_EMI *prev; /* 0x170 */
    cEFF_EMI *next; /* 0x174 */
    EMI_HEAD *head;        /* 0x178 */
    EMI_DATA *cur;         /* 0x17C: the one of head that is next, or its only one */
    u32 otPriID;           /* 0x180: of an effect of the menus */
    int timer;             /* 0x184 */
    u32 curNo;             /* 0x188 */
    int flag;              /* 0x18C: cEFF_SYSTEM::EMI_SET_CTRL and others */
    MTX *farMat;           /* 0x190: the far end of a band goes with it */
    u8 field_0x194[0xC];   /* 0x194 */
    VEC farPos;            /* 0x1A0 */
    /* size 0x1B0 */
};

#endif
