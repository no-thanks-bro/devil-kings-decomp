#ifndef CDEBUG_H
#define CDEBUG_H

#include "types.h"

class cIdObject;
class cIdPoly4F;
class cIdPoly4FT;
class cIdPoly4G;

/* Tests and logs for the developers. */
class cDebug
{
public:
    enum
    {
        FTOA_SIZE = 64
    };
    cDebug();
    virtual ~cDebug();
    /* Writes the message to the logs and stops the program. */
    void debugBreak(const char *message);
    /* A number as text, at least width long, filled up with the character at fill; digits = behind the point */
    char *ftoa(f32 value, char *fill, int width, int digits);
    void copyTest();
    void allocatorTest();
    void directoryTest();
    void fopenTest();
    void bitfieldTest();
    /* Adds a line with the time to a file on the developers' PC. */
    void hddLogging(char *message);
    void cockpitTest_init();
    void cockpitTest_main();
    void cockpitTest_release();
    /* The game plays by itself, one stage after the other with each character, weapon and difficulty. */
    void autoLoopInit();
    void autoLoopStageInitProc();
    int autoLoopStageProc();
    void autoLoopStageExitProc();
    /* The next character that can be chosen, from playerNo on */
    void autoLoopCharaChk();
    void autoLoopLog(char *message);

    char text[FTOA_SIZE]; /* 0x00: of ftoa() */
    int logFile;         /* 0x40: -1 = not open */
    int stageNo;         /* 0x44 */
    int playerNo;        /* 0x48 */
    int weaponNo;        /* 0x4C */
    int difficulty;      /* 0x50 */
    int loopNum;         /* 0x54: stages until now */
    /* 0x58: virtual table */
    /* size 0x5C */
};

extern cIdPoly4F *pPoly4F;   /* 0x2A8998 */
extern cIdPoly4FT *pPoly4FT; /* 0x2A899C */
extern cIdPoly4G *pPoly4G;   /* 0x2A89A0 */
extern int PlayerNoListUSA[12]; /* 0x2A89B0: the characters that can be chosen */
extern cDebug Debug; /* 0x488DF8 */

#endif
