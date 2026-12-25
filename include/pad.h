#ifndef PAD_H
#define PAD_H

#include <new>
#include "libpad.h"
#include "types.h"

struct JOY_WORK;

enum PAD_NUMBER
{
    PAD_1 = 0,
    PAD_2 = 1
};

/* The state and the capabilities of a controller (PAD_PORT::flag). */
enum PAD_FLAG
{
    PAD_READY = 0x01,
    PAD_FOUND = 0x02,
    PAD_ANALOG = 0x04,    /* its analog sticks are switched on */
    PAD_EX_ID = 0x08,
    PAD_MODE_SET = 0x10,
    PAD_ACT_ALIGN = 0x20, /* the vibration motors can be used */
    PAD_PRESS = 0x40      /* its buttons are pressure sensitive */
};

/* The steps from plugging in a controller until it is ready. */
enum PAD_STEP
{
    PAD_STEP_ID = 0,
    PAD_STEP_EX_ID = 1,
    PAD_STEP_MODE = 2,
    PAD_STEP_MODE_WAIT = 3,
    PAD_STEP_ALIGN = 4,
    PAD_STEP_ALIGN_WAIT = 5,
    PAD_STEP_ID_AGAIN = 6,
    PAD_STEP_PRESS = 7,
    PAD_STEP_PRESS_WAIT = 8,
    PAD_STEP_READY = 9
};

/* The data written by scePadRead. */
struct PAD_DATA
{
    u8 status;         /* 0x00 */
    u8 id;             /* 0x01 */
    u16 button;        /* 0x02: the high byte is the second one */
    u32 stick;         /* 0x04: right x, right y, left x, left y */
    u8 press[12];      /* 0x08 */
    u8 field_0x14[12]; /* 0x14: not used */
};

struct PAD_PORT
{
    u16 step;            /* 0x00: PAD_STEP */
    u16 id;              /* 0x02 */
    u8 field_0x04[8];    /* 0x04: not used */
    int flag;            /* 0x0C: PAD_FLAG */
    u8 actAlign[6];      /* 0x10: the motor controlled by each byte of actDirect */
};

/* One vibration, running or waiting. */
struct PAD_ACT
{
    u8 kind;     /* 0x00: ACT_SMALL ... of pad.cpp, 0 = free */
    u8 power;    /* 0x01: power of the large motor */
    u8 from;     /* 0x02 */
    u8 to;       /* 0x03 */
    u16 delay;   /* 0x04: frames until it starts */
    u16 time;    /* 0x06: frames left */
    u8 field_0x08[2]; /* 0x08: not used */
    s16 speed;   /* 0x0A: decrease of the power per frame, in 1/16 */
    s16 change;  /* 0x0C: total decrease of the power so far, in 1/16 */
    u8 field_0x0e[2]; /* 0x0E: not used */
};

enum
{
    PAD_ACT_MAX = 32
};

/* The two controllers. */
class classPAD_WORK
{
public:
    void init();
    void main();
    void Pad_set(JOY_WORK *joy, u32 pad);
    void Pad_act_set(u32 action, u32 time);
    void Pad_actuater();
    void Pad_act_start(u32 no);
    void Pad_act_stop(u32 no);
    void Pad_act_all_stop();
    void Pad_mess();
    int isAlive(PAD_NUMBER no);

private:
    u8 dma1[scePadDmaBufferMax] __attribute__((aligned(64))); /* 0x000 */
    PAD_DATA data1;                                           /* 0x100 */
    int state[2];                                             /* 0x120 */
    PAD_PORT port1;                                           /* 0x128 */
    PAD_ACT act[PAD_ACT_MAX];                                 /* 0x140 */
    u8 actDirect[6];                                          /* 0x340: [0]: small motor on, [1]: power of the large motor */
    u8 dma2[scePadDmaBufferMax] __attribute__((aligned(64))); /* 0x380 */
    PAD_DATA data2;                                           /* 0x480 */
    PAD_PORT port2;                                           /* 0x4A0 */
};

/* The buttons by function, not by position. */
class cPadCheck
{
public:
    enum PAD_BUTTON_MEANING
    {
        BUTTON_UP = 0,
        BUTTON_DOWN = 1,
        BUTTON_LEFT = 2,
        BUTTON_RIGHT = 3,
        BUTTON_OK = 4,
        BUTTON_CANCEL = 5,
        BUTTON_MENU_LEFT = 6, /* the square button */
        BUTTON_SKIP = 7,      /* the start button: skips a cutscene, closes a panel or pauses */
        BUTTON_ATTACK = 8,
        BUTTON_ATTACK_2 = 9,
        BUTTON_SPECIAL = 10,
        BUTTON_JUMP = 11,
        BUTTON_CAMERA = 12,
        BUTTON_L1 = 13,
        BUTTON_R1 = 14,
        BUTTON_CROSS = 15,
        BUTTON_TRIANGLE = 16,
        BUTTON_MAX = 17
    };
    enum PAD_TIMING
    {
        TIMING_PUSH = 0,
        TIMING_HOLD = 1,
        TIMING_REPEAT = 2,
        TIMING_REPEAT_SLOW = 3
    };
    enum
    {
        SETTING_MAX = 4 /* buttons with the same function */
    };

    cPadCheck();
    virtual ~cPadCheck();
    void init();
    int checkPad(PAD_BUTTON_MEANING meaning, PAD_TIMING timing);
    u32 getButtonSetting(PAD_BUTTON_MEANING meaning, u32 no);
    void setButtonSetting(PAD_BUTTON_MEANING meaning, u32 no, u32 button);
    void setAnalog2Digital(u32 on);
    int isAlive(PAD_NUMBER no);
    void setDefaultPadButton();

private:
    u32 setting[BUTTON_MAX][SETTING_MAX]; /* 0x000 */
};

extern cPadCheck PadCheck;

#endif
