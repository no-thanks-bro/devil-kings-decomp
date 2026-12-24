#ifndef CCAPTUREMANAGER_H
#define CCAPTUREMANAGER_H

#include "types.h"

class cCaptureManager
{
public:
    enum CAPMAN_FIELD
    {
        CAPMAN_FIELD_0
    };

    cCaptureManager();
    virtual ~cCaptureManager();
    void init();
    void main(); /* return type ? */
    void release();
    void capture();
    int isCapturing();
    void capture1();
    void capture2(CAPMAN_FIELD);
    void set_oddEven(u32 a) { oddEven = a; }

    int field_0x00; /* 0x000 */
    int field_0x04; /* 0x004 */
    u32 oddEven;    /* 0x008 */
    /* 0x00C: virtual table */
    /* size 0x10 */
};

extern cCaptureManager CaptureManager; /* 0x488C90 */

#endif
