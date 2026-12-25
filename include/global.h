/* The global state of the game. */
#ifndef GLOBAL_H
#define GLOBAL_H

#include "libgraph.h"
#include "vec.h"

/* Flags of the running program, named as in its flag editor; 12, 13 and 15 have no name there. */
enum SYS_FLAG
{
    SYS_GAME = 0,
    SYS_DEBUG = 1,
    SYS_FLAG_VIEW = 2,
    SYS_SCRATCH = 3,
    SYS_SOFT_RESET = 4,
    SYS_E3_MODE = 5,
    SYS_EXCEPTION = 6,
    SYS_RECT_OUT = 7,
    SYS_PAUSE = 8,
    SYS_LOADING = 9,
    SYS_MOT_EVENT = 10,
    SYS_STAGE = 11,
    SYS_EVENT_WAIT = 12, /* from the request of an event or a mission panel to its last frame: the game cannot be paused */
    SYS_EVENT_PLAY = 13, /* a cutscene is shown */
    SYS_PAD_DISCONNECT = 14,
    SYS_EVENT = 15,      /* RoomBase::check_Event() has started an event of the room */
    SYS_SOFT_RESET_NG = 16,
    SYS_PAL = 17
};

/* Debug switches of the developers. */
enum DEBUG_FLAG
{
    DBG_EXEPTION_DISP = 0,
    DBG_NO_DEBUG_DISP = 1,
    DBG_VRAM_VIEW_MODE = 2,
    DBG_MODE_CHAR_MACHINE = 3,
    DBG_VIBRATE_OFF = 4,
    DBG_BGM_MUTE = 5,
    DBG_SE_MUTE = 6,
    DBG_SCROLL_OFF = 7,
    DBG_DEBUG_CAMERA = 8,
    DBG_LOG_DISP_OFF = 9,
    DBG_SCROLL_ATARI_DISP = 10,
    DBG_IOP_REBOOT_OFF = 11,
    DBG_MEM_CHAIN_DISP = 12,
    DBG_ROOM_JUMP = 13,
    DBG_NO_EMSET = 14,
    DBG_TXT_EMSET = 15,
    DBG_INABA_MACHINE = 16,
    DBG_NISHIMURA_MACHINE = 17,
    DBG_SAITOU_MACHINE = 18,
    DBG_KITAMURA_MACHINE = 19,
    DBG_SHIMAMORI_MACHINE = 20,
    DBG_Z_VIEW = 21,
    DBG_BRIGHTNESS_VIEW = 22,
    DBG_ALL_NO_DIE = 23,
    DBG_CAPTURE_MODE = 24,
    DBG_MOT_STOP = 25,
    DBG_TANABE_MACHINE = 26,
    DBG_MORI_MACHINE = 27,
    DBG_T10000 = 28,
    DBG_SCROLL_CLIP_OFF = 29,
    DBG_MOUSE_CURSOR_SHOW = 30,
    DBG_TANABE_CAMERA = 31,
    DBG_PL_Y_MANUAL_CONTROL = 32,
    DBG_COCKPIT_OFF = 33,
    DBG_EM_SET_TOOL = 34,
    DBG_ATARI_CHECKER = 35,
    DBG_VRAM_INFO_DISP = 36,
    DBG_EVENT_CAMERA = 37,
    DBG_YOSHIZUMI_MACHINE = 38,
    DBG_NO_EFFSET = 39,
    DBG_SEQUENCE_ADMIN = 40,
    DBG_AUTO_LOOP = 41,
    DBG_PL_NO_DAMAGE = 42,
    DBG_EVCAM_TOOL = 43,
    DBG_STAGE_ALL = 44,
    DBG_PLAYER_ALL = 45,
    DBG_TANABE_ROTATE = 46,
    DBG_PLAYER_TEST = 47,
    DBG_EFF_TOOL_REC = 48,
    DBG_USB_WIN_HIDE = 49,
    DBG_BG_MOVE = 50,
    DBG_READ_SIZE_LOG = 51,
    DBG_DEATH_13 = 52,
    DBG_TECH_ALL = 53,
    DBG_ATARI_EASY = 54,
    DBG_USB_USE = 55,
    DBG_WEAPON_ALL = 56,
    DBG_ITEM_ALL = 57,
    DBG_CPU_TEST = 58,
    DBG_MISSIONPANEL_VIEW = 59,
    DBG_PERFORMANCE_CHECK = 60,
    DBG_SHOW_HEAP_PROG_ALLOC_FREE = 61,
    DBG_NOT_DEATH = 62,
    DBG_PL_SUPER_JUMP = 63,
    DBG_STOP_MESSAGE = 64,
    DBG_OOI_MACHINE = 65,
    DBG_PLAYER_INFO = 66,
    DBG_ALL_EVENT = 67,
    DBG_AUTO_EVENT = 68,
    DBG_HUTTOBI_MODE = 69,
    DBG_CPU_DATA = 70,
    DBG_MEMORY_CARD_TEST = 71,
    DBG_ENDING = 72,
    DBG_INPUT_LEVEL = 73,
    DBG_MSG_TEST = 74,
    DBG_SE_HISTORY_DISP_EZ = 75,
    DBG_EVENT_LINE_DRAW_ON = 76,
    DBG_STAGE_SELECT = 77,
    DBG_EM_PACK_OFF = 78,
    DBG_COLORFUL_WIPE = 79,
    DBG_CHEAT_INPUT = 80,
    DBG_TAKEDA_ESCAPE = 81,
    DBG_TAKEDA_DIE = 82,
    DBG_AUTO_LOOP_EZ = 83,
    DBG_KYOTEN_DRAW = 84,
    DBG_COMPLETE_DATA = 85
};

/* What is frozen, and what is not drawn (.._DISP). */
enum STOP_FLAG
{
    STOP_PLAYER = 0,
    STOP_SUB_CHAR = 1,
    STOP_ENEMY = 2,
    STOP_VIBRATE = 3,
    STOP_OBJ = 4,
    STOP_CAMERA = 5,
    STOP_BG = 6,
    STOP_MESSAGE = 7,
    STOP_SE = 8,
    STOP_BGM = 9,
    STOP_PAD1 = 10,
    STOP_PAD2 = 11,
    STOP_SCENARIO = 12,
    STOP_COCKPIT = 13,
    STOP_PL_DISP = 14,
    STOP_EM_DISP = 15,
    STOP_EFF00 = 16,
    STOP_EFF01 = 17,
    STOP_EFF02 = 18,
    STOP_EFF03 = 19,
    STOP_EFF00_DISP = 20,
    STOP_EFF01_DISP = 21,
    STOP_EFF02_DISP = 22,
    STOP_EFF03_DISP = 23,
    STOP_COCKPIT_DISP = 24,
    STOP_BG_DISP = 25,
    STOP_ALPHA_FOG = 26,
    STOP_CINESCO = 27,
    STOP_CINESCO_DISP = 28,
    STOP_MESSAGE_2 = 29,
    STOP_MESSAGE_DISP = 30,
    STOP_EVENT = 31,
    STOP_STAGE = 32,
    STOP_EVENT_DISP = 33,
    STOP_SCROLL_DISP = 34,
    STOP_TIMER = 35,
    STOP_36 = 36 /* has no name in the editor; always set with STOP_TIMER */
};

enum
{
    JOY_BUTTON_MAX = 16
};

/* One controller, as the game reads it. The buttons are bits (SCE_PAD.. of libpad.h). */
struct JOY_WORK
{
    u16 on;                          /* 0x00: held */
    u16 old;                         /* 0x02: held in the last frame */
    u16 trg;                         /* 0x04: pressed in this frame */
    u16 off;                         /* 0x06: released in this frame */
    u8 field_0x08[4];                /* 0x08: not used */
    u32 analog2Digital;              /* 0x0C: the left stick also counts as the arrow buttons */
    u8 field_0x10[2];                /* 0x10: not used */
    u16 repeat;                      /* 0x12: pressed, and repeatedly while it is held */
    u16 repeatSlow;                  /* 0x14 */
    s8 repeatTime[JOY_BUTTON_MAX];     /* 0x16: frames until the next repeat */
    s8 repeatSlowTime[JOY_BUTTON_MAX]; /* 0x26 */
    u8 rawRightX;                    /* 0x36: the raw values of the sticks, 255 = left and up */
    u8 rawRightY;                    /* 0x37 */
    u8 rawLeftX;                     /* 0x38 */
    u8 rawLeftY;                     /* 0x39 */
    u8 pressUp;                      /* 0x3A: pressure of each button, 0 to 255 */
    u8 pressDown;                    /* 0x3B */
    u8 pressLeft;                    /* 0x3C */
    u8 pressRight;                   /* 0x3D */
    u8 pressTriangle;                /* 0x3E */
    u8 pressCross;                   /* 0x3F */
    u8 pressSquare;                  /* 0x40 */
    u8 pressCircle;                  /* 0x41 */
    u8 pressL1;                      /* 0x42 */
    u8 pressR1;                      /* 0x43 */
    u8 pressL2;                      /* 0x44 */
    u8 pressR2;                      /* 0x45 */
    s8 leftX;                        /* 0x46: the sticks, 0 in the middle, right and up are positive */
    s8 leftY;                        /* 0x47 */
    s8 rightX;                       /* 0x48 */
    s8 rightY;                       /* 0x49 */
    f32 angle;                       /* 0x4C: of the left stick or the arrow buttons */
    f32 worldAngle;                  /* 0x50: the same direction in the world: turned by the angle of the camera */
};

/* The display registers of the GS: which part of its memory is shown. */
struct capGsDispEnv
{
    sceGsDispEnv env; /* 0x00: the circuit that shows the frame */
    u64 dispfb1;      /* 0x28: a second circuit, see MainSetRect() */
    u64 display1;     /* 0x30 */
};

/* The registers of the GS for the two frame buffers (Sony's sceGsDBuffDc, changed by Capcom). */
struct capGsDBuffDc
{
    capGsDispEnv disp[2]; /* 0x000 */
    sceGifTag giftag0;    /* 0x070: a packet for each frame buffer; it ends before or after the clearing */
    sceGsDrawEnv1 draw01; /* 0x080 */
    sceGsDrawEnv2 draw02; /* 0x100 */
    sceGsClear clear0;    /* 0x180: the colour that the frame is cleared with */
    sceGifTag giftag1;    /* 0x1E0 */
    sceGsDrawEnv1 draw11; /* 0x1F0 */
    sceGsDrawEnv2 draw12; /* 0x270 */
    sceGsClear clear1;    /* 0x2F0 */
    sceGifTag giftag2;    /* 0x350: the second buffer, see MainSetRect(); it does not write to the depth buffer */
    sceGsDrawEnv1 draw21; /* 0x360 */
    sceGsDrawEnv2 draw22; /* 0x3E0 */
    sceGsClear clear2;    /* 0x460 */
};

/* The number of depths in each group of drawing chains. */
enum
{
    SYS_OT_NUM = 0x100,
    SYS_OT_FRONT_NUM = 0x20,
    SYS_OT_BACK_NUM = 0x20,
    SYS_OT_MOJI_NUM = 2
};

struct SYSTEM_WORK
{
    JOY_WORK pad[2];         /* 0x000 */
    u32 frame;               /* 0x0A8: frame counter */
    u32 bufferNo;            /* 0x0AC: the frame buffer that is drawn now, 0 or 1 */
    u32 nextBufferNo;        /* 0x0B0: the frame buffer that the vertical blank shows during loading */
    u32 oddField;            /* 0x0B4: 1 while GS_CSR shows the even field: the next one is the odd field */
    u32 vsyncCount;          /* 0x0B8: counted by Main_Get_Vsync(), also during a pause */
    capGsDBuffDc dbuff;      /* 0x0C0 */
    sceGsDispEnv plainDisp[4]; /* 0x580: GUESS: the name; never read. For VRAM_FRAME0, then VRAM_STENCIL, each with a
                                  second one 0x40 pages behind it */
    u8 field_0x620[4];       /* 0x620: not used */
    capGsDispEnv *dispNow;   /* 0x624: of the frame buffer that is shown now; never read */
    sceGsDrawEnv1 *draw1Now; /* 0x628 */
    sceGsDrawEnv2 *draw2Now; /* 0x62C */
    void *work;              /* 0x630: memory for the packets of the menus or of the stage, from HEAP_FIXED */
    void *workNow;           /* 0x634 */
    u16 startRoomNo;         /* 0x638: this and the next member are the room and the player that cGame starts with; nothing sets them */
    u16 startPlayerNo;       /* 0x63A */
    u8 field_0x63c[8];       /* 0x63C: not used */
    u16 scratchNo;           /* 0x644: the half of the scratchpad that DrawOt fills next */
    u8 bgMode;               /* 0x646: 1 = the frame is cleared with a colour; Set_bg_mode() */
    u8 bgModeOld;            /* 0x647: the value that Reset_bg_mode() restores */
    u8 bgROld;               /* 0x648 */
    u8 bgGOld;               /* 0x649 */
    u8 bgBOld;               /* 0x64A */
    u32 ot[SYS_OT_NUM];          /* 0x64C: drawing chains, cleared by Main_draw_clear() */
    u32 otFront[SYS_OT_FRONT_NUM]; /* 0xA4C: drawn last, with SYS_RECT_OUT only */
    u32 otBack[SYS_OT_BACK_NUM]; /* 0xACC: GUESS: the name; cleared, but never drawn */
    u32 mojiOt[SYS_OT_MOJI_NUM]; /* 0xB4C: the drawing chains of the debug text; 1 is drawn first, then 0 over it */
    u32 sysFlag[1];          /* 0xB54: SYS_FLAG */
    u32 sysFlagOld[1];       /* 0xB58: in the last frame */
    u32 debugFlag[3];        /* 0xB5C: DEBUG_FLAG */
    u32 stopFlag[2];         /* 0xB68: STOP_FLAG */
    u32 stopFlagOld[2];      /* 0xB70 */
    u8 field_0xb78[8];       /* 0xB78: not used */
    u32 roomFlag[8];         /* 0xB80: progress of the events of a room, ROOM_FLAG */
    u8 field_0xba0[0x10];    /* 0xBA0: not used */
};

extern SYSTEM_WORK Sys;

/* Flags are counted from the highest bit of the first word. */
inline void Flg_on(u32 *flag, u32 no) { flag[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32 *flag, u32 no) { flag[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline int Flg_ck(u32 *flag, u32 no) { return (flag[no >> 5] & (0x80000000 >> (no & 31))) != 0; }

/* The state of the random number generator. */
extern int Rnd_base;
extern int GameRndBase;
extern f32 GameRndBaseF;

/* 0, 0, 0, 1 */
extern VEC unitVec;
extern MTX unitMat;

#endif
