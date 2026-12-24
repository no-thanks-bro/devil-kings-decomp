#ifndef CDEBUG_H
#define CDEBUG_H

#include "types.h"

class cIdObject;
class cIdPoly4FT;
class cIdPoly4G;

class cDebug
{
public:
    cDebug();
    virtual ~cDebug();
    void debugBreak(const char *);
    char *ftoa(f32 value, char *text, int width, int digits);
    void copyTest();
    void allocatorTest();
    void directoryTest(); /* return type ? */
    void fopenTest(); /* return type ? */
    void bitfieldTest();
    void hddLogging(char *);
    cIdObject *cockpitTest_init();
    void cockpitTest_main();
    void cockpitTest_release(); /* return type ? */
    void autoLoopInit();
    void autoLoopStageInitProc(); /* return type ? */
    int autoLoopStageProc();
    void autoLoopStageExitProc();
    void autoLoopCharaChk();
    void autoLoopLog(char *);

    u8 field_0x00; /* 0x000 ? */
    u8 field_0x01[0x3F]; /* 0x001 */
    int field_0x40; /* 0x040 */
    int field_0x44; /* 0x044 ? */
    int field_0x48; /* 0x048 */
    int field_0x4c; /* 0x04C ? */
    int field_0x50; /* 0x050 ? */
    int field_0x54; /* 0x054 */
    /* 0x058: virtual table */
    /* size 0x5C */
};

extern cIdObject *pPoly4F; /* 0x2A8998 */
extern cIdPoly4FT *pPoly4FT; /* 0x2A899C */
extern cIdPoly4G *pPoly4G[4]; /* 0x2A89A0 */
extern u8 PlayerNoListUSA[0x30]; /* 0x2A89B0 ? */
extern u8 ofsofsofs[0x88]; /* 0x2A89E0 ? */
extern cDebug Debug; /* 0x488DF8 */

#endif
