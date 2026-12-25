/* The log for the developers: its last lines are shown on the screen for a while. */
#include <new>
#include "dbLog.h"
#include "cDebug.h"
#include "eprintf.h"
#include "global.h"
#include "libc.h"
#include "libpad.h"
#include "stdarg.h"
#include "stdio.h"

enum
{
    LOG_LINE_HEIGHT = 8,
    LOG_MARK_WIDTH = 16 /* the mark goes so far to the right and begins again */
};

cLog Log;

void cLog::init()
{
    modeReset();
    clear();
}

void cLog::mes(u32 mode, u8 color, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vmes(mode, color, format, args);
    va_end(args);
}

void cLog::err(u32 mode, u32 kind, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    verr(mode, kind, format, args);
    va_end(args);
}

void cLog::warn(u32 mode, u32 kind, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    vwarn(mode, kind, format, args);
    va_end(args);
}

void cLog::vmes(u32 mode, u8 color, const char *format, char *args)
{
    if (!Flg_ck(Sys.debugFlag, DBG_LOG_DISP_OFF))
        add(mode, 0, format, args)->color = color;
}

void cLog::verr(u32 mode, u32 kind, const char *format, char *args)
{
    if (!Flg_ck(Sys.debugFlag, DBG_LOG_DISP_OFF))
        add(mode, kind, format, args)->color = LOG_COLOR_ERR;
}

void cLog::vwarn(u32 mode, u32 kind, const char *format, char *args)
{
    if (!Flg_ck(Sys.debugFlag, DBG_LOG_DISP_OFF))
        add(mode, kind, format, args)->color = LOG_COLOR_WARN;
}

void cLog::clear()
{
    dispTime = 0;
    now = 0;
    for (cLogWork *p = line; p < &line[LINE_MAX]; p++)
        p->clear();
}

int cLog::modeReset()
{
    modeSet(160, 128, 180, 5);
    dispTime = 0;
    scroll = 0;
    return 1;
}

int cLog::modeSet(s16 x, s16 y, u8 time, u8 lineNum)
{
    this->x = x;
    this->y = y;
    this->time = time;
    this->lineNum = lineNum;
    return 1;
}

void cLog::disp()
{
    if (Sys.pad[1].trg & SCE_PADselect)
        dispTime = time;
    if (dispTime == 0)
        return;

    int no = (now + LINE_MAX - lineNum - scroll + 1) % LINE_MAX;
    s16 x = this->x;
    s16 y = this->y;
    for (int i = 0; i < lineNum; i++) {
        line[no].print(x, y);
        y += LOG_LINE_HEIGHT;
        no = (no + 1) % LINE_MAX;
    }
    if (flag & LOG_REPEATED) {
        eprintf(this->x + markX - LOG_MARK_WIDTH, this->y + (lineNum - 1) * LOG_LINE_HEIGHT, 0, 0, ">");
        flag &= ~LOG_REPEATED;
        markX = (markX + 1) % LOG_MARK_WIDTH;
    }
    if (dispTime != LOG_ALWAYS)
        dispTime--;
}

int cLog::dispLineNum(s16 x, s16 y)
{
    for (int i = 0; i < lineNum; i++) {
        eprintf(x, y, 0, 0, "%02d", i - (lineNum - LINE_MAX) - scroll);
        y += LOG_LINE_HEIGHT;
    }
    return 1;
}

int cLog::on(u8 time)
{
    dispTime = time;
    return 1;
}

int cLog::scrSet(s8 step)
{
    int no = scroll + step;
    if (no < 0)
        no = 0;
    if (no > LINE_MAX - lineNum)
        no = LINE_MAX - lineNum;
    scroll = no;
    return 1;
}

cLogWork *cLog::add(u32 mode, u32 kind, const char *format, char *args)
{
    cLogWork *p = &line[now];
    char text[256];

    vsprintf(text, format, args);
    if (strncmp(p->text, text, sizeof(text)) == 0) {
        flag |= LOG_REPEATED;
        if (!(mode & LOG_REPEAT_NO_DISP)) {
            if (!(mode & LOG_NO_DISP))
                dispTime = time;
        }
    } else {
        now = (now + 1) % LINE_MAX;
        p = &line[now];
        strncpy(p->text, text, cLogWork::TEXT_MAX - 1);
        p->text[cLogWork::TEXT_MAX - 1] = '\0';
        if (!(mode & LOG_NO_PRINT))
            scePrintf("LogErr[%s]\n", text);
        if (Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP))
            Debug.autoLoopLog(text);
        p->kind = kind;
        if (!(mode & LOG_NO_DISP))
            dispTime = time;
    }
    return p;
}

void cLogWork::print(int x, int y)
{
    eprintf(x, y, color, 0, text);
}

void cLogWork::clear()
{
    color = 0;
    kind = 0;
    text[0] = '\0';
}
