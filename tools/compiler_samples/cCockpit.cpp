//@ hideALLCockpitEffect__8cCockpit hideALLCockpit__8cCockpitb show__18cCockpit_EnemyInfo
//@ DoorEvent_isEndInit__18cCockpit_DoorEvent DoorEventON__18cCockpit_DoorEvent WhiteOutIN__20cCockpit_CinemaScopef
#include "sample.h"

class cIdObject
{
public:
    void resume();
};

class cCockpit
{
public:
    void hideEffect(u32 mask, u32 frame);
    void hideALLCockpitEffect();
    void hideALLCockpit(bool all);
};

void cCockpit::hideALLCockpitEffect()
{
    hideEffect(0xFFF, 300);
}

void cCockpit::hideALLCockpit(bool all)
{
    if (all == true)
        Flg_on(Sys.stopFlag, 13);
    Flg_on(Sys.stopFlag, 24);
    Flg_on(Sys.stopFlag, 29);
    Flg_on(Sys.stopFlag, 30);
    hideALLCockpitEffect();
}

class cCockpit_EnemyInfo
{
public:
    void show();

    u8 field_0x000[0x660];
    cIdObject *obj[5]; /* 0x660 */
};

void cCockpit_EnemyInfo::show()
{
    obj[0]->resume();
    obj[1]->resume();
    obj[2]->resume();
    obj[3]->resume();
    obj[4]->resume();
}

class cCockpit_DoorEvent : public cActionCtrl
{
public:
    enum
    {
        ACTION_ON = 2,
        ACTION_NONE = 99
    };
    int DoorEvent_isEndInit();
    int DoorEvent_isEnd();
    int DoorEventON();

    u8 field_0x014[0x300 - 0x14];
    int endInit; /* 0x300 */
    u8 field_0x304[4];
    cActionCtrl door[2]; /* 0x308 */
    int count;           /* 0x330 */
    int step;            /* 0x334 */
};

int cCockpit_DoorEvent::DoorEvent_isEndInit()
{
    return endInit;
}

int cCockpit_DoorEvent::DoorEventON()
{
    if (!DoorEvent_isEndInit())
        return 0;
    if (!DoorEvent_isEnd())
        return 0;
    door[0].setAction(ACTION_NONE);
    door[1].setAction(ACTION_NONE);
    count = 0;
    step = 0;
    setAction(ACTION_ON);
    return 1;
}

class cCockpit_CinemaScope
{
public:
    void WhiteOutIN(f32 time);

    u8 field_0x000[0x174];
    cActionCtrl whiteOut; /* 0x174 */
    u8 field_0x188[0x7AC - 0x188];
    f32 whiteOutTime; /* 0x7AC */
    f32 whiteOutR;    /* 0x7B0 */
    f32 whiteOutG;    /* 0x7B4 */
    f32 whiteOutB;    /* 0x7B8 */
    f32 whiteOutA;    /* 0x7BC */
};

void cCockpit_CinemaScope::WhiteOutIN(f32 time)
{
    whiteOut.setAction(1);
    whiteOutTime = time;
    whiteOutR = 160.0f;
    whiteOutG = 160.0f;
    whiteOutB = 160.0f;
    whiteOutA = 128.0f;
}
