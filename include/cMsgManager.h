#ifndef CMSGMANAGER_H
#define CMSGMANAGER_H

#include "types.h"
#include "sub_mori.h"
#include "vec.h"
#include "vector.h"

/* The language of the console, numbered as in its settings. */
enum LanguageFlag
{
    LANGUAGE_JAPANESE = 0,
    LANGUAGE_ENGLISH = 1,
    LANGUAGE_FRENCH = 2,
    LANGUAGE_GERMAN = 3,
    LANGUAGE_ITALIAN = 4,
    LANGUAGE_SPANISH = 5
};

/* A text is an array of s16: a letter is its number in the font; a negative value is a code, followed by its
   parameters. Codes from MSG_REPLACE_TOP downwards insert another text with that number. */
enum MSG_CODE
{
    MSG_END = -1,
    MSG_NEW_LINE = -2,
    MSG_NEW_PAGE = -3,
    MSG_PRIORITY = -5,
    MSG_REPLACE_TOP = -10000
};

/* The codes without their sign, as push() and getMsgCodeParamNum() take them. Each decoration code is followed by the code that ends it. */
enum MSG_TAG
{
    MSG_TAG_END = 1,
    MSG_TAG_NEW_LINE = 2,
    MSG_TAG_NEW_PAGE = 3,
    MSG_TAG_PRIORITY = 5,
    MSG_TAG_TIME = 6,           /* duration of the page */
    MSG_TAG_COLOR = 110,        /* index in f_vColorTable */
    MSG_TAG_COLOR_END = 111,
    MSG_TAG_SCALE = 112,        /* in percent, as the next two codes */
    MSG_TAG_SCALE_END = 113,
    MSG_TAG_SCALE_X = 114,
    MSG_TAG_SCALE_X_END = 115,
    MSG_TAG_SCALE_Y = 116,
    MSG_TAG_SCALE_Y_END = 117,
    MSG_TAG_TYPE_4 = 302,       /* the type of the message: MsgType */
    MSG_TAG_TYPE_0 = 1001,
    MSG_TAG_TYPE_1 = 1002,
    MSG_TAG_EXTERNAL_CHAR = 1005, /* a character that is not in the font: cMsgManager::externalChar */
    MSG_TAG_TYPE_3 = 1006
};

bool isMsgChar(s16 code);
bool isMsgCode(s16 code);
bool isMsgReplaceCode(s16 code);
/* These functions take the code without its sign. */
bool isCharDecorateMsgCode(s16 code);
bool isMsgCloseCode(s16 code);
int getMsgCodeParamNum(s16 code);

/* A letter in the font textures. */
struct FontCode
{
    u16 texNo;  /* 0x0: bits 9 and up: the texture, bit 8: its palette; the other bits are never read */
    u16 u;      /* 0x2 */
    u16 v;      /* 0x4 */
    u16 width;  /* 0x6 */
};

/* The file with the positions of the letters. */
class cLoadFontCode
{
public:
    struct HEADER
    {
        u8 field_0x00[4]; /* 0x00: not used */
        u16 num;    /* 0x4: number of letters */
        u16 height; /* 0x6: height of every letter */
        u16 width;  /* 0x8: width of the widest letter */
        u8 field_0x0a[6]; /* 0x0A: not used */
        /* size 0x10; the letters follow */
    };

    cLoadFontCode();
    ~cLoadFontCode();
    int load(void *file);
    int load(u32 fileNo);
    void unload();
    HEADER *getHeader();
    FontCode *getFontCode(u16 no);

    void *file;     /* 0x0 */
    HEADER *header; /* 0x4 */
    FontCode *code; /* 0x8 */
    int isShared;   /* 0xC: 1 = file is owned by somebody else, unload() does not free it */
};

/* The file that maps ASCII characters to letters of the font. */
class cLoadAsciiTable
{
public:
    struct HEADER
    {
        u8 field_0x00[8]; /* 0x00: not used */
        /* size 0x8; the numbers follow */
    };

    cLoadAsciiTable();
    ~cLoadAsciiTable();
    int load(void *file);
    int load(u32 fileNo);
    void unload();
    HEADER *getHeader();
    s16 *getAscii(u16 ascii);

    void *file;     /* 0x0 */
    HEADER *header; /* 0x4 */
    s16 *code;      /* 0x8 */
    int isShared;   /* 0xC */
};

/* A file of texts. */
class cLoadMsgDat
{
public:
    struct HEADER
    {
        u8 field_0x00[4]; /* 0x00: not used */
        u32 msgNum;     /* 0x04: total number of s16 in all texts */
        u32 lineNum;    /* 0x08: number of texts */
        u32 offsetInfo; /* 0x0C: offsets in the file */
        u32 msg;        /* 0x10 */
    };
    struct OFFSET_INFO
    {
        u32 offset; /* 0x0: index of the first s16 of the text */
        u32 length; /* 0x4 */
    };

    cLoadMsgDat();
    ~cLoadMsgDat();
    int load(void *file);
    int load(u32 fileNo);
    void unload();
    HEADER *getHeader();
    OFFSET_INFO *getOffsetInfo(u16 line);
    s16 getMsg(u16 no);
    /* length may be NULL. */
    s16 *getMsgLine(u16 line, u32 *length);

    void *file;              /* 0x00 */
    HEADER *header;          /* 0x04 */
    OFFSET_INFO *offsetInfo; /* 0x08 */
    s16 *msg;                /* 0x0C */
    int isShared;            /* 0x10 */
};

/* The decorations that are active at a position in the text, and their combined result. */
class cMsgTagStack
{
public:
    enum
    {
        TAG_MAX = 5,
        PARAM_MAX = 5
    };
    struct TAG
    {
        s16 code; /* 0x0: MSG_TAG */
        s16 param[PARAM_MAX]; /* 0x2 */
        /* size 0xC */
    };
    struct EFFECT
    {
        VEC rgba;   /* 0x00: 128 = unchanged colour */
        f32 scaleX; /* 0x10 */
        f32 scaleY; /* 0x14 */
        /* size 0x20 */
    };

    cMsgTagStack();
    ~cMsgTagStack();
    void init();
    /* Removes the last decoration with this code. */
    int pop(s16 code);
    /* Reads the code at msg[no] and returns its length in s16. */
    int push(s16 *msg, u32 no);
    EFFECT *getEffect();
    EFFECT *update();

    TAG tag[TAG_MAX]; /* 0x00 */
    int num;          /* 0x3C */
    EFFECT effect;    /* 0x40 */
    /* size 0x60 */
};

/* The parameters of MSG_TAG_TYPE_0. */
struct MsgType0
{
    void init()
    {
        param[0] = -1;
        param[1] = -1;
        param[2] = -1;
    }

    s16 param[3];
};

/* The parameters of MSG_TAG_TYPE_4. */
struct MsgType4
{
    s16 param[2];
};

/* The type code at the start of a text. */
struct MsgType
{
    /* kind: the number in the name MSG_TAG_TYPE_ */
    enum
    {
        KIND_NONE = -1,
        KIND_TALK = 0,      /* dialogue: cCockpit_CharactorMessage */
        KIND_TACTICS = 1,   /* cCockpit_TacticsMessage */
        KIND_TACTICS_2 = 2, /* displayed the same way, but getMsgType() never returns it */
        KIND_3 = 3,
        KIND_VOICE = 4      /* voice only */
    };

    MsgType()
    {
        kind = KIND_NONE;
        type0.init();
        type4.param[0] = -1;
        type4.param[1] = -1;
    }

    s16 kind; /* 0x0 */
    union     /* 0x2 */
    {
        MsgType0 type0;
        MsgType4 type4;
        s16 type1;
    };
};

/* A page of a text. */
struct MsgPageInfo
{
    enum
    {
        TIME_DEFAULT = 120
    };

    MsgPageInfo() { init(); }
    void init()
    {
        lineNum = 0;
        charNum = 0;
        time = -1;
        start = 0;
        type4.param[0] = -1;
        type4.param[1] = -1;
        isTimeSet = 0;
        type0.init();
    }

    s16 lineNum;       /* 0x00 */
    s16 charNum;       /* 0x02 */
    s16 start;         /* 0x04: index of the first s16 */
    s16 time;          /* 0x06: in frames */
    int isTimeSet;     /* 0x08: 1 = the duration is set by the text itself */
    MsgType4 type4;    /* 0x0C */
    MsgType0 type0;    /* 0x10 */
    /* size 0x18 */
};

struct MsgInfo
{
    MsgInfo()
    {
        priority = -1;
        pageNum = 0;
        page.clear();
    }

    MsgType type;             /* 0x00 */
    s16 pageNum;              /* 0x08 */
    s8 priority;              /* 0x0A */
    vector<MsgPageInfo> page; /* 0x0C */
    /* size 0x1C */
};

/* The texts of one screen, with their font. */
class cMsgManager
{
public:
    /* A character from a texture of the screen itself. */
    struct EXTERNAL_CHAR
    {
        VEC uv;
        VEC rgba; /* never read (GUESS: the name) */
    };
    struct POS
    {
        POS()
        {
            x = 0.0f;
            y = 0.0f;
        }

        f32 x;
        f32 y;
    };
    struct SIZE
    {
        SIZE()
        {
            w = 0.0f;
            h = 0.0f;
        }

        f32 w;
        f32 h;
    };

    enum
    {
        EXTERNAL_CHAR_MAX = 32,
        /* loadMsgPack(): the entries of the file */
        PACK_MSG = 0,
        PACK_REPLACE = 1,
        PACK_FONT = 2,
        PACK_ASCII = 3,
        PACK_TEX_TOP = 4, /* the first texture */
        LINE_ALL = 0xFFFF /* for lineEnd: all lines to the end */
    };
    enum
    {
        FILE_NONE = 0xFFFFFFFF /* for loadTex() and asciiFile */
    };

    cMsgManager();
    ~cMsgManager();
    /* The font textures get the numbers from texNo + 1 on in grIdStrManager. The external characters always use texture 0; every screen passes texNo = 0. */
    void init(u32 texNo);
    void initExternalChar();
    void release();
    int loadTex(u32 file0, u32 file1, u32 file2, u32 file3, u32 file4, u32 file5, u32 file6, u32 file7, u32 file8, u32 file9);
    int loadMsgData(u32 msgFile, u32 replaceFile, u32 fontFile, u32 asciiFile);
    void loadExternalFont(LanguageFlag language);
    int loadMsgPack(u32 fileNo);
    /* Counts the letters up to the end of the page. length: number of s16 including the end code, may be NULL. Returns 0 at the end of the text. */
    int countMsgPageChar(s16 *msg, u32 *charNum, u32 *length);
    void setupMsgInfo();
    void startMsg();
    MsgType getMsgType(u32 no);
    int getMsgPriority(u32 no);
    int getPageInfo(s16 *msg, MsgPageInfo *page, s16 *pos);
    int getMsgInfo0(u32 no, MsgInfo *info, bool isReplace);
    MsgInfo *getMsgInfo(u32 no, bool isReplace);
    int getMsgLineNum(u32 no);
    SIZE _getMsgDrawSize(u32 no, u32 pageNo, f32 scaleX, f32 scaleY, cLoadMsgDat *dat, bool isReplace);
    SIZE getMsgDrawSize(u32 no, u32 pageNo, f32 scaleX, f32 scaleY);
    /* Draws the lines from lineTop to lineEnd and returns the position after the last letter. rgba: 128 = unchanged,
       may be NULL. alpha: negative = the alpha of rgba. rate: the visible fraction of the letter height. */
    POS _drawMsg(u32 no, u32 pageNo, u32 lineTop, u32 lineEnd, f32 x, f32 y, u32 unused, f32 scaleX, f32 scaleY, f32 *rgba, f32 alpha,
                 f32 rate, cLoadMsgDat *dat, u32 center, bool isReplace);
    POS drawMsg(u32 no, u32 pageNo, f32 x, f32 y, u32 unused, f32 scaleX, f32 scaleY, f32 alpha, f32 rate, u32 center);
    POS _drawMsgID(u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, cLoadMsgDat *dat, u32 center, u32 lineTop, u32 lineEnd);
    POS drawMsgID(u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center, u32 lineTop, u32 lineEnd);
    /* These functions return the width. */
    f32 drawChar(FontCode *code, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center);
    f32 drawChar(char c, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 center);
    /* digits: minimum number of digits, padded with 0. */
    f32 getValueW_int(int value, f32 scale, int digits);
    /* digits: number of digits after the decimal point. */
    f32 getValueW_float(f32 value, f32 scale, u32 digits);
    f32 drawInt(int value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, bool isRight, int digits, u32 center);
    f32 drawFloat(f32 value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 digits, bool isRight, u32 center);
    int setExternalChar(u32 no, f32 *uv, f32 *rgba);
    int isLoadComplete();
    cLoadMsgDat *getMsgDat() { return &msgDat; }

    cMsgTagStack tagStack;       /* 0x000 */
    cLoadFontCode fontCode;      /* 0x060 */
    cLoadMsgDat msgDat;          /* 0x070 */
    cLoadMsgDat replaceDat;      /* 0x084: the texts inserted by the codes from MSG_REPLACE_TOP on */
    cLoadAsciiTable asciiTable;  /* 0x098 */
    cLoadPack pack;              /* 0x0A8 */
    int isPack;                  /* 0x0BC: 1 = loadMsgPack() was called; never read */
    u32 texNo;                   /* 0x0C0 */
    u32 texNum;                  /* 0x0C4: number of font textures */
    int priority;                /* 0x0C8 */
    f32 marginX;                 /* 0x0CC: space between two letters */
    f32 marginY;                 /* 0x0D0: space between two lines */
    int isProportional;          /* 0x0D4: 0 = every letter takes the width of the widest one */
    vector<MsgInfo> msgInfo;     /* 0x0D8 */
    vector<MsgInfo> replaceInfo; /* 0x0E8 */
    EXTERNAL_CHAR externalChar[EXTERNAL_CHAR_MAX]; /* 0x100 */
    /* size 0x500 */
};

/* Sets the spacing between letters and between lines. */
inline void setMsgMargin(cMsgManager *msgManager, f32 x, f32 y)
{
    msgManager->marginX = x;
    msgManager->marginY = y;
}

#endif
