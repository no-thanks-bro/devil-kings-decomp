//@ plWepCk__10cPlWep0806 attackPosScale__10cPlWep0105UiRA3_fR11ATK_CK_WORK ck_offence_motion__10cPlWep1300
#include "sample.h"

struct ATK_CK_WORK
{
    f32 radius; /* 0x00 */
};

class cObj
{
public:
    u8 field_0x000[0x44C];
    u32 motionNo; /* 0x44C */
};

class cPlWep
{
public:
    u8 field_0x000[0x65C];
    cObj *owner; /* 0x65C */
    u8 field_0x660[0x6C4 - 0x660];
    f32 *effScale; /* 0x6C4 */
    f32 *effAlpha; /* 0x6C8 */
    f32 *effColor; /* 0x6CC */
    int form;      /* 0x6D0 */
};

class cPlWep0806 : public cPlWep
{
public:
    void plWepCk();
};

void cPlWep0806::plWepCk()
{
    if (form == 0) {
        *effAlpha = 0.0f;
        *effScale = 4.0f;
        effColor[0] = 0.0f;
        effColor[1] = 0.0f;
        effColor[2] = 0.0f;
        effColor[3] = 1.0f;
    }
}

class cPlWep0105 : public cPlWep
{
public:
    void attackPosScale(u32 no, f32 (&pos)[4], ATK_CK_WORK &work);
};

void cPlWep0105::attackPosScale(u32 no, f32 (&pos)[4], ATK_CK_WORK &work)
{
    if (form == 1) {
        switch (no) {
        case 0:
            pos[2] = 17.0f;
            work.radius = 4.0f;
            break;
        case 1:
            pos[2] = 27.0f;
            work.radius = 2.0f;
            break;
        }
    }
}

class cPlWep1300 : public cPlWep
{
public:
    int ck_offence_motion();

    u8 field_0x6D4[0xB82 - 0x6D4];
    s8 attackStep; /* 0xB82 */
    u8 field_0xB83;
    s8 offence; /* 0xB84 */
};

int cPlWep1300::ck_offence_motion()
{
    u32 motionNo = owner->motionNo;
    if (attackStep != 3)
        return 0;
    int on;
    switch (motionNo) {
    case 1:
    case 8:
    case 11:
        on = 1;
        break;
    default:
        on = 0;
        break;
    }
    if (offence != on) {
        offence = on;
        return 1;
    }
    return 0;
}
