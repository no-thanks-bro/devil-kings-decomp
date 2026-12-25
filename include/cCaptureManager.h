#ifndef CCAPTUREMANAGER_H
#define CCAPTUREMANAGER_H

#include "types.h"

/* Writes the picture to a file on the developers' PC. The screen shows two halves, the even lines and the odd ones, one after the
   other: both are written, and the two together. */
class cCaptureManager
{
public:
    enum CAPMAN_FIELD
    {
        CAPMAN_FIELD_EVEN = 0,
        CAPMAN_FIELD_ODD = 1
    };
    enum CAPMAN_STATE
    {
        CAPMAN_IDLE = 0,
        CAPMAN_STOP = 1, /* everything stands still from now on */
        CAPMAN_EVEN = 2,
        CAPMAN_ODD = 3,
        CAPMAN_END = 4
    };

    cCaptureManager();
    virtual ~cCaptureManager();
    void init();
    void main();
    void release();
    void capture();
    int isCapturing();
    void capture1();
    void capture2(CAPMAN_FIELD field);
    void set_oddEven(u32 oddEven_) { oddEven = oddEven_; }

    int state;     /* 0x0: CAPMAN_STATE */
    int request;   /* 0x4: 1 = a picture is wanted */
    u32 oddEven;   /* 0x8: which half the screen shows */
    /* 0xC: virtual table */
    /* size 0x10 */
};

extern cCaptureManager CaptureManager; /* 0x488C90 */

#endif
