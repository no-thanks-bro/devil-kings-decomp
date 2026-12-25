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
    virtual void eff_common_member_set(u32 anmNo, u8 subGroup, cObj *obj, u16 coreFlg, u16 kind, f32 *effPos, MTX *mat, f32 *effAng,
                                       u8 group);
    cEFF_EMI *emiSet(u32 no, f32 *effPos, f32 *effAng, MTX *mat, cObj *obj, u16 coreFlg, u16 kind, u16 flag, u8 group, f32 *farPos,
                     MTX *farMat);
    void emiDel(u32 no, u32 kind, MTX *mat, cObj *obj, s8 time);
    void emiDisp(u8 on, u32 no, u32 kind, MTX *mat, cObj *obj);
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

    u8 field_0x160[0x10];  /* 0x160: not used */
    cEFF_EMI *prev; /* 0x170 */
    cEFF_EMI *next; /* 0x174 */
    EMI_HEAD *head;        /* 0x178 */
    EMI_DATA *cur;         /* 0x17C: the next entry of head, or its only one */
    u32 otPriID;           /* 0x180: drawing order of an effect of the menus */
    int timer;             /* 0x184 */
    u32 curNo;             /* 0x188 */
    int flag;              /* 0x18C: cEFF_SYSTEM::EMI_SET_CTRL and others */
    MTX *farMat;           /* 0x190: the matrix that the far end of a ribbon follows */
    VEC farPos;            /* 0x1A0 */
    /* size 0x1B0 */
};

#endif
