/* The ground of a room: finds the cells that the camera sees, and draws them. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cGame.h"
#include "cMemory.h"
#include "cOriginParts.h"
#include "cScroll.h"
#include "cWorldLight.h"
#include "caplib.h"
#include "global.h"
#include "libc.h"
#include "libdma.h"
#include "libgs.h"
#include "objScroll.h"
#include "otw.h"
#include "vu1_prog.h"

#define SOURCE_FILE "D:/muhon/prog/scroll.cpp"

/* The maximum number of pieces that the ground of a room has. */
#define SCR_PARTS_MAX 600

/* No cell in this entry of scrClipTblOfs. */
#define CLIP_OFS_NONE 15

/* The priority of the ground in the drawing order: far behind. */
#define SCROLL_OT_PRIORITY 750

/* The memory for the packets of the drawing hardware (cOriginParts::PreparePrimMemory()), in units of 16 bytes. */
#define SBLK_PRIM_MEMORY (SBLK_PRIM_MAX * SBLK_PRIM_SIZE)
#define SOBJ_PRIM_MEMORY (SOBJ_PRIM_MAX * SOBJ_PRIM_SIZE)
enum
{
    PRIM_TEST_START0 = 0x212C5, /* from m_pstPrimStart, for each of the two frames */
    PRIM_TEST_START1 = 0x1FA7A
};

/* The quarter of its cell in which the camera is. */
enum
{
    QUARTER_RIGHT = 1,
    QUARTER_LEFT = 2,
    QUARTER_TOP = 4,
    QUARTER_BOTTOM = 8
};

cScroll g_Scroll;
cOriginParts gScrOriginParts[SCR_PARTS_MAX];
PARTS_TAGS gScrPartsTags[SCR_PARTS_MAX] __attribute__((aligned(128)));

cScroll *g_rScr = &g_Scroll;
char *scrClipTblBit = NULL;
cOriginParts *pgScrOriginParts = gScrOriginParts;
PARTS_TAGS *pgScrPartsTags = gScrPartsTags;

struct SCR_CLIP_DIST
{
    f32 clipDist;    /* cScroll::clipDist */
    f32 scrAlphaFogZ; /* cScrSet::alphaFogZ */
};

/* How far one sees in each room. The second one is a depth on the screen, not a distance. */
SCR_CLIP_DIST g_scrObjClipDist[] = {
    { 450.0f, 400.0f },
    { 300.0f, 550.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 450.0f, 380.0f },
    { 450.0f, 380.0f },
    { 500.0f, 360.0f },
    { 450.0f, 380.0f },
    { 500.0f, 350.0f },
    { 450.0f, 380.0f },
    { 450.0f, 380.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 500.0f, 380.0f },
    { 450.0f, 400.0f },
    { 500.0f, 380.0f },
};

/* The cells that are drawn, relative to the one with the camera: for each direction of the camera and each quarter of
   its cell. */
int scrClipTblOfs[8][4][DRAW_BLOCK_MAX][2] = {
    {
        {
            { -2, 1 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { 2, 1 }, { -2, 2 }, { -1, 2 },
            { 0, 2 }, { 1, 2 }, { 2, 2 }, { -2, 3 }, { -1, 3 }, { 0, 3 }, { 1, 3 },
            { 2, 3 }, { -2, 4 }, { -1, 4 }, { 0, 4 }, { 1, 4 }, { 2, 4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, -1 }, { -1, -1 }, { 1, -1 },
        },
        {
            { -2, 1 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { 2, 1 }, { -2, 2 }, { -1, 2 },
            { 0, 2 }, { 1, 2 }, { 2, 2 }, { -2, 3 }, { -1, 3 }, { 0, 3 }, { 1, 3 },
            { 2, 3 }, { -2, 4 }, { -1, 4 }, { 0, 4 }, { 1, 4 }, { 2, 4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, -1 }, { -1, -1 }, { 1, -1 },
        },
        {
            { -2, 1 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { 2, 1 }, { -2, 2 }, { -1, 2 },
            { 0, 2 }, { 1, 2 }, { 2, 2 }, { -2, 3 }, { -1, 3 }, { 0, 3 }, { 1, 3 },
            { 2, 3 }, { -2, 4 }, { -1, 4 }, { 0, 4 }, { 1, 4 }, { 2, 4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, -1 }, { -1, -1 }, { 1, -1 },
        },
        {
            { -2, 1 }, { -1, 1 }, { 0, 1 }, { 1, 1 }, { 2, 1 }, { -2, 2 }, { -1, 2 },
            { 0, 2 }, { 1, 2 }, { 2, 2 }, { -2, 3 }, { -1, 3 }, { 0, 3 }, { 1, 3 },
            { 2, 3 }, { -2, 4 }, { -1, 4 }, { 0, 4 }, { 1, 4 }, { 2, 4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, -1 }, { -1, -1 }, { 1, -1 },
        },
    },
    {
        {
            { 2, -1 }, { 1, 0 }, { 0, 1 }, { -1, 2 }, { 3, -1 }, { 2, 0 }, { 1, 1 },
            { 0, 2 }, { -1, 3 }, { 3, 0 }, { 2, 1 }, { 1, 2 }, { 0, 3 }, { 3, 1 },
            { 2, 2 }, { 1, 3 }, { 3, 2 }, { 2, 3 }, { 3, 3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 0, -1 }, { -1, 0 }, { -1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 2, -1 }, { 1, 0 }, { 0, 1 }, { -1, 2 }, { 3, -1 }, { 2, 0 }, { 1, 1 },
            { 0, 2 }, { -1, 3 }, { 3, 0 }, { 2, 1 }, { 1, 2 }, { 0, 3 }, { 3, 1 },
            { 2, 2 }, { 1, 3 }, { 3, 2 }, { 2, 3 }, { 3, 3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 0, -1 }, { -1, 0 }, { -1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 2, -1 }, { 1, 0 }, { 0, 1 }, { -1, 2 }, { 3, -1 }, { 2, 0 }, { 1, 1 },
            { 0, 2 }, { -1, 3 }, { 3, 0 }, { 2, 1 }, { 1, 2 }, { 0, 3 }, { 3, 1 },
            { 2, 2 }, { 1, 3 }, { 3, 2 }, { 2, 3 }, { 3, 3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 0, -1 }, { -1, 0 }, { -1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 2, -1 }, { 1, 0 }, { 0, 1 }, { -1, 2 }, { 3, -1 }, { 2, 0 }, { 1, 1 },
            { 0, 2 }, { -1, 3 }, { 3, 0 }, { 2, 1 }, { 1, 2 }, { 0, 3 }, { 3, 1 },
            { 2, 2 }, { 1, 3 }, { 3, 2 }, { 2, 3 }, { 3, 3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 0, -1 }, { -1, 0 }, { -1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
    },
    {
        {
            { 1, -2 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 1, 2 }, { 2, -2 }, { 2, -1 },
            { 2, 0 }, { 2, 1 }, { 2, 2 }, { 3, -2 }, { 3, -1 }, { 3, 0 }, { 3, 1 },
            { 3, 2 }, { 4, -2 }, { 4, -1 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { -1, 0 }, { -1, -1 }, { -1, 1 },
        },
        {
            { 1, -2 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 1, 2 }, { 2, -2 }, { 2, -1 },
            { 2, 0 }, { 2, 1 }, { 2, 2 }, { 3, -2 }, { 3, -1 }, { 3, 0 }, { 3, 1 },
            { 3, 2 }, { 4, -2 }, { 4, -1 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { -1, 0 }, { -1, -1 }, { -1, 1 },
        },
        {
            { 1, -2 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 1, 2 }, { 2, -2 }, { 2, -1 },
            { 2, 0 }, { 2, 1 }, { 2, 2 }, { 3, -2 }, { 3, -1 }, { 3, 0 }, { 3, 1 },
            { 3, 2 }, { 4, -2 }, { 4, -1 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { -1, 0 }, { -1, -1 }, { -1, 1 },
        },
        {
            { 1, -2 }, { 1, -1 }, { 1, 0 }, { 1, 1 }, { 1, 2 }, { 2, -2 }, { 2, -1 },
            { 2, 0 }, { 2, 1 }, { 2, 2 }, { 3, -2 }, { 3, -1 }, { 3, 0 }, { 3, 1 },
            { 3, 2 }, { 4, -2 }, { 4, -1 }, { 4, 0 }, { 4, 1 }, { 4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { -1, 0 }, { -1, -1 }, { -1, 1 },
        },
    },
    {
        {
            { -1, -2 }, { 0, -1 }, { 1, 0 }, { 2, 1 }, { -1, -3 }, { 0, -2 }, { 1, -1 },
            { 2, 0 }, { 3, 1 }, { 0, -3 }, { 1, -2 }, { 2, -1 }, { 3, 0 }, { 1, -3 },
            { 2, -2 }, { 3, -1 }, { 2, -3 }, { 3, -2 }, { 3, -3 }, { -1, -1 }, { 0, 0 },
            { 1, 1 }, { -1, 0 }, { 0, 1 }, { -1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -1, -2 }, { 0, -1 }, { 1, 0 }, { 2, 1 }, { -1, -3 }, { 0, -2 }, { 1, -1 },
            { 2, 0 }, { 3, 1 }, { 0, -3 }, { 1, -2 }, { 2, -1 }, { 3, 0 }, { 1, -3 },
            { 2, -2 }, { 3, -1 }, { 2, -3 }, { 3, -2 }, { 3, -3 }, { -1, -1 }, { 0, 0 },
            { 1, 1 }, { -1, 0 }, { 0, 1 }, { -1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -1, -2 }, { 0, -1 }, { 1, 0 }, { 2, 1 }, { -1, -3 }, { 0, -2 }, { 1, -1 },
            { 2, 0 }, { 3, 1 }, { 0, -3 }, { 1, -2 }, { 2, -1 }, { 3, 0 }, { 1, -3 },
            { 2, -2 }, { 3, -1 }, { 2, -3 }, { 3, -2 }, { 3, -3 }, { -1, -1 }, { 0, 0 },
            { 1, 1 }, { -1, 0 }, { 0, 1 }, { -1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -1, -2 }, { 0, -1 }, { 1, 0 }, { 2, 1 }, { -1, -3 }, { 0, -2 }, { 1, -1 },
            { 2, 0 }, { 3, 1 }, { 0, -3 }, { 1, -2 }, { 2, -1 }, { 3, 0 }, { 1, -3 },
            { 2, -2 }, { 3, -1 }, { 2, -3 }, { 3, -2 }, { 3, -3 }, { -1, -1 }, { 0, 0 },
            { 1, 1 }, { -1, 0 }, { 0, 1 }, { -1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
    },
    {
        {
            { -2, -1 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 2, -1 }, { -2, -2 }, { -1, -2 },
            { 0, -2 }, { 1, -2 }, { 2, -2 }, { -2, -3 }, { -1, -3 }, { 0, -3 }, { 1, -3 },
            { 2, -3 }, { -2, -4 }, { -1, -4 }, { 0, -4 }, { 1, -4 }, { 2, -4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, 1 }, { -1, 1 }, { 1, 1 },
        },
        {
            { -2, -1 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 2, -1 }, { -2, -2 }, { -1, -2 },
            { 0, -2 }, { 1, -2 }, { 2, -2 }, { -2, -3 }, { -1, -3 }, { 0, -3 }, { 1, -3 },
            { 2, -3 }, { -2, -4 }, { -1, -4 }, { 0, -4 }, { 1, -4 }, { 2, -4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, 1 }, { -1, 1 }, { 1, 1 },
        },
        {
            { -2, -1 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 2, -1 }, { -2, -2 }, { -1, -2 },
            { 0, -2 }, { 1, -2 }, { 2, -2 }, { -2, -3 }, { -1, -3 }, { 0, -3 }, { 1, -3 },
            { 2, -3 }, { -2, -4 }, { -1, -4 }, { 0, -4 }, { 1, -4 }, { 2, -4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, 1 }, { -1, 1 }, { 1, 1 },
        },
        {
            { -2, -1 }, { -1, -1 }, { 0, -1 }, { 1, -1 }, { 2, -1 }, { -2, -2 }, { -1, -2 },
            { 0, -2 }, { 1, -2 }, { 2, -2 }, { -2, -3 }, { -1, -3 }, { 0, -3 }, { 1, -3 },
            { 2, -3 }, { -2, -4 }, { -1, -4 }, { 0, -4 }, { 1, -4 }, { 2, -4 }, { -1, 0 },
            { 0, 0 }, { 1, 0 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 0, 1 }, { -1, 1 }, { 1, 1 },
        },
    },
    {
        {
            { 1, -2 }, { 0, -1 }, { -1, 0 }, { -2, 1 }, { 1, -3 }, { 0, -3 }, { -1, -2 },
            { -2, -1 }, { -3, 0 }, { -1, -3 }, { -2, -2 }, { -3, -1 }, { -3, 1 }, { 0, -2 },
            { -1, -1 }, { -2, 0 }, { -2, -3 }, { -3, -2 }, { -3, -3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 1, -2 }, { 0, -1 }, { -1, 0 }, { -2, 1 }, { 1, -3 }, { 0, -3 }, { -1, -2 },
            { -2, -1 }, { -3, 0 }, { -1, -3 }, { -2, -2 }, { -3, -1 }, { -3, 1 }, { 0, -2 },
            { -1, -1 }, { -2, 0 }, { -2, -3 }, { -3, -2 }, { -3, -3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 1, -2 }, { 0, -1 }, { -1, 0 }, { -2, 1 }, { 1, -3 }, { 0, -3 }, { -1, -2 },
            { -2, -1 }, { -3, 0 }, { -1, -3 }, { -2, -2 }, { -3, -1 }, { -3, 1 }, { 0, -2 },
            { -1, -1 }, { -2, 0 }, { -2, -3 }, { -3, -2 }, { -3, -3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { 1, -2 }, { 0, -1 }, { -1, 0 }, { -2, 1 }, { 1, -3 }, { 0, -3 }, { -1, -2 },
            { -2, -1 }, { -3, 0 }, { -1, -3 }, { -2, -2 }, { -3, -1 }, { -3, 1 }, { 0, -2 },
            { -1, -1 }, { -2, 0 }, { -2, -3 }, { -3, -2 }, { -3, -3 }, { 1, -1 }, { 0, 0 },
            { -1, 1 }, { 1, 0 }, { 0, 1 }, { 1, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
    },
    {
        {
            { -1, -2 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { -1, 2 }, { -2, -2 }, { -2, -1 },
            { -2, 0 }, { -2, 1 }, { -2, 2 }, { -3, -2 }, { -3, -1 }, { -3, 0 }, { -3, 1 },
            { -3, 2 }, { -4, -2 }, { -4, -1 }, { -4, 0 }, { -4, 1 }, { -4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 1, 0 }, { 1, 1 }, { 1, -1 },
        },
        {
            { -1, -2 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { -1, 2 }, { -2, -2 }, { -2, -1 },
            { -2, 0 }, { -2, 1 }, { -2, 2 }, { -3, -2 }, { -3, -1 }, { -3, 0 }, { -3, 1 },
            { -3, 2 }, { -4, -2 }, { -4, -1 }, { -4, 0 }, { -4, 1 }, { -4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 1, 0 }, { 1, 1 }, { 1, -1 },
        },
        {
            { -1, -2 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { -1, 2 }, { -2, -2 }, { -2, -1 },
            { -2, 0 }, { -2, 1 }, { -2, 2 }, { -3, -2 }, { -3, -1 }, { -3, 0 }, { -3, 1 },
            { -3, 2 }, { -4, -2 }, { -4, -1 }, { -4, 0 }, { -4, 1 }, { -4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 1, 0 }, { 1, 1 }, { 1, -1 },
        },
        {
            { -1, -2 }, { -1, -1 }, { -1, 0 }, { -1, 1 }, { -1, 2 }, { -2, -2 }, { -2, -1 },
            { -2, 0 }, { -2, 1 }, { -2, 2 }, { -3, -2 }, { -3, -1 }, { -3, 0 }, { -3, 1 },
            { -3, 2 }, { -4, -2 }, { -4, -1 }, { -4, 0 }, { -4, 1 }, { -4, 2 }, { 0, -1 },
            { 0, 0 }, { 0, 1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { 1, 0 }, { 1, 1 }, { 1, -1 },
        },
    },
    {
        {
            { -2, -1 }, { -1, 0 }, { 0, 1 }, { 1, 2 }, { -3, -1 }, { -2, 0 }, { -1, 1 },
            { 0, 2 }, { 1, 3 }, { -1, -1 }, { 0, 0 }, { 1, 1 }, { -3, 0 }, { -2, 1 },
            { -1, 2 }, { 0, 3 }, { -3, 1 }, { -2, 2 }, { -1, 3 }, { -3, 2 }, { -2, 3 },
            { -3, 3 }, { 0, -1 }, { 1, 0 }, { 1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -2, -1 }, { -1, 0 }, { 0, 1 }, { 1, 2 }, { -3, -1 }, { -2, 0 }, { -1, 1 },
            { 0, 2 }, { 1, 3 }, { -1, -1 }, { 0, 0 }, { 1, 1 }, { -3, 0 }, { -2, 1 },
            { -1, 2 }, { 0, 3 }, { -3, 1 }, { -2, 2 }, { -1, 3 }, { -3, 2 }, { -2, 3 },
            { -3, 3 }, { 0, -1 }, { 1, 0 }, { 1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -2, -1 }, { -1, 0 }, { 0, 1 }, { 1, 2 }, { -3, -1 }, { -2, 0 }, { -1, 1 },
            { 0, 2 }, { 1, 3 }, { -1, -1 }, { 0, 0 }, { 1, 1 }, { -3, 0 }, { -2, 1 },
            { -1, 2 }, { 0, 3 }, { -3, 1 }, { -2, 2 }, { -1, 3 }, { -3, 2 }, { -2, 3 },
            { -3, 3 }, { 0, -1 }, { 1, 0 }, { 1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
        {
            { -2, -1 }, { -1, 0 }, { 0, 1 }, { 1, 2 }, { -3, -1 }, { -2, 0 }, { -1, 1 },
            { 0, 2 }, { 1, 3 }, { -1, -1 }, { 0, 0 }, { 1, 1 }, { -3, 0 }, { -2, 1 },
            { -1, 2 }, { 0, 3 }, { -3, 1 }, { -2, 2 }, { -1, 3 }, { -3, 2 }, { -2, 3 },
            { -3, 3 }, { 0, -1 }, { 1, 0 }, { 1, -1 }, { CLIP_OFS_NONE, CLIP_OFS_NONE }, { CLIP_OFS_NONE, CLIP_OFS_NONE },
        },
    },
};

char *cScroll::GetClipBlockBitsPointer(int dir, int side, int no)
{
    return NULL;
}

cScroll::cScroll()
{
    int i;
    for (i = 0; i < BLOCK_NUM; i++)
        block[i] = NULL;
    drawDir = 0;
    drawSide = 0;
    field_0x08 = 0;
    field_0x0c = 0;
    field_0x14 = 0;
    field_0x18 = 0;
    for (i = 0; i < CLIP_TABLE_MAX; i++)
        clipTable[i] = NULL;
    clipNo = -1;
    field_0x10 = 0;
}

cScroll::~cScroll()
{
    for (int i = 0; i < BLOCK_NUM; i++)
        block[i] = NULL;
}

void cScroll::InitScrArray()
{
    for (vector<cObjScroll *>::iterator it = objList.begin(); it != objList.end(); it++) {
        (*it)->Initialize();
        (*it)->Hide();
    }
}

void cScroll::ClearScrArray()
{
    for (int i = 0; i < BLOCK_NUM; i++)
        block[i] = NULL;
    InitVector();
}

void cScroll::Release()
{
    for (vector<cObjScroll *>::iterator it = objList.begin(); it != objList.end(); it++) {
        (*it)->Release();
        cObjScroll *obj = *it;
        DELETE_CHECKED(obj, cMemory::HEAP_ROOM, 136);
    }
    ClearScrArray();
    objList.clear();
    cOriginParts::ResetPrimMemory(gPrimMemoryInfoSObj, &cOriginParts::m_numUseSObjPrimInfo, SOBJ_PRIM_SIZE,
                                  SOBJ_PRIM_MAX);
    cOriginParts::ReleasePrimMemoryInfo();
    for (int i = 0; i < CLIP_TABLE_MAX; i++)
        clipTable[i] = NULL;
}

void cScroll::SetDMATagsScroll(PARTS_TAGS *tags, cOriginParts *parts)
{
    SetGlobalMatrix2DMA(tags->matrix[Sys.bufferNo], &tags->trans[Sys.bufferNo]);
    if (Flg_ck(Sys.stopFlag, STOP_ALPHA_FOG))
        parts->InitDMATag(tags, Vu1_sc_type0, Vu1_sc_type0_e, Vu1_sc_type1, Vu1_sc_type1_e, 0);
    else if (clipGame == 1)
        parts->InitDMATag(tags, Vu1_sc_alpha_type0, Vu1_sc_alpha_type0_e, Vu1_sc_alpha_type1, Vu1_sc_alpha_type1_e, 0);
    else
        parts->InitDMATag(tags, Vu1_sc_type0, Vu1_sc_type0_e, Vu1_sc_type1, Vu1_sc_type1_e, 0);
}

void cScroll::PrepareTrans(cObj *obj, cOriginParts *parts, PARTS_TAGS *tags)
{
    parts->PrepareTransScrollBlock(obj, (G_MATS_SCROLL *)(tags->matrix[Sys.bufferNo] + 1));
}

void cScroll::SetOT(cOriginParts *parts, PARTS_TAGS *tags)
{
    PARTS_TRANS_TAGS *trans = &tags->trans[Sys.bufferNo];
    parts->Set2OTScrollBlock(trans, 0);
    cOtw_tag.set_ot0((u32 *)trans, (u32 *)&trans->tag[5], SCROLL_OT_PRIORITY);
}

/* The first tag sends the packet with the matrices, the second one goes on behind itself. */
void cScroll::SetGlobalMatrix2DMA(QWORD *packet, PARTS_TRANS_TAGS *tags)
{
    tags->tag[0].d[0] = (u64)((u32)packet & 0x0FFFFFFF) << 32 | (DMATAG_REF | G_MATS_SCROLL_QWC);
    tags->tag[0].w[2] = 0;
    tags->tag[0].w[3] = 0;
    packet->w[0] = 0;
    packet->w[1] = 0;
    packet->w[2] = VIF_SET_STCYCL(4, 4);
    packet->w[3] = VIF_SET_UNPACK_V4_32(0, G_MATS_SCROLL_QWC - 1);
    tags->tag[1].d[0] = DMATAG_CNT;
    tags->tag[1].w[2] = 0;
    tags->tag[1].w[3] = 0;
}

/* One part of the memory for the packets of the drawing hardware is empty again. */
#define RESET_PRIM(now, start, end, size) \
    {                                     \
        now = start;                      \
        end = start;                      \
        size = 0;                         \
    }

/* The part for the models of the scenery; each of the two frame buffers has its own. */
static inline void resetPrimScrollObjTest(SYSTEM_WORK *sys)
{
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollObjStartTest = cOriginParts::m_pstPrimStart + PRIM_TEST_START1;
    else
        cOriginParts::m_pstPrimScrollObjStartTest = cOriginParts::m_pstPrimStart + PRIM_TEST_START0;
    RESET_PRIM(cOriginParts::m_pstPrimScrollObjTest, cOriginParts::m_pstPrimScrollObjStartTest,
               cOriginParts::m_pstPrimScrollObjEndTest, cOriginParts::m_usePrimScrollObjMemorySizeTest);
}

/* GUESS: a helper of this file; the class of the game has no such function. */
static inline u32 getMdbData(const cObj *obj)
{
    return obj->mdbData;
}

/* An older form of InitializeTest(), in which each triangle strip of a model is a piece of its own. Nothing
   calls it. */
int cScroll::Initialize(u32 scrFile, u32 texFile, int texNo)
{
    SYSTEM_WORK *sys = &Sys;

    InitOriginPartsList();
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart;
    else
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY;
    RESET_PRIM(cOriginParts::m_pstPrimScroll, cOriginParts::m_pstPrimScrollStart, cOriginParts::m_pstPrimScrollEnd,
               cOriginParts::m_usePrimScrollMemorySize);
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY * 2;
    else
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY * 2 + SOBJ_PRIM_MEMORY;
    RESET_PRIM(cOriginParts::m_pstPrimScrollObj, cOriginParts::m_pstPrimScrollObjStart,
               cOriginParts::m_pstPrimScrollObjEnd, cOriginParts::m_usePrimScrollObjMemorySize);
    resetPrimScrollObjTest(sys);
    cOriginParts::PreparePrimMemory(sys->work);
    for (int i = 0; i < BLOCK_NUM; i++)
        block[i] = NULL;
    memset(gScrOriginParts, 0, sizeof(gScrOriginParts));
    SCR_FILE *file = (SCR_FILE *)scrFile;
    if (!file)
        return 0;

    int partsNo = 0;
    for (int i = 0; i < file->modelNum; i++) {
        cObjScroll *obj = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 257) cObjScroll;
        obj->inBlock = 0;
        obj->Initialize();
        objList.push_back(obj);

        SCR_FILE_GROUND *ground = (SCR_FILE_GROUND *)(file->modelOfs + scrFile) + i;
        u32 mdbFile = ground->mdbOfs + scrFile;
        obj->variant = i;
        obj->mdbData = mdbFile;
        obj->scale[0] = ground->scale[0];
        obj->scale[1] = ground->scale[0];
        obj->scale[2] = ground->scale[0];
        obj->scale[3] = 1.0f;
        obj->ang[0] = ground->ang[0];
        obj->ang[1] = ground->ang[1];
        obj->ang[2] = ground->ang[2];
        obj->ang[3] = 1.0f;
        obj->pos[0] = ground->pos[0];
        obj->pos[1] = ground->pos[1];
        obj->pos[2] = ground->pos[2];
        obj->pos[3] = 1.0f;

        cMdb mdb(obj->mdbData);
        int num = mdb.getStripNum();
        for (int j = 0; j < num; j++) {
            pgScrOriginParts[partsNo].SetData(j, (u32 *)getMdbData(obj), NULL);
            obj->SetOriginParts(&pgScrOriginParts[partsNo]);
            obj->SetPartsTag(&pgScrPartsTags[partsNo]);
            pgScrOriginParts[partsNo].CalcUsePrimMemorySize();
            partsNo++;
        }
        obj->setupModel_MdbT(mdbFile, 0);
        obj->setupModel_T32T(texNo, mdbFile, texFile, VinfoSub[VRAM_SCR].texAddr,
                             VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
    }
    g_rScr->InitScrArray();

    for (int z = 0; z < BLOCK_LINE_NUM; z++) {
        for (int x = 0; x < BLOCK_LINE_NUM; x++) {
            for (vector<cObjScroll *>::iterator it = objList.begin(); it != objList.end(); it++) {
                cObjScroll *obj = *it;
                int objX = (int)(obj->pos[0] / BLOCK_SIZE);
                int objZ = (int)(obj->pos[2] / BLOCK_SIZE);
                if (x == objX && z == objZ) {
                    if (block[z * BLOCK_LINE_NUM + x] == NULL) {
                        block[z * BLOCK_LINE_NUM + x] = obj;
                        obj->inBlock = 1;
                    }
                    break;
                }
            }
        }
    }

    QWORD *prim = cOriginParts::m_pstPrim;
    cOriginParts::m_usePrimMemorySize += (SBLK_PRIM_MEMORY + SOBJ_PRIM_MEMORY) * 2;
    cOriginParts::m_pstPrim = prim + (SBLK_PRIM_MEMORY + SOBJ_PRIM_MEMORY) * 2;
    cOriginParts::m_pstPrimEnd = cOriginParts::m_pstPrim;
    pScrSetWork->farMdlDisp = 1;
    clipGame = 1;
    alphaFogRate = 1.4f;
    alphaFogZ = 250.0f;
    field_0x08 = 0;
    field_0x0c = 0;
    field_0x14 = 0;
    field_0x18 = 0;
    field_0x10 = 0;
    alphaFogOfs = 0.0f;
    for (int i = 0; i < CLIP_TABLE_MAX; i++)
        clipTable[i] = NULL;
    clipNo = -1;
    SetClipDistGame();
    return file->modelNum;
}

/* Creates the ground of a room, one model for each cell of the grid, and divides the memory for its packets. scrFile:
   address of an SCR_FILE; texNo: file number of the textures. Returns the number of models. */
int cScroll::InitializeTest(u32 scrFile, u32 texFile, int texNo)
{
    SYSTEM_WORK *sys = &Sys;

    InitOriginPartsList();
    /* Two halves for the models without joints, one for each of the two frames, followed by two for those with joints. */
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart;
    else
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY;
    RESET_PRIM(cOriginParts::m_pstPrimScroll, cOriginParts::m_pstPrimScrollStart, cOriginParts::m_pstPrimScrollEnd,
               cOriginParts::m_usePrimScrollMemorySize);
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY * 2;
    else
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + SBLK_PRIM_MEMORY * 2 + SOBJ_PRIM_MEMORY;
    RESET_PRIM(cOriginParts::m_pstPrimScrollObj, cOriginParts::m_pstPrimScrollObjStart,
               cOriginParts::m_pstPrimScrollObjEnd, cOriginParts::m_usePrimScrollObjMemorySize);
    resetPrimScrollObjTest(sys);
    cOriginParts::PreparePrimMemory(sys->work);
    for (int i = 0; i < BLOCK_NUM; i++)
        block[i] = NULL;
    memset(gScrOriginParts, 0, sizeof(gScrOriginParts));
    SCR_FILE *file = (SCR_FILE *)scrFile;
    if (!file)
        return 0;

    int partsNo = 0;
    for (int i = 0; i < file->modelNum; i++) {
        cObjScroll *obj = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 438) cObjScroll;
        obj->inBlock = 0;
        obj->Initialize();
        objList.push_back(obj);

        SCR_FILE_GROUND *ground = (SCR_FILE_GROUND *)(file->modelOfs + scrFile) + i;
        u32 mdbFile = ground->mdbOfs + scrFile;
        obj->variant = i;
        obj->mdbData = mdbFile;
        obj->scale[0] = ground->scale[0];
        obj->scale[1] = ground->scale[0];
        obj->scale[2] = ground->scale[0];
        obj->scale[3] = 1.0f;
        obj->ang[0] = ground->ang[0];
        obj->ang[1] = ground->ang[1];
        obj->ang[2] = ground->ang[2];
        obj->ang[3] = 1.0f;
        obj->pos[0] = ground->pos[0];
        obj->pos[1] = ground->pos[1];
        obj->pos[2] = ground->pos[2];
        obj->pos[3] = 1.0f;

        cMdb mdb(obj->mdbData);
        pgScrOriginParts[partsNo].SetData(0, (u32 *)obj->mdbData, NULL);
        obj->SetOriginParts(&pgScrOriginParts[partsNo]);
        obj->SetPartsTag(&pgScrPartsTags[partsNo]);
        pgScrOriginParts[partsNo].CalcUsePrimMemorySizeTest();
        partsNo++;
        obj->setupModel_MdbT(mdbFile, 0);
        obj->setupModel_T32TScroll(texNo, mdbFile, texFile, VinfoSub[VRAM_SCR].texAddr,
                             VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
    }
    g_rScr->InitScrArray();

    /* The first model of the list whose position is in a cell becomes the ground of this cell. */
    for (int z = 0; z < BLOCK_LINE_NUM; z++) {
        for (int x = 0; x < BLOCK_LINE_NUM; x++) {
            for (vector<cObjScroll *>::iterator it = objList.begin(); it != objList.end(); it++) {
                cObjScroll *obj = *it;
                int objX = (int)(obj->pos[0] / BLOCK_SIZE);
                int objZ = (int)(obj->pos[2] / BLOCK_SIZE);
                if (x == objX && z == objZ) {
                    if (block[z * BLOCK_LINE_NUM + x] == NULL) {
                        block[z * BLOCK_LINE_NUM + x] = obj;
                        obj->inBlock = 1;
                    }
                    break;
                }
            }
        }
    }

    QWORD *prim = cOriginParts::m_pstPrim;
    cOriginParts::m_usePrimMemorySize += (SBLK_PRIM_MEMORY + SOBJ_PRIM_MEMORY) * 2;
    cOriginParts::m_pstPrim = prim + (SBLK_PRIM_MEMORY + SOBJ_PRIM_MEMORY) * 2;
    cOriginParts::m_pstPrimEnd = cOriginParts::m_pstPrim;
    pScrSetWork->farMdlDisp = 1;
    clipGame = 1;
    alphaFogRate = 1.4f;
    alphaFogZ = 250.0f;
    field_0x08 = 0;
    field_0x0c = 0;
    field_0x14 = 0;
    field_0x18 = 0;
    field_0x10 = 0;
    for (int i = 0; i < CLIP_TABLE_MAX; i++)
        clipTable[i] = NULL;
    clipNo = -1;
    SetClipDistGame();
    return file->modelNum;
}

void cScroll::SetClipDistGame()
{
    clipDist = g_scrObjClipDist[Game.roomNo].clipDist;
    clipDistST = clipDist + 200.0f;
    pScrSetWork->alphaFogZ = g_scrObjClipDist[Game.roomNo].scrAlphaFogZ;
}

void cScroll::SetClipDistEvent()
{
    clipDist = 600.0f;
    clipDistST = 800.0f;
    pScrSetWork->alphaFogZ = 350.0f;
}

/* An older form of MoveTest(), for the pieces of Initialize(). Nothing calls it. */
void cScroll::MoveOld()
{
    VEC angVec;
    VEC pos;
    int camX;
    int camZ;

    Trans_Clipmatrix_set();
    WorldLight.PrepareWorldLightScr();
    copyVec(angVec, CamWork.get_ang());
    copyVec(pos, CamWork.get_pos());
    int bufferNo = Sys.bufferNo;
    int side = 0;
    f32 middleX = 0.0f;
    f32 middleZ = 0.0f;
    f32 angle = angVec[1] * RAD_TO_DEG;
    angle += 22.5f;
    if (angle < 0.0f)
        angle += 360.0f;
    camX = (int)(pos[0] / BLOCK_SIZE);
    camZ = (int)(pos[2] / BLOCK_SIZE);
    f32 left = camX * BLOCK_SIZE;
    f32 right = (camX + 1) * BLOCK_SIZE;
    f32 top = camZ * BLOCK_SIZE;
    f32 bottom = (camZ + 1) * BLOCK_SIZE;
    middleX = left + (right - left) * 0.5f;
    middleZ = top + (bottom - top) * 0.5f;
    /* side: the quarter of its cell in which the camera is; dir: the eighth of a circle to which it looks */
    u32 quarter = 0;
    if (pos[0] > middleX)
        quarter |= QUARTER_RIGHT;
    else
        quarter |= QUARTER_LEFT;
    if (pos[2] < middleZ)
        quarter |= QUARTER_TOP;
    else
        quarter |= QUARTER_BOTTOM;
    switch (quarter) {
    case QUARTER_RIGHT | QUARTER_TOP:
        side = 0;
        break;
    case QUARTER_LEFT | QUARTER_BOTTOM:
        side = 2;
        break;
    case QUARTER_LEFT | QUARTER_TOP:
        side = 1;
        break;
    case QUARTER_RIGHT | QUARTER_BOTTOM:
        side = 3;
        break;
    }

    int dir;
    if (angle >= 0.0f && angle < 45.0f) {
        dir = 0;
    } else if (angle >= 45.0f && angle < 90.0f) {
        dir = 1;
    } else if (angle >= 90.0f && angle < 135.0f) {
        dir = 2;
    } else if (angle >= 135.0f && angle < 180.0f) {
        dir = 3;
    } else if (angle >= 180.0f && angle < 225.0f) {
        dir = 4;
    } else if (angle >= 225.0f && angle < 270.0f) {
        dir = 5;
    } else if (angle >= 270.0f && angle < 315.0f) {
        dir = 6;
    } else if (angle >= 315.0f) {
        dir = 7;
    } else {
        dir = 8; /* never, for an angle from -180 to 180 */
    }
    drawDir = dir;
    drawSide = side;

    SYSTEM_WORK *sys = &Sys;
    resetPrimScrollObjTest(sys);

    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (scrClipTblOfs[dir][side][i][0] == CLIP_OFS_NONE && scrClipTblOfs[dir][side][i][1] == CLIP_OFS_NONE)
            continue;
        int x = scrClipTblOfs[dir][side][i][0] + camX;
        if (x >= BLOCK_LINE_NUM)
            continue;
        if (x < 0)
            continue;
        int z = scrClipTblOfs[dir][side][i][1] + camZ;
        if (z >= BLOCK_LINE_NUM)
            continue;
        if (z < 0)
            continue;
        if (CheckClipData(x, z))
            continue;
        cObjScroll *obj = block[z * BLOCK_LINE_NUM + x];
        if (!obj)
            continue;
        int num = obj->GetNumOriginParts();
        for (int j = 0; j < num; j++) {
            cOriginParts *parts = obj->GetOriginPartsPointer(j);
            PARTS_TAGS *tags = obj->GetPartsTagPointer(j);
            int got = cOriginParts::GetSObjPrimMemory(parts, gPrimMemoryInfoSBlk, &cOriginParts::m_numUseSBlkPrimInfo,
                                                      SBLK_PRIM_SIZE, SBLK_PRIM_MAX);
            if (got == 1) {
                parts->SetPartsTagScroll(tags, G_MATS_SCROLL_QWC);
                parts->CreateDmaDataScrollBlock(1, 1);
                SetDMATagsScroll(tags, parts);
                G_MATS_SCROLL *mats = (G_MATS_SCROLL *)(tags->matrix[bufferNo] + 1);
                mats->alphaFogRate = alphaFogRate;
                mats->alphaFogZ = alphaFogZ;
                PrepareTrans(obj, parts, tags);
                cOriginParts::SetDrawListScrBlk(parts, sys->bufferNo);
                parts->drawSwitch = got;
            } else {
                parts->drawSwitch = 0;
            }
        }
        obj->Show();
    }
    pScrSetWork->scrMdlTagSet();
}

void cScroll::Move()
{
    g_rScr->MoveTest();
}

void cScroll::CalcDrawObject() {}

/* Finds the cells that the camera sees and prepares their packets. */
void cScroll::MoveTest()
{
    VEC pos;
    VEC target;
    VEC way;

    if (Flg_ck(Sys.stopFlag, STOP_SCROLL_DISP))
        return;
    int side = 0;
    f32 middleX = 0.0f;
    f32 middleZ = 0.0f;
    Trans_Clipmatrix_set();
    WorldLight.PrepareWorldLightScr();
    int bufferNo = Sys.bufferNo;
    copyVec(pos, CamWork.get_pos());
    copyVec(target, CamWork.get_target());
    capVu0SubVectorXYZ(way, target, pos);
    f32 angle = atan2f(way[0], way[2]) * RAD_TO_DEG;
    angle += 22.5f;
    if (angle < 0.0f)
        angle += 360.0f;
    int camX = (int)(pos[0] / BLOCK_SIZE);
    int camZ = (int)(pos[2] / BLOCK_SIZE);
    f32 left = camX * BLOCK_SIZE;
    f32 right = (camX + 1) * BLOCK_SIZE;
    f32 top = camZ * BLOCK_SIZE;
    f32 bottom = (camZ + 1) * BLOCK_SIZE;
    middleX = left + (right - left) * 0.5f;
    middleZ = top + (bottom - top) * 0.5f;
    /* side: the quarter of its cell in which the camera is; dir: the eighth of a circle to which it looks */
    u32 quarter = 0;
    if (pos[0] > middleX)
        quarter |= QUARTER_RIGHT;
    else
        quarter |= QUARTER_LEFT;
    if (pos[2] < middleZ)
        quarter |= QUARTER_TOP;
    else
        quarter |= QUARTER_BOTTOM;
    switch (quarter) {
    case QUARTER_RIGHT | QUARTER_TOP:
        side = 0;
        break;
    case QUARTER_LEFT | QUARTER_BOTTOM:
        side = 2;
        break;
    case QUARTER_LEFT | QUARTER_TOP:
        side = 1;
        break;
    case QUARTER_RIGHT | QUARTER_BOTTOM:
        side = 3;
        break;
    }

    int dir;
    if (angle >= 0.0f && angle < 45.0f) {
        dir = 0;
    } else if (angle >= 45.0f && angle < 90.0f) {
        dir = 1;
    } else if (angle >= 90.0f && angle < 135.0f) {
        dir = 2;
    } else if (angle >= 135.0f && angle < 180.0f) {
        dir = 3;
    } else if (angle >= 180.0f && angle < 225.0f) {
        dir = 4;
    } else if (angle >= 225.0f && angle < 270.0f) {
        dir = 5;
    } else if (angle >= 270.0f && angle < 315.0f) {
        dir = 6;
    } else if (angle >= 315.0f) {
        dir = 7;
    } else {
        dir = 8; /* never, for an angle from -180 to 180 */
    }
    drawDir = dir;
    drawSide = side;

    SYSTEM_WORK *sys = &Sys;
    resetPrimScrollObjTest(sys);

    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (scrClipTblOfs[dir][side][i][0] == CLIP_OFS_NONE && scrClipTblOfs[dir][side][i][1] == CLIP_OFS_NONE)
            continue;
        int x = scrClipTblOfs[dir][side][i][0] + camX;
        if (x >= BLOCK_LINE_NUM)
            continue;
        if (x < 0)
            continue;
        int z = scrClipTblOfs[dir][side][i][1] + camZ;
        if (z >= BLOCK_LINE_NUM)
            continue;
        if (z < 0)
            continue;
        if (CheckClipData(x, z))
            continue;
        cObjScroll *obj = block[z * BLOCK_LINE_NUM + x];
        if (!obj)
            continue;
        cOriginParts *parts = obj->GetOriginPartsPointer(0);
        PARTS_TAGS *tags = obj->GetPartsTagPointer(0);
        int got = cOriginParts::GetSObjPrimMemory(parts, gPrimMemoryInfoSBlk, &cOriginParts::m_numUseSBlkPrimInfo,
                                                  SBLK_PRIM_SIZE, SBLK_PRIM_MAX);
        if (got == 1) {
            parts->SetPartsTagScroll(tags, G_MATS_SCROLL_QWC);
            parts->CreateDmaDataScrollBlockTest(1, 1);
            SetDMATagsScroll(tags, parts);
            G_MATS_SCROLL *mats = (G_MATS_SCROLL *)(tags->matrix[bufferNo] + 1);
            mats->alphaFogRate = alphaFogRate;
            mats->alphaFogZ = alphaFogZ + alphaFogOfs;
            PrepareTrans(obj, parts, tags);
            cOriginParts::SetDrawListScrBlk(parts, sys->bufferNo);
            parts->drawSwitch = got;
        } else {
            parts->drawSwitch = 0;
        }
        obj->Show();
    }
    pScrSetWork->scrMdlTagSetTest();
}

/* Whether the event leaves this cell out. */
int cScroll::CheckClipData(int x, int z)
{
    if (clipNo == -1 || clipNo >= CLIP_TABLE_MAX)
        return 0;
    CLIP_TABLE *table = clipTable[clipNo];
    if (!table)
        return 0;
    int num = table->num;
    int hit = 0;
    CLIP_DATA *data = table->data;
    for (int i = 0; i < num; i++, data++) {
        if (x == data->x && z == data->z) {
            hit = 1;
            break;
        }
    }
    return hit;
}

void cScroll::SetEvClip(int no)
{
    clipNo = no;
}

/* The cell no of those that are drawn when the camera is in the cell x, z. -1 = none. */
int cScroll::GetDrawBlockIndexByIndex(int no, int x, int z)
{
    if (no >= DRAW_BLOCK_MAX)
        return -1;
    int blockX = scrClipTblOfs[drawDir][drawSide][no][0] + x;
    if (blockX >= BLOCK_LINE_NUM)
        return -1;
    if (blockX < 0)
        return -1;
    int blockZ = scrClipTblOfs[drawDir][drawSide][no][1] + z;
    if (blockZ >= BLOCK_LINE_NUM)
        return -1;
    if (blockZ < 0)
        return -1;
    if (scrClipTblOfs[drawDir][drawSide][no][0] == CLIP_OFS_NONE && scrClipTblOfs[drawDir][drawSide][no][1] == CLIP_OFS_NONE)
        return -1;
    if (CheckClipData(blockX, blockZ))
        return -1;
    return blockZ * BLOCK_LINE_NUM + blockX;
}

void cScroll::TransOld()
{
    VEC pos;

    pScrSetWork->scrMdlTrans();
    copyVec(pos, CamWork.get_pos());
    int camX = (int)(pos[0] / BLOCK_SIZE);
    int camZ = (int)(pos[2] / BLOCK_SIZE);
    int dir = drawDir;
    int side = drawSide;
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int x = scrClipTblOfs[dir][side][i][0] + camX;
        if (x >= BLOCK_LINE_NUM)
            continue;
        if (x < 0)
            continue;
        int z = scrClipTblOfs[dir][side][i][1] + camZ;
        if (z >= BLOCK_LINE_NUM)
            continue;
        if (z < 0)
            continue;
        if (scrClipTblOfs[dir][side][i][0] == CLIP_OFS_NONE && scrClipTblOfs[dir][side][i][1] == CLIP_OFS_NONE)
            continue;
        if (CheckClipData(x, z))
            continue;
        cObjScroll *obj = block[z * BLOCK_LINE_NUM + x];
        if (!obj)
            continue;
        int num = obj->GetNumOriginParts();
        for (int j = 0; j < num; j++) {
            cOriginParts *parts = obj->GetOriginPartsPointer(j);
            if (parts->drawSwitch == 1)
                SetOT(parts, obj->GetPartsTagPointer(j));
        }
        obj->Hide();
    }
    cOriginParts::ReturnSObjPrimMemoryScrBlk();
}

void cScroll::Trans()
{
    g_rScr->TransTest();
}

/* Adds what MoveTest() prepared to the drawing chain. */
void cScroll::TransTest()
{
    VEC pos;

    if (Flg_ck(Sys.stopFlag, STOP_SCROLL_DISP))
        return;
    pScrSetWork->scrMdlTransTest();
    copyVec(pos, CamWork.get_pos());
    int camX = (int)(pos[0] / BLOCK_SIZE);
    int camZ = (int)(pos[2] / BLOCK_SIZE);
    int dir = drawDir;
    int side = drawSide;
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int x = scrClipTblOfs[dir][side][i][0] + camX;
        if (x >= BLOCK_LINE_NUM)
            continue;
        if (x < 0)
            continue;
        int z = scrClipTblOfs[dir][side][i][1] + camZ;
        if (z >= BLOCK_LINE_NUM)
            continue;
        if (z < 0)
            continue;
        if (scrClipTblOfs[dir][side][i][0] == CLIP_OFS_NONE && scrClipTblOfs[dir][side][i][1] == CLIP_OFS_NONE)
            continue;
        if (CheckClipData(x, z))
            continue;
        cObjScroll *obj = block[z * BLOCK_LINE_NUM + x];
        if (!obj)
            continue;
        cOriginParts *parts = obj->GetOriginPartsPointer(0);
        if (parts->drawSwitch == 1)
            SetOT(parts, obj->GetPartsTagPointer(0));
        obj->Hide();
    }
    cOriginParts::ReturnSObjPrimMemoryScrBlk();
}

int cScroll::IsDrawPosition(f32 *pos)
{
    int z = (int)(pos[2] / BLOCK_SIZE);
    int x = (int)(pos[0] / BLOCK_SIZE);
    cObjScroll *obj = block[z * BLOCK_LINE_NUM + x];
    int isHidden = 1;
    if (obj)
        isHidden = obj->isClip();
    return isHidden;
}

void cScroll::db_ScrTrans()
{
    Trans_Clipmatrix_set();
    for (int i = 0; i < BLOCK_NUM; i++) {
        if (block[i])
            block[i]->state |= cObj::OBJ_SHOW;
    }
}
