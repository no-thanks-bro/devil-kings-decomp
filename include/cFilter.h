#ifndef CFILTER_H
#define CFILTER_H

#include "types.h"
#include "vec.h"
#include "vector.h"

class cIdObject;

/* What a room says of its picture: the file "FL". */
struct FILTER_PARAM
{
    u8 blurAlpha;         /* 0x00: how much of the last picture stays; 0 = no blur */
    u8 blurType;          /* 0x01: cFILTER::BLUR_TYPE_... */
    u8 glareType;         /* 0x02: cFILTER::GLARE_TYPE_... */
    u8 field_0x03;        /* 0x03: not used by any function */
    u8 glareR;            /* 0x04: the glare around what is bright */
    u8 glareG;            /* 0x05 */
    u8 glareB;            /* 0x06 */
    u8 glareA;            /* 0x07: 0 = no glare */
    u8 glareStart;        /* 0x08: what is darker than this gets none */
    u8 glareEnd;          /* 0x09: from here on all get the same */
    u8 behindOt;          /* 0x0A: 1 = in front of all others in the order of drawing: end_set() */
    u8 field_0x0b[0x15];  /* 0x0B: not used by any function */
    u8 fogColor[4];       /* 0x20: the colour in the middle of clut_fog */
    u8 zmapOn;            /* 0x24 */
    u8 field_0x25[0x3];   /* 0x25: not used by any function */
    /* size 0x28 */
};

/* Effects over the whole picture. */
class cFILTER
{
public:
    enum BLUR_KIND
    {
        BLUR_KIND_NONE,
        BLUR_KIND_LINES,
        BLUR_KIND_SPREAD,
        BLUR_KIND_REV_SPREAD,
        BLUR_KIND_RIGHT,
        BLUR_KIND_LEFT,
        BLUR_KIND_ROLING,
        BLUR_KIND_7
    };
    enum BLUR_DIR
    {
        BLUR_DIR_NONE,
        BLUR_DIR_REV_SPREAD,
        BLUR_DIR_SPREAD,
        BLUR_DIR_RIGHT,
        BLUR_DIR_LEFT,
        BLUR_DIR_ROLING
    };
    enum /* FILTER_PARAM::blurType */
    {
        BLUR_TYPE_MIX = 0, /* the last picture is mixed with the new one */
        BLUR_TYPE_ADD = 1  /* it is added to it */
    };
    enum /* FILTER_PARAM::glareType: any other value than this one adds the glare to the picture */
    {
        GLARE_TYPE_BLACK = 1 /* it is mixed with it */
    };
    enum
    {
        LINE_MAX = 31
    };

    void init_game(u32 data);
    void InitContener();
    void init_loop();
    void main();
    void pack(u64 reg, u64 data);
    void pack_f(u64 reg, f32 a, f32 b);
    void gif_tag_start(u8 eop, u64 reg);
    void gif_tag_end();
    void end_set(u8 behindOt);
    void zmap(u32 frame);
    void fog(u32 frame);
    void view_to_stencil(u32 frame, u32 to);
    void SetBlurDirType(int dir);
    void SetBlurParamCommon(int time, int size, int alpha);
    void ReqBlurEffLines(int time, int size, int alpha, int num, int radiusX, int radiusY, int ofsX, int ofsY,
                         int width, int widthRand, int startAngle, int angleRange, f32 *color);
    void ReqBlurEffSpread(int time, int size, int alpha);
    void ReqBlurEffRevSpread(int time, int size, int alpha);
    void ReqBlurEffRight(int time, int size, int alpha);
    void ReqBlurEffLeft(int time, int size, int alpha);
    void ReqBlurEffRoling(int time, int size, int alpha);
    void SetBlurEffLinesParam(int time, int size, int alpha, int num, int radiusX, int radiusY, int ofsX, int ofsY,
                              int width, int widthRand, int startAngle, int angleRange, f32 *color);
    void BlurEffEnd();
    void MoveBlurCommon();
    void MoveLinesBlur();
    void MoveSpread();
    void MoveRevSpread();
    void MoveRight();
    void MoveLeft();
    void MoveRoling();
    void Move();
    void blur(u32 frame, u64 blend, u8 alpha);
    void brightness_level_make(u32 frame);
    void brightness_level_view(u32 frame);
    void glare_clut_white();
    void glare_clut_black();
    void glare(u32 frame, u64 blend, u8 alpha);
    void conv_G2A(u32 to, u32 from);
    void make_clut(u32 addr, u32 *clut);
    virtual ~cFILTER() {}

    FILTER_PARAM param;             /* 0x000 */
    int blurOn;                     /* 0x028: an effect with a blur runs */
    int blurKind;                   /* 0x02C: BLUR_KIND */
    int blurDir;                    /* 0x030: BLUR_DIR: how the last picture is moved when it is laid over the new one */
    int dirX1;                      /* 0x034: SetBlurDirType(): by so much each of its edges is moved */
    int dirY1;                      /* 0x038 */
    int dirX2;                      /* 0x03C */
    int dirY2;                      /* 0x040 */
    int uvOfsX1;                    /* 0x044: blur(): by so much the part of the last picture that is taken is moved; always 0 */
    int uvOfsY1;                    /* 0x048: always 0 */
    int uvOfsX2;                    /* 0x04C: always 0 */
    int uvOfsY2;                    /* 0x050: always 0 */
    int blurAlpha;                  /* 0x054: SetBlurParamCommon() */
    int blurSize;                   /* 0x058 */
    int blurTime;                   /* 0x05C: in frames, -1 = without an end */
    int linesReady;                 /* 0x060: the lines have been made */
    int lineNum;                    /* 0x064 */
    int radiusX;                    /* 0x068: the lines end so far from the middle */
    int radiusY;                    /* 0x06C */
    int ofsX;                       /* 0x070: the middle is so far beside the target of the camera */
    int ofsY;                       /* 0x074 */
    int lineWidth;                  /* 0x078 */
    int lineWidthRand;              /* 0x07C */
    VEC lineColor;                  /* 0x080 */
    int startAngle;                 /* 0x090: the part of the circle where the lines are, in degrees */
    int angleRange;                 /* 0x094 */
    int linesDisp;                  /* 0x098: 1 = they are drawn */
    int linesMove;                  /* 0x09C: 1 = they are set anew in each frame */
    vector<cIdObject *> lines;      /* 0x0A0 */
    int on;                         /* 0x0B0: 0 = main() makes nothing */
    u8 field_0xb4[0x4C];            /* 0x0B4: not used by any function */
    u8 packet[0x10000];             /* 0x100 */
    u32 *packetTop;                 /* 0x10100: the first word of the packet that is built */
    u64 *packetPos;                 /* 0x10104: where it goes on */
    u64 *gifTag;                    /* 0x10108: gif_tag_start() */
    u32 gifNum;                     /* 0x1010C: registers since then */
    u16 gifEop;                     /* 0x10110 */
    u64 gifReg;                     /* 0x10118 */
    /* 0x10120: virtual table */
    /* size 0x10124 or more */
};

extern cFILTER filter_sys;

extern u32 clut_fog[256]; /* 0x55C600 */

#endif
