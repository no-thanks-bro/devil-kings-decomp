#ifndef SUB_ID_H
#define SUB_ID_H

#include "cIdObject.h"
#include "cIdPoly4FT.h"
#include "types.h"
#include "vec.h"

/* Images that appear, move and disappear together. */
class cIdPolyGroup
{
public:
    enum
    {
        POLY_MAX = 20
    };

    cIdPolyGroup();
    ~cIdPolyGroup();
    int set(cIdObject *object);
    void release();
    void drawOn();
    void drawOff();
    void hide();
    void resume();
    void setParent(cIdObject *parent);
    void setUpdateFlag(u16 flag);
    void update();
    void setTexManager(cTexManager *texManager);

    cIdObject *poly[POLY_MAX]; /* 0x00 */
    int num;                   /* 0x50 */
};

/* The layout of the characters in the texture. */
enum NumTexType
{
    NUM_TEX_10 = 0, /* all digits in one row, and below them , . - * / = and the brackets */
    NUM_TEX_5 = 1   /* two rows of five digits */
};

/* A number, drawn with one image for each character. */
class cDrawNumber
{
public:
    enum
    {
        POLY_MAX = 12,
        VALUE_MAX = 1000000000
    };
    enum FLAG
    {
        FLAG_MINUS = 1, /* a negative number is drawn with a minus sign */
        FLAG_FLOAT = 2  /* drawFloat() is used, which draws a decimal point */
    };

    cDrawNumber();
    ~cDrawNumber();
    int init(cTexManager *texManager, u32 texNo, u32 polyNum, u32 width, u32 height, u32 flag, cIdObject *parent, NumTexType texType);
    void release();
    void drawOn();
    void drawOff();
    void hide();
    void resume();
    void initFrame();
    int getCharUV_type0(char c, f32 *uv);
    int getCharUV_type1(char c, f32 *uv);
    /* Returns the width of the integer. */
    f32 getValueW_int(int value, f32 scale, int digits);
    f32 getValueW_float(f32 value, f32 scale, u32 decimals);
    /* These functions draw and return the width. right: x is the right end of the number. */
    f32 drawChar(char c, u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, u32 center);
    f32 drawInt(int value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, bool right, int digits, u32 center, u32 *next, u32 no);
    f32 drawFloat(f32 value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 decimals, int pri, bool right, u32 center, u32 no);
    /* Returns image no, counted from the last character. */
    cIdPoly4FT *getPoly(u32 no);
    /* Moves that image by the first two values of xywh and gives it the size in the other two; sets its colour. Either can
       be NULL. */
    void addCalibrate(u32 no, f32 *xywh, f32 *rgba);
    void addCalibrateALL(f32 *xywh, f32 *rgba);
    void setSpace(f32 space_) { space = space_; }
    void setBlendType(int blendType_) { blendType = blendType_; }
    u32 getWidth() { return width; }
    u32 getHeight() { return height; }
    u32 getDrawNum() { return drawNum; }

    cIdPoly4FT *poly[POLY_MAX]; /* 0x00 */
    cTexManager *texManager;    /* 0x30 */
    u32 texNo;                  /* 0x34 */
    u32 polyNum;                /* 0x38 */
    u32 width;                  /* 0x3C: width of a character */
    u32 height;                 /* 0x40 */
    int texType;                /* 0x44: NumTexType */
    u32 flag;                   /* 0x48 */
    int blendType;              /* 0x4C */
    u32 drawNum;                /* 0x50: number of characters currently shown */
    f32 space;                  /* 0x54: space between two characters */
};

/* Updates a number with up to three digits. */
void UpdateNumbers(PolyData *poly100, PolyData *poly10, PolyData *poly1, int value, f32 *rect, f32 *rgba, f32 step, TEX *tex0, TEX *tex5);
/* Returns the texture area of the digit no in a texture with ten digits in a row. */
f32 *getNumUV(f32 *out, const f32 *uv, int no);
/* The same for two textures, with the digits 0 to 4 and 5 to 9. */
void getNumUV_2(TEX *out, u8 no, TEX *tex0, TEX *tex5);
/* Converts character positions to screen coordinates. */
u32 getCharX(u32 x);
u32 getCharY(u32 y);
u32 getCharY2(u32 y);

#endif
