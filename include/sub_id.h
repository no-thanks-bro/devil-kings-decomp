#ifndef SUB_ID_H
#define SUB_ID_H

#include "cIdObject.h"
#include "cIdPoly4FT.h"
#include "types.h"
#include "vec.h"

/* Pictures that appear, move and go together. */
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

/* How the characters are placed in the texture. */
enum NumTexType
{
    NUM_TEX_10 = 0, /* all digits side by side, below them , . - * / = and the brackets */
    NUM_TEX_5 = 1   /* two rows of five digits */
};

/* A number made of pictures, one for each character. */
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
        FLAG_MINUS = 1, /* there is a picture for the minus */
        FLAG_FLOAT = 2  /* and one for the point */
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
    /* The width of the whole number. */
    f32 getValueW_int(int value, f32 scale, int digits);
    f32 getValueW_float(f32 value, f32 scale, u32 decimals);
    /* These draw and return the width. right: the number ends at x. */
    f32 drawChar(char c, u32 no, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, u32 center);
    f32 drawInt(int value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, int pri, bool right, int digits, u32 center, u32 *next, u32 no);
    f32 drawFloat(f32 value, f32 x, f32 y, f32 scaleX, f32 scaleY, f32 *rgba, u32 decimals, int pri, bool right, u32 center, u32 no);
    /* The picture no, counted from the last character. */
    cIdPoly4FT *getPoly(u32 no);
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
    u32 width;                  /* 0x3C: of a character */
    u32 height;                 /* 0x40 */
    int texType;                /* 0x44: NumTexType */
    u32 flag;                   /* 0x48 */
    int blendType;              /* 0x4C */
    u32 drawNum;                /* 0x50: characters of the number that is shown */
    f32 space;                  /* 0x54: between two characters */
};

/* A number with up to three digits. */
void UpdateNumbers(PolyData *poly100, PolyData *poly10, PolyData *poly1, int value, f32 *rect, f32 *rgba, f32 step, TEX *tex0, TEX *tex5);
/* The part of a texture with ten digits side by side that shows the digit no. */
f32 *getNumUV(f32 *out, const f32 *uv, int no);
/* The same for two textures, 0 to 4 and 5 to 9. */
void getNumUV_2(TEX *out, u8 no, TEX *tex0, TEX *tex5);
/* Places on the screen, counted in letters. */
u32 getCharX(u32 x);
u32 getCharY(u32 y);
u32 getCharY2(u32 y);

#endif
