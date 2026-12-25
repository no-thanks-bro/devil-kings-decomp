#ifndef CDEBUG_H
#define CDEBUG_H

#include "types.h"

class cIdObject;
class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;

/* Test and logging functions for the developers. */
class cDebug
{
public:
    enum
    {
        FTOA_SIZE = 64
    };
    cDebug();
    virtual ~cDebug();
    /* Writes the message to the logs and halts the program. */
    void debugBreak(const char *message);
    /* Converts a number to text with at least width characters, padded with the character at fill; digits = number of
       digits after the decimal point */
    char *ftoa(f32 value, char *fill, int width, int digits);
    void copyTest();
    void allocatorTest();
    void directoryTest();
    void fopenTest();
    void bitfieldTest();
    /* Appends a line with the time to a file on the developers' PC. */
    void hddLogging(char *message);
    void cockpitTest_init();
    void cockpitTest_main();
    void cockpitTest_release();
    /* Automatic test: the game plays every stage with each character, weapon and difficulty. Nothing starts it in this version. */
    void autoLoopInit();
    void autoLoopStageInitProc();
    int autoLoopStageProc();
    void autoLoopStageExitProc();
    /* Finds the next selectable character, starting at playerNo */
    void autoLoopCharaChk();
    void autoLoopLog(char *message);

    char text[FTOA_SIZE]; /* 0x00: buffer of ftoa() */
    int logFile;         /* 0x40: -1 = not open */
    int stageNo;         /* 0x44 */
    int playerNo;        /* 0x48 */
    int weaponNo;        /* 0x4C */
    int difficulty;      /* 0x50 */
    int loopNum;         /* 0x54: number of stages played so far */
    /* 0x58: virtual table */
    /* size 0x5C */
};

extern cIdPoly4F *pPoly4F;   /* 0x2A8998 */
extern cIdPoly4FT *pPoly4FT; /* 0x2A899C */
extern cIdPoly4G *pPoly4G;   /* 0x2A89A0 */
extern int PlayerNoListUSA[12]; /* 0x2A89B0: the selectable characters */
extern cDebug Debug; /* 0x488DF8 */

#endif
