#ifndef R009_H
#define R009_H

#include "RoomBase.h"

/* A captain is defeated, allies come. The same for the next three. */
class cEv009_ENGUN_00 : public cREvt
{
public:
    cEv009_ENGUN_00();
    virtual void Event_Init();
};

class cEv009_ENGUN_01 : public cREvt
{
public:
    cEv009_ENGUN_01();
    virtual void Event_Init();
};

class cEv009_ENGUN_02 : public cREvt
{
public:
    cEv009_ENGUN_02();
    virtual void Event_Init();
};

class cEv009_ENGUN_03 : public cREvt
{
public:
    cEv009_ENGUN_03();
    virtual void Event_Init();
};

/* Masamune attacks the headquarters: the battle starts with him. */
class cEv009_MASA_TOUJOU_00 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_00();
    virtual void Event_End();
};

/* Not used: nothing starts it. */
class cEv009_MASA_TOUJOU_01 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_01();
    virtual void Event_Init();
};

/* The player comes to the stronghold, where Masamune waits for him with three more units. */
class cEv009_MASA_TOUJOU_02 : public cREvt
{
public:
    cEv009_MASA_TOUJOU_02();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* Masamune is defeated for the first time: he flees on his horse and the gate opens; his army and two allied units come. */
class cEv009_DOOR : public cREvt
{
public:
    cEv009_DOOR();
    virtual void Event_Init();
    virtual void Event_End();
    virtual void Event_FinalEnd();
};

/* He must fight without his horse: it was defeated, or the player waited for him at the stronghold. */
class cEv009_UMA_OTI : public cREvt
{
public:
    cEv009_UMA_OTI();
    virtual void Event_Init();
    virtual void Event_End();
};

/* He is defeated after he lost his horse. If he had not reached his stronghold, the special mission is completed. */
class cEv009_DIE_00 : public cREvt
{
public:
    cEv009_DIE_00();
    virtual void Event_End();
};

/* He is defeated in his stronghold. */
class cEv009_DIE_01 : public cREvt
{
public:
    cEv009_DIE_01();
    virtual void Event_End();
};

class cEv009_WIN : public cREvt
{
public:
    cEv009_WIN();
    virtual void Event_End();
};

/* The player passes a point on the way: a panel is shown. */
class cEv009_PANE : public cREvt
{
public:
    cEv009_PANE();
    virtual void Event_End();
};

/* The player reaches the stronghold: is Masamune already there? */
class cEv009_EVT_CK : public cREvt
{
public:
    cEv009_EVT_CK();
    virtual void Event_End();
};

/* The territory of Masamune. He attacks the headquarters at once; when he is defeated there, he rides back to his
   stronghold, and the player chases him. */
class r009 : public RoomBase
{
public:
    r009();
    virtual ~r009();
    virtual void r_Initialize();
    virtual void r_Release();
    virtual void r_Move();
    virtual int room_TimeEffect(u32 no, u32 &frame);
    virtual void StartEvt_Init();
    virtual void StartEvt_End();

    /* The events and states of the room (SYSTEM_WORK::roomFlag). */
    enum FLAG
    {
        /* each of these starts the event of its number (set_Event) */
        FLAG_EVT_ENGUN_00 = 0,
        FLAG_EVT_ENGUN_01 = 1,
        FLAG_EVT_ENGUN_02 = 2,
        FLAG_EVT_ENGUN_03 = 3,
        FLAG_MASA_TOUJOU_00 = 4,
        FLAG_MASA_TOUJOU_01 = 5,
        FLAG_MASA_TOUJOU_02 = 6,
        FLAG_DOOR = 7,
        FLAG_UMA_OTI = 8,
        FLAG_DIE_00 = 9,
        FLAG_DIE_01 = 10,
        FLAG_WIN = 11,
        FLAG_PANE = 12,
        FLAG_EVT_CK = 13,
        FLAG_MASA_RIDE = 15,   /* Masamune rides to his stronghold */
        FLAG_PL_AHEAD = 16,    /* the player gets there first: when he comes near, Masamune dismounts */
        FLAG_UMA_OTI_DONE = 17, /* he has lost his horse */
        FLAG_VOICE = 18,       /* 18 to 28: one for each position in voice_pos_tbl */
        FLAG_ENGUN_00 = 29,    /* the allies come after the message */
        FLAG_ENGUN_01 = 30,
        FLAG_ENGUN_02 = 31,
        FLAG_ENGUN_03 = 32,
        FLAG_MASA_GUARD = 33,  /* the same for the units at the stronghold */
        FLAG_MASA_GOAL = 34    /* Masamune has reached his stronghold */
    };
    /* The models of the room (cScrSet::mdl). */
    enum MDL
    {
        MDL_DOOR = 0,
        MDL_DOOR_OPEN = 1,
        MDL_DOOR_WALL = 2, /* the gate that the cutscene shows while it opens; its position is that of the wall on the map */
        /* the player passes them, cEv009_PANE and cEv009_EVT_CK start */
        MDL_HIT_PANE = 3,
        MDL_HIT_EVT_CK = 4
    };

private:
    int gameFrame;                             /* 0x290 */
    cEv009_ENGUN_00 evEngun00;            /* 0x2A0 */
    cEv009_ENGUN_01 evEngun01;            /* 0x2D0 */
    cEv009_ENGUN_02 evEngun02;            /* 0x300 */
    cEv009_ENGUN_03 evEngun03;            /* 0x330 */
    cEv009_MASA_TOUJOU_00 evMasaToujou00; /* 0x360 */
    cEv009_MASA_TOUJOU_01 evMasaToujou01; /* 0x390 */
    cEv009_MASA_TOUJOU_02 evMasaToujou02; /* 0x3C0 */
    cEv009_DOOR evDoor;                   /* 0x3F0 */
    cEv009_UMA_OTI evUmaOti;              /* 0x420 */
    cEv009_DIE_00 evDie00;                /* 0x450 */
    cEv009_DIE_01 evDie01;                /* 0x480 */
    cEv009_WIN evWin;                     /* 0x4B0 */
    cEv009_PANE evPane;                   /* 0x4E0 */
    cEv009_EVT_CK evEvtCk;                /* 0x510 */
};

#endif
