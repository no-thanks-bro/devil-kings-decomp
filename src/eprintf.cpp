/* Text on the screen for the developers. */
#include "eprintf.h"
#include "cMemory.h"
#include "cVram.h"
#include "global.h"
#include "hdd.h"
#include "libgraph.h"
#include "libgs.h"
#include "stdarg.h"
#include "stdio.h"

enum
{
    MOJI_NUM = 0x700,
    MOJI_WIDTH = 8,
    MOJI_HEIGHT = 8,
    MOJI_SOLID = 8, /* bit of the colour: no blending */
    MOJI_Y_MAX = 464,
    FILE_MOJI = 0x9CC
};

/* A sprite whose texture coordinates are given in pixels; alpha: it is blended with what is behind it. */
#define SPRT_CODE(alpha) PACKET_CODE(PACKET_KIND_SPRT_UV, 5, (u32)SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, alpha, 0, 1, 1, 0))

/* The letters of a frame, and where the next one goes. */
struct MOJI_WORK
{
    PACKET_REG tex0[3];
    PACKET_REG tex1[2];
    PACKET_REG test[2];
    PACKET_REG alpha[2];
    PACKET_SPRT_UV prim[MOJI_NUM]; /* 0x90 */
    PACKET_SPRT_UV *next;          /* 0x13490 */
    u16 field_0x13494;             /* 0x13494: not used */
    u8 width;                      /* 0x13496 */
    u8 height;                     /* 0x13497 */
    u16 x;                         /* 0x13498 */
    u16 y;                         /* 0x1349A */
    u16 startX;                    /* 0x1349C */
};

const char *pPrintPageName[PAGE_MAX] = {
    "PAGE_COMMON",
    "PAGE_SYS",
    "PAGE_VVIEW",
    "PAGE_EFF",
    "PAGE_DAT_EFF",
    "PAGE_MEMORY",
    "PAGE_SAITOU",
    "PAGE_SHIMAMORI",
    "PAGE_KITAMURA",
    "PAGE_TANABE",
    "PAGE_MORI",
    "PAGE_CAMERA",
    "PAGE_SE",
    "PAGE_ADX",
    "PAGE_NONE",
};

/* The colours of a text by their number */
static u32 moji_color[8] = {0x80808080, 0x80800000, 0x80000080, 0x80800080, 0x80008000, 0x80808000, 0x80008080, 0x80404040};

MOJI_WORK Moji;
static int moji_tex;
static char moji_buf[SCREEN_WIDTH];

static void moji_print(const char *text, int x, int y, u32 color, int depth);
static int moji_code(char c);

void eprintf(int x, int y, int color, int page, int depth, const char *format, ...)
{
    int height = MOJI_HEIGHT;
    int width = MOJI_WIDTH;
    if (y < -height || y > MOJI_Y_MAX - height || x >= SCREEN_WIDTH)
        return;
    va_list args;
    va_start(args, format);
    int length = vsprintf(moji_buf, format, args);
    va_end(args);
    if (length + 1 >= (int)sizeof(moji_buf))
        *(int *)0 = 0; /* stops the program: the text was too long */
    int rest = SCREEN_WIDTH - x;
    if (length * width > rest)
        moji_buf[rest / width] = '\0';
    moji_print(moji_buf, x, y, color, depth);
}

void eprintf(int x, int y, int color, int page, const char *format, ...)
{
    if (Print_page == PAGE_NONE)
        return;
    int height = MOJI_HEIGHT;
    int width = MOJI_WIDTH;
    if (y < -height || y > MOJI_Y_MAX - height || x >= SCREEN_WIDTH)
        return;
    if (Print_page != page && page != PAGE_COMMON)
        return;
    va_list args;
    va_start(args, format);
    int length = vsprintf(moji_buf, format, args);
    va_end(args);
    if (length + 1 >= (int)sizeof(moji_buf))
        *(int *)0 = 0; /* stops the program: the text was too long */
    int rest = SCREEN_WIDTH - x;
    if (length * width > rest)
        moji_buf[rest / width] = '\0';
    moji_print(moji_buf, x, y, color, 0);
}

/* Adds a packet for each letter to the drawing chain of the texts. color: its lower three bits are an index in
   moji_color, MOJI_SOLID = no blending; depth: 0 = in front. */
static void moji_print(const char *text, int x, int y, u32 color, int depth)
{
    int width = Moji.width;
    int height = Moji.height;
    VRAM_INFO *tex = &Vinfo[moji_tex];
    int alpha;
    u32 *ot;
    if (color & MOJI_SOLID) {
        ot = &Sys.mojiOt[0];
        alpha = 0;
    } else {
        ot = &Sys.mojiOt[1];
        alpha = 1;
    }
    int colorNo = color & 7;
    int z = 0xFFFF - depth;
    PACKET_SPRT_UV *p = Moji.next;
    for (; *text != '\0'; text++) {
        if (p >= &Moji.prim[MOJI_NUM])
            break;
        if (*text == '\n') {
            x = Moji.x = Moji.startX;
            y = Moji.y += MOJI_HEIGHT;
        } else {
            if (*text != ' ') {
                p->tag = OT_IS_PACKET;
                p->code = SPRT_CODE(0);
                p->clut = 0;
                if (alpha)
                    p->code = SPRT_CODE(1);
                RGBA_WORD(p->rgba) = moji_color[colorNo];
                u32 code = moji_code(*text) - ' ';
                u32 u = (code & 0x1F) * MOJI_WIDTH;
                u32 v = (code & 0xE0) >> 2; /* 32 letters in a row */
                p->vtx[0].pos.z = z;
                p->vtx[1].pos.z = z;
                p->tex = tex;
                p->clut = 0;
                p->vtx[0].uv = u << 4 | v << 20;
                int x0 = x + SCREEN_LEFT;
                int y0 = y + SCREEN_TOP;
                p->vtx[1].uv = (u + MOJI_WIDTH) << 4 | (v + MOJI_HEIGHT) << 20;
                p->vtx[0].pos.xy = (x0 << 4 & 0xFFFF) | y0 << 20;
                p->vtx[1].pos.xy = ((x0 + width) << 4 & 0xFFFF) | (y0 + height) << 20;
                AddPrim(ot, &p->tag);
                p++;
            }
            x += Moji.width;
        }
    }
    Moji.x = x;
    Moji.next = p;
}

/* The characters 1 to 4 are the circle, the cross, the triangle and the square of the controller; the font has them in place of these letters. */
static int moji_code(char c)
{
    switch (c) {
    case 1:
        return '}';
    case 2:
        return '`';
    case 3:
        return '|';
    case 4:
        return '{';
    }
    return c;
}

/* How the letters are drawn. */
void Moji_env_set()
{
    sceGsTex0 *tex0 = (sceGsTex0 *)&Vinfo[VinfoSub[VRAM_SYSTEM].texNo].tex0;
    PACKET_REG *p = &Moji.tex0[0];
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEX0_2);
    tex0->CSA = 0;
    tex0->PSM = SCE_GS_PSMT8;
    tex0->CLD = 2;
    tex0->TCC = 1;
    tex0->TFX = 0;
    p->data = *(u64 *)tex0;
    AddPrim(&Sys.mojiOt[1], &p->tag);
    tex0->PSM = SCE_GS_PSMT4;
    tex0->CLD = 0;

    p = &Moji.test[0];
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = SCE_GS_SET_TEST(1, SCE_GS_ALPHA_GEQUAL, 128, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    AddPrim(&Sys.mojiOt[0], &p->tag);
    p = &Moji.alpha[0];
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
    p->data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128);
    AddPrim(&Sys.mojiOt[0], &p->tag);

    p = &Moji.tex1[0];
    sceGsTex1 *tex1 = (sceGsTex1 *)&Vinfo[VinfoSub[VRAM_SYSTEM].texNo].tex1;
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEX1_2);
    tex1->LCM = 0;
    tex1->MMAG = 0;
    tex1->MMIN = 0;
    p->data = *(u64 *)tex1;
    AddPrim(&Sys.mojiOt[0], &p->tag);

    p = &Moji.test[1];
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_TEST_2);
    p->data = SCE_GS_SET_TEST(0, SCE_GS_ALPHA_GEQUAL, 128, 0, 0, 0, 1, SCE_GS_DEPTH_GEQUAL);
    AddPrim(&Sys.mojiOt[1], &p->tag);
    p = &Moji.alpha[1];
    p->tag = OT_IS_PACKET;
    p->code = PACKET_REG_CODE(SCE_GS_ALPHA_2);
    p->data = SCE_GS_SET_ALPHA(SCE_GS_ALPHA_CS, SCE_GS_ALPHA_CD, SCE_GS_ALPHA_AS, SCE_GS_ALPHA_CD, 128);
    AddPrim(&Sys.mojiOt[1], &p->tag);
}

void Moji_init()
{
    Moji_prim_init();
    Moji_sys_init();
    u32 *file = (u32 *)FileReadAlloc(FILE_MOJI, cMemory::HEAP_DEFAULT, NULL);
    moji_tex = cVram_work.Mem2vram_addr_id(FILE_MOJI, file, classVRAM::VRAM_SEND_T32, VinfoSub[VRAM_SYSTEM].texAddr,
                                           VinfoSub[VRAM_SYSTEM].loadClutNo, VRAM_SYSTEM, 0);
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/eprintf.cpp", 316);
}

void Moji_prim_init()
{
    PACKET_SPRT_UV *p = Moji.prim;
    for (u32 i = MOJI_NUM; i != 0; i--) {
        p->tag = OT_IS_PACKET;
        p->code = SPRT_CODE(0);
        p->clut = 0;
        p++;
    }
}

void Moji_sys_init()
{
    Moji.width = MOJI_WIDTH;
    Moji.height = MOJI_HEIGHT;
    Moji.next = Moji.prim;
}

void Disp_err_mess(char *message, u32 *ot)
{
}
