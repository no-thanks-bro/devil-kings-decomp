/* The controllers: detects and reads them, runs their motors, and assigns the buttons to actions. */
#include "pad.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "cCamera.h"
#include "eprintf.h"
#include "global.h"
#include "libc.h"
#include "ps2.h"
#include "stdio.h"

enum
{
    PAD_ID_ANALOG = 7,        /* the controller with two sticks and motors */
    NO_BUTTON = 0xFFFF,        /* PAD_DATA::button: a bit is 0 while its button is pressed */
    STICK_MIDDLE = 0x80808080, /* the four values of the sticks */
    STICK_LOW = 80,            /* analog2Digital: outside of these limits the stick counts as a button */
    STICK_HIGH = 176
};

/* PAD_ACT::kind */
enum
{
    ACT_SMALL = 1,
    ACT_LARGE = 2,
    ACT_FADE = 4 /* the power of the large motor changes from PAD_ACT::from to PAD_ACT::to; cleared when it starts */
};

/* Frames until a held button counts again: the first time, then each time. */
enum
{
    REPEAT_FIRST = 10,
    REPEAT_NEXT = 2,
    REPEAT_SLOW_FIRST = 20,
    REPEAT_SLOW_NEXT = 4
};

cPadCheck PadCheck;

void classPAD_WORK::init()
{
    while (!scePadInit(0))
        scePrintf("NG:Pad_init\n");
    if (!scePadPortOpen(0, 0, dma1))
        scePrintf("ERROR:scePadPortOpen1\n");
    if (!scePadPortOpen(1, 0, dma2))
        scePrintf("ERROR:scePadPortOpen2\n");
    /* port2 is not set: all 0, also its actAlign */
    port1.step = PAD_STEP_ID;
    port1.flag = 0;
    port1.id = 0;
    port1.actAlign[0] = 0;
    port1.actAlign[1] = 1;
    port1.actAlign[2] = port1.actAlign[3] = port1.actAlign[4] = port1.actAlign[5] = 0xff;
    int i = 6;
    while (i--)
        actDirect[i] = 0;
}

/* Reads both controllers. A new one goes through the steps PAD_STEP_..., one in each frame, before it is read. The
   library has a 0 for a pressed button; button and stick are inverted here, so that a pressed button is 1. */
void classPAD_WORK::main()
{
    JOY_WORK *joy = Sys.pad;
    state[0] = scePadGetState(0, 0);
    if (state[0] == scePadStateStable || state[0] == scePadStateFindCTP1) {
        if (port1.flag & PAD_READY) {
            if (port1.id != scePadInfoMode(0, 0, InfoModeCurID, 0)) {
                port1.flag = 0;
                port1.step = PAD_STEP_ID;
            }
            scePadRead(0, 0, &data1);
        } else {
            switch (port1.step) {
            case PAD_STEP_ID: {
                int id = scePadInfoMode(0, 0, InfoModeCurID, 0);
                if (scePadInfoMode(0, 0, InfoModeIdTable, 1) == PAD_ID_ANALOG || id == PAD_ID_ANALOG) {
                    port1.step = PAD_STEP_EX_ID;
                    port1.flag |= PAD_FOUND;
                    if (id == PAD_ID_ANALOG)
                        port1.flag |= PAD_ANALOG;
                }
                break;
            }
            case PAD_STEP_EX_ID:
                if (scePadInfoMode(0, 0, InfoModeCurExID, 0) == 2)
                    port1.flag |= PAD_EX_ID;
                port1.step = PAD_STEP_MODE;
                break;
            case PAD_STEP_MODE:
                if (scePadSetMainMode(0, 0, scePadModeAnalog, scePadModeLock) == 1)
                    port1.step = PAD_STEP_MODE_WAIT;
                break;
            case PAD_STEP_MODE_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    port1.step = PAD_STEP_MODE;
                    break;
                case scePadReqStateComplete:
                    port1.step = PAD_STEP_ALIGN;
                    port1.flag |= PAD_MODE_SET;
                    break;
                }
                break;
            case PAD_STEP_ALIGN:
                if (scePadSetActAlign(0, 0, port1.actAlign))
                    port1.step = PAD_STEP_ALIGN_WAIT;
                break;
            case PAD_STEP_ALIGN_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    port1.step = PAD_STEP_ALIGN;
                    break;
                case scePadReqStateComplete:
                    port1.step = PAD_STEP_ID_AGAIN;
                    port1.flag |= PAD_ACT_ALIGN;
                    break;
                }
                break;
            case PAD_STEP_ID_AGAIN:
                if (scePadInfoMode(0, 0, InfoModeCurID, 0) == PAD_ID_ANALOG)
                    port1.flag |= PAD_ANALOG;
                port1.step = PAD_STEP_PRESS;
                break;
            case PAD_STEP_PRESS:
                if (scePadInfoPressMode(0, 0)) {
                    if (scePadEnterPressMode(0, 0)) {
                        port1.step = PAD_STEP_PRESS_WAIT;
                        port1.flag |= PAD_PRESS;
                    }
                } else {
                    port1.step = PAD_STEP_READY;
                }
                break;
            case PAD_STEP_PRESS_WAIT:
                switch (scePadGetReqState(0, 0)) {
                case scePadReqStateFaild:
                    port1.step = PAD_STEP_PRESS;
                    break;
                case scePadReqStateComplete:
                    port1.step = PAD_STEP_READY;
                    break;
                }
                break;
            case PAD_STEP_READY:
                port1.flag |= PAD_READY;
                port1.id = scePadInfoMode(0, 0, InfoModeCurID, 0);
                port1.step = PAD_STEP_ID;
                break;
            }
            data1.button = NO_BUTTON;
        }
    } else {
        data1.button = NO_BUTTON;
        data1.stick = STICK_MIDDLE;
        if (state[0] == scePadStateDiscon) {
            port1.flag = 0;
            port1.step = PAD_STEP_ID;
        }
    }
    if (!(port1.flag & PAD_ANALOG))
        data1.stick = STICK_MIDDLE;
    data1.button = ~data1.button;
    data1.stick = ~data1.stick;
    Pad_set(&joy[0], 1);

    state[1] = scePadGetState(1, 0);
    if (state[1] == scePadStateStable || state[1] == scePadStateFindCTP1) {
        if (port2.flag & PAD_READY) {
            if (port2.id != scePadInfoMode(1, 0, InfoModeCurID, 0)) {
                port2.flag = 0;
                port2.step = PAD_STEP_ID;
            }
            scePadRead(1, 0, &data2);
        } else {
            switch (port2.step) {
            case PAD_STEP_ID: {
                /* a slip: asks the first controller */
                int id = scePadInfoMode(0, 0, InfoModeCurID, 0);
                if (scePadInfoMode(0, 0, InfoModeIdTable, 1) == PAD_ID_ANALOG || id == PAD_ID_ANALOG) {
                    port2.step = PAD_STEP_EX_ID;
                    port2.flag |= PAD_FOUND;
                    if (id == PAD_ID_ANALOG)
                        port2.flag |= PAD_ANALOG;
                }
                break;
            }
            case PAD_STEP_EX_ID:
                if (scePadInfoMode(1, 0, InfoModeCurExID, 0) == 2)
                    port2.flag |= PAD_EX_ID;
                port2.step = PAD_STEP_MODE;
                break;
            case PAD_STEP_MODE:
                if (scePadSetMainMode(1, 0, scePadModeAnalog, scePadModeLock) == 1)
                    port2.step = PAD_STEP_MODE_WAIT;
                break;
            case PAD_STEP_MODE_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    port2.step = PAD_STEP_MODE;
                    break;
                case scePadReqStateComplete:
                    port2.step = PAD_STEP_ALIGN;
                    port2.flag |= PAD_MODE_SET;
                    break;
                }
                break;
            case PAD_STEP_ALIGN:
                if (scePadSetActAlign(1, 0, port2.actAlign))
                    port2.step = PAD_STEP_ALIGN_WAIT;
                break;
            case PAD_STEP_ALIGN_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    port2.step = PAD_STEP_ALIGN;
                    break;
                case scePadReqStateComplete:
                    port2.step = PAD_STEP_ID_AGAIN;
                    port2.flag |= PAD_ACT_ALIGN;
                    break;
                }
                break;
            case PAD_STEP_ID_AGAIN:
                if (scePadInfoMode(1, 0, InfoModeCurID, 0) == PAD_ID_ANALOG)
                    port2.flag |= PAD_ANALOG;
                port2.step = PAD_STEP_PRESS;
                break;
            case PAD_STEP_PRESS:
                if (scePadInfoPressMode(1, 0)) {
                    if (scePadEnterPressMode(1, 0)) {
                        port2.step = PAD_STEP_PRESS_WAIT;
                        port2.flag |= PAD_PRESS;
                    }
                } else {
                    port2.step = PAD_STEP_READY;
                }
                break;
            case PAD_STEP_PRESS_WAIT:
                switch (scePadGetReqState(1, 0)) {
                case scePadReqStateFaild:
                    port2.step = PAD_STEP_PRESS;
                    break;
                case scePadReqStateComplete:
                    port2.step = PAD_STEP_READY;
                    break;
                }
                break;
            case PAD_STEP_READY:
                port2.flag |= PAD_READY;
                port2.id = scePadInfoMode(1, 0, InfoModeCurID, 0);
                port2.step = PAD_STEP_ID;
                break;
            }
            data2.button = NO_BUTTON;
        }
    } else {
        /* the steps do not start again when the controller is gone, unlike those of the first one */
        data2.button = NO_BUTTON;
        data2.stick = STICK_MIDDLE;
    }
    if (!(port2.flag & PAD_ANALOG))
        data2.stick = STICK_MIDDLE;
    scePadRead(1, 0, &data2);
    data2.button = ~data2.button;
    data2.stick = ~data2.stick;
    if (Flg_ck(Sys.stopFlag, STOP_PAD2))
        Pad_set(&joy[1], 0);
    else
        Pad_set(&joy[1], 2);
    Pad_actuater();
}

namespace {

/* 0 to 255 with the middle at 128 -> -128 to 127, and 0 around the middle */
s8 convertAnalogStickValue(s8 value)
{
    int limit = 47;
    value += 128;
    bool far;
    if (value < 0)
        far = value < -limit;
    else
        far = value > limit;
    if (!far)
        value = 0;
    return value;
}

}

/* pad: 0 = nothing is pressed, 1 and 2 = the controller */
void classPAD_WORK::Pad_set(JOY_WORK *joy, u32 pad)
{
    u8 none[32];
    memset(none, 0, sizeof(none));
    none[4] = 0x80;
    none[5] = 0x80;
    none[6] = 0x80;
    none[7] = 0x80;
    u8 *data = (u8 *)&data1;
    if (pad == 2)
        data = (u8 *)&data2;
    if (pad == 0)
        data = none;
    joy->old = joy->on;
    joy->on = data[2] << 8 | data[3];
    if (joy->analog2Digital) {
        if (!(joy->on & (SCE_PADLleft | SCE_PADLright))) {
            if (joy->rawLeftX > STICK_HIGH)
                joy->on |= SCE_PADLleft;
            if (joy->rawLeftX < STICK_LOW)
                joy->on |= SCE_PADLright;
        }
        if (!(joy->on & (SCE_PADLup | SCE_PADLdown))) {
            if (joy->rawLeftY > STICK_HIGH)
                joy->on |= SCE_PADLup;
            if (joy->rawLeftY < STICK_LOW)
                joy->on |= SCE_PADLdown;
        }
    }
    joy->trg = joy->on & (joy->on ^ joy->old);
    joy->off = joy->old & (joy->on ^ joy->old);
    joy->rawRightX = data[4];
    joy->rawRightY = data[5];
    joy->rawLeftX = data[6];
    joy->rawLeftY = data[7];
    joy->pressRight = data[8];
    joy->pressLeft = data[9];
    joy->pressUp = data[10];
    joy->pressDown = data[11];
    joy->pressTriangle = data[12];
    joy->pressCircle = data[13];
    joy->pressCross = data[14];
    joy->pressSquare = data[15];
    joy->pressL1 = data[16];
    joy->pressR1 = data[17];
    joy->pressL2 = data[18];
    joy->pressR2 = data[19];
    joy->rightX = convertAnalogStickValue(255 - data[4]);
    joy->rightY = convertAnalogStickValue(data[5]);
    joy->leftX = convertAnalogStickValue(255 - data[6]);
    joy->leftY = convertAnalogStickValue(data[7]);
    f32 y = joy->leftY;
    f32 x = -joy->leftX;
    if (joy->on & SCE_PADLup) {
        y += 128.0f;
        if (y > 127.0f)
            y = 127.0f;
    } else if (joy->on & SCE_PADLdown) {
        y -= 128.0f;
        if (y < -128.0f)
            y = -128.0f;
    }
    if (joy->on & SCE_PADLleft) {
        x += 128.0f;
        if (x > 127.0f)
            x = 127.0f;
    } else if (joy->on & SCE_PADLright) {
        x -= 128.0f;
        if (x < -128.0f)
            x = -128.0f;
    }
    joy->angle = atan2f(x, y);
    cCamera *camera = &CamWork;
    VEC target;
    VEC pos;
    VEC dir;
    copyVec(target, camera->target);
    copyVec(pos, camera->pos);
    capVu0SubVectorXYZ(dir, target, pos);
    joy->worldAngle = Adjust_theta(joy->angle + atan2f(dir[0], dir[2]) - camera->stickAngle);
    for (int i = JOY_BUTTON_MAX - 1; i >= 0; i--) {
        if ((joy->on & joy->trg) >> i & 1) {
            joy->repeatTime[i] = REPEAT_FIRST;
            joy->repeat |= 1 << i;
            joy->repeatSlowTime[i] = REPEAT_SLOW_FIRST;
            joy->repeatSlow |= 1 << i;
        } else if (joy->on >> i & 1) {
            if (joy->repeatTime[i]) {
                joy->repeatTime[i]--;
                joy->repeat &= ~(1 << i);
            } else {
                joy->repeatTime[i] = REPEAT_NEXT;
                joy->repeat |= 1 << i;
            }
            if (joy->repeatSlowTime[i]) {
                joy->repeatSlowTime[i]--;
                joy->repeatSlow &= ~(1 << i);
            } else {
                joy->repeatSlowTime[i] = REPEAT_SLOW_NEXT;
                joy->repeatSlow |= 1 << i;
            }
        } else {
            joy->repeat &= ~(1 << i);
            joy->repeatTime[i] = 0;
            joy->repeatSlow &= ~(1 << i);
            joy->repeatSlowTime[i] = 0;
        }
    }
}

/* action: the four bytes from the highest: kind, power, from, to; time: frames << 16 | delay */
void classPAD_WORK::Pad_act_set(u32 action, u32 time)
{
    PAD_ACT *p = act;
    u32 i = 0;
    while (p->kind) {
        i++;
        if (i >= PAD_ACT_MAX)
            return;
        p++;
    }
    p->kind = action >> 24;
    p->power = action >> 16;
    p->from = action >> 8;
    p->to = action;
    p->time = time >> 16;
    p->delay = time + 1;
    p->speed = 0;
    p->change = 0;
}

void classPAD_WORK::Pad_actuater()
{
    PAD_ACT *p = act;
    u32 i = 0;
    actDirect[0] = 0;
    actDirect[1] = 0;
    if (Flg_ck(Sys.debugFlag, DBG_VIBRATE_OFF)) {
        Pad_act_all_stop();
    } else if (!Flg_ck(Sys.stopFlag, STOP_VIBRATE)) {
        for (; i < PAD_ACT_MAX; i++, p++) {
            if (p->kind & (ACT_SMALL | ACT_LARGE)) {
                if (p->delay) {
                    p->delay--;
                } else if (p->time) {
                    Pad_act_start(i);
                    p->time--;
                } else {
                    Pad_act_stop(i);
                }
            }
        }
    }
    scePadSetActDirect(0, 0, actDirect);
}

void classPAD_WORK::Pad_act_start(u32 no)
{
    PAD_ACT *p = &act[no];
    if (p->kind & ACT_SMALL)
        actDirect[0] = 1;
    if (p->kind & ACT_FADE) {
        p->power = p->from;
        p->speed = (p->from - p->to) * 16 / p->time;
        p->change = 0;
        p->kind &= ACT_SMALL | ACT_LARGE;
    }
    if (p->kind & ACT_LARGE) {
        if (p->change)
            p->power = (p->from * 16 - p->change) / 16;
        if (actDirect[1] < p->power)
            actDirect[1] = p->power;
    }
    if (p->speed)
        p->change += p->speed;
}

void classPAD_WORK::Pad_act_stop(u32 no)
{
    act[no].kind = 0;
}

void classPAD_WORK::Pad_act_all_stop()
{
    PAD_ACT *p = act;
    int i = PAD_ACT_MAX;
    while (i--) {
        p->kind = 0;
        p++;
    }
}

void classPAD_WORK::Pad_mess()
{
    return;
    /* GUESS: which values were shown; of the switched off lines the game keeps only the texts */
    eprintf(16, 16, 0, PAGE_SYS, "%4d\n", port1.step);
    eprintf(16, 24, 0, PAGE_SYS, "%8b\n", port1.flag);
    eprintf(16, 32, 0, PAGE_SYS, "%4x %4x\n", Sys.pad[0].on, Sys.pad[0].trg);
    u16 *data = (u16 *)&data1;
    eprintf(16, 40, 0, PAGE_SYS, "%4x %4x %4x %4x %4x %4x %4x %4x  %16x\n", data[0], data[1], data[2], data[3], data[4], data[5], data[6],
            data[7], data1.stick);
    eprintf(16, 48, 0, PAGE_SYS, "%2x %2x %2x %2x %4x %4x %4x %2x %2x %2x %2x %2x %2x\n", act[0].kind, act[0].power, act[0].from, act[0].to,
            act[0].delay, act[0].time, act[0].speed, actDirect[0], actDirect[1], actDirect[2], actDirect[3], actDirect[4], actDirect[5]);
}

int classPAD_WORK::isAlive(PAD_NUMBER no)
{
    switch (no) {
    case PAD_1:
        return port1.flag;
    case PAD_2:
        return port2.flag;
    }
    return 0;
}

cPadCheck::cPadCheck()
{
    init();
}

cPadCheck::~cPadCheck()
{
}

void cPadCheck::init()
{
    setDefaultPadButton();
}

int cPadCheck::checkPad(PAD_BUTTON_MEANING meaning, PAD_TIMING timing)
{
    u32 button = 0;
    switch (timing) {
    case TIMING_PUSH:
        button = Sys.pad[0].trg;
        break;
    case TIMING_HOLD:
        button = Sys.pad[0].on;
        break;
    case TIMING_REPEAT:
        button = Sys.pad[0].repeat;
        break;
    case TIMING_REPEAT_SLOW:
        button = Sys.pad[0].repeatSlow;
        break;
    }
    for (u32 i = 0; i < SETTING_MAX; i++) {
        if (button & setting[meaning][i])
            return 1;
    }
    return 0;
}

u32 cPadCheck::getButtonSetting(PAD_BUTTON_MEANING meaning, u32 no)
{
    return setting[meaning][no];
}

void cPadCheck::setButtonSetting(PAD_BUTTON_MEANING meaning, u32 no, u32 button)
{
    setting[meaning][no] = button;
}

void cPadCheck::setAnalog2Digital(u32 on)
{
    Sys.pad[0].analog2Digital = on;
}

int cPadCheck::isAlive(PAD_NUMBER no)
{
    return c_ps2.pad.isAlive(no);
}

void cPadCheck::setDefaultPadButton()
{
    for (u32 i = 0; i < BUTTON_MAX; i++) {
        for (u32 j = 0; j < SETTING_MAX; j++)
            setting[i][j] = 0;
    }
    setButtonSetting(BUTTON_UP, 0, SCE_PADLup);
    setButtonSetting(BUTTON_DOWN, 0, SCE_PADLdown);
    setButtonSetting(BUTTON_LEFT, 0, SCE_PADLleft);
    setButtonSetting(BUTTON_RIGHT, 0, SCE_PADLright);
    setButtonSetting(BUTTON_OK, 0, SCE_PADRdown);
    setButtonSetting(BUTTON_CANCEL, 0, SCE_PADRup);
    setButtonSetting(BUTTON_MENU_LEFT, 0, SCE_PADRleft);
    setButtonSetting(BUTTON_SKIP, 0, SCE_PADstart);
    setButtonSetting(BUTTON_ATTACK, 0, SCE_PADRleft);
    setButtonSetting(BUTTON_ATTACK_2, 0, SCE_PADRup);
    setButtonSetting(BUTTON_SPECIAL, 0, SCE_PADRright);
    setButtonSetting(BUTTON_JUMP, 0, SCE_PADRdown);
    setButtonSetting(BUTTON_CAMERA, 0, SCE_PADL2);
    setButtonSetting(BUTTON_CAMERA, 1, SCE_PADR2);
    setButtonSetting(BUTTON_CAMERA, 2, SCE_PADR3);
    setButtonSetting(BUTTON_L1, 0, SCE_PADL1);
    setButtonSetting(BUTTON_R1, 0, SCE_PADR1);
    setButtonSetting(BUTTON_CROSS, 0, SCE_PADRdown);
    setButtonSetting(BUTTON_TRIANGLE, 0, SCE_PADRup);
}
