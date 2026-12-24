#ifndef CMSGMANAGER_H
#define CMSGMANAGER_H

#include "types.h"
#include "vec.h"

class cLoadMsgDat;

/* The language of the letters that are not in the font of the screen itself. */
enum LanguageFlag
{
    LANGUAGE_JAPANESE = 0,
    LANGUAGE_ENGLISH = 1,
    LANGUAGE_FRENCH = 2,
    LANGUAGE_GERMAN = 3,
    LANGUAGE_ITALIAN = 4,
    LANGUAGE_SPANISH = 5
};

/* How large a text is on the screen. */
struct MSG_DRAW_SIZE
{
    MSG_DRAW_SIZE()
    {
        width = 0.0f;
        height = 0.0f;
    }

    f32 width;
    f32 height;
};

/* The texts of one screen, with their letters. */
class cMsgManager
{
public:
    /* A letter or sign from the texture of the screen itself */
    struct EXTERNAL_CHAR
    {
        VEC field_0x00;
        VEC field_0x10;
    };

    enum
    {
        EXTERNAL_CHAR_MAX = 32
    };
    enum
    {
        FILE_NONE = 0xFFFFFFFF,
        CHAR_ALL = 0xFFFF /* charNum: the whole text */
    };

    cMsgManager();
    ~cMsgManager();
    void init(u32 a);
    void initExternalChar();
    void release();
    /* The pages of the font, by the numbers of their files; FILE_NONE = there is no such page. */
    int loadTex(u32 page0, u32 page1, u32 page2, u32 page3, u32 page4, u32 page5, u32 page6, u32 page7, u32 page8, u32 page9);
    /* The texts, the second set of texts, the letters of the font; asciiFile may be FILE_NONE. */
    int loadMsgData(u32 msgFile, u32 msgFile2, u32 fontCodeFile, u32 asciiFile);
    void loadExternalFont(LanguageFlag language);
    MSG_DRAW_SIZE _drawMsgID(u32 msgNo, f32 x, f32 y, f32 width, f32 height, f32 *rgba, cLoadMsgDat *msgDat, u32 priority,
                             u32 firstChar, u32 charNum);
    /* width and height are those of a letter, 1 = as in the font. */
    MSG_DRAW_SIZE drawMsgID(u32 msgNo, f32 x, f32 y, f32 width, f32 height, f32 *rgba, u32 priority /* GUESS */,
                            u32 firstChar /* GUESS */, u32 charNum);
    int setExternalChar(u32 no, f32 *a, f32 *b);

    u8 field_0x000[0xCC];
    f32 marginX;                 /* 0x0CC: added to the distance of the letters */
    f32 marginY;                 /* 0x0D0: and of the lines */
    u8 field_0x0d4[0x2C];
    EXTERNAL_CHAR externalChar[EXTERNAL_CHAR_MAX]; /* 0x100 */
    /* size 0x500 */
};

/* The distance of the letters and of the lines. */
inline void setMsgMargin(cMsgManager *msgManager, f32 x, f32 y)
{
    msgManager->marginX = x;
    msgManager->marginY = y;
}

#endif
