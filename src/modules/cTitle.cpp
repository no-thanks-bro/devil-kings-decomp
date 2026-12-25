/* The title screen and its menu, and the movies that run while no button is pressed. */
#include "cTitle.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "MovePolygon.h"
#include "cADX.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cMovie.h"
#include "cSndSE.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "pad.h"

/* File and sound numbers */
enum
{
    FILE_TITLE_ID = 0x11D,
    MOVIE_OPENING = 2, /* syuu_cg.sfd */
    MOVIE_ANIME = 3,   /* syuu_ani.sfd: only after it was seen in the game */
    MOVIE_PLAY = 31,   /* syuu_ply.sfd */
    MOVIE_TITLE_1 = 128,
    MOVIE_TITLE_2 = 129,
    STREAM_TITLE = 4,
    SE_START = 6,
    SE_TITLE = 30,
    SE_CURSOR = 32,
    SE_OK = 34,
    EFFECT_ITEM = 0x4B3
};

enum
{
    DEMO_NUM = 3,
    TITLE_SOUND_FRAME = 100, /* of MOVIE_TITLE_1: the title appears, with a sound */
    TITLE_FRAME = 1380 /* then the screen fades to black and the movies start again */
};

/* A number that wraps around at both ends */
#define LOOP(no, max) ((no) < 0 ? (max) : (no) > (max) ? 0 : (no))

extern MovePolygon MPoly; /* of cGallery */

/* The movies that run before the title, in turn */
int Syu_Movie[DEMO_NUM] = { MOVIE_OPENING, MOVIE_ANIME, MOVIE_PLAY };

cTitle::cTitle()
{
    step = STEP_INIT;
    moveStep = Game.getTitleR1();
    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
}

cTitle::~cTitle()
{
    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
}

int cTitle::execute()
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

/* The images in the file are in the order of POLY. */
#define POLY_SET(no) \
    poly[no]->setParent(NULL); \
    poly[no]->SetTexManager(&texManager); \
    poly[no]->setPoly(&loadId.getPolyDataID(no)->poly); \
    poly[no]->DrawOff()

#define POLY_RETURN(object) \
    if (object) { \
        grIdDrawManager->ReturnIdObject(object); \
        object = NULL; \
    }

/* Creates the images of the title screen and fills them from FILE_TITLE_ID. white and black cover the whole screen, for
   the fades. */
void cTitle::init()
{
    commonInit();
    Sys.work = Sys.workNow;
    poly[POLY_BACK] = NULL;
    poly[POLY_STORY] = NULL;
    poly[POLY_STORY_ON] = NULL;
    poly[POLY_FREE] = NULL;
    poly[POLY_FREE_ON] = NULL;
    poly[POLY_GALLERY] = NULL;
    poly[POLY_GALLERY_ON] = NULL;
    poly[POLY_OPTION] = NULL;
    poly[POLY_OPTION_ON] = NULL;
    poly[POLY_TITLE] = NULL;
    poly[POLY_START] = NULL;
    poly[POLY_COPYRIGHT] = NULL;
    poly[POLY_BRUSH_LEFT] = NULL;
    poly[POLY_BRUSH] = NULL;
    poly[POLY_BRUSH_RIGHT] = NULL;
    poly[POLY_RIGHTS] = NULL;
    poly[POLY_STORY_CURSOR] = NULL;
    poly[POLY_FREE_CURSOR] = NULL;
    poly[POLY_GALLERY_CURSOR] = NULL;
    poly[POLY_OPTION_CURSOR] = NULL;
    poly[POLY_PLAY_DEMO] = NULL;
    poly[POLY_PLAY_DEMO_ON] = NULL;
    poly[POLY_PLAY_DEMO_CURSOR] = NULL;
    white = NULL;
    black = NULL;
    field_0x6c4 = 0;
    Set_bg_mode(1, 0, 0, 0);
    step = STEP_MAIN;
    cVram_work.initIDMap();
    texManager.clear();
    poly[POLY_BACK] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_STORY] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_STORY_ON] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_FREE] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_FREE_ON] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_GALLERY] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_GALLERY_ON] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_OPTION] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_OPTION_ON] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_TITLE] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_START] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_COPYRIGHT] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_BRUSH_LEFT] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_BRUSH] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_BRUSH_RIGHT] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_RIGHTS] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_STORY_CURSOR] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_FREE_CURSOR] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_GALLERY_CURSOR] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_OPTION_CURSOR] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_PLAY_DEMO] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_PLAY_DEMO_ON] = grIdDrawManager->ReqIdPoly4FT();
    poly[POLY_PLAY_DEMO_CURSOR] = grIdDrawManager->ReqIdPoly4FT();
    white = grIdDrawManager->ReqIdPoly4F();
    black = grIdDrawManager->ReqIdPoly4F();
    {
        cLoadID loadId;
        if (loadId.load(FILE_TITLE_ID)) {
            texManager.init(loadId.getTexHeader()->num);
            loadId.settingTexManager(&texManager, true);
            POLY_SET(POLY_BACK);
            POLY_SET(POLY_STORY);
            POLY_SET(POLY_STORY_ON);
            POLY_SET(POLY_FREE);
            POLY_SET(POLY_FREE_ON);
            POLY_SET(POLY_GALLERY);
            POLY_SET(POLY_GALLERY_ON);
            POLY_SET(POLY_OPTION);
            POLY_SET(POLY_OPTION_ON);
            POLY_SET(POLY_TITLE);
            POLY_SET(POLY_START);
            POLY_SET(POLY_COPYRIGHT);
            POLY_SET(POLY_BRUSH_LEFT);
            POLY_SET(POLY_BRUSH);
            POLY_SET(POLY_BRUSH_RIGHT);
            POLY_SET(POLY_RIGHTS);
            POLY_SET(POLY_STORY_CURSOR);
            POLY_SET(POLY_FREE_CURSOR);
            POLY_SET(POLY_GALLERY_CURSOR);
            POLY_SET(POLY_OPTION_CURSOR);
            POLY_SET(POLY_PLAY_DEMO);
            POLY_SET(POLY_PLAY_DEMO_ON);
            POLY_SET(POLY_PLAY_DEMO_CURSOR);
            VEC xywh = { 0.0f, 0.0f, 512.0f, 448.0f };
            white->set_XYWH(xywh, NULL, NULL, 2, cIdObject::BLEND_ALPHA, 0);
            white->DrawOff();
            black->set_XYWH(xywh, NULL, NULL, 2, cIdObject::BLEND_ALPHA, 0);
            black->DrawOff();
        }
        loadId.unload();
    }
    demoNo = 0;
}

void cTitle::main()
{
    commonMove();
    move();
}

void cTitle::release()
{
    MPoly.end_Poly();
    commonRelease();
    POLY_RETURN(poly[POLY_BACK]);
    POLY_RETURN(poly[POLY_STORY]);
    POLY_RETURN(poly[POLY_STORY_ON]);
    POLY_RETURN(poly[POLY_FREE]);
    POLY_RETURN(poly[POLY_FREE_ON]);
    POLY_RETURN(poly[POLY_GALLERY]);
    POLY_RETURN(poly[POLY_GALLERY_ON]);
    POLY_RETURN(poly[POLY_OPTION]);
    POLY_RETURN(poly[POLY_OPTION_ON]);
    POLY_RETURN(poly[POLY_TITLE]);
    POLY_RETURN(poly[POLY_START]);
    POLY_RETURN(poly[POLY_COPYRIGHT]);
    POLY_RETURN(poly[POLY_BRUSH_LEFT]);
    POLY_RETURN(poly[POLY_BRUSH]);
    POLY_RETURN(poly[POLY_BRUSH_RIGHT]);
    POLY_RETURN(poly[POLY_RIGHTS]);
    POLY_RETURN(poly[POLY_STORY_CURSOR]);
    POLY_RETURN(poly[POLY_FREE_CURSOR]);
    POLY_RETURN(poly[POLY_GALLERY_CURSOR]);
    POLY_RETURN(poly[POLY_OPTION_CURSOR]);
    POLY_RETURN(poly[POLY_PLAY_DEMO]);
    POLY_RETURN(poly[POLY_PLAY_DEMO_ON]);
    POLY_RETURN(poly[POLY_PLAY_DEMO_CURSOR]);
    POLY_RETURN(white);
    POLY_RETURN(black);
    texManager.release();
}

/* What the player sees: movies, the title, the menu. The parts of the brush stroke lie side by side and move together. */
void cTitle::move()
{
    VEC xywh;
    int status;
    int end; /* 1 = the white over the title has faded; in the menu: an item was selected */

    switch (moveStep) {
    case MOVE_DEMO_REQ:
        Movie.reqFullScreenTextureMovie(Syu_Movie[demoNo], 0);
        moveStep = MOVE_DEMO;
        demoNo++;
        if (Syu_Movie[demoNo] == MOVIE_ANIME && !Game.check_GalleryMovie_Code(MOVIE_ANIME))
            demoNo++;
        demoNo = LOOP(demoNo, DEMO_NUM - 1);
        break;
    case MOVE_DEMO:
        status = Movie.getStatus();
        if (status == cMovie::STATUS_NONE) {
            moveStep = MOVE_DEMO_END;
        } else if (status == cMovie::STATUS_PLAYING) {
            black->DrawOff();
            Set_bg_mode(1, 255, 255, 255);
            if (Sys.pad[PAD_1].trg & SCE_PADstart) {
                Movie.stopMovie();
                moveStep = MOVE_TITLE_REQ;
            }
        }
        break;
    case MOVE_DEMO_END:
        moveStep = MOVE_TITLE_REQ;
        break;
    case MOVE_LOGO_REQ:
        Movie.reqFullScreenTextureMovie(MOVIE_TITLE_1, 0);
        moveStep = MOVE_LOGO;
        break;
    case MOVE_LOGO:
        status = Movie.getStatus();
        if (status == cMovie::STATUS_NONE) {
            moveStep = MOVE_LOGO_END;
        } else if (status == cMovie::STATUS_PLAYING) {
            Set_bg_mode(1, 255, 255, 255);
            if (Movie.getFrameNo() == TITLE_SOUND_FRAME)
                SndSE.seReq2D(Game.get_core0BankNo(), SE_TITLE, 0);
            if (Sys.pad[PAD_1].trg & SCE_PADstart) {
                Movie.stopMovie();
                moveStep = MOVE_LOGO_END;
            }
        }
        break;
    case MOVE_LOGO_END:
        moveStep = MOVE_TITLE_REQ;
        break;
    case MOVE_TITLE_REQ:
        Movie.reqFullScreenTextureMovie(MOVIE_TITLE_2, 1);
        whiteRgba[0] = 255.0f;
        whiteRgba[1] = 255.0f;
        whiteRgba[2] = 255.0f;
        whiteRgba[3] = 128.0f;
        white->SetRgba(whiteRgba);
        white->SetPriority(2);
        white->DrawOn();
        whiteSpeed = -128.0f / 180.0f;
        poly[POLY_TITLE]->DrawOn();
        poly[POLY_COPYRIGHT]->DrawOn();
        poly[POLY_RIGHTS]->DrawOn();
        poly[POLY_START]->DrawOn();
        startRgba[0] = 255.0f;
        startRgba[1] = 255.0f;
        startRgba[2] = 255.0f;
        startRgba[3] = 0.0f;
        poly[POLY_START]->SetRgba(startRgba);
        startSpeed = 128.0f / 90.0f;
        Adx.changeStream(cADX::PURPOSE_BGM, STREAM_TITLE, 0, 0, 0, 100, 100.0f, 0.0f);
        blackRgba[0] = 0.0f;
        blackRgba[1] = 0.0f;
        blackRgba[2] = 0.0f;
        blackRgba[3] = 0.0f;
        black->SetRgba(blackRgba);
        black->SetPriority(2);
        black->DrawOn();
        blackSpeed = 128.0f / 180.0f;
        moveStep = MOVE_TITLE_WAIT;
        frame = 0;
        break;
    case MOVE_TITLE_WAIT:
        if (Movie.getStatus() == cMovie::STATUS_PLAYING)
            moveStep = MOVE_TITLE;
        break;
    case MOVE_TITLE:
        Set_bg_mode(1, 0, 0, 0);
        end = 0;
        if (whiteRgba[3] > 0.0f) {
            whiteRgba[3] += whiteSpeed;
            if (whiteRgba[3] < 0.0f)
                whiteRgba[3] = 0.0f;
            white->SetRgba(whiteRgba);
        } else {
            end = 1;
        }
        startRgba[3] += startSpeed;
        if (startRgba[3] > 128.0f) {
            startRgba[3] = 128.0f;
            startSpeed = -startSpeed;
        }
        if (startRgba[3] < 0.0f) {
            startRgba[3] = 0.0f;
            startSpeed = -startSpeed;
        }
        poly[POLY_START]->SetRgba(startRgba);
        if (frame == TITLE_FRAME)
            Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 180, -1.0f);
        /* nobody has pressed start: the screen goes black, then the next movie */
        if (frame > TITLE_FRAME) {
            if (blackRgba[3] < 128.0f) {
                blackRgba[3] += blackSpeed;
                if (blackRgba[3] > 128.0f)
                    blackRgba[3] = 128.0f;
                black->SetRgba(blackRgba);
            } else {
                Movie.stopMovie();
                poly[POLY_TITLE]->DrawOff();
                poly[POLY_START]->DrawOff();
                poly[POLY_COPYRIGHT]->DrawOff();
                poly[POLY_RIGHTS]->DrawOff();
                white->DrawOff();
                moveStep = MOVE_DEMO_REQ;
                Adx.stopAllStream();
            }
        }
        if (Sys.pad[PAD_1].trg & SCE_PADstart) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_START, 0);
            moveStep = MOVE_WIPE;
            wipeLeftXywh[0] = 512.0f;
            wipeLeftXywh[1] = 0.0f;
            wipeLeftXywh[2] = 256.0f;
            wipeLeftXywh[3] = 448.0f;
            poly[POLY_BRUSH_LEFT]->set_XYWH(wipeLeftXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH_LEFT]->SetPriority(2);
            poly[POLY_BRUSH_LEFT]->DrawOn();
            wipeXywh[0] = 768.0f;
            wipeXywh[1] = 0.0f;
            wipeXywh[2] = 512.0f;
            wipeXywh[3] = 448.0f;
            poly[POLY_BRUSH]->set_XYWH(wipeXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH]->SetPriority(2);
            poly[POLY_BRUSH]->DrawOn();
            wipeRightXywh[0] = 1280.0f;
            wipeRightXywh[1] = 0.0f;
            wipeRightXywh[2] = 256.0f;
            wipeRightXywh[3] = 448.0f;
            poly[POLY_BRUSH_RIGHT]->set_XYWH(wipeRightXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH_RIGHT]->SetPriority(2);
            poly[POLY_BRUSH_RIGHT]->DrawOn();
            wipeSpeed = -768.0f / 18.0f;
            if (end != 1)
                white->DrawOff();
        }
        frame++;
        break;
    case MOVE_WIPE:
        if (wipeLeftXywh[0] > -256.0f) {
            wipeLeftXywh[0] += wipeSpeed;
            wipeXywh[0] += wipeSpeed;
            wipeRightXywh[0] += wipeSpeed;
            if (wipeLeftXywh[0] < -256.0f) {
                wipeLeftXywh[0] = -256.0f;
                wipeXywh[0] = 0.0f;
                wipeRightXywh[0] = 512.0f;
            }
            poly[POLY_BRUSH_LEFT]->set_XYWH(wipeLeftXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH]->set_XYWH(wipeXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH_RIGHT]->set_XYWH(wipeRightXywh, NULL, NULL, -1, -1, -1);
            break;
        }
        Movie.stopMovie();
        moveStep = MOVE_MENU_INIT;
        poly[POLY_TITLE]->DrawOff();
        poly[POLY_COPYRIGHT]->DrawOff();
        poly[POLY_RIGHTS]->DrawOff();
        poly[POLY_START]->DrawOff();
        if (Game.isSoftReset == 1)
            Game.ResetIDWork();
        Game.isSoftReset = 0;
        /* fall through */
    case MOVE_MENU_INIT:
        poly[POLY_BACK]->DrawOn();
        itemOld = item = Game.getTitleLastSelectItem();
        poly[POLY_STORY]->DrawOn();
        poly[POLY_FREE]->DrawOn();
        poly[POLY_PLAY_DEMO]->DrawOn();
        poly[POLY_GALLERY]->DrawOn();
        poly[POLY_OPTION]->DrawOn();
        if (Adx.stream[Adx.getChannelByPurpose(cADX::PURPOSE_BGM)].fileNo != STREAM_TITLE)
            Adx.changeStream(cADX::PURPOSE_BGM, STREAM_TITLE, 0, 0, 0, 100, 100.0f, 0.0f);
        wipeLeftXywh[0] = -256.0f;
        wipeLeftXywh[1] = 0.0f;
        wipeLeftXywh[2] = 256.0f;
        wipeLeftXywh[3] = 448.0f;
        poly[POLY_BRUSH_LEFT]->set_XYWH(wipeLeftXywh, NULL, NULL, -1, -1, -1);
        poly[POLY_BRUSH_LEFT]->SetPriority(2);
        poly[POLY_BRUSH_LEFT]->DrawOn();
        wipeXywh[0] = 0.0f;
        wipeXywh[1] = 0.0f;
        wipeXywh[2] = 512.0f;
        wipeXywh[3] = 448.0f;
        poly[POLY_BRUSH]->set_XYWH(wipeXywh, NULL, NULL, -1, -1, -1);
        poly[POLY_BRUSH]->SetPriority(2);
        poly[POLY_BRUSH]->DrawOn();
        wipeRightXywh[0] = 512.0f;
        wipeRightXywh[1] = 0.0f;
        wipeRightXywh[2] = 256.0f;
        wipeRightXywh[3] = 448.0f;
        poly[POLY_BRUSH_RIGHT]->set_XYWH(wipeRightXywh, NULL, NULL, -1, -1, -1);
        poly[POLY_BRUSH_RIGHT]->SetPriority(2);
        poly[POLY_BRUSH_RIGHT]->DrawOn();
        wipeSpeed = -768.0f / 18.0f;
        black->DrawOff();
        moveStep = MOVE_MENU;
        break;
    case MOVE_MENU:
        if (wipeLeftXywh[0] > -1024.0f) {
            wipeLeftXywh[0] += wipeSpeed;
            wipeXywh[0] += wipeSpeed;
            wipeRightXywh[0] += wipeSpeed;
            if (wipeLeftXywh[0] < -1024.0f) {
                wipeLeftXywh[0] = -1024.0f;
                wipeXywh[0] = -1024.0f;
                wipeRightXywh[0] = -1024.0f;
                switch (item) {
                case ITEM_STORY:
                    MPoly.set_Poly(poly[POLY_STORY_CURSOR]);
                    break;
                case ITEM_FREE:
                    MPoly.set_Poly(poly[POLY_FREE_CURSOR]);
                    break;
                case ITEM_PLAY_DEMO:
                    MPoly.set_Poly(poly[POLY_PLAY_DEMO_CURSOR]);
                    break;
                case ITEM_GALLERY:
                    MPoly.set_Poly(poly[POLY_GALLERY_CURSOR]);
                    break;
                case ITEM_OPTION:
                    MPoly.set_Poly(poly[POLY_OPTION_CURSOR]);
                    break;
                }
            }
            poly[POLY_BRUSH_LEFT]->set_XYWH(wipeLeftXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH]->set_XYWH(wipeXywh, NULL, NULL, -1, -1, -1);
            poly[POLY_BRUSH_RIGHT]->set_XYWH(wipeRightXywh, NULL, NULL, -1, -1, -1);
        } else {
            if (item == ITEM_STORY) {
                poly[POLY_STORY_ON]->DrawOn();
                poly[POLY_STORY]->DrawOff();
                if (itemOld != item) {
                    poly[POLY_STORY]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
                    playEffectID(EFFECT_ITEM, xywh, 3, 0);
                    MPoly.set_Poly(poly[POLY_STORY_CURSOR]);
                }
            } else {
                poly[POLY_STORY_ON]->DrawOff();
                poly[POLY_STORY]->DrawOn();
            }
            if (item == ITEM_FREE) {
                poly[POLY_FREE_ON]->DrawOn();
                poly[POLY_FREE]->DrawOff();
                if (itemOld != item) {
                    poly[POLY_FREE]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
                    playEffectID(EFFECT_ITEM, xywh, 3, 0);
                    MPoly.set_Poly(poly[POLY_FREE_CURSOR]);
                }
            } else {
                poly[POLY_FREE_ON]->DrawOff();
                poly[POLY_FREE]->DrawOn();
            }
            if (item == ITEM_PLAY_DEMO) {
                poly[POLY_PLAY_DEMO_ON]->DrawOn();
                poly[POLY_PLAY_DEMO]->DrawOff();
                if (itemOld != item) {
                    poly[POLY_PLAY_DEMO]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
                    playEffectID(EFFECT_ITEM, xywh, 3, 0);
                    MPoly.set_Poly(poly[POLY_PLAY_DEMO_CURSOR]);
                }
            } else {
                poly[POLY_PLAY_DEMO_ON]->DrawOff();
                poly[POLY_PLAY_DEMO]->DrawOn();
            }
            if (item == ITEM_GALLERY) {
                poly[POLY_GALLERY_ON]->DrawOn();
                poly[POLY_GALLERY]->DrawOff();
                if (itemOld != item) {
                    poly[POLY_GALLERY]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
                    playEffectID(EFFECT_ITEM, xywh, 3, 0);
                    MPoly.set_Poly(poly[POLY_GALLERY_CURSOR]);
                }
            } else {
                poly[POLY_GALLERY_ON]->DrawOff();
                poly[POLY_GALLERY]->DrawOn();
            }
            if (item == ITEM_OPTION) {
                poly[POLY_OPTION_ON]->DrawOn();
                poly[POLY_OPTION]->DrawOff();
                if (itemOld != item) {
                    poly[POLY_OPTION]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
                    playEffectID(EFFECT_ITEM, xywh, 3, 0);
                    MPoly.set_Poly(poly[POLY_OPTION_CURSOR]);
                }
            } else {
                poly[POLY_OPTION_ON]->DrawOff();
                poly[POLY_OPTION]->DrawOn();
            }
            if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH)) {
                end = 0;
                switch (item) {
                case ITEM_STORY:
                    Game.gameMode = cGame::GAME_MODE_STORY;
                    Game.set_routine_1_next(cGame::R1_PLAYER_SELECT);
                    end = 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    moveStep = MOVE_END;
                    Game.playerId[0] = Game.playerId[1] = Game.ConvertPLID(0);
                    Game.storyCursor = 0;
                    break;
                case ITEM_FREE:
                    Game.gameMode = cGame::GAME_MODE_FREE;
                    Game.set_routine_1_next(cGame::R1_PLAYER_SELECT);
                    end = 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    moveStep = MOVE_END;
                    Game.playerId[0] = Game.playerId[1] = Game.ConvertPLID(0);
                    Game.freeCursor = 0;
                    break;
                case ITEM_PLAY_DEMO:
                    Game.gameMode = cGame::GAME_MODE_NONE;
                    end = 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    moveStep = MOVE_PLAY_DEMO_REQ;
                    break;
                case ITEM_GALLERY:
                    Game.gameMode = cGame::GAME_MODE_NONE;
                    Game.set_routine_1_next(cGame::R1_GALLERY);
                    end = 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    moveStep = MOVE_END;
                    break;
                case ITEM_OPTION:
                    Game.gameMode = cGame::GAME_MODE_NONE;
                    Game.set_routine_1_next(cGame::R1_OPTION);
                    Game.optionLine = 0;
                    end = 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    moveStep = MOVE_END;
                    break;
                }
                if (end == 1) {
                    blackRgba[0] = 0.0f;
                    blackRgba[1] = 0.0f;
                    blackRgba[2] = 0.0f;
                    blackRgba[3] = 0.0f;
                    black->SetRgba(blackRgba);
                    black->SetPriority(2);
                    black->DrawOn();
                    blackSpeed = 128.0f / 6.0f;
                    Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, 6, -1.0f);
                    break;
                }
            }
            itemOld = item;
            if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_REPEAT_SLOW)) {
                if (item > 0) {
                    item--;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                } else {
                    item = ITEM_MAX - 1;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
            }
            if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_REPEAT_SLOW)) {
                if (item < ITEM_MAX - 1) {
                    item++;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                } else {
                    item = 0;
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
                }
            }
        }
        break;
    case MOVE_END:
        if (blackRgba[3] < 128.0f) {
            blackRgba[3] += blackSpeed;
            if (blackRgba[3] > 128.0f)
                blackRgba[3] = 128.0f;
            black->SetRgba(blackRgba);
        } else {
            deleteEffectID(EFFECT_ITEM, 0);
            if (!Movie.isAlive()) {
                Game.setTitleLastSelectItem(item);
                MPoly.end_Poly();
                step = STEP_RELEASE;
            }
        }
        break;
    case MOVE_PLAY_DEMO_REQ:
        if (blackRgba[3] < 128.0f) {
            blackRgba[3] += blackSpeed;
            if (blackRgba[3] > 128.0f)
                blackRgba[3] = 128.0f;
            black->SetRgba(blackRgba);
        } else {
            deleteEffectID(EFFECT_ITEM, 0);
            if (!Movie.isAlive()) {
                Game.setTitleLastSelectItem(item);
                poly[POLY_BACK]->DrawOff();
                poly[POLY_STORY]->DrawOff();
                poly[POLY_STORY_ON]->DrawOff();
                poly[POLY_FREE]->DrawOff();
                poly[POLY_FREE_ON]->DrawOff();
                poly[POLY_GALLERY]->DrawOff();
                poly[POLY_GALLERY_ON]->DrawOff();
                poly[POLY_OPTION]->DrawOff();
                poly[POLY_OPTION_ON]->DrawOff();
                poly[POLY_TITLE]->DrawOff();
                poly[POLY_START]->DrawOff();
                poly[POLY_COPYRIGHT]->DrawOff();
                poly[POLY_BRUSH_LEFT]->DrawOff();
                poly[POLY_BRUSH]->DrawOff();
                poly[POLY_BRUSH_RIGHT]->DrawOff();
                poly[POLY_RIGHTS]->DrawOff();
                poly[POLY_STORY_CURSOR]->DrawOff();
                poly[POLY_FREE_CURSOR]->DrawOff();
                poly[POLY_GALLERY_CURSOR]->DrawOff();
                poly[POLY_OPTION_CURSOR]->DrawOff();
                poly[POLY_PLAY_DEMO]->DrawOff();
                poly[POLY_PLAY_DEMO_ON]->DrawOff();
                poly[POLY_PLAY_DEMO_CURSOR]->DrawOff();
                Movie.reqFullScreenTextureMovie(MOVIE_PLAY, 0);
                moveStep = MOVE_PLAY_DEMO;
            }
        }
        break;
    case MOVE_PLAY_DEMO:
        status = Movie.getStatus();
        if (status == cMovie::STATUS_NONE) {
            moveStep = MOVE_PLAY_DEMO_END;
        } else if (status == cMovie::STATUS_PLAYING) {
            black->DrawOff();
            Set_bg_mode(1, 0, 0, 0);
            if (Sys.pad[PAD_1].trg & SCE_PADstart) {
                Movie.stopMovie();
                moveStep = MOVE_PLAY_DEMO_END;
            }
        }
        break;
    case MOVE_PLAY_DEMO_END:
        moveStep = MOVE_MENU_INIT;
        break;
    }
    MPoly.move_Poly();
    poly[POLY_BACK]->update();
    poly[POLY_STORY]->update();
    poly[POLY_STORY_ON]->update();
    poly[POLY_FREE]->update();
    poly[POLY_FREE_ON]->update();
    poly[POLY_GALLERY]->update();
    poly[POLY_GALLERY_ON]->update();
    poly[POLY_OPTION]->update();
    poly[POLY_OPTION_ON]->update();
    poly[POLY_TITLE]->update();
    poly[POLY_START]->update();
    poly[POLY_COPYRIGHT]->update();
    poly[POLY_BRUSH_LEFT]->update();
    poly[POLY_BRUSH]->update();
    poly[POLY_BRUSH_RIGHT]->update();
    poly[POLY_RIGHTS]->update();
    poly[POLY_STORY_CURSOR]->update();
    poly[POLY_FREE_CURSOR]->update();
    poly[POLY_GALLERY_CURSOR]->update();
    poly[POLY_OPTION_CURSOR]->update();
    poly[POLY_PLAY_DEMO]->update();
    poly[POLY_PLAY_DEMO_ON]->update();
    poly[POLY_PLAY_DEMO_CURSOR]->update();
    white->update();
    black->update();
}
