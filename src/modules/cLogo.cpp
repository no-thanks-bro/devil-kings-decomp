/* The screens with the logos of the companies at the start of the program. */
#include "cLogo.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cTitle.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "pad.h"

/* Numbers of files */
enum
{
    FILE_LOGO_ID = 0x11F
};

cLogo::cLogo()
{
    step = STEP_INIT;
}

cLogo::~cLogo()
{
    release();
}

int cLogo::execute()
{
    int end = 0;

    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_RELEASE:
        end = 1;
        release();
        break;
    }
    return end;
}

void cLogo::init()
{
    commonInit();
    cVram_work.initIDMap();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    step = STEP_MAIN;
    logo[0] = NULL;
    logo[1] = NULL;
    logo[2] = NULL;
    logo[0] = grIdDrawManager->ReqIdPoly4FT();
    logo[1] = grIdDrawManager->ReqIdPoly4FT();
    logo[2] = grIdDrawManager->ReqIdPoly4FT();
    cLoadID loadId;
    if (loadId.load(FILE_LOGO_ID)) {
        texManager.init(loadId.getTexHeader()->num);
        loadId.settingTexManager(&texManager, true);
        logo[0]->setParent(NULL);
        logo[0]->SetTexManager(&texManager);
        logo[0]->setPoly(&loadId.getPolyDataID(0)->poly);
        logo[0]->DrawOff();
        logo[1]->setParent(NULL);
        logo[1]->SetTexManager(&texManager);
        logo[1]->setPoly(&loadId.getPolyDataID(1)->poly);
        logo[1]->DrawOff();
        logo[2]->setParent(NULL);
        logo[2]->SetTexManager(&texManager);
        logo[2]->setPoly(&loadId.getPolyDataID(2)->poly);
        logo[2]->DrawOff();
    }
    loadId.unload();
}

void cLogo::main()
{
    commonMove();
    move();
}

void cLogo::release()
{
    commonRelease();
    if (logo[0]) {
        grIdDrawManager->ReturnIdObject(logo[0]);
        logo[0] = NULL;
    }
    if (logo[1]) {
        grIdDrawManager->ReturnIdObject(logo[1]);
        logo[1] = NULL;
    }
    if (logo[2]) {
        grIdDrawManager->ReturnIdObject(logo[2]);
        logo[2] = NULL;
    }
}

/* Shows the three logos one after the other: 30 frames of fading in, 120 of waiting, 30 of fading out. The start button
   ends the waiting and makes the fading twice as fast. rgba[3] is the opacity; fadeSpeed below 0 = the logo fades out. */
void cLogo::move()
{
    f32 fadeTime = 30.0f;
    int waitTime = 120;
    f32 skipRate = 2.0f;

    switch (moveStep) {
    case MOVE_INIT_0:
        rgba[2] = 128.0f;
        rgba[0] = 128.0f;
        rgba[1] = 128.0f;
        rgba[3] = 0.0f;
        fadeSpeed = 128.0f / fadeTime;
        logo[0]->SetRgba(rgba);
        logo[0]->SetPriority(2);
        logo[0]->DrawOn();
        waitFrame = 0;
        moveStep = MOVE_FADE_0;
        break;
    case MOVE_FADE_0: {
        int end = 0;
        if (fadeSpeed > 0.0f) {
            rgba[3] += fadeSpeed;
            if (rgba[3] > 128.0f) {
                rgba[3] = 128.0f;
                fadeSpeed = -fadeSpeed;
            }
        } else if (fadeSpeed < 0.0f) {
            waitFrame++;
            if (waitFrame > waitTime) {
                rgba[3] += fadeSpeed;
                if (rgba[3] < 0.0f) {
                    rgba[3] = 0.0f;
                    end = 1;
                }
            }
        }
        logo[0]->SetRgba(rgba);
        if (end == 1)
            moveStep = MOVE_END_0;
        if (Sys.pad[PAD_1].trg & SCE_PADstart) {
            if (waitFrame > 60) { /* the first logo can be skipped only after 60 frames */
                if (waitFrame < waitTime)
                    waitFrame = waitTime;
                if (fadeSpeed > 0.0f)
                    fadeSpeed = -fadeSpeed;
                fadeSpeed *= skipRate;
            }
        }
        break;
    }
    case MOVE_END_0:
        logo[0]->DrawOff();
        moveStep = MOVE_INIT_1;
        break;
    case MOVE_INIT_1:
        rgba[2] = 128.0f;
        rgba[0] = 128.0f;
        rgba[1] = 128.0f;
        rgba[3] = 0.0f;
        fadeSpeed = 128.0f / fadeTime;
        logo[1]->SetRgba(rgba);
        logo[1]->SetPriority(2);
        logo[1]->DrawOn();
        waitFrame = 0;
        moveStep = MOVE_FADE_1;
        break;
    case MOVE_FADE_1: {
        int end = 0;
        if (fadeSpeed > 0.0f) {
            rgba[3] += fadeSpeed;
            if (rgba[3] > 128.0f) {
                rgba[3] = 128.0f;
                fadeSpeed = -fadeSpeed;
            }
        } else if (fadeSpeed < 0.0f) {
            waitFrame++;
            if (waitFrame > waitTime) {
                rgba[3] += fadeSpeed;
                if (rgba[3] < 0.0f) {
                    rgba[3] = 0.0f;
                    end = 1;
                }
            }
        }
        logo[1]->SetRgba(rgba);
        if (end == 1)
            moveStep = MOVE_END_1;
        if (Sys.pad[PAD_1].trg & SCE_PADstart) {
            if (waitFrame > 0) {
                if (waitFrame < waitTime)
                    waitFrame = waitTime;
                if (fadeSpeed > 0.0f)
                    fadeSpeed = -fadeSpeed;
                fadeSpeed *= skipRate;
            }
        }
        break;
    }
    case MOVE_END_1:
        logo[1]->DrawOff();
        moveStep = MOVE_INIT_2;
        break;
    case MOVE_INIT_2:
        rgba[2] = 128.0f;
        rgba[0] = 128.0f;
        rgba[1] = 128.0f;
        rgba[3] = 0.0f;
        fadeSpeed = 128.0f / fadeTime;
        logo[2]->SetRgba(rgba);
        logo[2]->SetPriority(2);
        logo[2]->DrawOn();
        waitFrame = 0;
        moveStep = MOVE_FADE_2;
        break;
    case MOVE_FADE_2: {
        int end = 0;
        if (fadeSpeed > 0.0f) {
            rgba[3] += fadeSpeed;
            if (rgba[3] > 128.0f) {
                rgba[3] = 128.0f;
                fadeSpeed = -fadeSpeed;
            }
        } else if (fadeSpeed < 0.0f) {
            waitFrame++;
            if (waitFrame > waitTime) {
                rgba[3] += fadeSpeed;
                if (rgba[3] < 0.0f) {
                    rgba[3] = 0.0f;
                    end = 1;
                }
            }
        }
        logo[2]->SetRgba(rgba);
        if (end == 1)
            moveStep = MOVE_END_2;
        if (Sys.pad[PAD_1].trg & SCE_PADstart) {
            if (waitFrame > 0) {
                if (waitFrame < waitTime)
                    waitFrame = waitTime;
                if (fadeSpeed > 0.0f)
                    fadeSpeed = -fadeSpeed;
                fadeSpeed *= skipRate;
            }
        }
        break;
    }
    case MOVE_END_2:
        logo[0]->DrawOff(); /* a slip: not logo[2], whose alpha is 0 by now */
        step = STEP_RELEASE;
        Game.setTitleR1(cTitle::MOVE_DEMO_REQ);
        Game.set_routine_1_next(cGame::R1_TITLE);
        break;
    }
    logo[0]->update();
    logo[1]->update();
    logo[2]->update();
}
