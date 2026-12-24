#ifndef CMOVIE_H
#define CMOVIE_H

#include "cIdPoly4FTM.h"
#include "cri_mw.h"

/* Plays a movie: on the whole screen, or into a texture. */
class cMovie
{
public:
    /* What getStatus() returns */
    enum STATUS
    {
        STATUS_NONE = 0,
        STATUS_STOP = 1,
        STATUS_PREPARE = 2,
        STATUS_PLAYING = 3,
        STATUS_STOPPING = 4,
        STATUS_END = 5,
        STATUS_ERROR = 6
    };
    enum FLAG
    {
        FLAG_LOOP = 1 << 0,
        FLAG_POLY = 1 << 1 /* with a square of its own that shows it */
    };
    enum MODE
    {
        MODE_FULL_SCREEN = 0,
        MODE_TEXTURE = 1
    };
    enum
    {
        TEXTURE_ADDR = 0x3200 /* its place in the memory of the GS */
    };

    cMovie();
    virtual ~cMovie();
    void init();
    void playFullScreenMovie();
    void playTextureMovie();
    void reqFullScreenMovie(u32 fileNo, u32 flag);
    void reqTextureMovie(u32 fileNo, u32 addr, u32 flag);
    void stopMovie();
    void pauseMovie(int on);
    int isPauseMovie();
    int isAlive();
    void main();
    void transMovieImage2FrameBuffer(u32 *image, u32 addr, int width, int height);
    int getStatus();
    void reqFullScreenTextureMovie(u32 fileNo, u32 flag);
    u32 getFrameNo();
    u32 getTotalFrameNum();

    MWPLY player; /* 0x00: -1 = none */
    int field_0x04;    /* 0x04: not used by any function */
    MwsfdFrmObj frame; /* 0x08 */
    u8 field_0x90[8];  /* 0x90: not used by any function */
    u32 totalFrameNum; /* 0x98 */
    u32 frameNo; /* 0x9C */
    u32 flag; /* 0xA0: FLAG */
    u32 playerStatus; /* 0xA4 */
    u32 oldPlayerStatus; /* 0xA8 */
    int mode; /* 0xAC: MODE */
    u32 textureAddr; /* 0xB0 */
    int stopping; /* 0xB4 */
    int requested; /* 0xB8 */
    u32 reqFileNo; /* 0xBC: what plays next */
    u32 reqTextureAddr; /* 0xC0: 0 = on the whole screen */
    u32 reqFlag; /* 0xC4 */
    cIdPoly4FTM *poly; /* 0xC8 */
    /* 0xCC: virtual table */
    /* size 0xD0 */
};

extern cMovie Movie;

#endif
