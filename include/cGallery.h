#ifndef CGALLERY_H
#define CGALLERY_H

#include "types.h"
#include "cIdBase.h"
#include "cIdObject.h"
#include "cIdStrManager.h"
#include "vec.h"

class cIdPoly4F;
class cIdPoly4FT;

/* The gallery: the profiles of the characters, the movies and the music, each shown as ??? until it is unlocked. */
class cGallery : public cIdBase
{
public:
    /* routine_0 */
    enum GALLERY_R0
    {
        R0_INIT = 0,
        R0_MAIN = 1,
        R0_RELEASE = 2
    };

    /* routine_1: the screen */
    enum GALLERY_R1
    {
        R1_DEFAULT = 0, /* the menu */
        R1_PROFILE = 1,
        R1_MOVIE = 2,
        R1_MUSIC = 3,
        R1_STAGE = 4, /* never reached: the menu has only the three before it */
        R1_EXIT = 5,
        R1_NONE = 6
    };

    /* routine_2: the steps, counted separately for each screen */
    enum GALLERY_R2
    {
        DEFAULT_INIT = 0,
        DEFAULT_MAIN = 1,
        DEFAULT_DECIDE = 2, /* MENU_POLY_LIGHT of the chosen line folds up; nothing of it is visible */
        DEFAULT_NEXT = 3,
        DEFAULT_FADE_IN = 4,
        DEFAULT_EXIT = 15,

        PROFILE_INIT = 0,
        PROFILE_START = 1,
        PROFILE_MAIN = 2,
        PROFILE_CHARA = 3, /* illustrations and voices of one character */
        PROFILE_EXTRA = 4, /* the same for the last row, which has only illustrations */
        PROFILE_TO_ILLUST = 5,
        PROFILE_ILLUST_INIT = 6,
        PROFILE_ILLUST = 7,
        PROFILE_ILLUST_END = 8,
        PROFILE_LOAD = 9,
        PROFILE_LOAD_WAIT = 10,
        PROFILE_FADE_IN = 11,
        PROFILE_ILLUST_FADE_IN = 12,
        PROFILE_UNLOAD = 13,
        PROFILE_RELEASE = 14,
        PROFILE_EXIT = 15,

        MOVIE_INIT = 0,
        MOVIE_START = 1,
        MOVIE_MAIN = 2,
        MOVIE_PLAY = 3,
        MOVIE_WAIT = 4,
        MOVIE_FADE_IN = 5,
        MOVIE_RESTART = 6,
        MOVIE_EXIT = 15,

        MUSIC_INIT = 0,
        MUSIC_START = 1,
        MUSIC_MAIN = 2,
        MUSIC_STOP = 3,
        MUSIC_WAIT = 4,
        MUSIC_PLAY = 5,
        MUSIC_FADE_IN = 6,
        MUSIC_EXIT = 15,

        STAGE_INIT = 0,
        STAGE_START = 1,
        STAGE_MAIN = 2,
        STAGE_TO_TEXT = 3,
        STAGE_LOAD = 4,
        STAGE_TEXT_INIT = 5,
        STAGE_TEXT = 6,
        STAGE_TEXT_END = 7,
        STAGE_FADE_IN = 8,
        STAGE_TEXT_FADE_IN = 9,
        STAGE_RELEASE = 10,
        STAGE_EXIT = 15,

        RELEASE_INIT = 0,
        RELEASE_TEXTURE = 1,
        RELEASE_FILE = 2,
        RELEASE_FADE_OUT = 6,
        RELEASE_END = 15
    };

    /* pad */
    enum JOY
    {
        JOY_LEFT = 1 << 0,
        JOY_RIGHT = 1 << 1,
        JOY_UP = 1 << 2,
        JOY_DOWN = 1 << 3,
        JOY_STOP = 1 << 4, /* the square button */
        JOY_OK = 1 << 5,
        JOY_CANCEL = 1 << 7,
        JOY_START = 1 << 8
    };

    enum VOICE_KIND
    {
        VOICE_NORMAL = 0, /* cVoice::playVoice() */
        VOICE_ID = 1      /* cVoice::playVoiceID() */
    };

    enum
    {
        POLY_MAX = 64,
        ROW_MAX = 8,     /* visible rows of a list */
        CHARA_MAX = 22,
        CHARA_EXTRA = 21, /* the last row of the profiles */
        ILLUST_MAX = 4,
        JOY_REPEAT_TIME = 9,
        BGM_NONE = 0x19A6
    };

    /* An illustration, in poly. */
    struct ILLUST
    {
        u16 isUsed;  /* 0x0 */
        u16 back;    /* 0x2: larger, behind the image, but its texture is empty */
        u16 picture; /* 0x4 */
    };

    cGallery();
    virtual ~cGallery();
    virtual int execute();
    virtual void init();
    virtual void main();
    virtual void release();
    virtual void toRelease();
    void move();
    void get_Joy();
    void set_JoyTime();
    void Gallery_Default();
    void Gallery_Profile();
    void Draw_Infomation();
    void Draw_RealTimeTexture(u32 row);
    void load_RealTimeTexture_2();
    void get_Realtime_TexNumber(s8 *order);
    void set_moveIllust(s8 no, u8 isLeft);
    void move_Illust();
    int change_pos(u16 no, f32 speed, f32 end);
    void Draw_Illust(u16 no);
    void set_Illust();
    void Gallery_Movie();
    void Gallery_Music();
    void reset_effect_music();
    void effect_music();
    void Gallery_Stage();
    int load_RealTimeTexture(u32 fileNo, u32 polyId, u32 no, int priority);
    void Ya_On(u32 no);
    void set_Prof_Voice();
    void set_Prof_Waku_2();
    void set_Prof_Waku();
    void set_Prof_One();
    void set_Prof_Chara();
    void set_Prof_Extra();
    void change_Draw_Profile();
    void change_Draw_Movie();
    void change_Draw_Music();
    void change_Draw_Stage();
    void set_BarPos(u32 no, f32 pos);
    void get_Stat(s8 cursor, s8 *rows, s8 before, s8 num, s8 max);
    void start_BGM(u32 no, u32 fadeInTime);
    int stop_BGM(u32 time);
    void set_BlackOut();
    int move_BlackOut();
    void reset_BlackOut();
    void set_BlackIn();
    int move_BlackIn();
    int get_VoiceId(s8 no);
    void Msg_Init_Chara();
    void Msg_Init(u32 no);
    int move_Polygon(u32 no);
    void move_alpha(cIdPoly4FT *poly, f32 &speed);
    int stop_Voice();
    int fadeout_Voice();
    int ck_PlayingVoice();
    void set_PolyAlpha();
    int move_PolyAlpha(u32 no);
    int move_PolyAlpha2(u32 no);
    int check_LockProfile(s8 no);
    int check_CursolStop(s8 last);
    int get_CharaId(u32 row);
    int Gallery_CheckClearStage(u32 no);
    int CheckMusicGallery(u32 no);
    int CheckClearEveryone();
    int CheckClearPL(u32 no);
    int check_Joy(u16 mask) { return (pad & mask) != 0; }
    void change_routine_2(GALLERY_R2 no) { routine_2 = no; }
    void change_routine_1(GALLERY_R1 no)
    {
        routine_1 = no;
        routine_2 = 0;
    }
    void change_routine_0(GALLERY_R0 no)
    {
        routine_0 = no;
        routine_1 = 0;
        routine_2 = 0;
    }

    int routine_0;                 /* 0x530: GALLERY_R0 */
    int routine_1;                 /* 0x534: GALLERY_R1 */
    int routine_2;                 /* 0x538: GALLERY_R2 */
    int routine_1_old;             /* 0x53C: the screen that was open when toRelease() was called, for release() */
    u8 isMsgLoaded;                /* 0x540: 1 = msgManager and loadManager are in use: from before the loading until the release */
    s8 isEnd;                      /* 0x541 */
    s8 menuNo;                     /* 0x542: the selected line of the menu */
    s8 cursor;                     /* 0x543: the selected row of a list */
    s8 partNo;                     /* 0x544: in a profile: 0 and 1 the illustrations, 2 and 3 the voices
                                      (for CHARA_EXTRA and on the whole screen: the illustration) */
    s8 partNoOld;                  /* 0x545 */
    u8 loadStep;                   /* 0x546 */
    u8 isExtra;                    /* 0x547: 1 = the row CHARA_EXTRA is selected */
    u8 isBgmRequest;               /* 0x548: 1 = the music of the menu shall start */
    u8 isBackFromIllust;           /* 0x549 */
    s8 voiceNo;                    /* 0x54A */
    s8 repeatNum;                  /* 0x54B: how often the held button has counted, the first press included, up to 3 */
    s8 musicNo;                    /* 0x54C: the row that is playing, -1 = none */
    u16 pad;                       /* 0x54E: JOY */
    u16 padRepeatTimer;            /* 0x550 */
    u16 cursorTimer;               /* 0x552 */
    u16 effectTimer;               /* 0x554 */
    s16 arrowTimer;                /* 0x556: frames until the arrows are dark again */
    int loadNo;                    /* 0x558: the character whose small images are being loaded */
    u32 bgmNo;                     /* 0x55C */
    f32 barStep;                   /* 0x560: distance the bar moves per row or page */
    int timer;                     /* 0x564 */
    int voiceKind;                 /* 0x568: VOICE_KIND */
    int voiceCharaNo;              /* 0x56C: LORD */
    u32 voiceFileNo;               /* 0x570 */
    u32 page;                      /* 0x574: page of the text, 8 lines each */
    u32 pageLast;                  /* 0x578 */
    int illustNum;                 /* 0x57C */
    ILLUST illust[ILLUST_MAX];     /* 0x580 */
    cLoadID loadId;                /* 0x598 */
    cAsyncLoadRTManager loadManager; /* 0x73C */
    PolyData stagePoly;            /* 0xA90 */
    s8 rowNo[ROW_MAX];             /* 0xB20: the entries shown in the visible rows */
    s8 illustStep;                 /* 0xB28: 1 = the illustrations are moving */
    s8 foldStep;                   /* 0xB29: see move_Polygon() */
    s8 alphaStep;                  /* 0xB2A: see move_PolyAlpha() */
    s8 isIllustMove;               /* 0xB2B */
    s8 loadOrder[CHARA_MAX];       /* 0xB2C: see get_Realtime_TexNumber() */
    u8 field_0xb42[0x6];           /* 0xB42: not used */
    int waitCount;                 /* 0xB48: frames or repetitions left */
    u8 field_0xb4c[0x4];           /* 0xB4C: not used */
    f32 illustSpeed;               /* 0xB50 */
    f32 fadeSpeed;                 /* 0xB54 */
    f32 alphaSpeed;                /* 0xB58 */
    cIdPoly4FT *poly[POLY_MAX];    /* 0xB5C */
    cIdPoly4F *fadePoly;           /* 0xC5C: covers the screen */
    VEC xywhKeep;                  /* 0xC60: position and size of an image before it grows or folds up */
    VEC fadeRgba;                  /* 0xC70 */
    /* size 0xC80 */
};

#endif
