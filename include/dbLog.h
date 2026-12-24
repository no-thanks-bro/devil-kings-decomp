#ifndef DBLOG_H
#define DBLOG_H

#include "types.h"

/* A line of the log. */
class cLogWork
{
public:
    enum
    {
        TEXT_MAX = 64
    };

    void print(int x, int y);
    void clear();

    u32 kind;            /* 0x00: GUESS: which part of the program it came from; only stored */
    u8 color;            /* 0x04: of eprintf() */
    u8 field_0x05[0x3];  /* 0x05: not used by any function */
    char text[TEXT_MAX]; /* 0x08 */
    u32 field_0x48;      /* 0x48: not used by any function */
    /* size 0x4C */
};

/* Messages of the program for the developers: the last lines are shown on the screen for a while. */
class cLog
{
public:
    enum
    {
        LINE_MAX = 100
    };
    enum LOG_FLAG
    {
        LOG_REPEATED = 1 /* the last line came again */
    };
    /* How a message is added (mode). */
    enum LOG_MODE
    {
        LOG_NO_DISP = 1,        /* does not bring the log onto the screen */
        LOG_REPEAT_NO_DISP = 2, /* not when it is the same as the last one */
        LOG_NO_PRINT = 4        /* does not go to the developers' PC */
    };
    enum
    {
        LOG_ALWAYS = 0xFF, /* dispTime: it stays on the screen */
        LOG_COLOR_WARN = 0,
        LOG_COLOR_ERR = 6
    };

    void init();
    void mes(u32 mode, u8 color, const char *format, ...);
    void err(u32 mode, u32 kind, const char *format, ...);
    void warn(u32 mode, u32 kind, const char *format, ...);
    void vmes(u32 mode, u8 color, const char *format, char *args);
    void verr(u32 mode, u32 kind, const char *format, char *args);
    void vwarn(u32 mode, u32 kind, const char *format, char *args);
    void clear();
    int modeReset();
    int modeSet(s16 x, s16 y, u8 time, u8 lineNum);
    void disp();
    int dispLineNum(s16 x, s16 y);
    int on(u8 time);
    /* Goes back to older lines (step above 0) or forward again. */
    int scrSet(s8 step);
    cLogWork *add(u32 mode, u32 kind, const char *format, char *args);

    u8 flag;                 /* 0x00: LOG_FLAG */
    u8 markX;                /* 0x01: a mark that moves when the last line came again */
    u8 field_0x02[0x4];      /* 0x02: not used by any function */
    u8 dispTime;             /* 0x06: frames until the log goes from the screen */
    u8 now;                  /* 0x07: the last line */
    u8 time;                 /* 0x08: how long a message stays on the screen */
    u8 lineNum;              /* 0x09: how many lines are shown */
    s16 x;                   /* 0x0A */
    s16 y;                   /* 0x0C */
    u8 scroll;               /* 0x0E: so many lines back */
    cLogWork line[LINE_MAX]; /* 0x10 */
    /* size 0x1DC0 */
};

extern cLog Log; /* 0x6193D0 */

#endif
