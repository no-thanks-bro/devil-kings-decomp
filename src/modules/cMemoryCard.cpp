/* The screen that saves and loads. Every frame execute() runs two state machines, one after the other:

   1. The menu, move(): `mode` (cMemoryCard::MODE, from Game.memoryCardMode) says why the screen is open and so which function runs:
      AfterResult(), AfterEnding(), OptionLoad(), AutoLoad() or UnlockPlayer(). `modeStep` is the state of that function (SAVE_..., LOAD_...,
      AUTO_LOAD_..., UNLOCK_...), `subStep` the state within SAVE_ANSWER, LOAD_ANSWER and SAVE_RUN. Only the menu sets these three.
   2. The access to the card, appExecute(): the function in appWork.exec, execSave() or execLoad(), with its own appWork.step. The menu starts it with
      setExec(). It passes the request to the library (mc.h); checkSave() or checkLoad() turn the library's status into a text and pass the buttons on.

   The access answers with global variables: mc_system_processing = 1 when it is finished, exit_status how it ended (the menu continues according to it),
   save_status and load_status whether the data was really saved or loaded, disp_next = 1 while "Next" has to be shown.

   mcwk belongs to a third part that is not in use, a check of the card before it is written or read: only execFirstCheck() and execWaitCard() set
   mcwk.status, and no state is reached that starts them. So it stays MC_IDLE, and mcwk.menuStep stays MENU_MAIN. */
#include "cMemoryCard.h"
#include "SSWkMemoryCard.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cIdPoly4G.h"
#include "cIdPoly4GT.h"
#include "cIdStrManager.h"
#include "cMemory.h"
#include "cOption.h"
#include "cPlCtrl.h"
#include "cSndSE.h"
#include "cTitle.h"
#include "cVram.h"
#include "global.h"
#include "libc.h"
#include "libcdvd.h"
#include "libpad.h"
#include "main_sub.h"
#include "mc.h"
#include "mcapp.h"
#include "pad.h"
#include "sifdev.h"
#include "stdio.h"
#include "sub_draw.h"
#include "sub_id.h"

#define SOURCE_FILE "D:/muhon/prog/cMemoryCard.cpp"

/* File numbers and sounds */
enum
{
    FILE_MEMORY_CARD_ID = 0x12D,
    FILE_MEMORY_CARD_MSG = 0x4C6,
    FILE_MEMORY_CARD_REPLACE = 0x4C7,
    FILE_MEMORY_CARD_FONT = 0x4C8,
    FILE_MEMORY_CARD_ASCII = 0x4C9,
    FILE_MEMORY_CARD_TEX = 0x4CA,
    TEX_NUMBER = 0x23,
    SE_OK_TITLE = 34 /* the sound of cTitle */
};

/* The texts in the file */
enum TEXT
{
    TEXT_CHECKING = 0x00,
    TEXT_NO_CARD_START = 0x01,
    TEXT_NO_DATA_START = 0x02,
    TEXT_NO_SPACE_START = 0x03,
    TEXT_LOAD_FAILED_START = 0x04,
    TEXT_SAVE = 0x0A,
    TEXT_OVERWRITE = 0x0B,
    TEXT_SAVING = 0x0C,
    TEXT_SAVE_OK = 0x0D,
    TEXT_SAVE_FAILED = 0x0E,
    TEXT_NO_CARD = 0x0F,
    TEXT_NO_SPACE = 0x11,
    TEXT_BROKEN = 0x12,
    TEXT_CREATE = 0x13,
    TEXT_NO_FORMAT = 0x14,
    TEXT_FORMATTING = 0x15,
    TEXT_FORMAT_FAILED = 0x17,
    TEXT_QUIT_SAVE = 0x18,
    TEXT_SAVE_CLEAR = 0x19,
    TEXT_CLEAR_NOT_SAVED = 0x1A,
    TEXT_SAVE_GAME = 0x1B,
    TEXT_NOT_SAVED = 0x1D,
    TEXT_LOAD = 0x1E,
    TEXT_LOADING = 0x1F,
    TEXT_LOAD_OK = 0x20,
    TEXT_LOAD_FAILED = 0x22,
    TEXT_NO_DATA = 0x23,
    TEXT_LOAD_FAILED_BROKEN = 0x24,
    TEXT_AUTO_LOAD_FAILED = 0x25,
    TEXT_NEXT = 0x26,
    TEXT_YES_NO = 0x29,
    TEXT_UNLOCK_RANMARU = 0x32,
    TEXT_UNLOCK_ITSUKI = 0x33,
    TEXT_UNLOCK_SASUKE = 0x34,
    TEXT_UNLOCK_TADAKATSU = 0x36,
    TEXT_UNLOCK_XAVIER = 0x3B,
    TEXT_UNLOCK_KENSHIN = 0x3E
};

/* The indices in ss_w[], the rows of memory_card_poly_data */
enum WORK_NO
{
    WORK_CURSOR = 0,
    WORK_NEXT_CURSOR = 1,
    WORK_FRAME = 2, /* frame around the message; nothing shows it */
    WORK_MESSAGE = 3,
    WORK_YES_NO = 4,
    WORK_NEXT = 5,
    WORK_NUM = 10
};

/* The two answers to a question: menu_cursor[] and APP_WORK::cursor */
enum MENU_CURSOR
{
    CURSOR_YES = 0,
    CURSOR_NO = 1
};

/* The unused check of the card, see above. Only isQuiet still changes, but it is 0 again before a text is set. */
struct MC_MENU_WORK
{
    enum MENU_STEP
    {
        MENU_MAIN = 0,
        MENU_WAIT_CARD = 1, /* there was no card: WaitSlotCard() */
        MENU_QUIT = 2       /* the player does not insert one: AskExitMC() */
    };

    u8 step;     /* 0x00 */
    u8 field_0x01; /* 0x01: only set to 0 */
    u8 field_0x02; /* 0x02: only set to 1 */
    u8 field_0x03; /* 0x03: not used */
    u8 request;  /* 0x04: 1 = nextStep is new */
    u8 nextStep; /* 0x05 */
    u8 isQuiet;  /* 0x06: 1 = the text stays as it is */
    u32 status;  /* 0x08: mcGetStatus() during the check of the card */
    u8 menuStep; /* 0x0C: MENU_STEP */
    u8 field_0x0d[3]; /* 0x0D: not used */
    u8 isPulled; /* 0x10: the card was removed */
    u8 field_0x11[3]; /* 0x11: not used */
    u8 field_0x14; /* 0x14: only set to 1, when there is no card */
    u8 field_0x15; /* 0x15: only set to 1, when there is no card */
    u8 field_0x16[0xA]; /* 0x16: not used */
    /* size 0x20 */
};

/* exit_status: how saving and loading ended */
enum EXIT_STATUS
{
    EXIT_OK = 1,
    EXIT_ERROR = 2,         /* also: no card when the options load */
    EXIT_LOAD_ERROR = 3,
    EXIT_CANCEL = 4,        /* nothing was saved: the answer was no, or there is no card or no space, or the file is broken */
    EXIT_NO_CARD = 6,       /* this and the next one only when the game starts */
    EXIT_NO_DATA_START = 7,
    EXIT_NO_DATA = 8,
    EXIT_BROKEN = 9,
    EXIT_NO_SPACE = 0x63
};

/* checkLoad(), checkSave(), firstCheckSub() */
enum CHECK_RESULT
{
    CHECK_BUSY = 0,
    CHECK_END = 1,
    CHECK_END_TEXT = 2 /* its text is still shown */
};

/* save_status, load_status: was it really saved or loaded? */
enum
{
    RESULT_NONE = 0,
    RESULT_OK = 1,
    RESULT_ERROR = 2
};

/* modeStep: the states of the functions that ask, save and load; MODE_STEP_END = finished */
enum
{
    /* UnlockPlayer() */
    UNLOCK_FIND = 0,
    UNLOCK_FIRST = 1, /* shows the text; each of the next states waits for the button */
    UNLOCK_WAIT_1 = 2,
    UNLOCK_WAIT_2 = 3,
    UNLOCK_WAIT_3 = 4,
    /* AskExitMC() */
    ASK_EXIT_START = 0,
    ASK_EXIT_ANSWER = 1,
    /* WaitSlotCard() */
    SLOT_EMPTY = 0,
    SLOT_CARD = 1,
    /* AfterResult(), AfterEnding() */
    SAVE_ASK = 0,
    SAVE_ANSWER = 1,
    SAVE_RUN = 2,
    /* AutoLoad() */
    AUTO_LOAD_INIT = 0,
    AUTO_LOAD_START = 1,
    AUTO_LOAD_RUN = 2,
    AUTO_LOAD_ANSWER = 3, /* continue without a save file? */
    AUTO_LOAD_NEXT = 5,   /* never reached */
    /* OptionLoad() */
    LOAD_ASK = 0,
    LOAD_ANSWER = 1,
    LOAD_START = 2,
    LOAD_RUN = 3,
    LOAD_QUIT = 4, /* continue without it? Never reached: its two exit_status come only with MODE_AUTO_LOAD */
    LOAD_NEXT = 5, /* shows a text until the button is pressed */
    MODE_STEP_END = 0x63
};

/* subStep */
enum
{
    /* of SAVE_ANSWER and LOAD_ANSWER: which question is asked */
    QUESTION_FIRST = 0,
    QUESTION_QUIT = 1, /* really not save? */
    /* of SAVE_RUN */
    SAVE_RUN_START = 0,
    SAVE_RUN_WAIT_IDLE = 1,
    SAVE_RUN_REQUEST = 2,
    SAVE_RUN_WAIT = 3,
    SAVE_RUN_QUIT = 4,  /* asks whether to stop */
    SAVE_RUN_ERROR = 5  /* shows a text until the button is pressed */
};

enum { ICON_SIZE = 0x1D258, ICON_SYS_SIZE = 0x3C4 };

/* The files on the card */
enum
{
    CARD_FILE_SAVE = 0,
    CARD_FILE_ICON_0 = 1,
    CARD_FILE_ICON_1 = 2,
    CARD_FILE_ICON_2 = 3,
    CARD_FILE_ICON_SYS = 4
};

/* APP_WORK::step of the functions that run as APP_WORK::exec; every later value (`default`) is the end */
enum
{
    EXEC_START = 0,
    EXEC_RUN = 1
};

/* Frames */
enum
{
    UNLOCK_TIME = 30, /* the shortest time that a text about a new character is shown */
    AUTO_LOAD_WAIT = 180
};

static u8 *icon0 = NULL;
static u8 *icon1 = NULL;
static u8 *icon2 = NULL;

/* When the layers begin to move: out, in */
u16 MC_MoveBGTimeData[2][9] = { 0 };

/* Positions of the cursor: at "Yes", "No" and "Next" */
f32 MC_Menu1CursorData[3][2] = {
    { 208.0f, 294.0f },
    { 296.0f, 294.0f },
    { 388.0f, 360.0f }
};

/* PLAYER_STATUS::defeatedLordFlag at the start */
int HistoryMaskData[PLAYER_MAX] = {
    0x4499, 0x0002, 0x0224, 0x4499, 0x4499, 0x0224, 0x8040, 0x4499,
    0x0100, 0x0224, 0x4499, 0x0800, 0x1000, 0x22000, 0x4499, 0x8040
};

/* The number of territories with which each character starts */
u8 FirstCountryNum[PLAYER_MAX] = { 3, 1, 2, 3, 3, 2, 1, 3, 1, 2, 3, 1, 1, 1, 3, 1 };

SSWk ss_w[WORK_NUM];
JOY_WORK my_joy;
static u8 iconSys[ICON_SYS_SIZE] __attribute__((aligned(64)));
u8 exit_status;
u8 disp_next; /* 1 = "Next" is shown */
u8 mc_system_processing; /* 1 = saving or loading is finished, see exit_status */
int menu_cursor[2]; /* MENU_CURSOR: the selected answer, and the one of the previous frame */
u8 cursor_move;
u8 load_status;
u8 save_status;
MC_MENU_WORK mcwk;
u16 m_ss_key_buff; /* the buttons of this frame; the arrow buttons repeat while they are held */
u8 mc_auto_rno; /* 1 = mc_auto_timer runs */
u8 mc_auto_GO; /* 1 = continues without a button */
s16 mc_auto_timer;
u8 SE_request;
u32 SE_code;
APP_WORK appWork;

static inline void setSystemProcessing(u8 isEnd) { mc_system_processing = isEnd; }
static void setupFiles();
static void setExec(void (*exec)(void));
static void execFirstCheck();
static void execWaitCard();
static void readIconSys();
static void readIcons();
static void setupSaveData(int dataNo);
static void execSave();
static void execLoad();
static void inputYesNo();
static int checkLoad();
static int checkSave();
static void dispYesNo();
static void resetPlayerData(u16);

cMemoryCard::cMemoryCard() : step(STEP_INIT)
{
}

cMemoryCard::~cMemoryCard()
{
}

int cMemoryCard::execute()
{
    int end = 0;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    ss_auto_repeat();
    answer = ANSWER_NONE;
    if (step != STEP_INIT) {
        msgManager.startMsg();
        grIdStrManager->InitFrame();
        setMsgMargin(&msgManager, -2.0f, 2.0f);
    }
    BG_Control();
    switch (step) {
    case STEP_INIT:
        init();
        break;
    case STEP_MAIN:
        main();
        break;
    case STEP_EXIT:
        exit();
        break;
    case STEP_RELEASE:
        release();
        if (blackOut.state == SSBlackOut::STATE_END)
            end = 1;
        else
            end = 0;
        break;
    }
    if (SE_request == 1)
        SndSE.seReq2D(Game.get_core0BankNo(), SE_code, 0);
    SE_request = 0;
    appExecute();
    BlackOut();
    menu_cursor[1] = menu_cursor[0];
    return end;
}

/* Loads the screen and creates an image for each part; Game.memoryCardMode (MODE_...) says why the screen was opened. */
void cMemoryCard::init()
{
    VEC xywh;
    s16 i;
    SSWk *wk;
    cMsgManager *msg;

    blackOut.step = SSBlackOut::STEP_INIT;
    blackOut.kind = SSBlackOut::KIND_BRIGHT;
    blackOut.state = SSBlackOut::STATE_WAIT;
    disp_next = 0;
    mode = Game.memoryCardMode;
    MC_access_type = Game.memoryCardMode;
    icon0 = (u8 *)Memory.allocHeap(ICON_SIZE, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 418);
    icon1 = (u8 *)Memory.allocHeap(ICON_SIZE, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 419);
    icon2 = (u8 *)Memory.allocHeap(ICON_SIZE, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 420);
    appInitialize();
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    Sys.work = Sys.workNow;
    memset(&mcwk, 0, sizeof(mcwk));
    isNoSave = 1;
    existStep = 0;
    field_0x116d = 0;
    ss_w_setup_init_data();
    step = STEP_MAIN;
    cVram_work.initIDMap();
    texManager.clear();
    for (i = 0; i < WORK_NUM; i++) {
        if (ss_w[i].use == 1) {
            switch (ss_w[i].polyKind) {
            case SS_POLY_4F:
                poly4F[ss_w[i].polyNo] = grIdDrawManager->ReqIdPoly4F();
                break;
            case SS_POLY_4FT:
                poly4FT[ss_w[i].polyNo] = grIdDrawManager->ReqIdPoly4FT();
                break;
            case SS_POLY_4G:
                poly4G[ss_w[i].polyNo] = grIdDrawManager->ReqIdPoly4G();
                break;
            case SS_POLY_4GT:
                poly4GT[ss_w[i].polyNo] = grIdDrawManager->ReqIdPoly4GT();
                break;
            }
        } else {
            break;
        }
    }
    loadId.load(FILE_MEMORY_CARD_ID);
    texManager.init(loadId.getTexHeader()->num);
    loadId.settingTexManager(&texManager, true);
    wk = ss_w;
    for (i = 0; i < WORK_NUM; i++) {
        if (wk->use == 1) {
            switch (wk->polyKind) {
            case SS_POLY_MSG:
            case SS_POLY_MSG_2:
            case SS_POLY_MSG_3:
                break;
            default:
                ss_w_SetTex(wk);
                ss_w_Poly(loadId, wk);
                ss_w_update(wk->polyKind, wk->polyNo);
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                ss_w_get_XYWH(wk, xywh);
                wk->pos.x = xywh[0];
                wk->pos.y = xywh[1];
                wk->imageW = xywh[2];
                wk->imageH = xywh[3];
                break;
            }
        } else {
            break;
        }
        wk++;
    }
    msg = &msgManager;
    msg->init(0);
    msg->priority = 1;
    msg->loadTex(FILE_MEMORY_CARD_TEX, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                 cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(FILE_MEMORY_CARD_MSG, FILE_MEMORY_CARD_REPLACE, FILE_MEMORY_CARD_FONT, FILE_MEMORY_CARD_ASCII);
    for (i = 0; i < 2; i++)
        menu_cursor[i] = 0;
    blackOut.state = SSBlackOut::STATE_START;
}

void cMemoryCard::main()
{
    commonMove();
    move();
}

/* The menu: runs the function for the mode. */
void cMemoryCard::move()
{
    switch (mode) {
    case MODE_RESULT:
    case MODE_OPTION_SAVE:
        switch (mcwk.menuStep) {
        case MC_MENU_WORK::MENU_MAIN:
            AfterResult();
            if (isNoSave == 0) {
                switch (mcwk.status) {
                case MC_NO_CARD_ASK:
                    mcwk.menuStep = MC_MENU_WORK::MENU_WAIT_CARD;
                    modeStep = 0;
                    subStep = 0;
                    mcwk.isQuiet = 1;
                    setExec(execFirstCheck);
                    break;
                case MC_NO_SPACE_ASK:
                case MC_CARD_OK:
                case MC_NO_SAVE_FILE_ASK:
                case MC_BROKEN_SYSTEM_ASK:
                    break;
                }
            }
            break;
        case MC_MENU_WORK::MENU_WAIT_CARD: /* never reached, and neither is MENU_QUIT */
            if (WaitSlotCard()) {
                mcwk.menuStep = MC_MENU_WORK::MENU_MAIN;
                modeStep = 0;
                subStep = 0;
                appWork.exec = NULL;
            }
            break;
        case MC_MENU_WORK::MENU_QUIT:
            if (AskExitMC()) {
                step = STEP_EXIT;
                mode = MODE_RESULT; /* for exit() */
                modeStep = 0;
                subStep = 0;
                appWork.exec = NULL;
            }
            break;
        }
        CheckDispNext();
        break;
    case MODE_UNLOCK:
        if (UnlockPlayer()) {
            Game.memoryCardMode = MODE_ENDING;
            mode = MODE_ENDING;
            modeStep = 0;
            subStep = 0;
        }
        break;
    case MODE_ENDING:
        switch (mcwk.menuStep) {
        case MC_MENU_WORK::MENU_MAIN:
            AfterEnding();
            if (isNoSave == 0) {
                switch (mcwk.status) {
                case MC_NO_CARD_ASK:
                    mcwk.menuStep = MC_MENU_WORK::MENU_WAIT_CARD;
                    modeStep = 0;
                    subStep = 0;
                    mcwk.isQuiet = 1;
                    setExec(execFirstCheck);
                    break;
                case MC_NO_SPACE_ASK:
                case MC_CARD_OK:
                case MC_NO_SAVE_FILE_ASK:
                case MC_BROKEN_SYSTEM_ASK:
                    break;
                }
            }
            break;
        case MC_MENU_WORK::MENU_WAIT_CARD: /* never reached, and neither is MENU_QUIT */
            if (WaitSlotCard()) {
                mcwk.menuStep = MC_MENU_WORK::MENU_MAIN;
                modeStep = 0;
                subStep = 0;
                appWork.exec = NULL;
            }
            break;
        case MC_MENU_WORK::MENU_QUIT:
            if (AskExitMC()) {
                step = STEP_EXIT;
                mode = MODE_RESULT; /* for exit() */
                modeStep = 0;
                subStep = 0;
                appWork.exec = NULL;
            }
            break;
        }
        CheckDispNext();
        break;
    case MODE_OPTION_LOAD:
        OptionLoad();
        CheckDispNext();
        break;
    case MODE_AUTO_LOAD:
        AutoLoad();
        CheckDispNext();
        break;
    }
    move_ss_work();
    if (appWork.status & MC_WAIT_YES_NO) {
        DispYESorNO();
        SetupMCMessage(MESSAGE_NEXT_OFF);
    }
    disp_next = 0;
}

/* Shows "Next" if the function of the mode, or the access to the card in the last frame, has set disp_next. */
void cMemoryCard::CheckDispNext()
{
    if (disp_next == 1)
        SetupMCMessage(MESSAGE_NEXT_ON);
    else
        SetupMCMessage(MESSAGE_NEXT_OFF);
}

/* The bits of GAME_SAVE_DATA::usablePlayer: the positions in the choice of a character, see cGame::ConvertPLID() */
enum
{
    USABLE_START = 0x3F, /* the first six */
    USABLE_KENSHIN = 1 << 6,
    USABLE_SASUKE = 1 << 7,
    USABLE_RANMARU = 1 << 8,
    USABLE_ITSUKI = 1 << 9,
    USABLE_XAVIER = 1 << 10,
    USABLE_TADAKATSU = 1 << 11
};

/* MODE_UNLOCK: unlocks the character that comes with this victory and shows the text about him. 1 = all texts were shown. */
int cMemoryCard::UnlockPlayer()
{
    switch (modeStep) {
    case UNLOCK_FIND:
        modeStep++;
        unlockMsg[0] = -1;
        unlockMsg[1] = -1;
        unlockMsg[2] = -1;
        switch (Game.selectPlayerNo) {
        case LORD_MASAMUNE:
            if (!(Game.data.usablePlayer & USABLE_ITSUKI)) {
                Game.data.usablePlayer |= USABLE_ITSUKI;
                unlockMsg[0] = TEXT_UNLOCK_ITSUKI;
            }
            break;
        case LORD_YUKIMURA:
            if (!(Game.data.usablePlayer & USABLE_TADAKATSU)) {
                Game.data.usablePlayer |= USABLE_TADAKATSU;
                unlockMsg[0] = TEXT_UNLOCK_TADAKATSU;
            }
            break;
        case LORD_NOBUNAGA:
            if (!(Game.data.usablePlayer & USABLE_RANMARU)) {
                Game.data.usablePlayer |= USABLE_RANMARU;
                unlockMsg[0] = TEXT_UNLOCK_RANMARU;
            }
            break;
        case LORD_SHINGEN:
            if (!(Game.data.usablePlayer & USABLE_SASUKE)) {
                Game.data.usablePlayer |= USABLE_SASUKE;
                unlockMsg[0] = TEXT_UNLOCK_SASUKE;
            }
            break;
        case LORD_NOUHIME:
            if (!(Game.data.usablePlayer & USABLE_XAVIER)) {
                Game.data.usablePlayer |= USABLE_XAVIER;
                unlockMsg[0] = TEXT_UNLOCK_XAVIER;
            }
            break;
        case LORD_KASUGA:
            if (!(Game.data.usablePlayer & USABLE_KENSHIN)) {
                Game.data.usablePlayer |= USABLE_KENSHIN;
                unlockMsg[0] = TEXT_UNLOCK_KENSHIN;
            }
            break;
        case LORD_IMAGAWA:
            break;
        }
        /* fall through */
    case UNLOCK_FIRST:
        if (unlockMsg[0] == -1)
            return 1;
        unlockTimer = UNLOCK_TIME;
        modeStep++;
        ss_w[WORK_MESSAGE].action = SS_ON;
        ss_w[WORK_MESSAGE].dataNo = unlockMsg[0];
        SetupMCMessage(MESSAGE_NEXT_ON);
        break;
    case UNLOCK_WAIT_1: /* until the button is pressed; then the second text, if there is one */
        if (--unlockTimer <= 0) {
            unlockTimer = 0;
            if (my_joy.trg & SCE_PADRdown) {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
                if (unlockMsg[1] == -1)
                    return 1;
                unlockTimer = UNLOCK_TIME;
                modeStep++;
                ss_w[WORK_MESSAGE].action = SS_ON;
                ss_w[WORK_MESSAGE].dataNo = unlockMsg[1];
            }
        }
        break;
    case UNLOCK_WAIT_2: /* the same for the third text. Never reached: one victory unlocks one character */
        if (--unlockTimer <= 0) {
            unlockTimer = 0;
            if (my_joy.trg & SCE_PADRdown) {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
                if (unlockMsg[2] == -1)
                    return 1;
                unlockTimer = UNLOCK_TIME;
                modeStep++;
                ss_w[WORK_MESSAGE].action = SS_ON;
                ss_w[WORK_MESSAGE].dataNo = unlockMsg[2];
            }
        }
        break;
    case UNLOCK_WAIT_3:
        if (--unlockTimer <= 0) {
            unlockTimer = 0;
            if (my_joy.trg & SCE_PADRdown) {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* Nobody calls it. 1 = every character but Tadakatsu has won the war. */
int cMemoryCard::CheckAllClear()
{
    if (Game.data.usablePlayer & (1 << LORD_TADAKATSU)) /* never set: the bit that unlocks him is USABLE_TADAKATSU */
        return 0;
    for (s16 i = 0; i < PLAYER_MAX; i++) {
        if (i != LORD_TADAKATSU && !Game.CheckEndingData(i, ENDING_ANY))
            return 0;
    }
    return 1;
}

/* Asks whether to continue without saving. 1 = yes. Never called: MENU_QUIT is not reached. */
int cMemoryCard::AskExitMC()
{
    switch (modeStep) {
    case ASK_EXIT_START:
        modeStep++;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_NO;
        SetupMCMessage(MESSAGE_QUIT_SAVE);
        break;
    case ASK_EXIT_ANSWER:
        select_YES_or_NO();
        if (answer == ANSWER_YES)
            return 1;
        break;
    }
    return 0;
}

/* Waits until a card is inserted. 1 = it is there. Never called: MENU_WAIT_CARD is not reached. */
int cMemoryCard::WaitSlotCard()
{
    switch (modeStep) {
    case SLOT_EMPTY:
        switch (mcwk.status) {
        case MC_IDLE:
            modeStep = SLOT_CARD; /* a card was inserted; it is checked again */
            mcwk.isQuiet = 0;
            setExec(execWaitCard);
            break;
        case MC_NO_CARD_ASK:
            if (my_joy.trg & SCE_PADRdown) {
                mcwk.menuStep = MC_MENU_WORK::MENU_QUIT;
                modeStep = SLOT_EMPTY;
                subStep = 0;
                subStep2 = 0;
                appWork.exec = NULL;
            }
            break;
        }
        break;
    case SLOT_CARD:
        if (mcwk.status == MC_IDLE)
            return 1;
        break;
    }
    return 0;
}

/* MODE_RESULT and MODE_OPTION_SAVE: asks, saves, and sets which part of the game follows. */
void cMemoryCard::AfterResult()
{
    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (modeStep) {
    case SAVE_ASK:
        modeStep = SAVE_ANSWER;
        subStep = QUESTION_FIRST;
        subStep2 = 0;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_NO;
        SetupMCMessage(MESSAGE_SAVE_GAME);
        SetupMCMessage(MESSAGE_CURSOR_ON);
        break;
    case SAVE_ANSWER:
        select_YES_or_NO();
        switch (answer) {
        case ANSWER_YES:
            switch (subStep) {
            case QUESTION_FIRST:
                modeStep++;
                subStep = SAVE_RUN_START;
                subStep2 = 0;
                isNoSave = 0;
                mcwk.isQuiet = 0;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            case QUESTION_QUIT:
                modeStep = MODE_STEP_END;
                isNoSave = 1;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            }
            break;
        case ANSWER_NO:
            switch (subStep) {
            case QUESTION_FIRST:
                subStep = QUESTION_QUIT;
                subStep2 = 0;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_QUIT_SAVE);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            case QUESTION_QUIT: /* back to the first question */
                modeStep = SAVE_ASK;
                subStep = QUESTION_FIRST;
                subStep2 = 0;
                break;
            }
            break;
        }
        break;
    case SAVE_RUN:
        switch (subStep) {
        case SAVE_RUN_START:
            subStep++;
            /* fall through */
        case SAVE_RUN_WAIT_IDLE: /* until the check of the card is finished; there is none, so it continues at once */
            if (mcwk.status == MC_IDLE) {
                subStep++;
                mcwk.isQuiet = 1;
            }
            break;
        case SAVE_RUN_REQUEST:
            subStep++;
            mcwk.isQuiet = 0;
            answer = ANSWER_NONE;
            menu_cursor[0] = CURSOR_NO;
            mc_system_processing = 0;
            setExec(execSave);
            break;
        case SAVE_RUN_WAIT: /* execSave() works and shows its texts; continues according to how it ended */
            if (mc_system_processing == 1) {
                switch (exit_status) {
                case EXIT_CANCEL:
                    subStep++;
                    answer = ANSWER_NONE;
                    menu_cursor[1] = CURSOR_NO;
                    menu_cursor[0] = CURSOR_NO;
                    SetupMCMessage(MESSAGE_QUIT_SAVE);
                    break;
                case EXIT_ERROR:
                    subStep = SAVE_RUN_ERROR;
                    SetupMCMessage(MESSAGE_NEXT_ON);
                    break;
                default: /* EXIT_OK */
                    modeStep = MODE_STEP_END;
                    break;
                }
            }
            break;
        case SAVE_RUN_QUIT:
            select_YES_or_NO();
            switch (answer) {
            case ANSWER_YES:
                modeStep = MODE_STEP_END;
                break;
            case ANSWER_NO:
                modeStep = SAVE_ASK;
                subStep = QUESTION_FIRST;
                subStep2 = 0;
                break;
            }
            break;
        case SAVE_RUN_ERROR:
            disp_next = 1;
            SetupMCMessage(MESSAGE_NEXT_ON);
            if (my_joy.trg & SCE_PADRdown) {
                answer = ANSWER_YES;
                subStep = SAVE_RUN_QUIT;
                SetupMCMessage(MESSAGE_NEXT_OFF);
                disp_next = 0;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                menu_cursor[1] = CURSOR_NO;
                SetupMCMessage(MESSAGE_QUIT_SAVE);
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
            }
            break;
        }
        break;
    case MODE_STEP_END: /* sets the part of the game that follows */
        step = STEP_EXIT;
        mode = MODE_RESULT; /* for exit() */
        modeStep = 0;
        subStep = 0;
        if (Game.gameMode == cGame::GAME_MODE_FREE) {
            Game.routine_1_next = cGame::R1_PLAYER_SELECT;
            Game.freeLevel[Game.selectPlayerNo] = SELECT_PLAYER.level;
            Game.freeExp[Game.selectPlayerNo] = SELECT_PLAYER.exp;
            if (save_status == RESULT_OK)
                Game.freeLevel[Game.selectPlayerNo] = FREE_LEVEL_STORY;
        } else if (Game.memoryCardMode == MODE_RESULT) {
            Game.routine_1_next = cGame::R1_STAGE_SELECT;
            if (Game.countryStays == 1) {
                Game.stageSelectStart = cGame::START_AFTER_DEFENCE;
            } else {
                switch (SELECT_PLAYER.extraStage) {
                case STAGE_HONNOUJI_A:
                    Game.stageSelectStart = cGame::START_HONNOUJI;
                    break;
                case STAGE_HONNOUJI_B:
                    Game.stageSelectStart = cGame::START_HONNOUJI_2;
                    break;
                default:
                    Game.stageSelectStart = cGame::START_AFTER_RESULT;
                    break;
                }
            }
        } else {
            Game.routine_1_next = cGame::R1_OPTION;
            Game.optionLine = cOption::OPTION_SAVE;
        }
        break;
    }
}

/* MODE_ENDING: asks and saves after a story was won; the war of the character starts over. */
void cMemoryCard::AfterEnding()
{
    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (modeStep) {
    case SAVE_ASK:
        modeStep = SAVE_ANSWER;
        subStep = QUESTION_FIRST;
        subStep2 = 0;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_YES;
        SetupMCMessage(MESSAGE_SAVE_CLEAR);
        SetupMCMessage(MESSAGE_CURSOR_ON);
        resetPlayerData(Game.selectPlayerNo);
        break;
    case SAVE_ANSWER:
        select_YES_or_NO();
        switch (answer) {
        case ANSWER_YES:
            switch (subStep) {
            case QUESTION_FIRST:
                modeStep++;
                subStep = SAVE_RUN_START;
                subStep2 = 0;
                isNoSave = 0;
                mcwk.isQuiet = 0;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            case QUESTION_QUIT:
                modeStep = MODE_STEP_END;
                isNoSave = 1;
                Game.isWarResetUnsaved[Game.selectPlayerNo] = 1;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            }
            break;
        case ANSWER_NO:
            switch (subStep) {
            case QUESTION_FIRST:
                subStep = QUESTION_QUIT;
                subStep2 = 0;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_QUIT_SAVE);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            case QUESTION_QUIT: /* back to the first question */
                modeStep = SAVE_ASK;
                subStep = QUESTION_FIRST;
                subStep2 = 0;
                break;
            }
            break;
        }
        break;
    case SAVE_RUN:
        switch (subStep) {
        case SAVE_RUN_START:
            subStep++;
            /* fall through */
        case SAVE_RUN_WAIT_IDLE: /* until the check of the card is finished; there is none, so it continues at once */
            if (mcwk.status == MC_IDLE) {
                subStep++;
                mcwk.isQuiet = 1;
            }
            break;
        case SAVE_RUN_REQUEST:
            subStep++;
            mcwk.isQuiet = 0;
            answer = ANSWER_NONE;
            menu_cursor[0] = CURSOR_NO;
            mc_system_processing = 0;
            setExec(execSave);
            break;
        case SAVE_RUN_WAIT: /* execSave() works and shows its texts; continues according to how it ended */
            if (mc_system_processing == 1) {
                switch (exit_status) {
                case EXIT_CANCEL:
                    subStep++;
                    answer = ANSWER_NONE;
                    menu_cursor[1] = CURSOR_NO;
                    menu_cursor[0] = CURSOR_NO;
                    SetupMCMessage(MESSAGE_QUIT_SAVE);
                    break;
                case EXIT_ERROR:
                    subStep = SAVE_RUN_ERROR;
                    SetupMCMessage(MESSAGE_NEXT_ON);
                    break;
                default: /* EXIT_OK */
                    modeStep = MODE_STEP_END;
                    break;
                }
            }
            break;
        case SAVE_RUN_QUIT:
            select_YES_or_NO();
            switch (answer) {
            case ANSWER_YES:
                modeStep = MODE_STEP_END;
                break;
            case ANSWER_NO:
                modeStep = SAVE_ASK;
                subStep = QUESTION_FIRST;
                subStep2 = 0;
                break;
            }
            break;
        case SAVE_RUN_ERROR:
            disp_next = 1;
            SetupMCMessage(MESSAGE_NEXT_ON);
            if (my_joy.trg & SCE_PADRdown) {
                answer = ANSWER_YES;
                subStep = SAVE_RUN_QUIT;
                SetupMCMessage(MESSAGE_NEXT_OFF);
                disp_next = 0;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_QUIT_SAVE);
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
            }
            break;
        }
        break;
    case MODE_STEP_END: /* sets the part of the game that follows */
        Game.routine_1_next = cGame::R1_TITLE;
        Game.setTitleR1(cTitle::MOVE_TITLE_REQ);
        step = STEP_EXIT;
        mode = MODE_RESULT; /* for exit() */
        modeStep = 0;
        subStep = 0;
        break;
    }
}

/* MODE_AUTO_LOAD: loads without asking; if there is no card or no save file, or if loading fails, asks whether to begin without one. */
void cMemoryCard::AutoLoad()
{
    s16 i;

    switch (modeStep) {
    case AUTO_LOAD_INIT:
        modeStep++;
        SetupDefaultData();
        /* fall through */
    case AUTO_LOAD_START:
        modeStep++;
        subStep = 0;
        subStep2 = 0;
        mcwk.isQuiet = 0;
        mc_system_processing = 0;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_NO;
        setExec(execLoad);
        break;
    case AUTO_LOAD_RUN: /* execLoad() works and shows its texts; continues according to how it ended */
        if (mc_system_processing == 1) {
            switch (exit_status) {
            case EXIT_NO_CARD:
                modeStep = AUTO_LOAD_ANSWER;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_NO_CARD_START);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            case EXIT_NO_DATA_START:
                modeStep = AUTO_LOAD_ANSWER;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_NO_DATA_START);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            case EXIT_LOAD_ERROR:
                modeStep = AUTO_LOAD_ANSWER;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_AUTO_LOAD_FAILED);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            case EXIT_BROKEN:
                modeStep = AUTO_LOAD_ANSWER;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_LOAD_FAILED);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                break;
            default: /* EXIT_OK, or EXIT_NO_SPACE and the answer was yes */
                modeStep = MODE_STEP_END;
                break;
            }
        }
        break;
    case AUTO_LOAD_ANSWER:
        select_YES_or_NO();
        switch (answer) {
        case ANSWER_YES:
            modeStep = MODE_STEP_END;
            mcWork.exec = NULL;
            break;
        case ANSWER_NO: /* tries again */
            modeStep = AUTO_LOAD_START;
            break;
        }
        break;
    case AUTO_LOAD_NEXT:
        disp_next = 1;
        SetupMCMessage(MESSAGE_NEXT_ON);
        if (my_joy.trg & SCE_PADRdown) {
            answer = ANSWER_YES;
            modeStep = MODE_STEP_END;
            SetupMCMessage(MESSAGE_NEXT_OFF);
            disp_next = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
        }
        break;
    case MODE_STEP_END: /* the logos follow */
        Game.routine_1_next = cGame::R1_LOGO;
        for (i = 0; i < PLAYER_MAX; i++) {
            Game.difficulty[i] = Game.save.player[i].difficulty[0];
            Game.difficultyExtra[i] = Game.save.player[i].difficultyExtra[0];
        }
        step = STEP_EXIT;
        mode = MODE_RESULT; /* for exit() */
        modeStep = 0;
        subStep = 0;
        break;
    }
}

/* MODE_OPTION_LOAD: asks, then loads. */
void cMemoryCard::OptionLoad()
{
    s16 i;

    Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (modeStep) {
    case LOAD_ASK:
        modeStep = LOAD_ANSWER;
        subStep = QUESTION_FIRST;
        subStep2 = 0;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_NO;
        SetupMCMessage(MESSAGE_LOAD);
        SetupMCMessage(MESSAGE_CURSOR_ON);
        break;
    case LOAD_ANSWER:
        select_YES_or_NO();
        switch (answer) {
        case ANSWER_YES:
            switch (subStep) {
            case QUESTION_FIRST:
                modeStep++; /* LOAD_START */
                subStep = QUESTION_FIRST;
                subStep2 = 0;
                isNoSave = 0;
                mcwk.isQuiet = 0;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            }
            break;
        case ANSWER_NO:
            switch (subStep) {
            case QUESTION_FIRST:
                modeStep = MODE_STEP_END;
                isNoSave = 1;
                SetupMCMessage(MESSAGE_CURSOR_OFF);
                break;
            }
            break;
        }
        break;
    case LOAD_START:
        modeStep++;
        mc_system_processing = 0;
        answer = ANSWER_NONE;
        menu_cursor[0] = CURSOR_NO;
        setExec(execLoad);
        break;
    case LOAD_RUN: /* execLoad() works and shows its texts; continues according to how it ended */
        if (mc_system_processing == 1) {
            switch (exit_status) {
            case EXIT_NO_CARD:
                modeStep++;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_NO_CARD);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                mcwk.isQuiet = 1;
                setExec(execFirstCheck);
                break;
            case EXIT_NO_DATA_START:
                modeStep++;
                answer = ANSWER_NONE;
                menu_cursor[0] = CURSOR_NO;
                SetupMCMessage(MESSAGE_NO_DATA_START);
                SetupMCMessage(MESSAGE_CURSOR_ON);
                mcwk.isQuiet = 1;
                break;
            case EXIT_NO_DATA:
                modeStep = LOAD_NEXT;
                SetupMCMessage(MESSAGE_NO_DATA);
                disp_next = 1;
                SetupMCMessage(MESSAGE_NEXT_ON);
                break;
            case EXIT_ERROR:
                modeStep = LOAD_NEXT;
                SetupMCMessage(MESSAGE_NO_CARD);
                break;
            case EXIT_LOAD_ERROR:
            case EXIT_BROKEN:
                modeStep = LOAD_NEXT;
                break;
            default: /* EXIT_OK */
                modeStep = MODE_STEP_END;
                break;
            }
        }
        break;
    case LOAD_QUIT:
        if (mcwk.status == MC_NO_CARD_ASK) {
            modeStep = LOAD_NEXT;
            SetupMCMessage(MESSAGE_NO_CARD_2);
            disp_next = 1;
            SetupMCMessage(MESSAGE_NEXT_ON);
        } else {
            select_YES_or_NO();
            switch (answer) {
            case ANSWER_YES:
                modeStep = MODE_STEP_END;
                mcWork.exec = NULL;
                break;
            case ANSWER_NO:
                modeStep = LOAD_ASK;
                break;
            }
        }
        break;
    case LOAD_NEXT:
        disp_next = 1;
        SetupMCMessage(MESSAGE_NEXT_ON);
        if (my_joy.trg & SCE_PADRdown) {
            answer = ANSWER_YES;
            modeStep = MODE_STEP_END;
            SetupMCMessage(MESSAGE_NEXT_OFF);
            disp_next = 0;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
        }
        break;
    case MODE_STEP_END: /* back to the options */
        Game.routine_1_next = cGame::R1_OPTION;
        Game.optionLine = cOption::OPTION_LOAD;
        for (i = 0; i < PLAYER_MAX; i++) {
            Game.difficulty[i] = Game.save.player[i].difficulty[0];
            Game.difficultyExtra[i] = Game.save.player[i].difficultyExtra[0];
        }
        step = STEP_EXIT;
        mode = MODE_RESULT; /* for exit() */
        modeStep = 0;
        subStep = 0;
        break;
    }
}

/* Puts a text into the window, or turns "Yes No" or "Next" with its cursor on or off: MESSAGE. */
void cMemoryCard::SetupMCMessage(u8 message)
{
    ss_w[WORK_MESSAGE].action = SS_ON;
    ss_w[WORK_MESSAGE].timer = 0;
    switch (message) {
    case MESSAGE_AUTO_LOAD_FAILED:
        ss_w[WORK_MESSAGE].dataNo = TEXT_AUTO_LOAD_FAILED;
        break;
    case MESSAGE_LOAD_FAILED:
        ss_w[WORK_MESSAGE].dataNo = TEXT_LOAD_FAILED_START;
        break;
    case MESSAGE_SAVE:
        ss_w[WORK_MESSAGE].dataNo = TEXT_SAVE;
        break;
    case MESSAGE_SAVE_GAME:
        ss_w[WORK_MESSAGE].dataNo = TEXT_SAVE_GAME;
        break;
    case MESSAGE_NOT_SAVED:
        ss_w[WORK_MESSAGE].dataNo = TEXT_NOT_SAVED;
        break;
    case MESSAGE_CLEAR_NOT_SAVED:
    case MESSAGE_CLEAR_NOT_SAVED_2:
        ss_w[WORK_MESSAGE].dataNo = TEXT_CLEAR_NOT_SAVED;
        break;
    case MESSAGE_NO_CARD_START:
        ss_w[WORK_MESSAGE].dataNo = TEXT_NO_CARD_START;
        break;
    case MESSAGE_NO_CARD:
    case MESSAGE_NO_CARD_2:
        ss_w[WORK_MESSAGE].dataNo = TEXT_NO_CARD;
        break;
    case MESSAGE_NO_DATA:
        ss_w[WORK_MESSAGE].dataNo = TEXT_NO_DATA;
        break;
    case MESSAGE_NO_DATA_START:
        ss_w[WORK_MESSAGE].dataNo = TEXT_NO_DATA_START;
        break;
    case MESSAGE_LOAD:
        ss_w[WORK_MESSAGE].dataNo = TEXT_LOAD;
        break;
    case MESSAGE_SAVE_CLEAR:
        ss_w[WORK_MESSAGE].dataNo = TEXT_SAVE_CLEAR;
        break;
    case MESSAGE_QUIT_SAVE:
        ss_w[WORK_MESSAGE].dataNo = TEXT_QUIT_SAVE;
        /* fall through */
    case MESSAGE_CURSOR_ON:
        ss_w[WORK_YES_NO].action = SS_ON;
        ss_w[WORK_YES_NO].dataNo = TEXT_YES_NO;
        ss_w[WORK_CURSOR].request = 1;
        ss_w[WORK_CURSOR].action = SS_FADE_IN;
        ss_w[WORK_CURSOR].timer = 0;
        ss_w[WORK_CURSOR].pos.x = MC_Menu1CursorData[menu_cursor[1]][0];
        ss_w[WORK_CURSOR].pos.y = MC_Menu1CursorData[menu_cursor[1]][1];
        break;
    case MESSAGE_ALL_OFF:
        ss_w[WORK_MESSAGE].action = SS_OFF;
        ss_w[WORK_MESSAGE].timer = 0;
        ss_w[WORK_NEXT].action = SS_OFF;
        ss_w[WORK_NEXT].timer = 0;
        /* fall through */
    case MESSAGE_CURSOR_OFF:
        ss_w[WORK_CURSOR].action = SS_OFF;
        ss_w[WORK_YES_NO].action = SS_OFF;
        break;
    case MESSAGE_OVERWRITE:
        ss_w[WORK_MESSAGE].dataNo = TEXT_OVERWRITE;
        break;
    case MESSAGE_NEXT_ON:
        ss_w[WORK_NEXT].action = SS_ON;
        ss_w[WORK_NEXT].dataNo = TEXT_NEXT;
        ss_w[WORK_NEXT_CURSOR].request = 1;
        ss_w[WORK_NEXT_CURSOR].action = SS_FADE_IN;
        ss_w[WORK_NEXT_CURSOR].timer = 0;
        ss_w[WORK_NEXT_CURSOR].pos.x = MC_Menu1CursorData[2][0];
        ss_w[WORK_NEXT_CURSOR].pos.y = MC_Menu1CursorData[2][1];
        break;
    case MESSAGE_NEXT_OFF:
        ss_w[WORK_NEXT_CURSOR].action = SS_OFF;
        ss_w[WORK_NEXT].action = SS_OFF;
        break;
    }
}

/* Nothing calls MCProcess(), MCPullCard() and MCExistCheck(). */
void cMemoryCard::MCProcess()
{
    if (mcwk.request == 1) {
        mcWork.step = 0;
        mcwk.request = 0;
        mcwk.field_0x02 = 1;
        mcwk.field_0x01 = 0;
        if (mcwk.nextStep == 1)
            mcwk.step = mcwk.nextStep;
    }
    switch (mcwk.step) {
    case 0:
        break;
    case 1:
        MC1stCheck();
        break;
    }
}

void cMemoryCard::MCPullCard()
{
    if (mcwk.isPulled == 0)
        mcwk.isPulled = 1;
}

void cMemoryCard::MCExistCheck()
{
    if (isNoSave == 1)
        return;
    switch (existStep) {
    case 0:
        mcWork.port = 0;
        existStep++;
        /* fall through */
    case 1: /* starts the check */
        initSubFunction();
        mcWork.status = MC_CHECK_CARD;
        cardState = CARD_CHECKING;
        existStep++;
        /* fall through */
    case 2: /* until the library has an answer */
        if (checkCardStatus(mcWork.port) != -1) {
            mcWork.op_step = 0;
            if (mcIsExistCard(mcWork.port) == 0) {
                cardState = CARD_NONE;
                mcWork.status = MC_NO_CARD;
                mcwk.field_0x14 = 1;
                mcwk.field_0x15 = 1;
            } else {
                cardState = CARD_EXISTS;
                mcWork.status = MC_IDLE;
            }
        }
        break;
    }
}

void cMemoryCard::MC1stCheck()
{
}

void cMemoryCard::exit()
{
    commonMove();
    if (mode == MODE_RESULT) { /* always: whoever sets STEP_EXIT sets it too */
        releaseStep = 0;
        step = STEP_RELEASE;
    }
    move_ss_work();
}

/* Frees the icons, fades the screen to black, then releases everything else. */
void cMemoryCard::release()
{
    s16 i;

    switch (releaseStep) {
    case 0:
        releaseStep = 1;
        blackOut.step = SSBlackOut::STEP_INIT;
        blackOut.kind = SSBlackOut::KIND_DARK;
        blackOut.state = SSBlackOut::STATE_WAIT;
        break;
    case 1: /* until the screen is black */
        if (blackOut.state != SSBlackOut::STATE_END)
            return;
        releaseStep = RELEASE_END;
        if (isReset != 0)
            Game.ResetIDWork();
        for (i = 0; i < WORK_NUM; i++) {
            SSWk *wk = &ss_w[i];
            if (wk->use == 1) {
                switch (wk->polyKind) {
                case SS_POLY_4F:
                    grIdDrawManager->ReturnIdObject(poly4F[wk->polyNo]);
                    break;
                case SS_POLY_4FT:
                    grIdDrawManager->ReturnIdObject(poly4FT[wk->polyNo]);
                    break;
                case SS_POLY_4G:
                    grIdDrawManager->ReturnIdObject(poly4G[wk->polyNo]);
                    break;
                case SS_POLY_4GT:
                    grIdDrawManager->ReturnIdObject(poly4GT[wk->polyNo]);
                    break;
                }
            }
        }
        msgManager.release();
        commonRelease();
        return;
    case RELEASE_END:
        return;
    }
    move_ss_work();
    if (icon0 != NULL)
        Memory.freeHeap(icon0, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 2446);
    if (icon1 != NULL)
        Memory.freeHeap(icon1, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 2450);
    if (icon2 != NULL)
        Memory.freeHeap(icon2, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 2454);
}

/* Updates the parts of the list and makes a new list of those that continue. */
void cMemoryCard::move_ss_work()
{
    VEC xywh;
    u8 no;

    orderNextPos = orderNext;
    for (no = 0; no < WORK_NUM; no++) {
        orderNow[no] = orderNext[no];
        orderNext[no] = ORDER_NONE;
    }
    orderNowPos = orderNow;
    while (1) {
        no = *orderNowPos;
        if (no == ORDER_NONE)
            return;
        SSWk *wk = &ss_w[no];
        ss_w_transcation(wk);
        switch (wk->polyKind) {
        case SS_POLY_MSG:
        case SS_POLY_MSG_2:
        case SS_POLY_MSG_3:
            switch (pauseAction) {
            case SS_PAUSE_DARK:
                if (wk->disp == 1) {
                    wk->action = SS_OFF;
                    wk->arg = 1;
                }
                break;
            case SS_PAUSE_BRIGHT:
            case SS_PAUSE_BRIGHT_NO_PAD:
                if (wk->arg == 1) {
                    wk->action = SS_ON;
                    wk->timer = 0;
                    wk->arg = 0;
                }
                break;
            case SS_PAUSE_BRIGHT_PICTURE:
                break;
            }
            break;
        default:
            ss_w_get_XYWH(wk, xywh);
            xywh[0] = wk->pos.x + bg[wk->bgNo].pos[0].x;
            xywh[1] = wk->pos.y + bg[wk->bgNo].pos[0].y;
            xywh[2] = wk->imageW;
            xywh[3] = wk->imageH;
            ss_w_set_XYWH(wk, xywh);
            switch (pauseAction) {
            case SS_PAUSE_DARK:
                if ((wk->flag & SS_FLAG_DARK) && wk->disp == 1)
                    FadeOut_Alpha(wk, pauseAlpha);
                break;
            case SS_PAUSE_BRIGHT:
            case SS_PAUSE_BRIGHT_PICTURE:
            case SS_PAUSE_BRIGHT_NO_PAD:
                if ((wk->flag & SS_FLAG_BRIGHT) && wk->disp == 1)
                    FadeOut_Alpha(wk, 128.0f);
                break;
            }
            break;
        }
        if (wk->use == 1) {
            *orderNextPos = no;
            orderNextPos++;
        }
        orderNowPos++;
    }
}

void cMemoryCard::ss_w_setup_init_data()
{
    s16 polyNum[100];
    s16 i;

    memset(ss_w, 0, sizeof(ss_w));
    for (int j = 0; j < 100; j++)
        polyNum[j] = 0;
    for (int j = 0; j < WORK_NUM; j++)
        orderNext[j] = ORDER_NONE;
    orderNextPos = orderNext;
    for (i = 0;; i++) {
        SS_W_DATA *data = &memory_card_poly_data[i];
        SSWk *wk = &ss_w[i];
        if (data->polyKind == SS_POLY_END)
            return;
        wk->use = 1;
        wk->no = i;
        wk->polyKind = data->polyKind;
        wk->type = data->type;
        wk->kind = data->kind;
        wk->timer = data->timer;
        wk->polyNo = polyNum[data->polyKind];
        wk->dataNo = data->dataNo;
        wk->bgNo = data->bgNo;
        wk->flag = data->flag;
        *orderNextPos = i;
        orderNextPos++;
        workNum++;
        polyNum[data->polyKind]++;
    }
}

/* Updates a part of the screen, once per frame: its type decides which function does it. */
void cMemoryCard::ss_w_transcation(SSWk *wk)
{
    switch (wk->type) {
    case 0:
        ss_w_prog_type00(wk);
        break;
    case 1:
        ss_w_prog_type01(wk);
        break;
    case 2:
        ss_w_prog_type02(wk);
        break;
    case 3:
        ss_w_prog_type03(wk);
        break;
    case 4:
        ss_w_prog_type04(wk);
        break;
    case 5:
        ss_w_prog_type05(wk);
        break;
    case 6:
        ss_w_prog_type06(wk);
        break;
    case 7:
        ss_w_prog_type07(wk);
        break;
    case 8:
        ss_w_prog_type08(wk);
        break;
    case 9:
        ss_w_prog_type09(wk);
        break;
    case 10:
        ss_w_prog_type10(wk);
        break;
    case 11:
        ss_w_prog_type11(wk);
        break;
    case 49:
        ss_w_prog_type49(wk);
        break;
    case 50:
        ss_w_prog_type50(wk);
        break;
    case 51:
        ss_w_prog_type51(wk);
        break;
    case 52:
        ss_w_prog_type52(wk);
        break;
    }
}

void cMemoryCard::ss_w_SetCenter(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetCenterXYWH(cIdObject::CENTER_X | cIdObject::CENTER_Y);
        break;
    }
}

void cMemoryCard::ss_w_get_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->GetUV(uv);
        break;
    }
}

void cMemoryCard::ss_w_set_UV(SSWk *wk, VEC &uv)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetUV(uv);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetUV(uv);
        break;
    }
}

void cMemoryCard::ss_w_get_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        break;
    }
}

void cMemoryCard::ss_w_set_XYWH(SSWk *wk, VEC &xywh)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    }
}

void cMemoryCard::ss_w_DrawOff(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOff();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOff();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOff();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOff();
        break;
    }
}

void cMemoryCard::ss_w_DrawOn(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->DrawOn();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->DrawOn();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->DrawOn();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->DrawOn();
        break;
    }
}

void cMemoryCard::ss_w_update(u8 polyKind, u16 polyNo)
{
    switch (polyKind) {
    case SS_POLY_4F:
        poly4F[polyNo]->update();
        break;
    case SS_POLY_4FT:
        poly4FT[polyNo]->update();
        break;
    case SS_POLY_4G:
        poly4G[polyNo]->update();
        break;
    case SS_POLY_4GT:
        poly4GT[polyNo]->update();
        break;
    }
}

void cMemoryCard::ss_w_Release(u8 polyKind, u16 no)
{
    switch (polyKind) {
    case SS_POLY_4F:
        grIdDrawManager->ReturnIdObject(poly4F[ss_w[no].polyNo]);
        break;
    case SS_POLY_4FT:
        grIdDrawManager->ReturnIdObject(poly4FT[ss_w[no].polyNo]);
        break;
    case SS_POLY_4G:
        grIdDrawManager->ReturnIdObject(poly4G[ss_w[no].polyNo]);
        break;
    case SS_POLY_4GT:
        grIdDrawManager->ReturnIdObject(poly4GT[ss_w[no].polyNo]);
        break;
    }
}

void cMemoryCard::ss_w_Poly(cLoadID &loadId, SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        poly4F[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4G:
        poly4G[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->setPoly(&loadId.getPolyDataID(wk->dataNo)->poly);
        break;
    }
}

void cMemoryCard::ss_w_SetTex(SSWk *wk)
{
    switch (wk->polyKind) {
    case SS_POLY_4F:
        break;
    case SS_POLY_4FT:
        poly4FT[wk->polyNo]->SetTexManager(&texManager);
        break;
    case SS_POLY_4G:
        break;
    case SS_POLY_4GT:
        poly4GT[wk->polyNo]->SetTexManager(&texManager);
        break;
    }
}

/* An image that is there from the start. */
void cMemoryCard::ss_w_prog_type00(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (--wk->timer < 0) {
            wk->step++;
            wk->disp = 1;
            wk->action = SS_OFF;
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
        }
        break;
    case SS_STEP_ON:
        if (wk->request != 0) {
            wk->request = 0;
            switch (wk->action) {
            case SS_FADE_OUT:
                wk->step = SS_STEP_FADE_OUT;
                wk->action = SS_OFF;
                wk->fadeAlpha = 128.0f;
                FadeOut_Alpha(wk, wk->fadeAlpha);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_FADE_IN:
                wk->step = SS_STEP_FADE_IN;
                wk->action = SS_OFF;
                wk->fadeAlpha = 0.0f;
                FadeOut_Alpha(wk, wk->fadeAlpha);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_ON:
                if (wk->disp == 0) {
                    wk->disp = 1;
                    FadeOut_Alpha(wk, 128.0f);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                }
                break;
            case SS_OFF:
                if (wk->disp == 1) {
                    wk->disp = 0;
                    wk->action = SS_OFF;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
                break;
            }
        }
        break;
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha -= wk->fadeSpeed;
            if (wk->fadeAlpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha += wk->fadeSpeed;
            if (wk->fadeAlpha >= 128.0f) {
                wk->step = SS_STEP_ON;
                FadeOut_Alpha(wk, 128.0f);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    }
}

/* An image that appears on request. */
void cMemoryCard::ss_w_prog_type01(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request != 0 && wk->action != SS_OFF && --wk->timer <= 0) {
            wk->step++;
            if (wk->action != SS_FADE_IN)
                FadeOut_Alpha(wk, 128.0f);
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->fadeAlpha = 128.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->fadeAlpha = 0.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            if (wk->disp == 1) {
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha -= wk->fadeSpeed;
            if (wk->fadeAlpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha += wk->fadeSpeed;
            if (wk->fadeAlpha >= wk->fadeEnd) {
                wk->step = SS_STEP_ON;
                FadeOut_Alpha(wk, wk->fadeEnd);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    }
}

/* Sets only the alpha of an image. */
void cMemoryCard::FadeOut_Alpha(SSWk *wk, f32 alpha)
{
    VEC rgba;

    poly4FT[wk->polyNo]->GetRgba(rgba);
    rgba[3] = alpha;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* The same code as type 01. */
void cMemoryCard::ss_w_prog_type02(SSWk *wk)
{
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request != 0 && wk->action != SS_OFF && --wk->timer <= 0) {
            wk->step++;
            if (wk->action != SS_FADE_IN)
                FadeOut_Alpha(wk, 128.0f);
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->fadeAlpha = 128.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->fadeAlpha = 0.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            if (wk->disp == 1) {
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SS_STEP_FADE_OUT:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha -= wk->fadeSpeed;
            if (wk->fadeAlpha <= 0.0f) {
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    case SS_STEP_FADE_IN:
        if (--wk->timer <= 0) {
            wk->timer = 1;
            wk->fadeAlpha += wk->fadeSpeed;
            if (wk->fadeAlpha >= wk->fadeEnd) {
                wk->step = SS_STEP_ON;
                FadeOut_Alpha(wk, wk->fadeEnd);
            } else {
                FadeOut_Alpha(wk, wk->fadeAlpha);
            }
        }
        break;
    }
}

/* An image that gets darker and brighter in turn once it was asked to fade. */
void cMemoryCard::ss_w_prog_type03(SSWk *wk)
{
    if (wk->request == 1) {
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_ON;
            wk->request = 0;
        }
    }
    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->request != 0 && wk->action != SS_OFF && --wk->timer <= 0) {
            wk->step++;
            if (wk->action != SS_FADE_IN)
                FadeOut_Alpha(wk, 128.0f);
        }
        break;
    case SS_STEP_ON:
        switch (wk->action) {
        case SS_FADE_OUT:
            wk->step = SS_STEP_FADE_OUT;
            wk->action = SS_OFF;
            wk->timer = 0;
            wk->fadeAlpha = 128.0f;
            wk->fadeSpeed = 1.6f;
            wk->fadeEnd = 32.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_FADE_IN:
            wk->step = SS_STEP_FADE_IN;
            wk->disp = 1;
            wk->action = SS_ON;
            wk->timer = 0;
            wk->fadeAlpha = 32.0f;
            wk->fadeSpeed = 1.6f;
            wk->fadeEnd = 128.0f;
            FadeOut_Alpha(wk, wk->fadeAlpha);
            ss_w_DrawOn(wk->polyKind, wk->polyNo);
            break;
        case SS_ON:
            if (wk->disp == 0) {
                wk->disp = 1;
                FadeOut_Alpha(wk, 128.0f);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (wk->kind == SS_KIND_SOUND)
                    SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            }
            break;
        case SS_OFF:
            if (wk->disp == 1) {
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
            }
            break;
        }
        break;
    case SS_STEP_FADE_OUT:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->timer = 1;
                wk->fadeAlpha -= wk->fadeSpeed;
                if (wk->fadeAlpha <= wk->fadeEnd) {
                    wk->step = SS_STEP_FADE_IN;
                    wk->fadeAlpha = wk->fadeEnd;
                    FadeOut_Alpha(wk, wk->fadeAlpha);
                    wk->fadeEnd = 128.0f;
                } else {
                    FadeOut_Alpha(wk, wk->fadeAlpha);
                }
            }
        } else {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->request = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        }
        break;
    case SS_STEP_FADE_IN:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
            wk->request = 0;
            wk->action = SS_OFF;
            ss_w_DrawOff(wk->polyKind, wk->polyNo);
        } else {
            if (--wk->timer <= 0) {
                wk->timer = 1;
                wk->fadeAlpha += wk->fadeSpeed;
                if (wk->fadeAlpha >= wk->fadeEnd) {
                    wk->step = SS_STEP_FADE_OUT;
                    wk->fadeAlpha = wk->fadeEnd;
                    FadeOut_Alpha(wk, wk->fadeAlpha);
                    wk->fadeEnd = 32.0f;
                } else {
                    FadeOut_Alpha(wk, wk->fadeAlpha);
                }
            }
        }
        break;
    }
}

/* The types 04 to 49 do nothing on this screen. */
void cMemoryCard::ss_w_prog_type04(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type05(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type06(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type07(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type08(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type09(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type10(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type11(SSWk *)
{
}

void cMemoryCard::ss_w_prog_type49(SSWk *)
{
}

/* A text that fades with letterFade. */
void cMemoryCard::ss_w_prog_type50(SSWk *wk)
{
    SSLetterData *data = &mc_letter_pos_data[wk->kind];
    VEC rgba;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF && --wk->timer <= 0) {
            wk->step++;
            wk->disp = 1;
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            rgba = mc_letter_color_data[data->color];
            if (letterFade.isOn != 0)
                rgba[3] = letterFade.alpha;
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].pos[1].x, data->y + bg[wk->bgNo].pos[1].y, data->scaleX, data->scaleY,
                                 rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* A number. */
void cMemoryCard::ss_w_prog_type51(SSWk *wk)
{
    SSNumberData *data = &mc_numerical_pos_data[wk->kind];
    VEC rgba;
    int value; /* nothing sets it: this screen has no number */
    f32 addX = 0.0f;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action == SS_OFF || --wk->timer > 0)
            break;
        wk->step++;
        wk->disp = 1;
        switch (wk->kind) {
        case 19:
        case 21:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, cDrawNumber::FLAG_FLOAT, NULL, NUM_TEX_10);
            break;
        default:
            wk->number.init(&texManager, TEX_NUMBER, data->polyNum, 12, 16, 0, NULL, NUM_TEX_10);
            break;
        }
        /* fall through */
    case SS_STEP_ON:
        if (wk->request != 0) {
            switch (wk->action) {
            case SS_OFF:
                wk->step = SS_STEP_OFF;
                wk->disp = 0;
                wk->number.drawOff();
                return;
            case SS_RELEASE:
                wk->use = 0;
                wk->disp = 0;
                wk->number.drawOff();
                wk->number.release();
                return;
            }
        }
        rgba = mc_letter_color_data[data->color];
        if (letterFade.isOn != 0)
            rgba[3] = letterFade.alpha;
        wk->number.drawInt(value, data->x + addX + bg[wk->bgNo].pos[1].x, data->y + bg[wk->bgNo].pos[1].y - 8.0f, data->scaleX, data->scaleY,
                             rgba, 10, data->isRight, data->digits, data->center, NULL, 0);
        break;
    }
}

/* A text. */
void cMemoryCard::ss_w_prog_type52(SSWk *wk)
{
    SSLetterData *data = &mc_letter_pos_data[wk->kind];
    VEC rgba;

    switch (wk->step) {
    case SS_STEP_OFF:
        if (wk->action != SS_OFF && --wk->timer <= 0) {
            wk->step++;
            wk->disp = 1;
        }
        break;
    case SS_STEP_ON:
        if (wk->action == SS_OFF) {
            wk->step = SS_STEP_OFF;
            wk->disp = 0;
        } else {
            rgba = mc_letter_color_data[data->color];
            msgManager.drawMsgID(wk->dataNo, data->x + bg[wk->bgNo].pos[1].x, data->y + bg[wk->bgNo].pos[1].y, data->scaleX, data->scaleY,
                                 rgba, cIdObject::CENTER_BOTTOM, 0, cMsgManager::LINE_ALL);
        }
        break;
    }
}

/* The left stick counts as the arrow buttons; the arrow buttons repeat while they are held. Fills in my_joy and m_ss_key_buff. */
void cMemoryCard::ss_auto_repeat()
{
    u16 key = 0;
    u16 stick = 0;

    my_joy = Sys.pad[PAD_1];
    if (pauseAction != SS_PAUSE_NONE) {
        if (pauseAction == SS_PAUSE_BRIGHT_NO_PAD) {
            my_joy.trg = 0;
            my_joy.on = 0;
            m_ss_key_buff = 0;
        } else {
            my_joy.on &= SCE_PADRright;
            my_joy.trg &= SCE_PADRright;
            m_ss_key_buff = my_joy.trg;
        }
        return;
    }
    if (Sys.pad[PAD_1].leftY > SS_STICK_MIN) {
        stick = SCE_PADLup;
        key = SCE_PADLup;
    } else if (Sys.pad[PAD_1].leftY < -SS_STICK_MIN) {
        stick = SCE_PADLdown;
        key = SCE_PADLdown;
    }
    if (Sys.pad[PAD_1].leftX > SS_STICK_MIN) {
        stick = SCE_PADLright;
        key = SCE_PADLright;
    } else if (Sys.pad[PAD_1].leftX < -SS_STICK_MIN) {
        stick = SCE_PADLleft;
        key = SCE_PADLleft;
    }
    key |= my_joy.on & SS_PAD_ARROWS;
    if (!(key & SS_PAD_ARROWS)) {
        padRepeatStep = SS_REPEAT_START;
        padRepeatTimer = 0;
        m_ss_key_buff = my_joy.trg;
        return;
    }
    switch (padRepeatStep) {
    case SS_REPEAT_START:
        padRepeatStep++;
        padRepeatTimer = SS_REPEAT_FIRST;
        m_ss_key_buff = key;
        break;
    case SS_REPEAT_RUN:
        if (--padRepeatTimer <= 0) {
            padRepeatTimer = SS_REPEAT_NEXT;
            m_ss_key_buff = stick | my_joy.on;
        } else {
            m_ss_key_buff = my_joy.trg;
        }
        break;
    }
}

/* Sets the brightness of an image, 1.0f = full. */
void cMemoryCard::SetupDark(SSWk *wk, f32 rate)
{
    VEC rgba;

    for (int i = 0; i < 3; i++)
        rgba[i] = rate * 128.0f;
    rgba[3] = 128.0f;
    poly4FT[wk->polyNo]->SetRgba(rgba);
}

/* The arrow button of this frame; only one counts. */
int cMemoryCard::PickupPadData()
{
    if (m_ss_key_buff & SCE_PADLup)
        return SCE_PADLup;
    if (m_ss_key_buff & SCE_PADLdown)
        return SCE_PADLdown;
    if (m_ss_key_buff & SCE_PADLleft)
        return SCE_PADLleft;
    if (m_ss_key_buff & SCE_PADLright)
        return SCE_PADLright;
    /* no value is returned if none of them is pressed */
}

/* Handles the pause, then the layers. */
void cMemoryCard::BG_Control()
{
    s16 i;
    s16 j;

    switch (pauseAction) {
    case SS_PAUSE_DARK:
        switch (pauseStep) {
        case SS_PAUSE_START:
            pauseStep = SS_PAUSE_FADE;
            pauseAlpha = 128.0f;
            /* fall through */
        case SS_PAUSE_FADE:
            pauseAlpha -= 12.8f;
            if (pauseAlpha <= 0.0f) {
                pauseAlpha = 0.0f;
                pauseStep = SS_PAUSE_FADE_END;
            }
            break;
        case SS_PAUSE_FADE_END:
            pauseAction = SS_PAUSE_STAY;
            break;
        }
        break;
    case SS_PAUSE_STAY:
        break;
    case SS_PAUSE_BRIGHT:
    case SS_PAUSE_BRIGHT_PICTURE:
    case SS_PAUSE_BRIGHT_NO_PAD:
        switch (pauseStep) {
        case SS_PAUSE_START:
            pauseStep = SS_PAUSE_FADE;
            break;
        case SS_PAUSE_FADE:
            pauseAction = SS_PAUSE_NONE;
            break;
        }
        break;
    }
    for (i = 0; i < BG_MAX; i++) {
        BGWk *wk = &bg[i];
        wk->isMoving = 0;
        for (j = 3; j > 0; j--)
            wk->pos[j] = wk->pos[j - 1];
        if (wk->request != 0) {
            if (--wk->timer > 0)
                return; /* the layers after this one wait too */
            wk->request = 0;
            if (wk->action == BG_ACTION_MOVE) {
                wk->step = BG_STEP_MOVE;
                wk->targetX = mc_BG_speed_data[wk->kind].targetX;
                wk->targetY = mc_BG_speed_data[wk->kind].targetY;
                wk->speedX = mc_BG_speed_data[wk->kind].speedX;
                wk->speedY = mc_BG_speed_data[wk->kind].speedY;
                wk->addX = mc_BG_speed_data[wk->kind].addX;
                wk->addY = mc_BG_speed_data[wk->kind].addY;
            }
        }
        switch (wk->step) {
        case BG_STEP_MOVE:
            if (!BGmove_XY(wk))
                wk->step = BG_STEP_STOP;
            else
                wk->isMoving = 1;
            break;
        case BG_STEP_NONE:
            break;
        case BG_STEP_PAD:
            wk->speedX = 0.0f;
            wk->speedY = 0.0f;
            if (my_joy.on & SCE_PADLleft) {
                wk->pos[0].x -= 4.0f;
                wk->speedX -= 4.0f;
            }
            if (my_joy.on & SCE_PADLright) {
                wk->pos[0].x += 4.0f;
                wk->speedX += 4.0f;
            }
            if (my_joy.on & SCE_PADLup) {
                wk->pos[0].y -= 2.0f;
                wk->speedY -= 2.0f;
            }
            if (my_joy.on & SCE_PADLdown) {
                wk->pos[0].y += 2.0f;
                wk->speedY += 2.0f;
            }
            break;
        }
    }
}

/* Moves a layer by one step. Returns 0 when it has reached its target. */
int cMemoryCard::BGmove_XY(BGWk *wk)
{
    u8 rest = 2;

    wk->pos[0].x += wk->speedX;
    wk->speedX += wk->addX;
    wk->pos[0].y += wk->speedY;
    wk->speedY += wk->addY;
    if (wk->speedX > 0.0f) {
        if (wk->pos[0].x >= wk->targetX) {
            wk->pos[0].x = wk->targetX;
            rest--;
        }
    } else {
        if (wk->pos[0].x <= wk->targetX) {
            wk->pos[0].x = wk->targetX;
            rest--;
        }
    }
    if (wk->speedY > 0.0f) {
        if (wk->pos[0].y >= wk->targetY) {
            wk->pos[0].y = wk->targetY;
            rest--;
        }
    } else {
        if (wk->targetY >= wk->pos[0].y) {
            wk->pos[0].y = wk->targetY;
            rest--;
        }
    }
    return rest;
}

void cMemoryCard::SetupMoveBG(u8 kind)
{
    s16 i;

    switch (kind) {
    case MOVE_BG_OUT:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_OUT;
            bg[i].timer = MC_MoveBGTimeData[0][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_OUT;
        break;
    case MOVE_BG_IN:
        for (i = 5; i < 10; i++) {
            bg[i].request = 1;
            bg[i].action = BG_ACTION_MOVE;
            bg[i].kind = BG_SLIDE_TAB_IN;
            bg[i].timer = MC_MoveBGTimeData[1][i];
        }
        bg[9].kind = BG_SLIDE_WIDE_TAB_IN;
        break;
    }
}

void cMemoryCard::select_YES_or_NO()
{
    disp_next = 0;
    SetupMCMessage(MESSAGE_NEXT_OFF);
    if (my_joy.trg & SCE_PADRdown) {
        if (menu_cursor[0] == CURSOR_YES) {
            answer = ANSWER_YES;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
        } else {
            answer = ANSWER_NO;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK_TITLE, 0);
        }
    } else if (my_joy.trg & SCE_PADRup) {
        answer = ANSWER_NO;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
    } else {
        if (m_ss_key_buff & (SCE_PADLleft | SCE_PADLright)) {
            menu_cursor[0] ^= 1;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        }
        ss_w[WORK_CURSOR].pos.x = MC_Menu1CursorData[menu_cursor[0]][0];
        ss_w[WORK_CURSOR].pos.y = MC_Menu1CursorData[menu_cursor[0]][1];
    }
}

void cMemoryCard::DispYESorNO()
{
    if (cursor_move == 1) {
        cursor_move = 0;
        SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
    }
    ss_w[WORK_CURSOR].pos.x = MC_Menu1CursorData[menu_cursor[1]][0];
    ss_w[WORK_CURSOR].pos.y = MC_Menu1CursorData[menu_cursor[1]][1];
}

void cMemoryCard::initSubFunction()
{
    mcWork.result = -1;
    mcWork.op_step = 0;
}

#define CARD_NAME "BASLUS-21297XXX"
#define ICON_NAME_0 "basara00.ico"
#define ICON_NAME_1 "basara01.ico"
#define ICON_NAME_2 "basara02.ico"
#define ICON_SYS_NAME "icon.sys"
#define ICON_FOLDER "cdrom0:\\LINKDATA\\ICON\\"

static void setupFiles()
{
    mcInitSystem();
    mcSetCurrentFolder(CARD_NAME);
    mcSetSaveFileInfo(CARD_FILE_SAVE, CARD_NAME, 1, 0x200, 0x80, sizeof(GAME_SAVE_DATA));
    mcSetFileInfo(CARD_FILE_ICON_0, ICON_NAME_0, ICON_SIZE, 1);
    mcSetFileInfo(CARD_FILE_ICON_1, ICON_NAME_1, ICON_SIZE, 1);
    mcSetFileInfo(CARD_FILE_ICON_2, ICON_NAME_2, ICON_SIZE, 1);
    mcSetFileInfo(CARD_FILE_ICON_SYS, ICON_SYS_NAME, ICON_SYS_SIZE, 2);
}

/* Starts an access to the card; appExecute() runs it from this frame on. */
static void setExec(void (*exec)(void))
{
    appWork.exec = exec;
    appWork.step = 0;
}

void appExecute(void)
{
    if (appWork.exec != NULL)
        appWork.exec();
}

void appInitialize(void)
{
    setupFiles();
    readIconSys();
    readIcons();
    appWork.exec = NULL;
    appWork.field_0x08 = 0;
    appWork.buf = NULL;
    appWork.port = 0;
    appWork.data_no = 0;
}

static void execNone()
{
}

/* Checks for a card again and again: mcwk.status. Never started, see at the top. */
static void execFirstCheck()
{
    switch (appWork.step) {
    case EXEC_START:
        mcRequestFirstCheck();
        appWork.step++;
        /* fall through */
    case EXEC_RUN:
        if (firstCheckSub() == CHECK_END)
            appWork.step--; /* starts again; so `default` is never reached */
        break;
    default:
        mc_system_processing = 1;
        break;
    }
}

/* Checks for a card once. Never started. */
static void execWaitCard()
{
    switch (appWork.step) {
    case EXEC_START:
        mcRequestFirstCheck();
        appWork.step++;
        /* fall through */
    case EXEC_RUN:
        if (firstCheckSub() == CHECK_END)
            appWork.step++;
        break;
    default:
        appWork.exec = NULL;
        break;
    }
}

/* Checks for a card once and loads the header of the save file. Nothing uses it. */
static void execFirstCheckSysLoad()
{
    int size;

    switch (appWork.step) {
    case EXEC_START:
        size = mcGetFileWorkSize(CARD_FILE_SAVE);
        appWork.buf = Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 4386);
        mcRequestFirstCheckSysLoad(CARD_FILE_SAVE, (u8 *)appWork.buf);
        appWork.step++;
        /* fall through */
    case EXEC_RUN:
        if (firstCheckSub() == CHECK_END)
            appWork.step++;
        break;
    default:
        mcFreeFileWorkArea();
        Memory.freeHeap(appWork.buf, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 4407);
        appWork.buf = NULL;
        mc_system_processing = 1;
        break;
    }
}

static void readIconSys()
{
    char path[128];
    char name[256];
    int fd;

    sceSnprintf(name, 255, "%s", strupr(ICON_SYS_NAME));
    sceSnprintf(path, sizeof(path), "%s%s;1", ICON_FOLDER, name);
    fd = sceOpen(path, SCE_RDONLY);
    if (fd >= 0) {
        sceRead(fd, iconSys, ICON_SYS_SIZE);
        sceClose(fd);
    } else {
        scePrintf("file load error\n path=%s\n", path);
        while (1)
            ;
    }
}

static void readIcons()
{
    char path0[128];
    char path1[128];
    char path2[128];
    char name[256];
    int fd;

    sceSnprintf(name, 255, "%s", strupr(ICON_NAME_0));
    sceSnprintf(path0, sizeof(path0), "%s%s;1", ICON_FOLDER, name);
    sceSnprintf(name, 255, "%s", strupr(ICON_NAME_1));
    sceSnprintf(path1, sizeof(path1), "%s%s;1", ICON_FOLDER, name);
    sceSnprintf(name, 255, "%s", strupr(ICON_NAME_2));
    sceSnprintf(path2, sizeof(path2), "%s%s;1", ICON_FOLDER, name);
    fd = sceOpen(path0, SCE_RDONLY);
    if (fd >= 0) {
        sceRead(fd, icon0, ICON_SIZE);
        sceClose(fd);
    } else {
        scePrintf("file load error\n path=%s\n", path0);
        while (1)
            ;
    }
    fd = sceOpen(path1, SCE_RDONLY);
    if (fd >= 0) {
        sceRead(fd, icon1, ICON_SIZE);
        sceClose(fd);
    } else {
        scePrintf("file load error\n path=%s\n", path1);
        while (1)
            ;
    }
    fd = sceOpen(path2, SCE_RDONLY);
    if (fd >= 0) {
        sceRead(fd, icon2, ICON_SIZE);
        sceClose(fd);
    } else {
        scePrintf("file load error\n path=%s\n", path2);
        while (1)
            ;
    }
}

/* In front of each save in the file. */
struct SAVE_HEADER
{
    u8 year; /* BCD */
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
};

static void setupSaveData(int dataNo)
{
    sceCdCLOCK clock;
    s16 no[4]; /* filled in, but not used */
    SAVE_HEADER *header;
    u8 *body;

    mcGetPtrSysCfg(CARD_FILE_SAVE);
    header = (SAVE_HEADER *)mcGetPtrDataHeader(CARD_FILE_SAVE, dataNo);
    if (sceCdReadClock(&clock) == 1) {
        header->year = clock.year;
        header->month = clock.month;
        header->day = clock.day;
        header->hour = clock.hour;
        header->minute = clock.minute;
        header->second = clock.second;
    }
    body = mcGetPtrDataBody(CARD_FILE_SAVE);
    if (Game.memoryCardMode == cMemoryCard::MODE_ENDING)
        resetPlayerData(Game.playerNo);
    Game.SetupSaveDataPack();
    memcpy(body, (u8 *)&Game.save, sizeof(GAME_SAVE_DATA));
    for (int i = 0; i < 4; i++)
        no[i] = i;
}

/* Saves: sends the request, then runs checkSave() every frame until it is finished. */
static void execSave()
{
    int size;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (appWork.step) {
    case EXEC_START:
        size = mcGetFileWorkSize(CARD_FILE_SAVE);
        appWork.buf = Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 4623);
        mcRequestSave(CARD_FILE_SAVE, (u8 *)appWork.buf);
        appWork.step++;
        save_status = RESULT_NONE;
        /* fall through */
    case EXEC_RUN:
        if (checkSave() == CHECK_END)
            appWork.step++;
        break;
    default:
        mcFreeFileWorkArea();
        Memory.freeHeap(appWork.buf, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 4649);
        setSystemProcessing(1);
        appWork.buf = NULL;
        appWork.exec = NULL;
        mcWork.status = MC_IDLE;
        break;
    }
}

/* Loads in the same way and copies the data to the game. At the start of the game it continues without a button,
   AUTO_LOAD_WAIT frames after loading. */
static void execLoad()
{
    int size;

    Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
    switch (appWork.step) {
    case EXEC_START:
        size = mcGetFileWorkSize(CARD_FILE_SAVE);
        appWork.buf = Memory.allocHeap(size, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 4684);
        mcRequestLoad(CARD_FILE_SAVE, (u8 *)appWork.buf);
        appWork.step++;
        mc_auto_rno = 0;
        load_status = RESULT_NONE;
        mc_auto_GO = 0;
        mc_auto_timer = AUTO_LOAD_WAIT;
        /* fall through */
    case EXEC_RUN:
        if (checkLoad() == CHECK_END)
            appWork.step++;
        break;
    default:
        if (load_status == RESULT_OK) {
            Game.save = *(GAME_SAVE_DATA *)mcWork.buf;
            Game.data = Game.save;
            Game.setOptionConfig(&Game.save.option);
            for (int i = 0; i < PLAYER_MAX; i++)
                Game.isWarResetUnsaved[i] = 0;
        }
        mcFreeFileWorkArea();
        Memory.freeHeap(appWork.buf, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 4726);
        appWork.exec = NULL;
        setSystemProcessing(1);
        appWork.buf = NULL;
        mcWork.status = MC_IDLE;
        break;
    }
    switch (mc_auto_rno) {
    case 0:
        break;
    case 1: /* the data was loaded: MC_LOAD_END */
        if (--mc_auto_timer <= 0)
            mc_auto_GO = 1;
        break;
    }
}

static void inputYesNo()
{
    if (my_joy.trg & SCE_PADRdown) {
        if (appWork.cursor == CURSOR_YES) {
            SE_request = 1;
            SE_code = SE_OK_TITLE;
            mcInputYesNo(0);
        } else {
            SE_request = 1;
            SE_code = SE_OK_TITLE;
            mcInputYesNo(1);
        }
    } else if (my_joy.trg & SCE_PADRup) {
        SE_request = 1;
        SE_code = SE_CANCEL;
        appWork.cursor = CURSOR_NO;
        mcInputYesNo(1);
    } else if (m_ss_key_buff & (SCE_PADLleft | SCE_PADLright)) {
        menu_cursor[0] = appWork.cursor ^= 1;
        cursor_move = 1;
    }
}

/* Gets the state of loading from the library and shows it. Returns CHECK_RESULT. */
static int checkLoad()
{
    int text = -1;
    int result = CHECK_BUSY;

    appWork.status_old = appWork.status;
    appWork.status = mcGetStatus();
    appWork.port = 0;
    appWork.data_no = 0;
    if (appWork.status & MC_WAIT_YES_NO)
        inputYesNo();
    else
        appWork.cursor = CURSOR_YES;
    if (!(appWork.status & MC_ACCESS_ERROR)) {
        appWork.field_0x24 = 0;
        if (appWork.status & MC_WAIT_CHECK) {
            if ((my_joy.trg & SCE_PADRdown) || mc_auto_GO == 1) {
                if (Game.memoryCardMode != cMemoryCard::MODE_AUTO_LOAD || appWork.status != MC_LOAD_END) {
                    SE_request = 1;
                    SE_code = SE_OK_TITLE;
                }
                mcInputCheck();
            }
        }
    }
    if (appWork.status & MC_WAIT_PORT)
        mcInputPortNo(appWork.port);
    else
        appWork.port = 0;
    if (appWork.status & MC_WAIT_DATA)
        mcInputDataNo(appWork.data_no);
    else
        appWork.data_no = 0;
    ss_w[WORK_YES_NO].action = SS_OFF;
    ss_w[WORK_CURSOR].action = SS_OFF;
    ss_w[WORK_CURSOR].timer = 0;
    switch (appWork.status) {
    case MC_IDLE:
        result = CHECK_END;
        break;
    case MC_START:
        text = TEXT_CHECKING;
        break;
    case MC_CHECK_CARD:
        text = TEXT_CHECKING;
        break;
    case MC_LOAD_HEADER:
    case MC_SELECT_PORT:
        text = TEXT_CHECKING;
        break;
    case MC_NO_CARD:
        if (Game.memoryCardMode == cMemoryCard::MODE_AUTO_LOAD) {
            exit_status = EXIT_NO_CARD;
        } else {
            exit_status = EXIT_ERROR;
            disp_next = 1;
        }
        result = CHECK_END;
        break;
    case MC_NO_SAVE_FILE:
        if (Game.memoryCardMode == cMemoryCard::MODE_AUTO_LOAD)
            exit_status = EXIT_NO_DATA_START;
        else
            exit_status = EXIT_NO_DATA;
        load_status = RESULT_ERROR;
        result = CHECK_END;
        break;
    case MC_LOAD_HEADER_ERROR:
    case MC_LOAD_ERROR:
        text = Game.memoryCardMode == cMemoryCard::MODE_AUTO_LOAD ? TEXT_AUTO_LOAD_FAILED : TEXT_LOAD_FAILED;
        load_status = RESULT_ERROR;
        exit_status = EXIT_LOAD_ERROR;
        disp_next = 1;
        result = CHECK_END_TEXT;
        break;
    case MC_INVALID_FILE:
    case MC_INVALID_DATA:
        text = TEXT_LOAD_FAILED_BROKEN;
        load_status = RESULT_ERROR;
        exit_status = EXIT_BROKEN;
        result = CHECK_END;
        break;
    case MC_LOAD_ASK:
        text = TEXT_LOAD;
        dispYesNo();
        break;
    case MC_LOAD_END:
        text = TEXT_LOAD_OK;
        exit_status = EXIT_OK;
        load_status = RESULT_OK;
        result = CHECK_END_TEXT;
        if (Game.memoryCardMode == cMemoryCard::MODE_AUTO_LOAD)
            mc_auto_rno = 1;
        else
            disp_next = 1;
        break;
    case MC_LOAD:
        text = TEXT_LOADING;
        break;
    case MC_NO_SPACE_ASK:
    case MC_NO_SPACE:
        text = TEXT_NO_SPACE_START;
        dispYesNo();
        exit_status = EXIT_NO_SPACE;
        break;
    }
    if (text != -1) {
        if (text == TEXT_NO_CARD) {
            ss_w[WORK_MESSAGE].action = SS_ON;
            ss_w[WORK_MESSAGE].timer = 0;
            ss_w[WORK_MESSAGE].dataNo = text;
            ss_w[WORK_CURSOR].action = SS_OFF;
            ss_w[WORK_YES_NO].action = SS_OFF;
        } else if (mcwk.isQuiet != 1) {
            ss_w[WORK_MESSAGE].action = SS_ON;
            ss_w[WORK_MESSAGE].timer = 0;
            ss_w[WORK_MESSAGE].dataNo = text;
        }
    }
    return result;
}

/* Gets the state of saving from the library and shows it. Returns CHECK_RESULT. */
static int checkSave()
{
    int text = -1;
    int result = CHECK_BUSY;
    int id;

    appWork.status_old = appWork.status;
    appWork.status = mcGetStatus();
    appWork.port = 0;
    appWork.data_no = 0;
    cursor_move = 0;
    if (appWork.status & MC_WAIT_YES_NO)
        inputYesNo();
    else
        appWork.cursor = CURSOR_YES;
    menu_cursor[0] = appWork.cursor;
    if (!(appWork.status & MC_ACCESS_ERROR)) {
        appWork.field_0x24 = 0;
        if (appWork.status & MC_WAIT_CHECK) {
            if (my_joy.trg & SCE_PADRdown) {
                SE_request = 1;
                SE_code = SE_OK_TITLE;
                mcInputCheck();
            }
        }
    }
    if (appWork.status & MC_WAIT_DATA) {
        mcWork.select = appWork.data_no;
        setupSaveData(appWork.data_no);
    } else {
        appWork.data_no = 0;
    }
    ss_w[WORK_YES_NO].action = SS_OFF;
    ss_w[WORK_CURSOR].action = SS_OFF;
    ss_w[WORK_CURSOR].timer = 0;
    switch (appWork.status) {
    case MC_IDLE:
        result = CHECK_END;
        break;
    case MC_START:
        break;
    case MC_CHECK_CARD:
    case MC_LOAD_HEADER:
    case MC_SELECT_PORT:
        text = TEXT_CHECKING;
        break;
    case MC_NO_CARD:
        text = TEXT_NO_CARD;
        disp_next = 1;
        exit_status = EXIT_CANCEL;
        break;
    case MC_FORMAT_ASK:
        text = TEXT_NO_FORMAT;
        dispYesNo();
        exit_status = EXIT_CANCEL;
        break;
    case MC_FORMAT:
        text = TEXT_FORMATTING;
        break;
    case MC_FORMAT_ERROR:
        text = TEXT_FORMAT_FAILED;
        disp_next = 1;
        result = CHECK_END_TEXT;
        break;
    case MC_CREATE_ASK:
        text = TEXT_CREATE;
        dispYesNo();
        exit_status = EXIT_CANCEL;
        break;
    case MC_CREATE:
        text = TEXT_SAVING;
        break;
    case MC_WAIT_CREATE_DATA:
        id = mcGetTargetFileId();
        if (id == CARD_FILE_ICON_SYS) {
            mcSetFileCreateData(CARD_FILE_ICON_SYS, iconSys);
        } else if (id == CARD_FILE_ICON_0) {
            mcSetFileCreateData(CARD_FILE_ICON_0, icon0);
        } else if (id == CARD_FILE_ICON_1) {
            mcSetFileCreateData(CARD_FILE_ICON_1, icon1);
        } else if (id != CARD_FILE_ICON_2) {
            scePrintf("create id error. id=%d\n", id);
            break;
        } else {
            mcSetFileCreateData(CARD_FILE_ICON_2, icon2);
        }
        text = TEXT_SAVING;
        break;
    case MC_SAVE:
        text = TEXT_SAVING;
        break;
    case MC_CREATE_ERROR:
    case MC_SAVE_ERROR:
        text = TEXT_SAVE_FAILED;
        disp_next = 1;
        exit_status = EXIT_ERROR;
        mcWork.exec = NULL;
        result = CHECK_END;
        break;
    case MC_LOAD_HEADER_ERROR:
        text = TEXT_NO_CARD;
        disp_next = 1;
        exit_status = EXIT_ERROR;
        result = CHECK_END;
        break;
    case MC_SAVE_ASK:
        text = TEXT_OVERWRITE;
        dispYesNo();
        break;
    case MC_OVERWRITE_ASK:
        text = TEXT_OVERWRITE;
        dispYesNo();
        exit_status = EXIT_CANCEL;
        break;
    case MC_SAVE_END:
        text = TEXT_SAVE_OK;
        save_status = RESULT_OK;
        disp_next = 1;
        exit_status = EXIT_OK;
        break;
    case MC_NO_SPACE:
        text = TEXT_NO_SPACE;
        disp_next = 1;
        exit_status = EXIT_CANCEL;
        break;
    case MC_INVALID_FILE:
        text = TEXT_BROKEN;
        disp_next = 1;
        exit_status = EXIT_CANCEL;
        break;
    }
    if (text != -1) {
        if (text == TEXT_NO_CARD) {
            ss_w[WORK_MESSAGE].action = SS_ON;
            ss_w[WORK_MESSAGE].timer = 0;
            ss_w[WORK_MESSAGE].dataNo = text;
            ss_w[WORK_CURSOR].action = SS_OFF;
            ss_w[WORK_YES_NO].action = SS_OFF;
        } else if (mcwk.isQuiet != 1) {
            ss_w[WORK_MESSAGE].action = SS_ON;
            ss_w[WORK_MESSAGE].timer = 0;
            ss_w[WORK_MESSAGE].dataNo = text;
        }
    }
    return result;
}

static void dispYesNo()
{
    ss_w[WORK_YES_NO].action = SS_ON;
    ss_w[WORK_YES_NO].dataNo = TEXT_YES_NO;
    ss_w[WORK_CURSOR].request = 1;
    ss_w[WORK_CURSOR].action = SS_FADE_IN;
    ss_w[WORK_CURSOR].timer = 0;
    ss_w[WORK_CURSOR].pos.x = MC_Menu1CursorData[menu_cursor[0]][0];
    ss_w[WORK_CURSOR].pos.y = MC_Menu1CursorData[menu_cursor[0]][1];
}

/* Gets the state of the check of the card from the library: mcwk.status. Returns CHECK_RESULT. */
int firstCheckSub()
{
    int text = -1;
    int result = CHECK_BUSY;

    mcwk.status = mcGetStatus();
    switch (mcwk.status) {
    case MC_IDLE:
        result = CHECK_END;
        break;
    case MC_START:
    case MC_CHECK_CARD:
    case MC_LOAD_SYSTEM:
    case MC_LOAD_SYSTEM_END:
        break;
    case MC_NO_CARD_ASK:
        text = TEXT_NO_CARD;
        break;
    case MC_NO_SPACE_ASK:
    case MC_CARD_OK:
    case MC_NO_SAVE_FILE_ASK:
    case MC_BROKEN_SYSTEM_ASK:
        break;
    }
    if (text != -1) {
        if (text == TEXT_NO_CARD) {
            ss_w[WORK_MESSAGE].action = SS_ON;
            disp_next = 1;
            ss_w[WORK_MESSAGE].timer = 0;
            ss_w[WORK_MESSAGE].dataNo = text;
            ss_w[WORK_CURSOR].action = SS_OFF;
            ss_w[WORK_YES_NO].action = SS_OFF;
        }
    }
    return result;
}

/* Fades the whole screen in at the start; at the end fades it to black, together with the music. */
void cMemoryCard::BlackOut()
{
    VEC pos[4];

    switch (blackOut.step) {
    case SSBlackOut::STEP_NONE:
        return;
    case SSBlackOut::STEP_INIT:
        blackOut.step = SSBlackOut::STEP_FADE;
        if (blackOut.kind == SSBlackOut::KIND_DARK) {
            blackOut.timer = 0;
            blackOut.alpha = 0;
            blackOut.speed = 16;
            if (Adx.getChannelByPurpose(cADX::PURPOSE_BGM) != cADX::CHANNEL_NONE) {
                Adx.fadeSetStream(Adx.getChannelByPurpose(cADX::PURPOSE_BGM), cADX::FADE_OUT, SSBlackOut::MUSIC_FADE_TIME, -1.0f);
                blackOut.musicTimer = SSBlackOut::MUSIC_TIME;
            }
        } else {
            blackOut.timer = 0;
            blackOut.alpha = SSBlackOut::ALPHA_MAX;
            blackOut.speed = -4;
        }
        break;
    case SSBlackOut::STEP_FADE:
        blackOut.musicTimer--;
        switch (blackOut.kind) {
        case SSBlackOut::KIND_DARK:
            if (--blackOut.timer <= 0) {
                blackOut.timer = 1;
                blackOut.alpha += blackOut.speed;
                if (blackOut.alpha >= SSBlackOut::ALPHA_MAX) {
                    blackOut.timer = 15;
                    blackOut.alpha = SSBlackOut::ALPHA_MAX;
                    blackOut.step++;
                }
            }
            break;
        case SSBlackOut::KIND_BRIGHT:
            if (blackOut.state == SSBlackOut::STATE_START) {
                if (--blackOut.timer <= 0) {
                    blackOut.timer = 1;
                    blackOut.alpha += blackOut.speed;
                    if (blackOut.alpha <= 0) {
                        blackOut.timer = 0;
                        blackOut.alpha = 0;
                        blackOut.step++;
                        blackOut.state = SSBlackOut::STATE_WAIT;
                    }
                }
            }
            break;
        }
        break;
    case SSBlackOut::STEP_WAIT:
        blackOut.musicTimer--;
        blackOut.timer--;
        if (blackOut.timer <= 0 && blackOut.musicTimer <= 0) {
            blackOut.step = SSBlackOut::STEP_END;
            blackOut.state = SSBlackOut::STATE_END;
        }
        break;
    case SSBlackOut::STEP_END:
        break;
    }
    pos[0][0] = -10.0f;
    pos[0][1] = -10.0f;
    pos[0][2] = 65535.0f;
    pos[0][3] = 1.0f;
    pos[1][0] = 522.0f;
    pos[1][1] = -10.0f;
    pos[1][2] = 65535.0f;
    pos[1][3] = 1.0f;
    pos[2][0] = -10.0f;
    pos[2][1] = 234.0f;
    pos[2][2] = 65535.0f;
    pos[2][3] = 1.0f;
    pos[3][0] = 522.0f;
    pos[3][1] = 234.0f;
    pos[3][2] = 65535.0f;
    pos[3][3] = 1.0f;
    Draw_Poly_2d(pos, blackOut.alpha << 24);
}

/* The data of a player who has none yet. */
void cMemoryCard::SetupDefaultData()
{
    s16 i;

    memset(&SELECT_PLAYER, 0, sizeof(Game.data.player));
    memset(Game.data.itemLevel, 0, 0xB8);
    for (i = 0; i < PLAYER_MAX; i++)
        PlCtrl.set_plBaseData_ID(i, &Game.plAttr[i], Game.levelData[i]);
    Setup1stPLData();
    Setup1stGameData();
    Setup1stMusicGalleryData();
    Setup1stMovieGalleryData();
    Game.setDefaultOption(true);
    Game.getOptionConfig(&Game.data.option);
    Game.save.option = Game.data.option;
    for (i = 0; i < PLAYER_MAX; i++)
        Game.freeLevel[i] = FREE_LEVEL_STORY;
    Game.battleStartNum[0] = 0;
    Game.battleStartNum[1] = 0;
}

void cMemoryCard::Setup1stMusicGalleryData()
{
    Game.save.musicGallery[0] = Game.data.musicGallery[0] = 0xF;
    Game.save.musicGallery[1] = Game.data.musicGallery[1] = 0;
}

void cMemoryCard::Setup1stMovieGalleryData()
{
    Game.save.movieGallery[0] = Game.data.movieGallery[0] = 0x10000001;
    Game.save.movieGallery[1] = Game.data.movieGallery[1] = 0;
}

/* Sets the data of all players, the items and the last selections to those of a new game. */
void cMemoryCard::Setup1stPLData()
{
    s16 i;
    s16 j;

    for (i = 0; i < PLAYER_MAX; i++) {
        Game.data.player[i].level = 0;
        Game.data.player[i].exp = 0;
        Game.data.player[i].battleNum[0] = 0;
        Game.data.player[i].battleNum[1] = 0;
        Game.data.player[i].battleCounter[0] = 0;
        Game.data.player[i].battleCounter[1] = 0;
        for (j = 1; j < PL_WEAPON_MAX; j++)
            Game.data.player[i].weaponLevel[j] = 0;
        Game.data.player[i].extraStage = STAGE_NONE;
        Game.data.player[i].weaponLevel[0] = 1;
        Game.data.player[i].wepNo = 0;
        Game.data.player[i].countryNum = FirstCountryNum[i];
        Game.data.player[i].wepLevel = 1;
        for (j = 0; j < PLUS_ITEM_MAX; j++)
            Game.data.player[i].item[j] = ITEM_NONE;
        Game.data.player[i].hasRyuha[0] = 0;
        Game.data.player[i].hasRyuha[1] = 0;
        Game.data.player[i].ryuha[0] = RYUHA_NONE;
        Game.data.player[i].ryuha[1] = RYUHA_NONE;
        Game.data.player[i].difficulty[0] = DIFFICULTY_NONE;
        Game.data.player[i].difficulty[1] = DIFFICULTY_NONE;
        SELECT_PLAYER.resultLord[0] = LORD_NONE;
        SELECT_PLAYER.resultLord[1] = LORD_NONE;
        Game.init_country_status(i);
        Game.init_general_status(i);
    }
    for (j = 0; j < PLAYER_MAX; j++)
        Game.data.player[j].defeatedLordFlag = HistoryMaskData[j];
    Game.save = Game.data;
    for (j = 0; j < 0x50; j++)
        Game.data.itemLevel[j] = 0;
    Game.playerId[0] = Game.playerId[1] = Game.ConvertPLID(0);
    Game.storyCursor = Game.freeCursor = 0;
    for (j = 0; j < PLAYER_MAX; j++)
        Game.field_0x712e[0] = 0;
}

/* The war starts over for the character that has won it. */
static void resetPlayerData(u16)
{
    SELECT_PLAYER.battleNum[0] = 0;
    SELECT_PLAYER.battleNum[1] = 0;
    SELECT_PLAYER.battleCounter[0] = 0;
    SELECT_PLAYER.battleCounter[1] = 0;
    SELECT_PLAYER.countryNum = FirstCountryNum[Game.selectPlayerNo];
    SELECT_PLAYER.difficulty[Game.mode] = DIFFICULTY_NONE;
    Game.difficulty[Game.selectPlayerNo] = DIFFICULTY_NONE;
    SELECT_PLAYER.extraStage = STAGE_NONE;
    SELECT_PLAYER.resultLord[Game.mode] = LORD_NONE;
    Game.init_country_status(Game.selectPlayerNo);
    Game.init_general_status(Game.selectPlayerNo);
}

void cMemoryCard::Setup1stGameData()
{
    Game.save.usablePlayer = Game.data.usablePlayer = USABLE_START;
    Game.data.difficultyNum = Game.save.difficultyNum = 3;
}

/* 1 = the game was won with this character. kind: the difficulty, or ENDING_ANY */
int cMemoryCard::CheckEndingData(u16 no, u8 kind)
{
    switch (kind) {
    case ENDING_ANY:
        for (s16 i = 0; i < ENDING_KIND_MAX; i++) {
            if (Game.data.ending[i][no] != 0)
                return 1;
        }
        return 0;
    case DIFFICULTY_EASY:
    case DIFFICULTY_NORMAL:
    case DIFFICULTY_HARD:
    case DIFFICULTY_EXTRA:
        return Game.data.ending[kind][no] != 0;
    default:
        return 0;
    }
}
