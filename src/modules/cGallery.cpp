/* The gallery: the profiles of the characters with their illustrations and voices, the movies, the music and the stages.
   The screens of the stages are never reached. */
#include "cGallery.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "CockpitParts_Counter.h"
#include "MovePolygon.h"
#include "SSCommon.h"
#include "cADX.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cIdPoly4F.h"
#include "cIdPoly4FT.h"
#include "cMovie.h"
#include "cSndSE.h"
#include "cTitle.h"
#include "cVoice.h"
#include "cVram.h"
#include "global.h"
#include "libpad.h"
#include "main_sub.h"
#include "pad.h"

/* File, sound and texture numbers */
enum
{
    FILE_MENU_ID = 0x133,
    FILE_PROFILE_ID = 0x135,
    FILE_MOVIE_ID = 0x137,
    FILE_MUSIC_ID = 0x139,
    FILE_STAGE_ID = 0x13B,
    FILE_ILLUST_ID = 0x13D,
    FILE_CHARA_MSG = 0x517,
    FILE_CHARA_REPLACE = 0x518,
    FILE_CHARA_FONT = 0x519,
    FILE_CHARA_ASCII = 0x51A,
    FILE_CHARA_TEX_0 = 0x51B,
    FILE_CHARA_TEX_1 = 0x51C,
    TEX_SMALL_FIRST = 0x30A, /* RealTime_Tex_tbl */
    TEX_SMALL_LAST = 0x31F,
    TEX_ILLUST_0 = 0x328,
    TEX_ILLUST_1 = 0x329,
    TEX_ILLUST_2 = 0x32A,
    TEX_ILLUST_3 = 0x32B
};

/* The indices of the textures in grIdStrManager */
enum
{
    TEXTURE_SMALL = 6, /* the first one of the characters */
    TEXTURE_STAGE = 15
};

enum
{
    MENU_MAX = 3,
    MOVIE_MAX = 29,
    MUSIC_MAX = 35,
    STAGE_MAX = 13,
    VOICE_MAX = 20,
    TITLE_TEX = 3,      /* the first texture with the titles of movies and music: each has 32, 16 below each other */
    TITLE_NONE = 30,    /* "???", in the second one: a title that is not known yet */
    NAME_NONE = 23,     /* "???" among the names of the characters */
    PAGE_LINES = 8,
    PART_ILLUST_MAX = 2 /* partNo: the voices come after the illustrations */
};

/* The characters in the order of their names in the texture: as in LORD, but with Toshiie after Kasuga */
enum
{
    CHARA_MASAMUNE = 0,
    CHARA_YUKIMURA = 1,
    CHARA_NOBUNAGA = 2,
    CHARA_NOUHIME = 3,
    CHARA_SHINGEN = 4,
    CHARA_KENSHIN = 5,
    CHARA_RANMARU = 6,
    CHARA_ITSUKI = 7,
    CHARA_SASUKE = 8,
    CHARA_MITSUHIDE = 9,
    CHARA_XAVIER = 10,
    CHARA_SHIMADSU = 11,
    CHARA_TADAKATSU = 12,
    CHARA_MATSU = 13,
    CHARA_KASUGA = 14,
    CHARA_TOSHIIE = 15,
    CHARA_HOUJO = 16,
    CHARA_MOURI = 17,
    CHARA_TOKUGAWA = 18,
    CHARA_CHOSOGABE = 19,
    CHARA_IMAGAWA = 20
};

/* loadStep of load_RealTimeTexture_2() and of load_RealTimeTexture() */
enum
{
    LOAD_INIT = 0,
    LOAD_REQUEST = 1,
    LOAD_WAIT = 2,

    LOAD_STAGE_INIT = 0,
    LOAD_STAGE_WAIT = 1
};

/* illustStep, foldStep and alphaStep */
enum
{
    ILLUST_STAND = 0,
    ILLUST_MOVE = 1,
    FOLD_START = 0,
    FOLD_NARROW = 1,
    FOLD_FLAT = 2,
    FOLD_END = 3,
    ALPHA_NONE = 0,
    ALPHA_START = 1,
    ALPHA_FADE = 2,
    ALPHA_BACK = 3 /* back to the start values */
};

/* The images of the menu */
enum
{
    MENU_POLY_LINE = 6,     /* four of each, but only three are used */
    MENU_POLY_LINE_ON = 10, /* lit: the selected one */
    MENU_POLY_LIGHT = 14,  /* not visible: this part of the texture is empty */
    MENU_POLY_CURSOR = 18, /* only three: copies that MPoly makes grow and fade out */
    MENU_POLY_MAX = 21
};

/* The images that all lists have */
enum
{
    LIST_POLY_UP = 10,   /* arrows that light up for a moment; the two before are the dark ones */
    LIST_POLY_DOWN = 11,
    LIST_POLY_RAIL = 12, /* the rail on which the scroll bar moves */
    LIST_POLY_BAR = 13
};

/* The images of the profiles */
enum
{
    PROFILE_POLY_FRAME_0 = 14, /* frames of the illustrations; _ON: lit, for the one under the cursor */
    PROFILE_POLY_FRAME_1 = 15,
    PROFILE_POLY_FRAME_0_ON = 16,
    PROFILE_POLY_FRAME_1_ON = 17,
    PROFILE_POLY_ROW = 18, /* the names */
    PROFILE_POLY_VOICE = 26, /* four images: the frame, the word, the dark arrows */
    PROFILE_POLY_VOICE_LEFT = 30, /* the arrows that light up */
    PROFILE_POLY_VOICE_RIGHT = 31,
    PROFILE_POLY_VOICE_NO_10 = 32,
    PROFILE_POLY_VOICE_NO_1 = 33,
    PROFILE_POLY_EXTRA = 34, /* four frames */
    PROFILE_POLY_EXTRA_ON = 38, /* four of them, one for each illustration */
    PROFILE_POLY_VOICE_ON = 42,
    PROFILE_POLY_SMALL_0 = 43, /* the small illustrations in the frames */
    PROFILE_POLY_SMALL_1 = 44,
    PROFILE_POLY_EXTRA_SMALL = 45, /* four images */
    PROFILE_POLY_CURSOR = 49,
    PROFILE_POLY_ONE = 50, /* for characters with only one illustration */
    PROFILE_POLY_ONE_ON = 51,
    PROFILE_POLY_ONE_SMALL = 52,
    PROFILE_POLY_NORMAL = 34, /* the images from here on are switched on later, when they are needed */
    PROFILE_POLY_MAX = 53
};

/* The images of the illustrations */
enum
{
    ILLUST_POLY_GROUND = 0,
    ILLUST_POLY_HELP = 1, /* which button leads back */
    ILLUST_POLY_LEFT_DARK = 2,
    ILLUST_POLY_RIGHT_DARK = 3,
    ILLUST_POLY_LEFT = 4, /* the arrows that light up */
    ILLUST_POLY_RIGHT = 5,
    ILLUST_POLY_HIGH_BACK = 6,
    ILLUST_POLY_HIGH = 7, /* the first and the second illustration, each with its own texture */
    ILLUST_POLY_SQUARE_BACK = 9,
    ILLUST_POLY_SQUARE = 10,
    ILLUST_POLY_WIDE_BACK = 12,
    ILLUST_POLY_WIDE = 13,
    ILLUST_POLY_HIGH_BACK_2 = 15, /* behind the second illustration */
    ILLUST_POLY_SQUARE_BACK_2 = 16,
    ILLUST_POLY_WIDE_BACK_2 = 17,
    ILLUST_POLY_SLASH = 18, /* between the two numbers */
    ILLUST_POLY_NUM = 19, /* the number of illustrations */
    ILLUST_POLY_NO = 20,  /* the number of the one that is shown */
    ILLUST_POLY_MAX = 21
};

/* CHARA_ILLUST_DATA::ILLUST::kind: the shape */
enum
{
    ILLUST_NONE = 0,
    ILLUST_HIGH = 1,
    ILLUST_SQUARE = 2,
    ILLUST_WIDE = 3
};

enum
{
    MOVIE_POLY_ROW = 14,
    MOVIE_POLY_MAX = 23
};

enum
{
    MUSIC_POLY_ROW = 14,
    MUSIC_POLY_NO_10 = 31,
    MUSIC_POLY_NO_1 = 39,
    MUSIC_POLY_EFFECT = 47, /* a copy of each row that grows and fades out while the music of the row plays */
    MUSIC_POLY_EFFECT_NOW = MUSIC_POLY_EFFECT + 1, /* the copy of the selected row, which is larger */
    MUSIC_POLY_MAX = 55
};

enum
{
    STAGE_POLY_ROW = 14,
    STAGE_POLY_AREA = 22,
    STAGE_POLY_TEXT = 31, /* the screen with the text starts here */
    STAGE_POLY_TITLE = 34,
    STAGE_POLY_MAX = 36
};

/* For change_pos(): moves on without an end */
#define POS_NO_END -10000.0f

struct CHARA_ILLUST_DATA
{
    struct ILLUST
    {
        u32 kind; /* 0x0: ILLUST_HIGH and so on */
        u32 tex;  /* 0x4: file */
    };

    int num;                               /* 0x00 */
    ILLUST illust[cGallery::ILLUST_MAX];   /* 0x04 */
};

struct CHARA_VOICE_DATA
{
    int kind; /* 0x0: cGallery::VOICE_KIND */
    u32 no;   /* 0x4: of this character */
};

/* The files for cMsgManager */
struct STAGE_MSG_DATA
{
    u32 msgFile;     /* 0x00 */
    u32 replaceFile; /* 0x04 */
    u32 fontFile;    /* 0x08 */
    u32 asciiFile;   /* 0x0C */
    u32 tex[5];      /* 0x10 */
};

/* The rows of the profiles: which character each one shows */
int chara_list[cGallery::CHARA_MAX] = {
    CHARA_NOBUNAGA, CHARA_MASAMUNE, CHARA_YUKIMURA, CHARA_KASUGA, CHARA_NOUHIME, CHARA_SHINGEN, CHARA_KENSHIN, CHARA_SASUKE,
    CHARA_RANMARU, CHARA_ITSUKI, CHARA_XAVIER, CHARA_TADAKATSU, CHARA_MITSUHIDE, CHARA_SHIMADSU, CHARA_MATSU, CHARA_TOSHIIE,
    CHARA_HOUJO, CHARA_MOURI, CHARA_TOKUGAWA, CHARA_CHOSOGABE, CHARA_IMAGAWA, cGallery::CHARA_EXTRA
};

/* The illustrations of each character, by its number, as in the tables below. The entries after num are filled up with some texture. */
CHARA_ILLUST_DATA chara_Illust_tbl[cGallery::CHARA_MAX] = {
    { 2, { { ILLUST_HIGH, 0x32A }, { ILLUST_HIGH, 0x32B },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_SQUARE, 0x32C }, { ILLUST_HIGH, 0x32D },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x32E }, { ILLUST_HIGH, 0x32F },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 1, { { ILLUST_HIGH, 0x330 }, { ILLUST_HIGH, 0x328 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x331 }, { ILLUST_HIGH, 0x332 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x333 }, { ILLUST_HIGH, 0x334 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_SQUARE, 0x335 }, { ILLUST_HIGH, 0x336 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x337 }, { ILLUST_WIDE, 0x338 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x339 }, { ILLUST_WIDE, 0x33A },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_SQUARE, 0x33B }, { ILLUST_HIGH, 0x33C },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x33D }, { ILLUST_HIGH, 0x33E },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_SQUARE, 0x33F }, { ILLUST_HIGH, 0x340 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 1, { { ILLUST_HIGH, 0x341 }, { ILLUST_HIGH, 0x328 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x342 }, { ILLUST_HIGH, 0x343 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x344 }, { ILLUST_HIGH, 0x345 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x328 }, { ILLUST_SQUARE, 0x329 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 1, { { ILLUST_SQUARE, 0x346 }, { ILLUST_HIGH, 0x328 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_HIGH, 0x347 }, { ILLUST_HIGH, 0x348 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 1, { { ILLUST_HIGH, 0x349 }, { ILLUST_HIGH, 0x328 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 2, { { ILLUST_SQUARE, 0x34A }, { ILLUST_WIDE, 0x34B },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 1, { { ILLUST_HIGH, 0x34C }, { ILLUST_HIGH, 0x328 },
           { ILLUST_NONE, 0x328 }, { ILLUST_NONE, 0x328 } } },
    { 4, { { ILLUST_HIGH, 0x34D }, { ILLUST_HIGH, 0x34E },
           { ILLUST_SQUARE, 0x34F }, { ILLUST_WIDE, 0x350 } } }
};

/* The textures with the small illustrations */
int RealTime_Tex_tbl[cGallery::CHARA_MAX] = {
    0x30A, 0x30B, 0x30C, 0x30D, 0x30E, 0x30F, 0x310, 0x311, 0x312, 0x313, 0x314,
    0x315, 0x316, 0x317, 0x318, 0x319, 0x31A, 0x31B, 0x31C, 0x31D, 0x31E, 0x31F
};

/* The number of voices in chara_Voice_No */
s8 chara_VoiceNum_tbl[cGallery::CHARA_MAX] = {
    20, 20, 20, 20, 20, 20, 20, 20, 20, 10, 20,
    10, 6, 10, 20, 10, 10, 10, 10, 10, 10, 0
};

CHARA_VOICE_DATA chara_Voice_No[cGallery::CHARA_MAX - 1][VOICE_MAX] = {
    {
        { 1, 0x00 }, { 0, 0x3A }, { 0, 0x4F }, { 0, 0x03 }, { 0, 0x04 },
        { 0, 0x61 }, { 0, 0x50 }, { 0, 0x2E }, { 0, 0x2B }, { 0, 0x2F },
        { 0, 0x53 }, { 0, 0x02 }, { 0, 0x6C }, { 0, 0x0A }, { 0, 0x0D },
        { 0, 0x0F }, { 0, 0x33 }, { 0, 0x6F }, { 0, 0x69 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 1, 0x01 }, { 0, 0x01 }, { 0, 0x03 },
        { 0, 0x04 }, { 0, 0x27 }, { 0, 0x2A }, { 0, 0x2B }, { 0, 0x30 },
        { 0, 0x31 }, { 0, 0x18 }, { 0, 0x2D }, { 0, 0x63 }, { 0, 0x51 },
        { 0, 0x16 }, { 0, 0x84 }, { 0, 0x65 }, { 0, 0x35 }, { 0, 0x60 }
    },
    {
        { 1, 0x00 }, { 0, 0x00 }, { 0, 0x03 }, { 0, 0x04 }, { 0, 0x2E },
        { 0, 0x2F }, { 0, 0x60 }, { 0, 0x61 }, { 0, 0x26 }, { 0, 0x3B },
        { 0, 0x1C }, { 0, 0x1D }, { 0, 0x1E }, { 0, 0x33 }, { 0, 0x4D },
        { 0, 0x85 }, { 0, 0x86 }, { 0, 0x16 }, { 0, 0x82 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 1, 0x03 }, { 0, 0x00 }, { 0, 0x01 },
        { 0, 0x32 }, { 0, 0x09 }, { 0, 0x2B }, { 0, 0x13 }, { 0, 0x19 },
        { 0, 0x37 }, { 0, 0x7E }, { 0, 0x1C }, { 0, 0x2F }, { 0, 0x27 },
        { 0, 0x24 }, { 0, 0x16 }, { 0, 0x7C }, { 0, 0x34 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 1, 0x01 }, { 0, 0x01 }, { 0, 0x02 },
        { 0, 0x18 }, { 0, 0x19 }, { 0, 0x1D }, { 0, 0x1E }, { 0, 0x24 },
        { 0, 0x2D }, { 0, 0x09 }, { 0, 0x10 }, { 0, 0x82 }, { 0, 0x4E },
        { 0, 0x2F }, { 0, 0x54 }, { 0, 0x7F }, { 0, 0x34 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 1, 0x02 }, { 0, 0x5F }, { 0, 0x75 },
        { 0, 0x05 }, { 0, 0x09 }, { 0, 0x00 }, { 0, 0x19 }, { 0, 0x02 },
        { 0, 0x1D }, { 0, 0x0D }, { 0, 0x01 }, { 0, 0x73 }, { 0, 0x72 },
        { 0, 0x11 }, { 0, 0x61 }, { 0, 0x52 }, { 0, 0x16 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 1, 0x01 }, { 0, 0x02 }, { 0, 0x15 },
        { 0, 0x33 }, { 0, 0x2B }, { 0, 0x2D }, { 0, 0x82 }, { 0, 0x11 },
        { 0, 0x09 }, { 0, 0x26 }, { 0, 0x25 }, { 0, 0x50 }, { 0, 0x51 },
        { 0, 0x16 }, { 0, 0x7C }, { 0, 0x7D }, { 0, 0x7E }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 1, 0x02 }, { 0, 0x02 }, { 0, 0x26 },
        { 0, 0x25 }, { 0, 0x2A }, { 0, 0x2E }, { 0, 0x1C }, { 0, 0x24 },
        { 0, 0x05 }, { 0, 0x66 }, { 0, 0x0C }, { 0, 0x51 }, { 0, 0x0E },
        { 0, 0x53 }, { 0, 0x60 }, { 0, 0x35 }, { 0, 0x33 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 0, 0x07 }, { 0, 0x02 }, { 0, 0x2D },
        { 0, 0x18 }, { 0, 0x19 }, { 0, 0x61 }, { 0, 0x5F }, { 0, 0x33 },
        { 0, 0x0F }, { 0, 0x54 }, { 0, 0x27 }, { 0, 0x28 }, { 0, 0x3B },
        { 0, 0x3A }, { 0, 0x22 }, { 0, 0x34 }, { 0, 0x79 }, { 0, 0x36 }
    },
    {
        { 0, 0x01 }, { 0, 0x1C }, { 0, 0x1E }, { 0, 0x1F }, { 0, 0x54 },
        { 0, 0x67 }, { 0, 0x5F }, { 0, 0x24 }, { 0, 0x25 }, { 0, 0x27 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 1, 0x02 }, { 0, 0x05 }, { 0, 0x1C },
        { 0, 0x1D }, { 0, 0x66 }, { 0, 0x4D }, { 0, 0x52 }, { 0, 0x2C },
        { 0, 0x60 }, { 0, 0x32 }, { 0, 0x24 }, { 0, 0x19 }, { 0, 0x51 },
        { 0, 0x3A }, { 0, 0x3B }, { 0, 0x16 }, { 0, 0x67 }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 0, 0x02 }, { 0, 0x2F }, { 0, 0x19 },
        { 0, 0x00 }, { 0, 0x25 }, { 0, 0x26 }, { 0, 0x1C }, { 0, 0x1E },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x00 }, { 0, 0x01 }, { 0, 0x02 }, { 0, 0x05 }, { 0, 0x06 },
        { 0, 0x07 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 1, 0x00 }, { 1, 0x02 }, { 1, 0x01 }, { 0, 0x22 }, { 0, 0x23 },
        { 0, 0x18 }, { 0, 0x19 }, { 0, 0x1C }, { 0, 0x16 }, { 0, 0x26 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 1, 0x02 }, { 0, 0x05 }, { 0, 0x2A },
        { 0, 0x00 }, { 0, 0x02 }, { 0, 0x60 }, { 0, 0x1D }, { 0, 0x24 },
        { 0, 0x25 }, { 0, 0x77 }, { 0, 0x2D }, { 0, 0x2F }, { 0, 0x75 },
        { 0, 0x1F }, { 0, 0x2C }, { 0, 0x35 }, { 0, 0x2B }, { 0, 0x36 }
    },
    {
        { 1, 0x00 }, { 1, 0x01 }, { 1, 0x02 }, { 0, 0x70 }, { 0, 0x2E },
        { 0, 0x00 }, { 0, 0x01 }, { 0, 0x24 }, { 0, 0x25 }, { 0, 0x35 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x14 }, { 0, 0x15 }, { 0, 0x16 }, { 0, 0x18 }, { 0, 0x19 },
        { 0, 0x36 }, { 0, 0x33 }, { 0, 0x34 }, { 0, 0x05 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x14 }, { 0, 0x0C }, { 0, 0x20 }, { 0, 0x15 }, { 0, 0x0B },
        { 0, 0x11 }, { 0, 0x00 }, { 0, 0x04 }, { 0, 0x03 }, { 0, 0x22 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x14 }, { 0, 0x2A }, { 0, 0x32 }, { 0, 0x19 }, { 0, 0x35 },
        { 0, 0x1E }, { 0, 0x49 }, { 0, 0x4C }, { 0, 0x04 }, { 0, 0x1F },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x14 }, { 0, 0x15 }, { 0, 0x02 }, { 0, 0x34 }, { 0, 0x12 },
        { 0, 0x19 }, { 0, 0x03 }, { 0, 0x04 }, { 0, 0x06 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    },
    {
        { 0, 0x15 }, { 0, 0x16 }, { 0, 0x17 }, { 0, 0x02 }, { 0, 0x2A },
        { 0, 0x1A }, { 0, 0x05 }, { 0, 0x06 }, { 0, 0x28 }, { 0, 0x1B },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 },
        { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }, { 0, 0x00 }
    }
};

/* The rows of the music, in the order of their titles in the textures: file numbers of cADX */
int music_tbl[MUSIC_MAX] = {
    4, 3, 2, 6, 30, 27, 37, 15, 33, 16, 18, 24,
    25, 11, 28, 14, 12, 13, 31, 17, 19, 20, 22, 23,
    26, 36, 42, 40, 48, 41, 45, 46, 47, 49, 51
};

/* The file with the image of each stage, in the order of the titles in the texture: from STAGE_KAWANAKAJIMA_A to STAGE_ODAWARA */
int stage_tex_tbl[STAGE_MAX] = {
    0x300, 0x2FD, 0x306, 0x308, 0x302, 0x307, 0x304, 0x2FE, 0x301, 0x303, 0x305, 0x309, 0x2FF
};

/* The texts about the stages */
STAGE_MSG_DATA stage_bun_tbl[STAGE_MAX] = {
    { 0x4D2, 0x4D3, 0x4D4, 0x4D5, { 0x4D6, 0x4D7,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4DD, 0x4DE, 0x4DF, 0x4E0, { 0x4E1, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4E2, 0x4E3, 0x4E4, 0x4E5, { 0x4E6, 0x4E7,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4E8, 0x4E9, 0x4EA, 0x4EB, { 0x4EC, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4ED, 0x4EE, 0x4EF, 0x4F0, { 0x4F1, 0x4F2,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4F3, 0x4F4, 0x4F5, 0x4F6, { 0x4F7, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4F8, 0x4F9, 0x4FA, 0x4FB, { 0x4FC, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4FD, 0x4FE, 0x4FF, 0x500, { 0x501, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x502, 0x503, 0x504, 0x505, { 0x506, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x507, 0x508, 0x509, 0x50A, { 0x50B, 0x50C,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x512, 0x513, 0x514, 0x515, { 0x516, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x50D, 0x50E, 0x50F, 0x510, { 0x511, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } },
    { 0x4D8, 0x4D9, 0x4DA, 0x4DB, { 0x4DC, cMsgManager::FILE_NONE,
        cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE } }
};

static f32 stage_unused = -1.0f; /* not used */

static s8 smallNum; /* load_RealTimeTexture_2(): how many characters are loaded */
MovePolygon MPoly;

cGallery::cGallery() : routine_0(R0_INIT)
{
}

cGallery::~cGallery()
{
    release();
}

/* Returns 1 when the gallery is finished. */
int cGallery::execute()
{
    int end = 0;

    switch (routine_0) {
    case R0_INIT:
        init();
        break;
    case R0_MAIN:
        main();
        break;
    case R0_RELEASE:
        release();
        if (isEnd == 1)
            end = 1;
        else
            end = 0;
        break;
    }
    return end;
}

void cGallery::init()
{
    commonInit();
    Sys.work = Sys.workNow;
    Set_bg_mode(1, 0, 0, 0);
    routine_0 = R0_MAIN;
    for (u32 i = 0; i < POLY_MAX; i++) {
        poly[i] = NULL;
        poly[i] = grIdDrawManager->ReqIdPoly4FT();
        poly[i]->DrawOff();
    }
    fadePoly = NULL;
    fadePoly = grIdDrawManager->ReqIdPoly4F();
    VEC xywh = { 0.0f, 0.0f, 512.0f, 448.0f };
    fadePoly->set_XYWH(xywh, NULL, NULL, 2, cIdObject::BLEND_ALPHA, 0);
    fadePoly->DrawOff();
    cVram_work.initIDMap();
    texManager.clear();
    bgmNo = cADX::STREAM_OPTION;
    musicNo = -1;
    isBgmRequest = 1;
    routine_1_old = R1_NONE;
    menuNo = 0;
    isEnd = 0;
    isMsgLoaded = 0;
}

void cGallery::main()
{
    commonMove();
    move();
}

/* Fades to black, then releases everything; isEnd is set when that is finished. */
void cGallery::release()
{
    int isStopped;

    grIdStrManager->InitFrame();
    switch (routine_2) {
    case RELEASE_INIT:
        if (routine_1_old == R1_MOVIE) {
            if (Movie.isAlive())
                Movie.stopMovie();
        }
        MPoly.end_Poly();
        routine_2 = RELEASE_FADE_OUT;
        /* fall through */
    case RELEASE_FADE_OUT:
        isStopped = 1;
        if (routine_1_old == R1_PROFILE) {
            if (isMsgLoaded == 1 && msgManager.getMsgDat())
                Draw_Infomation();
        } else if (routine_1_old == R1_MOVIE) {
            if (Movie.isAlive())
                isStopped = 0;
        } else if (routine_1_old == R1_STAGE) {
            if (isMsgLoaded == 1 && msgManager.getMsgDat()) {
                loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
                msgManager.drawMsgID(0, 40.0f, 150.0f, 0.9f, 0.9f, NULL, 0, page * PAGE_LINES, page * PAGE_LINES + PAGE_LINES - 1);
            }
        }
        if (move_BlackOut() == 1 && isStopped) {
            timer = 5;
            routine_2 = RELEASE_TEXTURE;
        }
        break;
    case RELEASE_TEXTURE:
        if (timer == 0) {
            if (loadManager.release()) {
                timer = 5;
                routine_2 = RELEASE_FILE;
            }
        } else {
            timer--;
        }
        break;
    case RELEASE_FILE:
        if (timer) {
            timer--;
        } else {
            Adx.stopAllStream();
            msgManager.release();
            loadId.unload();
            routine_2 = RELEASE_END;
        }
        break;
    case RELEASE_END:
        commonRelease();
        for (u32 i = 0; i < POLY_MAX; i++) {
            if (poly[i]) {
                grIdDrawManager->ReturnIdObject(poly[i]);
                poly[i] = NULL;
            }
        }
        if (fadePoly) {
            grIdDrawManager->ReturnIdObject(fadePoly);
            fadePoly = NULL;
        }
        isEnd = 1;
        break;
    }
}

/* Ends the gallery from outside, whichever screen is shown. */
void cGallery::toRelease()
{
    if (!fadePoly->IsDraw())
        set_BlackOut();
    routine_1_old = routine_1;
    if (ck_PlayingVoice())
        stop_Voice();
    stop_BGM(23);
    routine_0 = R0_RELEASE;
    routine_2 = RELEASE_INIT;
}

void cGallery::move()
{
    get_Joy();
    switch (routine_1) {
    case R1_DEFAULT:
        Gallery_Default();
        break;
    case R1_PROFILE:
        Gallery_Profile();
        break;
    case R1_MOVIE:
        Gallery_Movie();
        break;
    case R1_MUSIC:
        Gallery_Music();
        break;
    case R1_STAGE:
        Gallery_Stage();
        break;
    case R1_EXIT:
        routine_0 = R0_RELEASE;
        Game.set_routine_1_next(cGame::R1_TITLE);
        Game.setTitleR1(cTitle::MOVE_MENU_INIT);
        break;
    }
}

/* Reads the buttons of this frame. While a direction is held, it counts only every few frames. */
void cGallery::get_Joy()
{
    pad = 0;
    if (PadCheck.checkPad(cPadCheck::BUTTON_UP, cPadCheck::TIMING_HOLD))
        pad |= JOY_UP;
    else if (PadCheck.checkPad(cPadCheck::BUTTON_DOWN, cPadCheck::TIMING_HOLD))
        pad |= JOY_DOWN;
    if (PadCheck.checkPad(cPadCheck::BUTTON_RIGHT, cPadCheck::TIMING_HOLD))
        pad |= JOY_RIGHT;
    else if (PadCheck.checkPad(cPadCheck::BUTTON_LEFT, cPadCheck::TIMING_HOLD))
        pad |= JOY_LEFT;
    if (pad) {
        if (padRepeatTimer) {
            padRepeatTimer--;
            pad = 0;
        } else {
            padRepeatTimer = JOY_REPEAT_TIME;
            if (repeatNum < 3)
                repeatNum++;
        }
    } else {
        padRepeatTimer = 0;
        repeatNum = 0;
    }
    if (PadCheck.checkPad(cPadCheck::BUTTON_CANCEL, cPadCheck::TIMING_PUSH))
        pad |= JOY_CANCEL;
    if (PadCheck.checkPad(cPadCheck::BUTTON_MENU_LEFT, cPadCheck::TIMING_PUSH))
        pad |= JOY_STOP;
    if (PadCheck.checkPad(cPadCheck::BUTTON_OK, cPadCheck::TIMING_PUSH))
        pad |= JOY_OK;
    if (Sys.pad[PAD_1].trg & SCE_PADstart)
        pad |= JOY_START;
}

/* A direction that is held counts again only after a delay. */
void cGallery::set_JoyTime()
{
    padRepeatTimer = JOY_REPEAT_TIME;
    repeatNum = 0;
}

/* The menu. */
void cGallery::Gallery_Default()
{
    int isMoved = 0;
    s8 old = 0;

    switch (routine_2) {
    case DEFAULT_INIT: {
        cLoadID menuId;
        cVram_work.initIDMap();
        texManager.clear();
        if (menuId.load(FILE_MENU_ID)) {
            texManager.init(menuId.getTexHeader()->num);
            menuId.settingTexManager(&texManager, true);
            for (u32 i = 0; i < MENU_POLY_MAX; i++) {
                poly[i]->setParent(NULL);
                poly[i]->SetTexManager(&texManager);
                poly[i]->setPoly(&menuId.getPolyDataID(i)->poly);
                poly[i]->DrawOff();
            }
        }
        menuId.unload();
    }
        for (u32 i = 0; i < MENU_POLY_LINE; i++)
            poly[i]->DrawOn();
        for (u32 i = 0; i < MENU_MAX; i++) {
            if (menuNo == i) {
                poly[i + MENU_POLY_LINE_ON]->DrawOn();
                poly[menuNo + MENU_POLY_CURSOR]->DrawOn();
                MPoly.set_Poly(poly[menuNo + MENU_POLY_CURSOR]);
                poly[menuNo + MENU_POLY_LIGHT]->DrawOn();
            } else {
                poly[i + MENU_POLY_LINE]->DrawOn();
            }
        }
        alphaSpeed = 1.0f;
        set_BlackIn();
        if (isBgmRequest) {
            start_BGM(bgmNo, 1);
            isBgmRequest = 0;
        }
        routine_2 = DEFAULT_FADE_IN;
        /* fall through */
    case DEFAULT_FADE_IN:
        if (move_BlackIn())
            routine_2 = DEFAULT_MAIN;
        break;
    case DEFAULT_MAIN:
        if (check_Joy(JOY_UP)) {
            if (check_CursolStop(-1)) {
                old = menuNo;
                menuNo--;
                if (menuNo < 0)
                    menuNo = MENU_MAX - 1;
                isMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (check_CursolStop(-1)) {
                old = menuNo;
                menuNo++;
                if (menuNo >= MENU_MAX)
                    menuNo = 0;
                isMoved = 1;
            }
        }
        if (isMoved) {
            poly[old + MENU_POLY_LINE]->DrawOn();
            poly[old + MENU_POLY_LINE_ON]->DrawOff();
            poly[old + MENU_POLY_CURSOR]->DrawOff();
            poly[old + MENU_POLY_LIGHT]->DrawOff();
            poly[menuNo + MENU_POLY_LINE]->DrawOff();
            poly[menuNo + MENU_POLY_LINE_ON]->DrawOn();
            poly[menuNo + MENU_POLY_CURSOR]->DrawOn();
            MPoly.set_Poly(poly[menuNo + MENU_POLY_CURSOR]);
            poly[menuNo + MENU_POLY_LIGHT]->DrawOn();
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        } else if (check_Joy(JOY_OK)) {
            routine_2 = DEFAULT_DECIDE;
            set_BlackOut();
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            routine_2 = DEFAULT_EXIT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            stop_BGM(23);
            set_JoyTime();
        }
        move_alpha(poly[menuNo + MENU_POLY_LIGHT], alphaSpeed);
        break;
    case DEFAULT_DECIDE:
        if (move_Polygon(menuNo + MENU_POLY_LIGHT))
            routine_2 = DEFAULT_NEXT;
        break;
    case DEFAULT_NEXT:
        if (move_BlackOut()) {
            MPoly.end_Poly();
            change_routine_1((GALLERY_R1)(menuNo + R1_PROFILE));
        }
        break;
    case DEFAULT_EXIT:
        if (move_BlackOut()) {
            for (u32 i = 0; i < MENU_POLY_MAX; i++)
                poly[i]->DrawOff();
            MPoly.end_Poly();
            change_routine_1(R1_EXIT);
        }
        break;
    }
    MPoly.move_Poly();
    for (u32 i = 0; i < MENU_POLY_MAX; i++)
        poly[i]->update();
}

/* The characters: a list with the text and the small illustrations beside it, then the illustrations over the whole screen. */
void cGallery::Gallery_Profile()
{
    grIdStrManager->InitFrame();
    switch (routine_2) {
    case PROFILE_INIT:
        cursor = 0;
        isBackFromIllust = 0;
        routine_2 = PROFILE_LOAD;
        /* fall through */
    case PROFILE_LOAD: /* loads the images of the list */
        cVram_work.initIDMap();
        texManager.clear();
        if (loadId.load(FILE_PROFILE_ID)) {
            loadId.setNoLoadTexture(TEX_SMALL_FIRST);
            loadId.setNoLoadTexture(TEX_SMALL_LAST);
            texManager.init(loadId.getTexHeader()->num);
            loadId.settingTexManager(&texManager, true);
            for (u32 i = 0; i < PROFILE_POLY_MAX; i++) {
                poly[i]->setParent(NULL);
                poly[i]->SetTexManager(&texManager);
                poly[i]->setPoly(&loadId.getPolyDataID(i)->poly);
                poly[i]->DrawOff();
            }
        }
        msgManager.init(0);
        isMsgLoaded = 1;
        Msg_Init_Chara();
        isExtra = 0;
        for (u32 i = 0; i < PROFILE_POLY_NORMAL; i++) {
            if (i != LIST_POLY_UP && i != LIST_POLY_DOWN && i != PROFILE_POLY_FRAME_0_ON && i != PROFILE_POLY_FRAME_1_ON
                && i != PROFILE_POLY_VOICE_LEFT && i != PROFILE_POLY_VOICE_RIGHT)
                poly[i]->DrawOn();
        }
        arrowTimer = -1;
        barStep = 280.0f / (CHARA_MAX - 1);
        change_Draw_Profile();
        loadStep = LOAD_INIT;
        timer = 20;
        set_BlackIn();
        routine_2 = PROFILE_LOAD_WAIT;
        /* fall through */
    case PROFILE_LOAD_WAIT: /* allows 20 frames for loading the small illustrations of the characters */
        if (timer) {
            load_RealTimeTexture_2();
            timer--;
        } else {
            Draw_RealTimeTexture(cursor);
            routine_2 = PROFILE_START;
        }
        break;
    case PROFILE_START: /* after an illustration the cursor goes to the frames at once */
        if (isBackFromIllust != 1)
            partNo = 0;
        voiceNo = 0;
        voiceKind = VOICE_NORMAL;
        voiceCharaNo = 0;
        voiceFileNo = 0;
        set_Prof_Voice();
        alphaSpeed = 1.0f;
        poly[PROFILE_POLY_CURSOR]->DrawOn();
        if (isBackFromIllust == 1) {
            if (cursor == CHARA_EXTRA) {
                if (partNo >= ILLUST_MAX)
                    partNo = 0;
                poly[partNo + PROFILE_POLY_EXTRA_ON]->DrawOn();
                alphaSpeed = 1.0f;
            } else {
                if (partNo >= PART_ILLUST_MAX)
                    partNo = 0;
                if (chara_Illust_tbl[get_CharaId(cursor)].num == 1)
                    poly[PROFILE_POLY_ONE_ON]->DrawOn();
                else
                    poly[partNo + PROFILE_POLY_FRAME_0_ON]->DrawOn();
                alphaSpeed = 1.0f;
            }
            poly[PROFILE_POLY_CURSOR]->DrawOff();
        }
        routine_2 = PROFILE_FADE_IN;
        /* fall through */
    case PROFILE_FADE_IN:
        load_RealTimeTexture_2();
        Draw_Infomation();
        if (move_BlackIn()) {
            routine_2 = PROFILE_MAIN;
            repeatNum = 0;
            cursorTimer = 0;
            if (isBackFromIllust == 1) {
                if (cursor == CHARA_EXTRA)
                    routine_2 = PROFILE_EXTRA;
                else
                    routine_2 = PROFILE_CHARA;
                isBackFromIllust = 0;
            }
        }
        break;
    case PROFILE_MAIN: { /* the list */
        load_RealTimeTexture_2();
        Draw_Infomation();
        if (arrowTimer >= 0) {
            if (arrowTimer == 0) {
                if (poly[LIST_POLY_UP]->IsDraw())
                    poly[LIST_POLY_UP]->DrawOff();
                if (poly[LIST_POLY_DOWN]->IsDraw())
                    poly[LIST_POLY_DOWN]->DrawOff();
                if (poly[PROFILE_POLY_VOICE_LEFT]->IsDraw())
                    poly[PROFILE_POLY_VOICE_LEFT]->DrawOff();
                if (poly[PROFILE_POLY_VOICE_RIGHT]->IsDraw())
                    poly[PROFILE_POLY_VOICE_RIGHT]->DrawOff();
            }
            arrowTimer--;
        }
        int isMoved = 0;
        if (check_Joy(JOY_UP)) {
            if (check_CursolStop(0)) {
                cursor--;
                if (cursor < 0)
                    cursor = CHARA_MAX - 1;
                Ya_On(LIST_POLY_UP);
                isMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (check_CursolStop(CHARA_MAX - 1)) {
                cursor++;
                if (cursor >= CHARA_MAX)
                    cursor = 0;
                Ya_On(LIST_POLY_DOWN);
                isMoved = 1;
            }
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            change_Draw_Profile();
        } else if (check_Joy(JOY_OK)) {
            if (check_LockProfile(get_CharaId(cursor))) {
                if (cursor == CHARA_EXTRA) {
                    routine_2 = PROFILE_EXTRA;
                    poly[PROFILE_POLY_EXTRA_ON]->DrawOn();
                    alphaSpeed = 1.0f;
                } else {
                    routine_2 = PROFILE_CHARA;
                    if (chara_Illust_tbl[get_CharaId(cursor)].num == 1)
                        poly[PROFILE_POLY_ONE_ON]->DrawOn();
                    else
                        poly[PROFILE_POLY_FRAME_0_ON]->DrawOn();
                    alphaSpeed = 1.0f;
                }
                poly[PROFILE_POLY_CURSOR]->DrawOff();
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            routine_2 = PROFILE_EXIT;
            poly[PROFILE_POLY_CURSOR]->DrawOff();
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        }
        move_alpha(poly[PROFILE_POLY_CURSOR], alphaSpeed);
        break;
    }
    case PROFILE_CHARA: { /* the cursor is in the frames beside the list */
        if (arrowTimer >= 0) {
            if (arrowTimer == 0) {
                if (poly[LIST_POLY_UP]->IsDraw())
                    poly[LIST_POLY_UP]->DrawOff();
                if (poly[LIST_POLY_DOWN]->IsDraw())
                    poly[LIST_POLY_DOWN]->DrawOff();
                if (poly[PROFILE_POLY_VOICE_LEFT]->IsDraw())
                    poly[PROFILE_POLY_VOICE_LEFT]->DrawOff();
                if (poly[PROFILE_POLY_VOICE_RIGHT]->IsDraw())
                    poly[PROFILE_POLY_VOICE_RIGHT]->DrawOff();
            }
            arrowTimer--;
        }
        load_RealTimeTexture_2();
        Draw_Infomation();
        if (move_PolyAlpha(PROFILE_POLY_VOICE_ON))
            break;
        int isMoved = 0;
        int isVoiceMoved = 0;
        if (check_Joy(JOY_UP) || check_Joy(JOY_DOWN)) {
            if (partNo < PART_ILLUST_MAX) /* the illustrations are above, the voices below */
                partNo += 2;
            else
                partNo -= 2;
            isMoved = 1;
        }
        if (partNo < PART_ILLUST_MAX) {
            if (chara_Illust_tbl[get_CharaId(cursor)].num != 1) {
                if (check_Joy(JOY_LEFT) || check_Joy(JOY_RIGHT)) {
                    if (partNo & 1)
                        partNo--;
                    else
                        partNo++;
                    isMoved = 1;
                }
            }
        } else {
            if (check_Joy(JOY_LEFT)) {
                voiceNo--;
                if (voiceNo < 0)
                    voiceNo = chara_VoiceNum_tbl[get_CharaId(cursor)] - 1;
                Ya_On(PROFILE_POLY_VOICE_LEFT);
                isVoiceMoved = 1;
            } else if (check_Joy(JOY_RIGHT)) {
                voiceNo++;
                if (voiceNo >= chara_VoiceNum_tbl[get_CharaId(cursor)])
                    voiceNo = 0;
                Ya_On(PROFILE_POLY_VOICE_RIGHT);
                isVoiceMoved = 1;
            }
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            set_Prof_Waku();
        }
        if (isVoiceMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            set_Prof_Voice();
        }
        if (!isMoved && !isVoiceMoved) {
            if (check_Joy(JOY_OK)) {
                if (partNo < PART_ILLUST_MAX) {
                    if (partNo < chara_Illust_tbl[get_CharaId(cursor)].num) {
                        set_BlackOut();
                        routine_2 = PROFILE_TO_ILLUST;
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
                    } else {
                        SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
                    }
                } else {
                    if (ck_PlayingVoice())
                        stop_Voice();
                    int no = get_CharaId(cursor);
                    voiceKind = chara_Voice_No[no][voiceNo].kind;
                    voiceCharaNo = get_VoiceId(no);
                    voiceFileNo = chara_Voice_No[no][voiceNo].no;
                    if (voiceKind == VOICE_NORMAL)
                        Voice.playVoice(voiceCharaNo, voiceFileNo, 0, 100);
                    else
                        Voice.playVoiceID(voiceCharaNo, voiceFileNo, 0, 100);
                    set_PolyAlpha();
                }
                set_JoyTime();
            } else if (check_Joy(JOY_CANCEL)) {
                if (ck_PlayingVoice())
                    fadeout_Voice();
                poly[PROFILE_POLY_ONE_ON]->DrawOff();
                poly[PROFILE_POLY_FRAME_0_ON]->DrawOff();
                poly[PROFILE_POLY_FRAME_1_ON]->DrawOff();
                poly[PROFILE_POLY_VOICE_ON]->DrawOff();
                voiceNo = 0;
                routine_2 = PROFILE_START;
                set_Prof_Voice();
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
                set_JoyTime();
            }
        }
        int frame;
        switch (partNo) {
        case 0:
            if (chara_Illust_tbl[get_CharaId(cursor)].num == 1)
                frame = PROFILE_POLY_ONE_ON;
            else
                frame = PROFILE_POLY_FRAME_0_ON;
            break;
        case 1:
            frame = PROFILE_POLY_FRAME_1_ON;
            break;
        case 2:
        case 3:
            frame = PROFILE_POLY_VOICE_ON;
            break;
        }
        move_alpha(poly[frame], alphaSpeed);
        break;
    }
    /* the last row of the list: four illustrations, two in each line */
    case PROFILE_EXTRA: {
        load_RealTimeTexture_2();
        Draw_RealTimeTexture(cursor);
        int isMoved = 0;
        if (check_Joy(JOY_UP) || check_Joy(JOY_DOWN)) {
            if (partNo < 2)
                partNo += 2;
            else
                partNo -= 2;
            isMoved = 1;
        }
        if (check_Joy(JOY_LEFT) || check_Joy(JOY_RIGHT)) {
            if (partNo & 1)
                partNo--;
            else
                partNo++;
            isMoved = 1;
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            set_Prof_Waku_2();
        } else if (check_Joy(JOY_OK)) {
            set_BlackOut();
            routine_2 = PROFILE_TO_ILLUST;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            poly[PROFILE_POLY_EXTRA_ON + 0]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 1]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 2]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 3]->DrawOff();
            routine_2 = PROFILE_START;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        }
        move_alpha(poly[partNo + PROFILE_POLY_EXTRA_ON], alphaSpeed);
        break;
    }
    case PROFILE_TO_ILLUST: /* until the screen is black */
        Draw_Infomation();
        if (move_BlackOut()) {
            for (u32 i = 0; i < PROFILE_POLY_MAX; i++)
                poly[i]->DrawOff();
            routine_2 = PROFILE_UNLOAD;
            waitCount = 2;
        }
        break;
    case PROFILE_UNLOAD: /* releases the list */
        if (waitCount) {
            waitCount--;
        } else if (loadManager.release()) {
            msgManager.release();
            loadId.unload();
            isMsgLoaded = 0;
            Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
            routine_2 = PROFILE_ILLUST_INIT;
        }
        break;
    case PROFILE_ILLUST_INIT: {
        {
            cLoadID illustId;
            cVram_work.initIDMap();
            texManager.clear();
            if (illustId.load(FILE_ILLUST_ID)) {
                illustId.setNoLoadTexture(TEX_ILLUST_0);
                illustId.setNoLoadTexture(TEX_ILLUST_1);
                illustId.setNoLoadTexture(TEX_ILLUST_2);
                illustId.setNoLoadTexture(TEX_ILLUST_3);
                texManager.init(illustId.getTexHeader()->num);
                illustId.settingTexManager(&texManager, true);
                illustId.loadReplaceTexture(TEX_ILLUST_0, chara_Illust_tbl[get_CharaId(cursor)].illust[0].tex, &texManager);
                illustId.loadReplaceTexture(TEX_ILLUST_1, chara_Illust_tbl[get_CharaId(cursor)].illust[1].tex, &texManager);
                illustId.loadReplaceTexture(TEX_ILLUST_2, chara_Illust_tbl[get_CharaId(cursor)].illust[2].tex, &texManager);
                illustId.loadReplaceTexture(TEX_ILLUST_3, chara_Illust_tbl[get_CharaId(cursor)].illust[3].tex, &texManager);
                for (u32 i = 0; i < ILLUST_POLY_MAX; i++) {
                    poly[i]->setParent(NULL);
                    poly[i]->SetTexManager(&texManager);
                    poly[i]->setPoly(&illustId.getPolyDataID(i)->poly);
                    poly[i]->DrawOff();
                }
            }
            illustId.unload();
        }
        set_Illust();
        poly[ILLUST_POLY_GROUND]->DrawOn();
        poly[ILLUST_POLY_HELP]->DrawOn();
        poly[ILLUST_POLY_SLASH]->DrawOn();
        poly[ILLUST_POLY_NUM]->DrawOn();
        poly[ILLUST_POLY_NO]->DrawOn();
        if (illustNum >= 2) {
            poly[ILLUST_POLY_LEFT_DARK]->DrawOn();
            poly[ILLUST_POLY_RIGHT_DARK]->DrawOn();
        }
        if (cursor == CHARA_EXTRA) { /* the textures of the third and the fourth illustration */
            poly[illust[2].picture]->SetVramInfo(4);
            poly[illust[3].picture]->SetVramInfo(5);
        }
        VEC uv; /* the digits 1 to 4 are side by side */
        uv[0] = (illustNum - 1) * 0.078125f + 0.6875f;
        uv[1] = 0.0f;
        uv[2] = uv[0] + 0.078125f;
        uv[3] = 0.25f;
        poly[ILLUST_POLY_NUM]->SetUV(uv);
        Draw_Illust(partNo);
        routine_2 = PROFILE_ILLUST_FADE_IN;
    }
        /* fall through */
    case PROFILE_ILLUST_FADE_IN:
        if (move_BlackIn())
            routine_2 = PROFILE_ILLUST;
        break;
    case PROFILE_ILLUST: { /* one illustration over the whole screen */
        if (arrowTimer >= 0) {
            if (arrowTimer == 0) {
                if (poly[ILLUST_POLY_LEFT]->IsDraw())
                    poly[ILLUST_POLY_LEFT]->DrawOff();
                if (poly[ILLUST_POLY_RIGHT]->IsDraw())
                    poly[ILLUST_POLY_RIGHT]->DrawOff();
            }
            arrowTimer--;
        }
        int isMoved = 0;
        if (illustNum >= 2) {
            if (isIllustMove == 0) {
                if (check_Joy(JOY_LEFT)) {
                    partNoOld = partNo;
                    partNo--;
                    if (partNo < 0)
                        partNo = illustNum - 1;
                    Ya_On(ILLUST_POLY_LEFT);
                    isMoved = 1;
                    set_moveIllust(partNo, 1);
                } else if (check_Joy(JOY_RIGHT)) {
                    partNoOld = partNo;
                    partNo++;
                    if (partNo >= illustNum)
                        partNo = 0;
                    Ya_On(ILLUST_POLY_RIGHT);
                    isMoved = 1;
                    set_moveIllust(partNo, 0);
                }
            }
            if (isMoved)
                SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
        }
        move_Illust();
        if (!isMoved && check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            /* these belong to the previous screen and are off already */
            poly[PROFILE_POLY_EXTRA_ON + 0]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 1]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 2]->DrawOff();
            poly[PROFILE_POLY_EXTRA_ON + 3]->DrawOff();
            routine_2 = PROFILE_ILLUST_END;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        }
        break;
    }
    case PROFILE_ILLUST_END: /* until the screen is black, then back to the list */
        if (move_BlackOut()) {
            for (u32 i = 0; i < ILLUST_POLY_MAX; i++)
                poly[i]->DrawOff();
            isBackFromIllust = 1;
            routine_2 = PROFILE_LOAD;
        }
        break;
    case PROFILE_EXIT: /* until the screen is black */
        Draw_Infomation();
        if (move_BlackOut()) {
            for (u32 i = 0; i < PROFILE_POLY_MAX; i++)
                poly[i]->DrawOff();
            routine_2 = PROFILE_RELEASE;
            waitCount = 2;
        }
        break;
    case PROFILE_RELEASE: /* releases everything; the menu follows */
        if (waitCount) {
            waitCount--;
        } else if (loadManager.release()) {
            msgManager.release();
            isMsgLoaded = 0;
            Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
            loadId.unload();
            change_routine_1(R1_DEFAULT);
        }
        break;
    }
    for (u32 i = 0; i < PROFILE_POLY_MAX; i++)
        poly[i]->update();
}

/* The text and the small illustrations of the character under the cursor. */
void cGallery::Draw_Infomation()
{
    int no = get_CharaId(cursor);

    if (check_LockProfile(no)) {
        setMsgMargin(&msgManager, -2.0f, -8.8f);
        msgManager.drawMsgID(get_VoiceId(no), 245.0f, 72.0f, 0.9f, 0.9f, NULL, 0, 0, 14);
        Draw_RealTimeTexture(cursor);
    }
}

/* The small illustrations of the character in this row. */
void cGallery::Draw_RealTimeTexture(u32 row)
{
    PolyData data;
    int no = get_CharaId(row);

    if (no == CHARA_EXTRA) {
        data = loadId.getPolyDataID(PROFILE_POLY_EXTRA_SMALL)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
        data = loadId.getPolyDataID(PROFILE_POLY_EXTRA_SMALL + 1)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
        data = loadId.getPolyDataID(PROFILE_POLY_EXTRA_SMALL + 2)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
        data = loadId.getPolyDataID(PROFILE_POLY_EXTRA_SMALL + 3)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
    } else if (chara_Illust_tbl[no].num == 1) {
        data = loadId.getPolyDataID(PROFILE_POLY_ONE_SMALL)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
    } else {
        data = loadId.getPolyDataID(PROFILE_POLY_SMALL_0)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
        data = loadId.getPolyDataID(PROFILE_POLY_SMALL_1)->poly;
        loadManager.RegistPoly(no + TEXTURE_SMALL, &data);
    }
}

/* Loads the small illustrations of all characters one after the other, while the screen is already shown. */
void cGallery::load_RealTimeTexture_2()
{
    switch (loadStep) {
    case LOAD_INIT:
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        get_Realtime_TexNumber(loadOrder);
        smallNum = 0;
        loadManager.init();
        loadStep++;
        /* fall through */
    case LOAD_REQUEST:
        loadNo = loadOrder[smallNum];
        loadManager.registTexture(RealTime_Tex_tbl[loadNo], loadNo + TEXTURE_SMALL, 5);
        loadStep++;
        /* fall through */
    case LOAD_WAIT:
        loadManager.loading();
        if (loadManager.isLoadEnd(loadNo + TEXTURE_SMALL) == 1) {
            smallNum++;
            if (smallNum < CHARA_MAX) {
                loadStep = LOAD_REQUEST;
            } else {
                loadStep++;
                Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
            }
        }
        break;
    }
}

/* The order of loading: the characters nearest to the cursor first. */
void cGallery::get_Realtime_TexNumber(s8 *order)
{
    s8 distance[CHARA_MAX] = { 0, 1, 21, 2, 20, 3, 19, 4, 18, 5, 17, 6, 16, 7, 15, 8, 14, 9, 13, 10, 12, 11 };

    for (u32 i = 0; i < CHARA_MAX; i++) {
        s8 row = distance[i] + cursor;
        order[i] = get_CharaId(row % CHARA_MAX);
    }
}

/* The illustration no slides in from the right, or with isLeft from the left. */
void cGallery::set_moveIllust(s8 no, u8 isLeft)
{
    if (isIllustMove == 1)
        return;
    f32 dir = 1.0f;
    VEC xywh;
    VEC uv;

    illustStep = ILLUST_MOVE;
    get_CharaId(cursor);
    if (isLeft)
        dir = -1.0f;
    poly[illust[no].back]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[0] = dir * 512.0f + 256.0f;
    poly[illust[no].back]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
    poly[illust[no].picture]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[0] = dir * 512.0f + 256.0f;
    poly[illust[no].picture]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
    poly[illust[no].back]->DrawOn();
    poly[illust[no].picture]->DrawOn();
    illustSpeed = -(dir * 30.0f);
    isIllustMove = 1;
    uv[0] = no * 0.078125f + 0.6875f;
    uv[1] = 0.0f;
    uv[2] = uv[0] + 0.078125f;
    uv[3] = 0.25f;
    poly[ILLUST_POLY_NO]->SetUV(uv);
}

void cGallery::move_Illust()
{
    switch (illustStep) {
    case ILLUST_STAND:
        break;
    case ILLUST_MOVE:
        change_pos(illust[partNoOld].back, illustSpeed, POS_NO_END);
        change_pos(illust[partNoOld].picture, illustSpeed, POS_NO_END);
        change_pos(illust[partNo].back, illustSpeed, 256.0f);
        if (change_pos(illust[partNo].picture, illustSpeed, 256.0f)) {
            poly[illust[partNoOld].back]->DrawOff();
            poly[illust[partNoOld].picture]->DrawOff();
            illustStep = ILLUST_STAND;
            isIllustMove = 0;
        }
        break;
    }
}

/* Moves an image sideways. Returns 1 when it has reached end. */
int cGallery::change_pos(u16 no, f32 speed, f32 end)
{
    VEC xywh;
    int isReached = 0;

    poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[0] += speed;
    if (end != POS_NO_END) {
        if (speed < 0.0f) {
            if (xywh[0] <= end) {
                xywh[0] = end;
                isReached = 1;
            }
        } else {
            if (xywh[0] >= end) {
                xywh[0] = end;
                isReached = 1;
            }
        }
    }
    poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
    return isReached;
}

/* Shows the illustration no and its number. */
void cGallery::Draw_Illust(u16 no)
{
    VEC uv;

    for (u16 i = 0; i < illustNum; i++) {
        poly[illust[i].back]->DrawOff();
        poly[illust[i].picture]->DrawOff();
    }
    if (illust[no].isUsed) {
        poly[illust[no].back]->DrawOn();
        poly[illust[no].picture]->DrawOn();
    }
    uv[0] = no * 0.078125f + 0.6875f;
    uv[1] = 0.0f;
    uv[2] = uv[0] + 0.078125f;
    uv[3] = 0.25f;
    poly[ILLUST_POLY_NO]->SetUV(uv);
}

/* Chooses the images that show the illustrations of the character. */
void cGallery::set_Illust()
{
    int i;

    illustNum = chara_Illust_tbl[get_CharaId(cursor)].num;
    if (illustNum == 4) { /* CHARA_EXTRA */
        illust[0].isUsed = 1;
        illust[0].back = ILLUST_POLY_HIGH_BACK;
        illust[0].picture = ILLUST_POLY_HIGH;
        illust[1].isUsed = 1;
        illust[1].back = ILLUST_POLY_HIGH_BACK_2;
        illust[1].picture = ILLUST_POLY_HIGH + 1;
        illust[2].isUsed = 1;
        illust[2].back = ILLUST_POLY_SQUARE_BACK;
        illust[2].picture = ILLUST_POLY_SQUARE;
        illust[3].isUsed = 1;
        illust[3].back = ILLUST_POLY_WIDE_BACK_2;
        illust[3].picture = ILLUST_POLY_WIDE + 1;
        return;
    }
    for (i = 0; i < illustNum; i++) {
        switch (chara_Illust_tbl[get_CharaId(cursor)].illust[i].kind) {
        case ILLUST_HIGH:
            illust[i].isUsed = 1;
            if (i == 0)
                illust[0].back = ILLUST_POLY_HIGH_BACK;
            else
                illust[i].back = ILLUST_POLY_HIGH_BACK_2;
            illust[i].picture = i + ILLUST_POLY_HIGH;
            break;
        case ILLUST_SQUARE:
            illust[i].isUsed = 1;
            if (i == 0)
                illust[0].back = ILLUST_POLY_SQUARE_BACK;
            else
                illust[i].back = ILLUST_POLY_SQUARE_BACK_2;
            illust[i].picture = i + ILLUST_POLY_SQUARE;
            break;
        case ILLUST_WIDE:
            illust[i].isUsed = 1;
            if (i == 0)
                illust[0].back = ILLUST_POLY_WIDE_BACK;
            else
                illust[i].back = ILLUST_POLY_WIDE_BACK_2;
            illust[i].picture = i + ILLUST_POLY_WIDE;
            break;
        }
    }
    for (; i < ILLUST_MAX; i++)
        illust[i].isUsed = 0;
}

/* The movies. */
void cGallery::Gallery_Movie()
{
    int isMoved = 0;

    if (routine_1 != R1_DEFAULT)
        grIdStrManager->InitFrame();
    if (arrowTimer >= 0) {
        if (arrowTimer == 0) {
            if (poly[LIST_POLY_UP]->IsDraw())
                poly[LIST_POLY_UP]->DrawOff();
            if (poly[LIST_POLY_DOWN]->IsDraw())
                poly[LIST_POLY_DOWN]->DrawOff();
        }
        arrowTimer--;
    }
    switch (routine_2) {
    case MOVIE_INIT:
        cursor = 0;
        /* fall through */
    case MOVIE_RESTART: /* starts here again after a movie */
        cVram_work.initIDMap();
        texManager.clear();
        if (loadId.load(FILE_MOVIE_ID)) {
            texManager.init(loadId.getTexHeader()->num);
            loadId.settingTexManager(&texManager, true);
            for (u32 i = 0; i < MOVIE_POLY_MAX; i++) {
                poly[i]->setParent(NULL);
                poly[i]->SetTexManager(&texManager);
                poly[i]->setPoly(&loadId.getPolyDataID(i)->poly);
                poly[i]->DrawOff();
            }
        }
        /* fall through */
    case MOVIE_START:
        for (u32 i = 0; i < MOVIE_POLY_MAX; i++)
            poly[i]->DrawOn();
        poly[LIST_POLY_UP]->DrawOff();
        poly[LIST_POLY_DOWN]->DrawOff();
        arrowTimer = -1;
        barStep = 10.0f;
        change_Draw_Movie();
        set_BlackIn();
        routine_2 = MOVIE_FADE_IN;
        break;
    case MOVIE_FADE_IN:
        if (move_BlackIn())
            routine_2 = MOVIE_MAIN;
        break;
    case MOVIE_MAIN: /* the list */
        if (check_Joy(JOY_UP)) {
            if (check_CursolStop(0)) {
                cursor--;
                if (cursor < 0)
                    cursor = MOVIE_MAX - 1;
                Ya_On(LIST_POLY_UP);
                isMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (check_CursolStop(MOVIE_MAX - 1)) {
                cursor++;
                if (cursor >= MOVIE_MAX)
                    cursor = 0;
                Ya_On(LIST_POLY_DOWN);
                isMoved = 1;
            }
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            change_Draw_Movie();
        } else if (check_Joy(JOY_OK)) {
            if (Game.CheckMovieGalleryData(cursor)) {
                stop_BGM(1);
                Movie.reqFullScreenTextureMovie(Game.get_GalleryMovie_Code(cursor), 0);
                for (u32 i = 0; i < MOVIE_POLY_MAX; i++)
                    poly[i]->DrawOff();
                routine_2 = MOVIE_PLAY;
                SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            routine_2 = MOVIE_EXIT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        }
        break;
    case MOVIE_PLAY: { /* until the movie ends or the start button is pressed */
        int isStopped = 0;
        if (!Movie.isAlive()) {
            isStopped = 1;
        } else if (check_Joy(JOY_START)) {
            isStopped = 1;
            Movie.stopMovie();
            set_JoyTime();
        }
        if (isStopped) {
            timer = 60;
            routine_2 = MOVIE_WAIT;
        }
        break;
    }
    case MOVIE_WAIT: /* a second later the music starts again */
        if (timer) {
            timer--;
        } else {
            start_BGM(bgmNo, 1);
            routine_2 = MOVIE_RESTART;
        }
        break;
    case MOVIE_EXIT: /* until the screen is black, then the menu follows */
        if (move_BlackOut()) {
            for (u32 i = 0; i < MOVIE_POLY_MAX; i++)
                poly[i]->DrawOff();
            loadId.unload();
            change_routine_1(R1_DEFAULT);
        }
        break;
    }
    for (u32 i = 0; i < MOVIE_POLY_MAX; i++)
        poly[i]->update();
}

/* The music. */
void cGallery::Gallery_Music()
{
    int isMoved = 0;

    if (routine_1 != R1_DEFAULT)
        grIdStrManager->InitFrame();
    if (arrowTimer >= 0) {
        if (arrowTimer == 0) {
            if (poly[LIST_POLY_UP]->IsDraw())
                poly[LIST_POLY_UP]->DrawOff();
            if (poly[LIST_POLY_DOWN]->IsDraw())
                poly[LIST_POLY_DOWN]->DrawOff();
        }
        arrowTimer--;
    }
    effect_music();
    switch (routine_2) {
    case MUSIC_INIT:
        cVram_work.initIDMap();
        texManager.clear();
        if (loadId.load(FILE_MUSIC_ID)) {
            texManager.init(loadId.getTexHeader()->num);
            loadId.settingTexManager(&texManager, true);
            for (u32 i = 0; i < MUSIC_POLY_MAX; i++) {
                poly[i]->setParent(NULL);
                poly[i]->SetTexManager(&texManager);
                poly[i]->setPoly(&loadId.getPolyDataID(i)->poly);
                poly[i]->DrawOff();
            }
        }
        effectTimer = 0;
        cursor = 0;
        /* fall through */
    case MUSIC_START:
        for (u32 i = 0; i < MUSIC_POLY_MAX; i++) {
            if (i >= MUSIC_POLY_EFFECT)
                break;
            poly[i]->DrawOn();
        }
        poly[LIST_POLY_UP]->DrawOff();
        poly[LIST_POLY_DOWN]->DrawOff();
        arrowTimer = -1;
        barStep = 280.0f / (MUSIC_MAX - 1);
        change_Draw_Music();
        set_BlackIn();
        routine_2 = MUSIC_FADE_IN;
        break;
    case MUSIC_FADE_IN:
        if (move_BlackIn())
            routine_2 = MUSIC_MAIN;
        break;
    case MUSIC_MAIN: /* the list */
        if (check_Joy(JOY_UP)) {
            if (check_CursolStop(0)) {
                cursor--;
                if (cursor < 0)
                    cursor = MUSIC_MAX - 1;
                Ya_On(LIST_POLY_UP);
                isMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (check_CursolStop(MUSIC_MAX - 1)) {
                cursor++;
                if (cursor >= MUSIC_MAX)
                    cursor = 0;
                Ya_On(LIST_POLY_DOWN);
                isMoved = 1;
            }
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            change_Draw_Music();
        } else if (check_Joy(JOY_OK)) {
            if (CheckMusicGallery(cursor)) {
                reset_effect_music();
                musicNo = cursor;
                bgmNo = music_tbl[cursor];
                routine_2 = MUSIC_STOP;
            } else {
                SndSE.seReq2D(Game.get_core0BankNo(), SE_NG, 0);
            }
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            routine_2 = MUSIC_EXIT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        } else if (check_Joy(JOY_STOP)) {
            stop_BGM(1);
            musicNo = -1;
            bgmNo = BGM_NONE;
            reset_effect_music();
            set_JoyTime();
        }
        break;
    case MUSIC_STOP: /* a piece was selected: the old one ends first */
        if (stop_BGM(1) == 0) {
            timer = 30;
            routine_2 = MUSIC_WAIT;
        } else {
            routine_2 = MUSIC_PLAY;
        }
        break;
    case MUSIC_WAIT: /* half a second of silence */
        if (timer)
            timer--;
        else
            routine_2 = MUSIC_PLAY;
        break;
    case MUSIC_PLAY:
        start_BGM(bgmNo, 1);
        routine_2 = MUSIC_MAIN;
        break;
    case MUSIC_EXIT: /* until the screen is black, then the menu follows */
        if (move_BlackOut()) {
            reset_effect_music();
            for (u32 i = 0; i < MUSIC_POLY_MAX; i++)
                poly[i]->DrawOff();
            loadId.unload();
            change_routine_1(R1_DEFAULT);
        }
        break;
    }
    for (u32 i = 0; i < MUSIC_POLY_MAX; i++)
        poly[i]->update();
}

/* Hides the copies of all rows (MUSIC_POLY_EFFECT) and puts them back to full size and opacity. */
void cGallery::reset_effect_music()
{
    VEC rgba = { 127.0f, 127.0f, 127.0f, 127.0f };
    VEC xywh;

    for (u32 i = 0; i < ROW_MAX; i++) {
        poly[i + MUSIC_POLY_EFFECT]->SetRgba(rgba);
        poly[i + MUSIC_POLY_EFFECT]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        if (i + MUSIC_POLY_EFFECT == MUSIC_POLY_EFFECT_NOW) {
            xywh[2] = 287.0f;
            xywh[3] = 40.0f;
        } else {
            xywh[2] = 256.0f;
            xywh[3] = 32.0f;
        }
        poly[i + MUSIC_POLY_EFFECT]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        poly[i + MUSIC_POLY_EFFECT]->DrawOff();
    }
    effectTimer = 0;
}

/* Makes the copy of the row whose music plays grow and fade, if the row is on the screen. */
void cGallery::effect_music()
{
    VEC xywh; /* not used */

    if (musicNo == -1)
        return;
    for (u32 i = 0; i < ROW_MAX; i++) {
        if (musicNo == rowNo[i]) {
            move_PolyAlpha2(i + MUSIC_POLY_EFFECT);
            break;
        }
    }
}

/* The stages: a list, then an image and a text of several pages. Nothing leads here, and the titles are still Japanese. */
void cGallery::Gallery_Stage()
{
    int isMoved = 0;

    if (routine_1 != R1_DEFAULT)
        grIdStrManager->InitFrame();
    if (arrowTimer >= 0) {
        if (arrowTimer == 0) {
            if (poly[LIST_POLY_UP]->IsDraw())
                poly[LIST_POLY_UP]->DrawOff();
            if (poly[LIST_POLY_DOWN]->IsDraw())
                poly[LIST_POLY_DOWN]->DrawOff();
        }
        arrowTimer--;
    }
    switch (routine_2) {
    case STAGE_INIT:
        cVram_work.initIDMap();
        texManager.clear();
        if (loadId.load(FILE_STAGE_ID)) {
            texManager.init(loadId.getTexHeader()->num);
            loadId.settingTexManager(&texManager, true);
            for (u32 i = 0; i < STAGE_POLY_MAX; i++) {
                poly[i]->setParent(NULL);
                poly[i]->SetTexManager(&texManager);
                poly[i]->setPoly(&loadId.getPolyDataID(i)->poly);
                poly[i]->DrawOff();
            }
        }
        cursor = 0;
        loadStep = LOAD_STAGE_INIT;
        /* fall through */
    case STAGE_START:
        for (u32 i = 0; i < STAGE_POLY_MAX; i++)
            poly[i]->DrawOn();
        poly[LIST_POLY_UP]->DrawOff();
        poly[LIST_POLY_DOWN]->DrawOff();
        for (u32 i = STAGE_POLY_TEXT; i < STAGE_POLY_MAX; i++)
            poly[i]->DrawOff();
        arrowTimer = -1;
        barStep = 280.0f / (STAGE_MAX - 1);
        change_Draw_Stage();
        set_BlackIn();
        routine_2 = STAGE_FADE_IN;
        break;
    case STAGE_FADE_IN:
        if (move_BlackIn())
            routine_2 = STAGE_MAIN;
        break;
    case STAGE_MAIN: /* the list */
        if (check_Joy(JOY_UP)) {
            if (check_CursolStop(0)) {
                cursor--;
                if (cursor < 0)
                    cursor = STAGE_MAX - 1;
                Ya_On(LIST_POLY_UP);
                isMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (check_CursolStop(STAGE_MAX - 1)) {
                cursor++;
                if (cursor >= STAGE_MAX)
                    cursor = 0;
                Ya_On(LIST_POLY_DOWN);
                isMoved = 1;
            }
        }
        if (isMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            change_Draw_Stage();
        } else if (check_Joy(JOY_OK)) {
            set_BlackOut();
            routine_2 = STAGE_TO_TEXT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_OK, 0);
            set_JoyTime();
        } else if (check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            routine_2 = STAGE_EXIT;
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            set_JoyTime();
        }
        break;
    case STAGE_TO_TEXT: /* until the screen is black */
        if (move_BlackOut()) {
            routine_2 = STAGE_LOAD;
            isMsgLoaded = 1;
            Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        }
        break;
    case STAGE_LOAD: /* loads the image of the stage */
        if (load_RealTimeTexture(stage_tex_tbl[cursor], STAGE_POLY_TEXT, TEXTURE_STAGE, 6))
            routine_2 = STAGE_TEXT_INIT;
        break;
    case STAGE_TEXT_INIT: {
        loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
        for (u32 i = 1; i < STAGE_POLY_TEXT; i++)
            poly[i]->DrawOff();
        for (u32 i = STAGE_POLY_TEXT; i < STAGE_POLY_MAX; i++)
            poly[i]->DrawOn();
        poly[LIST_POLY_RAIL]->DrawOn();
        poly[LIST_POLY_BAR]->DrawOn();
        VEC uv;
        s8 column = cursor / 8; /* the titles are in one texture, eight in a column */
        s8 line = cursor % 8;
        uv[0] = column * 0.38085938f;
        uv[1] = line * 0.125f;
        uv[2] = uv[0] + 0.38085938f;
        uv[3] = uv[1] + 0.125f;
        poly[STAGE_POLY_TITLE]->SetUV(uv);
        msgManager.init(0);
        Msg_Init(cursor);
        barStep = 280.0f / pageLast;
        set_BarPos(LIST_POLY_BAR, page);
        set_BlackIn();
        routine_2 = STAGE_TEXT_FADE_IN;
    }
        /* fall through */
    case STAGE_TEXT_FADE_IN:
        loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
        msgManager.drawMsgID(0, 40.0f, 150.0f, 0.9f, 0.9f, NULL, 0, page * PAGE_LINES, page * PAGE_LINES + PAGE_LINES - 1);
        if (move_BlackIn()) {
            routine_2 = STAGE_TEXT;
            Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
        }
        break;
    case STAGE_TEXT: { /* turns the pages of the text */
        int isPageMoved = 0;
        loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
        if (check_Joy(JOY_UP)) {
            if (page > 0) {
                page--;
                isPageMoved = 1;
            }
        } else if (check_Joy(JOY_DOWN)) {
            if (page < pageLast) {
                page++;
                isPageMoved = 1;
            }
        }
        if (isPageMoved) {
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CURSOR, 0);
            set_BarPos(LIST_POLY_BAR, page);
        }
        msgManager.drawMsgID(0, 40.0f, 150.0f, 0.9f, 0.9f, NULL, 0, page * PAGE_LINES, page * PAGE_LINES + PAGE_LINES - 1);
        if (!isPageMoved && check_Joy(JOY_CANCEL)) {
            set_BlackOut();
            SndSE.seReq2D(Game.get_core0BankNo(), SE_CANCEL, 0);
            routine_2 = STAGE_TEXT_END;
            set_JoyTime();
        }
        break;
    }
    case STAGE_TEXT_END: /* until the screen is black */
        loadManager.RegistPoly(TEXTURE_STAGE, &stagePoly);
        msgManager.drawMsgID(0, 40.0f, 150.0f, 0.9f, 0.9f, NULL, 0, page * PAGE_LINES, page * PAGE_LINES + PAGE_LINES - 1);
        if (move_BlackOut()) {
            routine_2 = STAGE_RELEASE;
            waitCount = 2;
        }
        break;
    case STAGE_RELEASE: /* releases the image and the text; the list follows */
        if (waitCount) {
            waitCount--;
        } else if (loadManager.release()) {
            msgManager.release();
            isMsgLoaded = 0;
            routine_2 = STAGE_START;
        }
        break;
    case STAGE_EXIT: /* until the screen is black, then the menu follows */
        if (move_BlackOut()) {
            for (u32 i = 0; i < STAGE_POLY_MAX; i++)
                poly[i]->DrawOff();
            loadId.unload();
            change_routine_1(R1_DEFAULT);
        }
        break;
    }
    for (u32 i = 0; i < STAGE_POLY_MAX; i++)
        poly[i]->update();
}

/* Loads the image of a stage; returns 1 when it is loaded and stagePoly shows it. */
int cGallery::load_RealTimeTexture(u32 fileNo, u32 polyId, u32 no, int priority)
{
    switch (loadStep) {
    case LOAD_STAGE_INIT:
        loadManager.init();
        loadManager.registTexture(fileNo, no, priority);
        loadStep++;
        /* fall through */
    case LOAD_STAGE_WAIT:
        loadManager.loading();
        if (loadManager.isLoadEnd(no) == 1) {
            stagePoly = loadId.getPolyDataID(polyId)->poly;
            loadStep = LOAD_STAGE_INIT;
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Lights an arrow up for a moment. */
void cGallery::Ya_On(u32 no)
{
    poly[no]->DrawOn();
    arrowTimer = 9;
}

/* Shows the number of the selected voice. */
void cGallery::set_Prof_Voice()
{
    VEC uv10;
    VEC uv1;
    s8 ten = (voiceNo + 1) / 10;
    s8 one = (voiceNo + 1) % 10;
    uv10[0] = (ten / 8) * 0.0625f + 0.8671875f;
    uv10[1] = (ten % 8) * 0.125f + 0.0f;
    uv10[2] = uv10[0] + 0.0625f;
    uv10[3] = uv10[1] + 0.125f;
    uv1[0] = (one / 8) * 0.0625f + 0.8671875f;
    uv1[1] = (one % 8) * 0.125f + 0.0f;
    uv1[2] = uv1[0] + 0.0625f;
    uv1[3] = uv1[1] + 0.125f;
    poly[PROFILE_POLY_VOICE_NO_10]->SetUV(uv10);
    poly[PROFILE_POLY_VOICE_NO_1]->SetUV(uv1);
}

/* Lights the frame under the cursor, for CHARA_EXTRA. */
void cGallery::set_Prof_Waku_2()
{
    u32 on;
    u32 off0;
    u32 off1;
    u32 off2;

    switch (partNo) {
    case 0:
        on = PROFILE_POLY_EXTRA_ON;
        off0 = PROFILE_POLY_EXTRA_ON + 1;
        off1 = PROFILE_POLY_EXTRA_ON + 2;
        off2 = PROFILE_POLY_EXTRA_ON + 3;
        break;
    case 1:
        off0 = PROFILE_POLY_EXTRA_ON;
        on = PROFILE_POLY_EXTRA_ON + 1;
        off1 = PROFILE_POLY_EXTRA_ON + 2;
        off2 = PROFILE_POLY_EXTRA_ON + 3;
        break;
    case 2:
        off0 = PROFILE_POLY_EXTRA_ON;
        off1 = PROFILE_POLY_EXTRA_ON + 1;
        on = PROFILE_POLY_EXTRA_ON + 2;
        off2 = PROFILE_POLY_EXTRA_ON + 3;
        break;
    case 3:
        off0 = PROFILE_POLY_EXTRA_ON;
        off1 = PROFILE_POLY_EXTRA_ON + 1;
        off2 = PROFILE_POLY_EXTRA_ON + 2;
        on = PROFILE_POLY_EXTRA_ON + 3;
        break;
    }
    poly[on]->DrawOn();
    poly[off0]->DrawOff();
    poly[off1]->DrawOff();
    poly[off2]->DrawOff();
}

/* Lights the frame under the cursor, for all characters but CHARA_EXTRA. */
void cGallery::set_Prof_Waku()
{
    u32 on;
    u32 off0;
    u32 off1;
    u32 off2;

    switch (partNo) {
    case 0:
        if (chara_Illust_tbl[get_CharaId(cursor)].num == 1) {
            off0 = PROFILE_POLY_FRAME_0_ON;
            off1 = PROFILE_POLY_FRAME_1_ON;
            off2 = PROFILE_POLY_VOICE_ON;
            on = PROFILE_POLY_ONE_ON;
        } else {
            on = PROFILE_POLY_FRAME_0_ON;
            off0 = PROFILE_POLY_FRAME_1_ON;
            off1 = PROFILE_POLY_VOICE_ON;
            off2 = PROFILE_POLY_ONE_ON;
        }
        break;
    case 1:
        off0 = PROFILE_POLY_FRAME_0_ON;
        on = PROFILE_POLY_FRAME_1_ON;
        off1 = PROFILE_POLY_VOICE_ON;
        off2 = PROFILE_POLY_ONE_ON;
        break;
    case 2:
    case 3:
        off0 = PROFILE_POLY_FRAME_0_ON;
        off1 = PROFILE_POLY_FRAME_1_ON;
        on = PROFILE_POLY_VOICE_ON;
        off2 = PROFILE_POLY_ONE_ON;
        break;
    }
    poly[on]->DrawOn();
    poly[off0]->DrawOff();
    poly[off1]->DrawOff();
    poly[off2]->DrawOff();
}

/* The frames for a character with one illustration. */
void cGallery::set_Prof_One()
{
    poly[PROFILE_POLY_ONE]->DrawOn();
    poly[PROFILE_POLY_FRAME_0]->DrawOff();
    poly[PROFILE_POLY_FRAME_1]->DrawOff();
    poly[PROFILE_POLY_VOICE + 0]->DrawOn();
    poly[PROFILE_POLY_VOICE + 1]->DrawOn();
    poly[PROFILE_POLY_VOICE + 2]->DrawOn();
    poly[PROFILE_POLY_VOICE + 3]->DrawOn();
    poly[PROFILE_POLY_VOICE_NO_10]->DrawOn();
    poly[PROFILE_POLY_VOICE_NO_1]->DrawOn();
    poly[PROFILE_POLY_VOICE_LEFT]->DrawOff();
    poly[PROFILE_POLY_VOICE_RIGHT]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 0]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 1]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 2]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 3]->DrawOff();
    poly[PROFILE_POLY_EXTRA_ON]->DrawOff();
}

/* The frames for a character with two illustrations. */
void cGallery::set_Prof_Chara()
{
    poly[PROFILE_POLY_ONE]->DrawOff();
    poly[PROFILE_POLY_FRAME_0]->DrawOn();
    poly[PROFILE_POLY_FRAME_1]->DrawOn();
    poly[PROFILE_POLY_VOICE + 0]->DrawOn();
    poly[PROFILE_POLY_VOICE + 1]->DrawOn();
    poly[PROFILE_POLY_VOICE + 2]->DrawOn();
    poly[PROFILE_POLY_VOICE + 3]->DrawOn();
    poly[PROFILE_POLY_VOICE_NO_10]->DrawOn();
    poly[PROFILE_POLY_VOICE_NO_1]->DrawOn();
    poly[PROFILE_POLY_VOICE_LEFT]->DrawOff();
    poly[PROFILE_POLY_VOICE_RIGHT]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 0]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 1]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 2]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 3]->DrawOff();
    poly[PROFILE_POLY_EXTRA_ON]->DrawOff();
}

/* The frames for CHARA_EXTRA: four illustrations and no voices. */
void cGallery::set_Prof_Extra()
{
    poly[PROFILE_POLY_ONE]->DrawOff();
    poly[PROFILE_POLY_FRAME_0]->DrawOff();
    poly[PROFILE_POLY_FRAME_1]->DrawOff();
    poly[PROFILE_POLY_VOICE + 0]->DrawOff();
    poly[PROFILE_POLY_VOICE + 1]->DrawOff();
    poly[PROFILE_POLY_VOICE + 2]->DrawOff();
    poly[PROFILE_POLY_VOICE + 3]->DrawOff();
    poly[PROFILE_POLY_VOICE_LEFT]->DrawOff();
    poly[PROFILE_POLY_VOICE_RIGHT]->DrawOff();
    poly[PROFILE_POLY_VOICE_NO_10]->DrawOff();
    poly[PROFILE_POLY_VOICE_NO_1]->DrawOff();
    poly[PROFILE_POLY_EXTRA + 0]->DrawOn();
    poly[PROFILE_POLY_EXTRA + 1]->DrawOn();
    poly[PROFILE_POLY_EXTRA + 2]->DrawOn();
    poly[PROFILE_POLY_EXTRA + 3]->DrawOn();
}

/* Shows the rows around the cursor. The next three functions do the same for their lists. */
void cGallery::change_Draw_Profile()
{
    VEC uv;
    VEC xywh;

    get_Stat(cursor, rowNo, 1, ROW_MAX, CHARA_MAX);
    for (u32 i = 0; i < ROW_MAX; i++) {
        int no = get_CharaId(rowNo[i]);
        s8 name;
        if (check_LockProfile(no))
            name = no;
        else
            name = NAME_NONE;
        s8 column = name / 8;
        s8 line = name % 8;
        uv[0] = column * 0.2890625f;
        uv[1] = line * 0.125f;
        uv[2] = uv[0] + 0.2890625f;
        uv[3] = uv[1] + 0.125f;
        poly[i + PROFILE_POLY_ROW]->SetUV(uv);
    }
    if (get_CharaId(cursor) == CHARA_EXTRA) {
        set_Prof_Extra();
        isExtra = 1;
    } else {
        if (chara_Illust_tbl[get_CharaId(cursor)].num == 1)
            set_Prof_One();
        else
            set_Prof_Chara();
        isExtra = 0;
    }
    poly[LIST_POLY_BAR]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[1] = cursor * barStep + 84.0f;
    poly[LIST_POLY_BAR]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
}

void cGallery::change_Draw_Movie()
{
    VEC uv;
    VEC xywh;

    get_Stat(cursor, rowNo, 1, ROW_MAX, MOVIE_MAX);
    for (u32 i = 0; i < ROW_MAX; i++) {
        s8 no;
        u32 tex;
        if (Game.CheckMovieGalleryData(rowNo[i])) {
            tex = rowNo[i] / 32 + TITLE_TEX;
            no = rowNo[i] % 32;
        } else {
            no = TITLE_NONE;
            tex = TITLE_TEX + 1;
        }
        s8 column = no / 16;
        s8 line = no % 16;
        uv[0] = column * 0.5f;
        uv[1] = line * 0.0625f;
        uv[2] = uv[0] + 0.5f;
        uv[3] = uv[1] + 0.0625f;
        poly[i + MOVIE_POLY_ROW]->SetVramInfo(tex);
        poly[i + MOVIE_POLY_ROW]->SetUV(uv);
    }
    poly[LIST_POLY_BAR]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[1] = cursor * barStep + 84.0f;
    poly[LIST_POLY_BAR]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
}

/* Shows the rows of the list of music around the cursor: title and number of each. The titles are images, 32 on a texture
   page in two columns; TITLE_NONE stands for a piece that is not unlocked yet. */
void cGallery::change_Draw_Music()
{
    VEC rgba = { 127.0f, 127.0f, 127.0f, 127.0f };
    VEC effectXywh;
    VEC uv;
    VEC uv10;
    VEC uv1;
    VEC xywh;

    get_Stat(cursor, rowNo, 1, ROW_MAX, MUSIC_MAX);
    for (u32 i = 0; i < ROW_MAX; i++) {
        s8 no;
        u32 tex;
        if (CheckMusicGallery(rowNo[i])) {
            tex = rowNo[i] / 32 + TITLE_TEX;
            no = rowNo[i] % 32;
        } else {
            no = TITLE_NONE;
            tex = TITLE_TEX + 1;
        }
        s8 column = no / 16;
        s8 line = no % 16;
        uv[0] = column * 0.5f;
        uv[1] = line * 0.0625f;
        uv[2] = uv[0] + 0.5f;
        uv[3] = uv[1] + 0.0625f;
        poly[i + MUSIC_POLY_ROW]->SetVramInfo(tex);
        poly[i + MUSIC_POLY_ROW]->SetUV(uv);
        poly[i + MUSIC_POLY_EFFECT]->SetVramInfo(tex);
        poly[i + MUSIC_POLY_EFFECT]->SetUV(uv);
        poly[i + MUSIC_POLY_EFFECT]->SetRgba(rgba);
        poly[i + MUSIC_POLY_EFFECT]->get_XYWH(effectXywh, NULL, NULL, NULL, NULL, NULL);
        if (i + MUSIC_POLY_EFFECT == MUSIC_POLY_EFFECT_NOW) {
            effectXywh[2] = 287.0f;
            effectXywh[3] = 40.0f;
        } else {
            effectXywh[2] = 256.0f;
            effectXywh[3] = 32.0f;
        }
        poly[i + MUSIC_POLY_EFFECT]->set_XYWH(effectXywh, NULL, NULL, -1, -1, -1);
        poly[i + MUSIC_POLY_EFFECT]->DrawOff();
        s8 ten = (rowNo[i] + 1) / 10;
        s8 one = (rowNo[i] + 1) % 10;
        uv10[0] = ten * 0.0390625f + 0.5957031f;
        uv10[1] = 0.9375f;
        uv10[2] = uv10[0] + 0.0390625f;
        uv10[3] = 1.0f;
        uv1[0] = one * 0.0390625f + 0.5957031f;
        uv1[1] = 0.9375f;
        uv1[2] = uv1[0] + 0.0390625f;
        uv1[3] = 1.0f;
        poly[i + MUSIC_POLY_NO_10]->SetUV(uv10);
        poly[i + MUSIC_POLY_NO_1]->SetUV(uv1);
    }
    poly[LIST_POLY_BAR]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[1] = cursor * barStep + 84.0f;
    poly[LIST_POLY_BAR]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
}

void cGallery::change_Draw_Stage()
{
    VEC uv;
    VEC xywh;

    get_Stat(cursor, rowNo, 1, ROW_MAX, STAGE_MAX);
    for (u32 i = 0; i < ROW_MAX; i++) {
        s8 column = rowNo[i] / 8;
        s8 line = rowNo[i] % 8;
        uv[0] = column * 0.38085938f;
        uv[1] = line * 0.125f;
        uv[2] = uv[0] + 0.38085938f;
        uv[3] = uv[1] + 0.125f;
        poly[i + STAGE_POLY_ROW]->SetUV(uv);
        uv[0] = (rowNo[i] / 6) * 0.25f;
        uv[1] = (rowNo[i] % 6) * 0.1484375f;
        uv[2] = uv[0] + 0.25f;
        uv[3] = uv[1] + 0.1484375f;
        poly[i + STAGE_POLY_AREA]->SetUV(uv);
    }
    poly[LIST_POLY_BAR]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[1] = cursor * barStep + 84.0f;
    poly[LIST_POLY_BAR]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
}

/* Moves the scroll bar of a list or a text to this row or page. */
void cGallery::set_BarPos(u32 no, f32 pos)
{
    VEC xywh;

    poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[1] = pos * barStep + 84.0f;
    poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
}

/* Which rows of a list with max rows are on the screen: num of them; the first one is before rows above the cursor. */
void cGallery::get_Stat(s8 cursor, s8 *rows, s8 before, s8 num, s8 max)
{
    s8 row = cursor - before;

    if (row < 0)
        row = max + row;
    for (s8 i = 0; i < num; i++) {
        rows[i] = row;
        row++;
        if (row >= max)
            row = 0;
    }
}

void cGallery::start_BGM(u32 no, u32 fadeInTime)
{
    if (no != BGM_NONE)
        Adx.changeStream(cADX::PURPOSE_BGM, no, 1, fadeInTime, 0, 100, 100.0f, 0.0f);
}

/* Fades out the music over time frames. Returns 1 when nothing is playing. */
int cGallery::stop_BGM(u32 time)
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_BGM);

    if (channel == cADX::CHANNEL_NONE)
        return 1;
    Adx.fadeSetStream(channel, cADX::FADE_OUT, time, Adx.getFadeVolumeRate(channel));
    return 0;
}

/* Starts to fade to black; move_BlackOut() returns 1 when the screen is black. */
void cGallery::set_BlackOut()
{
    fadeRgba[0] = 0.0f;
    fadeRgba[1] = 0.0f;
    fadeRgba[2] = 0.0f;
    fadeRgba[3] = 0.0f;
    fadePoly->SetRgba(fadeRgba);
    fadePoly->SetPriority(2);
    fadePoly->DrawOn();
    fadeSpeed = 6.4f;
}

int cGallery::move_BlackOut()
{
    if (fadeRgba[3] < 128.0f) {
        fadeRgba[3] += fadeSpeed;
        if (fadeRgba[3] > 128.0f)
            fadeRgba[3] = 128.0f;
        fadePoly->SetRgba(fadeRgba);
        return 0;
    }
    return 1;
}

void cGallery::reset_BlackOut()
{
    if (fadePoly->IsDraw())
        fadePoly->DrawOff();
}

/* Starts to fade in; move_BlackIn() returns 1 when that is finished. */
void cGallery::set_BlackIn()
{
    fadeRgba[0] = 0.0f;
    fadeRgba[1] = 0.0f;
    fadeRgba[2] = 0.0f;
    fadeRgba[3] = 128.0f;
    fadePoly->SetRgba(fadeRgba);
    fadePoly->SetPriority(2);
    fadePoly->DrawOn();
    fadeSpeed = 6.4f;
}

int cGallery::move_BlackIn()
{
    if (fadeRgba[3] > 0.0f) {
        fadeRgba[3] -= fadeSpeed;
        if (fadeRgba[3] < 0.0f)
            fadeRgba[3] = 0.0f;
        fadePoly->SetRgba(fadeRgba);
        return 0;
    }
    fadePoly->DrawOff();
    return 1;
}

/* The LORD of a character, which is also its number for cVoice and for the texts */
int cGallery::get_VoiceId(s8 no)
{
    if (no < CHARA_TOSHIIE)
        return no + 1;
    if (no == CHARA_TOSHIIE)
        return LORD_TOSHIIE;
    return no;
}

/* The texts of the characters. */
void cGallery::Msg_Init_Chara()
{
    cMsgManager *msg = &msgManager;

    msg->priority = 4;
    msg->loadTex(FILE_CHARA_TEX_0, FILE_CHARA_TEX_1, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE,
                 cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(FILE_CHARA_MSG, FILE_CHARA_REPLACE, FILE_CHARA_FONT, FILE_CHARA_ASCII);
}

/* The text of a stage. */
void cGallery::Msg_Init(u32 no)
{
    cMsgManager *msg = &msgManager;

    msg->priority = 4;
    msg->loadTex(stage_bun_tbl[no].tex[0], stage_bun_tbl[no].tex[1], stage_bun_tbl[no].tex[2], stage_bun_tbl[no].tex[3], stage_bun_tbl[no].tex[4],
                 cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE, cMsgManager::FILE_NONE);
    msg->loadExternalFont(LANGUAGE_ENGLISH);
    msg->loadMsgData(stage_bun_tbl[no].msgFile, stage_bun_tbl[no].replaceFile, stage_bun_tbl[no].fontFile, stage_bun_tbl[no].asciiFile);
    setMsgMargin(msg, -2.0f, 3.0f);
    page = 0;
    u32 lineNum = msg->getMsgLineNum(0);
    pageLast = lineNum / PAGE_LINES;
    if (lineNum % PAGE_LINES == 0)
        pageLast--;
}

/* The image gets narrower and higher, then it is squeezed flat. Returns 1 at the end. */
int cGallery::move_Polygon(u32 no)
{
    VEC xywh;

    switch (foldStep) {
    case FOLD_START:
        poly[no]->get_XYWH(xywhKeep, NULL, NULL, NULL, NULL, NULL);
        poly[no]->SetBlendType(cIdObject::BLEND_ADD);
        waitCount = 3;
        foldStep++;
        break;
    case FOLD_NARROW:
        poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        xywh[2] *= 0.95f;
        xywh[3] *= 1.1f;
        poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        if (waitCount)
            waitCount--;
        else
            foldStep++;
        break;
    case FOLD_FLAT:
        poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        xywh[2] *= 1.1f;
        xywh[3] *= 0.75f;
        if (xywh[3] <= 2.0f) {
            xywh[3] = 0.0f;
            foldStep++;
        }
        poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        break;
    case FOLD_END:
        poly[no]->SetBlendType(cIdObject::BLEND_ALPHA);
        poly[no]->set_XYWH(xywhKeep, NULL, NULL, -1, -1, -1);
        poly[no]->DrawOff();
        foldStep = FOLD_START;
        return 1;
    }
    return 0;
}

/* Makes an image brighter and darker in turn. */
void cGallery::move_alpha(cIdPoly4FT *poly, f32 &speed)
{
    VEC rgba;

    poly->GetRgba(rgba);
    rgba[3] += speed;
    if (speed > 0.0f) {
        if (rgba[3] > 127.0f) {
            rgba[3] = 127.0f;
            speed = -speed;
        }
    } else if (speed < 0.0f) {
        if (rgba[3] < 48.0f) {
            rgba[3] = 48.0f;
            speed = -speed;
        }
    }
    poly->SetRgba(rgba);
}

/* Stops the voice at once; fadeout_Voice() fades it out. Both return 1 when no voice was playing. */
int cGallery::stop_Voice()
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);

    if (channel != cADX::CHANNEL_NONE) {
        Adx.stopStream(channel);
        return 0;
    }
    return 1;
}

int cGallery::fadeout_Voice()
{
    cADX::ADXT_CHANNEL channel = Adx.getChannelByPurpose(cADX::PURPOSE_EVENT);

    if (channel == cADX::CHANNEL_NONE)
        return 1;
    Adx.fadeSetStream(channel, cADX::FADE_OUT, 30, Adx.getFadeVolumeRate(channel));
    return 0;
}

int cGallery::ck_PlayingVoice()
{
    if (voiceKind == VOICE_NORMAL) {
        if (Voice.isPlayingVoice(voiceCharaNo, voiceFileNo) != cADX::CHANNEL_NONE)
            return 1;
    } else {
        if (Voice.isPlayingVoiceID(voiceCharaNo, voiceFileNo) != cADX::CHANNEL_NONE)
            return 1;
    }
    return 0;
}

/* Starts move_PolyAlpha(). */
void cGallery::set_PolyAlpha()
{
    alphaStep = ALPHA_START;
}

/* The image grows and fades, twice. Returns 0 when nothing moves. */
int cGallery::move_PolyAlpha(u32 no)
{
    VEC xywh;
    VEC rgba;

    switch (alphaStep) {
    case ALPHA_NONE:
        return 0;
    case ALPHA_START:
        poly[no]->get_XYWH(xywhKeep, NULL, NULL, NULL, NULL, NULL);
        poly[no]->GetRgba(rgba);
        rgba[3] = 127.0f;
        poly[no]->SetRgba(rgba);
        waitCount = 1;
        alphaStep++;
        break;
    case ALPHA_FADE:
        poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
        xywh[2] += 1.0f;
        xywh[3] += 1.0f;
        poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
        poly[no]->GetRgba(rgba);
        rgba[3] -= 8.0f;
        if (rgba[3] < 0.0f) {
            rgba[3] = 0.0f;
            alphaStep++;
        }
        poly[no]->SetRgba(rgba);
        break;
    case ALPHA_BACK:
        poly[no]->set_XYWH(xywhKeep, NULL, NULL, -1, -1, -1);
        poly[no]->GetRgba(rgba);
        rgba[3] = 127.0f;
        poly[no]->SetRgba(rgba);
        if (waitCount == 0) {
            alphaStep = ALPHA_NONE;
        } else {
            alphaStep = ALPHA_FADE;
            waitCount--;
        }
        break;
    }
    return 1;
}

/* The image grows and fades, again and again: for the row whose music plays. */
int cGallery::move_PolyAlpha2(u32 no)
{
    VEC xywh;
    VEC rgba;
    f32 pos[ROW_MAX][2] = { /* x and y of the rows, as in the menu file */
        { 320.0f, 87.0f }, { 324.0f, 130.0f }, { 320.0f, 169.0f }, { 320.0f, 208.0f },
        { 320.0f, 247.0f }, { 320.0f, 286.0f }, { 320.0f, 324.0f }, { 320.0f, 363.0f }
    };

    if (!poly[no]->IsDraw())
        poly[no]->DrawOn();
    if (effectTimer) {
        effectTimer--;
        return 0;
    }
    poly[no]->get_XYWH(xywh, NULL, NULL, NULL, NULL, NULL);
    xywh[2] += 0.7f;
    xywh[3] += 0.7f;
    poly[no]->GetRgba(rgba);
    rgba[3] -= 3.0f;
    if (rgba[3] < 0.0f) {
        effectTimer = 60;
        rgba[3] = 127.0f;
        if (no == MUSIC_POLY_EFFECT_NOW) {
            xywh[2] = 287.0f;
            xywh[3] = 40.0f;
        } else {
            xywh[2] = 256.0f;
            xywh[3] = 32.0f;
        }
        xywh[0] = pos[no - MUSIC_POLY_EFFECT][0];
        xywh[1] = pos[no - MUSIC_POLY_EFFECT][1];
    }
    poly[no]->SetRgba(rgba);
    poly[no]->set_XYWH(xywh, NULL, NULL, -1, -1, -1);
    return 0;
}

/* Returns 1 when the profile is unlocked: for a playable character after winning a war with him, for the others after winning the battle
   against them. */
int cGallery::check_LockProfile(s8 no)
{
    int stage;

    switch (no) {
    case CHARA_EXTRA:
        return CheckClearEveryone();
    case CHARA_MASAMUNE:
    case CHARA_YUKIMURA:
    case CHARA_NOBUNAGA:
    case CHARA_NOUHIME:
    case CHARA_SHINGEN:
    case CHARA_KENSHIN:
    case CHARA_RANMARU:
    case CHARA_ITSUKI:
    case CHARA_SASUKE:
    case CHARA_XAVIER:
    case CHARA_TADAKATSU:
    case CHARA_KASUGA:
        return CheckClearPL(get_VoiceId(no));
    case CHARA_SHIMADSU:
        stage = STAGE_SAINANTAN;
        break;
    case CHARA_MATSU:
    case CHARA_TOSHIIE:
        stage = STAGE_ANEGAWA;
        break;
    case CHARA_HOUJO:
        stage = STAGE_ODAWARA;
        break;
    case CHARA_MOURI:
        stage = STAGE_TAKAMATSU;
        break;
    case CHARA_TOKUGAWA:
        stage = STAGE_MIKATAGAHARA;
        break;
    case CHARA_CHOSOGABE:
        stage = STAGE_SHIKOKU;
        break;
    case CHARA_IMAGAWA:
        stage = STAGE_OKEHAZAMA;
        break;
    case CHARA_MITSUHIDE:
        if (Gallery_CheckClearStage(STAGE_YAMAZAKI))
            return 1;
        return Gallery_CheckClearStage(STAGE_HONNOUJI_B) != 0;
    default:
        return 0;
    }
    return Gallery_CheckClearStage(stage);
}

/* While a button is held, the cursor waits before the first repeat, and at last, the row at the end of the list in this
   direction (-1 = none). Returns 1 when the cursor may move. */
int cGallery::check_CursolStop(s8 last)
{
    if (repeatNum == 2) {
        if (cursorTimer)
            cursorTimer--;
        else
            cursorTimer = 2;
    } else if (repeatNum == 3) {
        if (cursor != last)
            cursorTimer = 0;
        else if (cursorTimer == 0)
            cursorTimer = 1;
        else
            cursorTimer--;
    } else {
        cursorTimer = 0;
    }
    return cursorTimer == 0;
}

/* The character that a row shows. */
int cGallery::get_CharaId(u32 row)
{
    return chara_list[row];
}

int cGallery::Gallery_CheckClearStage(u32 no)
{
    if (Game.data.clearStageGallery & (1 << no))
        return 1;
    return 0;
}

/* 1 = the music of this row is unlocked. */
int cGallery::CheckMusicGallery(u32 no)
{
    if (no >= 0x33)
        return 0;
    u8 word = no >> 5;
    u8 bit = no & 31;
    if (Game.data.musicGallery[word] & (1 << bit))
        return 1;
    return 0;
}

/* 1 = a war was won with any character; the name of the function says with everyone. */
int cGallery::CheckClearEveryone()
{
    for (s16 i = 0; i < ENDING_KIND_MAX; i++) {
        for (s16 j = 0; j < PLAYER_MAX; j++) {
            if (Game.data.ending[i][j])
                return 1;
        }
    }
    return 0;
}

/* 1 = a war was won with this LORD. */
int cGallery::CheckClearPL(u32 no)
{
    for (s16 i = 0; i < ENDING_KIND_MAX; i++) {
        if (Game.data.ending[i][no])
            return 1;
    }
    return 0;
}
