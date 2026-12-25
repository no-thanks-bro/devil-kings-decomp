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

    u32 kind;            /* 0x00: GUESS: the part of the program that sent it; only stored */
    u8 color;            /* 0x04: of eprintf() */
    u8 field_0x05[0x3];  /* 0x05: not used */
    char text[TEXT_MAX]; /* 0x08 */
    u32 field_0x48;      /* 0x48: not used */
    /* size 0x4C */
};

/* The messages of the program for the developers: the last lines are shown on the screen for a while. */
class cLog
{
public:
    enum
    {
        LINE_MAX = 100
    };
    enum LOG_FLAG
    {
        LOG_REPEATED = 1 /* the last line was repeated */
    };
    /* How a message is added (mode). */
    enum LOG_MODE
    {
        LOG_NO_DISP = 1,        /* does not make the log visible */
        LOG_REPEAT_NO_DISP = 2, /* does not make the log visible if it repeats the last line */
        LOG_NO_PRINT = 4        /* is not sent to the developers' PC */
    };
    enum
    {
        LOG_ALWAYS = 0xFF, /* dispTime: the log stays visible */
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
    /* Scrolls to older lines (step above 0) or to newer ones. */
    int scrSet(s8 step);
    cLogWork *add(u32 mode, u32 kind, const char *format, char *args);

    u8 flag;                 /* 0x00: LOG_FLAG */
    u8 markX;                /* 0x01: a mark that moves when the last line is repeated */
    u8 field_0x02[0x4];      /* 0x02: not used */
    u8 dispTime;             /* 0x06: frames until the log disappears */
    u8 now;                  /* 0x07: index of the last line */
    u8 time;                 /* 0x08: frames for which a message stays on the screen */
    u8 lineNum;              /* 0x09: number of visible lines */
    s16 x;                   /* 0x0A */
    s16 y;                   /* 0x0C */
    u8 scroll;               /* 0x0E: number of lines scrolled back */
    cLogWork line[LINE_MAX]; /* 0x10 */
    /* size 0x1DC0 */
};

extern cLog Log;

#endif
