/* Debug text on the screen. */
#ifndef EPRINTF_H
#define EPRINTF_H

#include "types.h"

/* The debug text is divided into pages, of which one is shown. */
enum
{
    PAGE_COMMON = 0, /* shown together with every page */
    PAGE_SYS = 1,
    PAGE_VVIEW = 2,
    PAGE_EFF = 3,
    PAGE_DAT_EFF = 4,
    PAGE_MEMORY = 5,
    PAGE_SAITOU = 6,
    PAGE_SHIMAMORI = 7,
    PAGE_KITAMURA = 8,
    PAGE_TANABE = 9,
    PAGE_MORI = 10,
    PAGE_CAMERA = 11,
    PAGE_SE = 12,
    PAGE_ADX = 13,
    PAGE_NONE = 14, /* no text at all, except that with a depth */
    PAGE_MAX = 15
};

extern const char *pPrintPageName[];
extern int Print_page;

/* color: one of 8 colours, plus 8 for text without blending, which is drawn over the other. */
void eprintf(int x, int y, int color, int page, const char *format, ...);
void eprintf(int x, int y, int color, int page, int depth, const char *format, ...);
void Moji_env_set();
void Moji_init();
void Moji_prim_init();
void Moji_sys_init();
void Disp_err_mess(char *message, u32 *ot);

#endif
