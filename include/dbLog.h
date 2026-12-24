#ifndef DBLOG_H
#define DBLOG_H

#include "types.h"

class cLogWork
{
public:
    void print(int, int);
    void clear();

    u8 field_0x00;      /* 0x000 ? */
    u8 field_0x01;      /* 0x001 ? */
    u8 field_0x02[0x2]; /* 0x002 */
    u8 field_0x04;      /* 0x004 */
    u8 field_0x05[0x1]; /* 0x005 */
    u8 field_0x06;      /* 0x006 */
    u8 field_0x07;      /* 0x007 */
    char field_0x08;    /* 0x008 */
    u8 field_0x09;      /* 0x009 */
    s16 field_0x0a;     /* 0x00A */
    /* size 0xC or more */
};

class cLog
{
public:
    void init();
    void mes(u32, u8, const char *, ...);
    void err(u32, u32, const char *, ...);
    void warn(u32, u32, const char *, ...);
    void vmes(u32, u8, const char *, char *);
    void verr(u32, u32, const char *, char *);
    void vwarn(u32, u32, const char *, char *);
    void clear();
    int modeReset();
    int modeSet(s16, s16, u8, u8);
    void disp();
    int dispLineNum(s16, s16);
    int on(u8);
    int scrSet(s8);
    cLog *add(u32, u32, const char *, char *);

    cLogWork field_0x00; /* 0x000 */
    s16 field_0x0c;      /* 0x00C */
    u8 field_0x0e;       /* 0x00E */
    u8 field_0x0f[0x1];  /* 0x00F */
    cLogWork field_0x10; /* 0x010 */
    u8 field_0x1c[0x2B]; /* 0x01C */
    u8 field_0x47;       /* 0x047 ? */
    u8 field_0x48[0x14]; /* 0x048 */
    cLogWork field_0x5c; /* 0x05C */
    /* size 0x68 or more */
};

extern u8 Log[0x1DC0]; /* 0x6193D0 ? */

#endif
