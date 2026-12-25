/* Writes screenshots to a file on the developers' PC. */
#include "cCaptureManager.h"
#include "global.h"
#include "libgs.h"
#include "stdio.h"
#include "sub_debug.h"
#include "trans.h"

enum
{
    CAPTURE_WIDTH = 512,
    CAPTURE_HEIGHT = 224, /* of one field */
    CAPTURE_NAME_SIZE = 64
};

/* The header of a Windows image file (BMP). Its numbers are not aligned, so they are written as bytes, the lowest one
   first. */
struct BMP_HEADER
{
    u8 type[2];
    u8 fileSize[4];
    u8 reserved[4];
    u8 dataOffset[4];
    u8 infoSize[4]; /* of the header from here on */
    u8 width[4];
    u8 height[4];
    u8 planes[2];
    u8 bitCount[2];
    u8 compression[4];
    u8 imageSize[4];
    u8 xPelsPerMeter[4];
    u8 yPelsPerMeter[4];
    u8 colorUsed[4];
    u8 colorImportant[4];
};

#define BYTES_2(x) { (x) & 0xFF, (x) >> 8 & 0xFF }
#define BYTES_4(x) { (x) & 0xFF, (x) >> 8 & 0xFF, (x) >> 16 & 0xFF, (x) >> 24 & 0xFF }

/* A pixel of the file */
struct BMP_COLOR
{
    u8 b;
    u8 g;
    u8 r;
};

enum
{
    BMP_INFO_SIZE = 40,   /* the header from infoSize on */
    PELS_PER_METER = 3780 /* 96 per inch */
};

struct BMP_FIELD
{
    BMP_HEADER header;
    BMP_COLOR color[CAPTURE_HEIGHT][CAPTURE_WIDTH];
};

struct BMP_FRAME
{
    BMP_HEADER header;
    BMP_COLOR color[CAPTURE_HEIGHT * 2][CAPTURE_WIDTH];
};

/* Memory that only the developers' machine has. */
#define CAPTURE_IMAGE ((u8 *)0x2000000)
#define CAPTURE_FRAME ((BMP_FRAME *)0x2100000)
#define CAPTURE_FIELD ((BMP_FIELD *)0x2200000)

cCaptureManager CaptureManager;

BMP_HEADER BmpHeaderField = {
    { 'B', 'M' },
    BYTES_4(sizeof(BMP_FIELD)),
    { 0, 0, 0, 0 },
    BYTES_4(sizeof(BMP_HEADER)),
    BYTES_4(BMP_INFO_SIZE),
    BYTES_4(CAPTURE_WIDTH),
    BYTES_4(CAPTURE_HEIGHT),
    BYTES_2(1),
    BYTES_2(sizeof(BMP_COLOR) * 8),
    BYTES_4(0),
    BYTES_4(CAPTURE_WIDTH * CAPTURE_HEIGHT * sizeof(BMP_COLOR)),
    BYTES_4(PELS_PER_METER),
    BYTES_4(PELS_PER_METER),
    BYTES_4(0),
    BYTES_4(0)
};
BMP_HEADER BmpHeaderFrame = {
    { 'B', 'M' },
    BYTES_4(sizeof(BMP_FRAME)),
    { 0, 0, 0, 0 },
    BYTES_4(sizeof(BMP_HEADER)),
    BYTES_4(BMP_INFO_SIZE),
    BYTES_4(CAPTURE_WIDTH),
    BYTES_4(CAPTURE_HEIGHT * 2),
    BYTES_2(1),
    BYTES_2(sizeof(BMP_COLOR) * 8),
    BYTES_4(0),
    BYTES_4(CAPTURE_WIDTH * CAPTURE_HEIGHT * 2 * sizeof(BMP_COLOR)),
    BYTES_4(PELS_PER_METER),
    BYTES_4(PELS_PER_METER),
    BYTES_4(0),
    BYTES_4(0)
};

cCaptureManager::cCaptureManager()
{
}

cCaptureManager::~cCaptureManager()
{
}

void cCaptureManager::init()
{
    state = CAPMAN_IDLE;
    request = 0;
}

void cCaptureManager::main()
{
    switch (state) {
    case CAPMAN_IDLE:
        if (request == 1) {
            SlowStopFlagSet(1);
            state = CAPMAN_STOP;
            request = 0;
        }
        break;
    case CAPMAN_STOP:
        state = CAPMAN_EVEN;
        break;
    case CAPMAN_EVEN:
        if (oddEven == 1) {
            capture1();
            capture2(CAPMAN_FIELD_EVEN);
            state = CAPMAN_ODD;
        }
        break;
    case CAPMAN_ODD:
        if (oddEven == 0) {
            capture1();
            capture2(CAPMAN_FIELD_ODD);
            state = CAPMAN_END;
        }
        break;
    case CAPMAN_END:
        SlowStopFlagSet(0);
        state = CAPMAN_IDLE;
        break;
    }
}

void cCaptureManager::release()
{
}

void cCaptureManager::capture()
{
    request = 1;
}

int cCaptureManager::isCapturing()
{
    return state != CAPMAN_IDLE;
}

void cCaptureManager::capture1()
{
    SYSTEM_WORK *sys = &Sys;
    char name[CAPTURE_NAME_SIZE];
    u8 *from = CAPTURE_IMAGE;

    StoreImage(CAPTURE_IMAGE, sys->draw1Now->frame1.FBP * 32, CAPTURE_WIDTH / 64, SCE_GS_PSMCT32, 0, 0, CAPTURE_WIDTH, CAPTURE_HEIGHT);
    CAPTURE_FIELD->header = BmpHeaderField;
    /* The rows of the file go from the bottom to the top. */
    BMP_COLOR *line = CAPTURE_FIELD->color[CAPTURE_HEIGHT];
    for (u32 y = 0; y < CAPTURE_HEIGHT; y++) {
        line -= CAPTURE_WIDTH;
        BMP_COLOR *to = line;
        for (u32 x = 0; x < CAPTURE_WIDTH; x++) {
            to->r = *from++;
            to->g = *from++;
            to->b = *from++;
            from++;
            to++;
        }
    }
    if (oddEven == 0)
        sceSnprintf(name, CAPTURE_NAME_SIZE, "d:/muhon/capture/oddEven/even/%08d.bmp", sys->frame);
    else
        sceSnprintf(name, CAPTURE_NAME_SIZE, "d:/muhon/capture/oddEven/odd/%08d.bmp", sys->frame);
    Save_file(name, (u8 *)CAPTURE_FIELD, sizeof(BMP_FIELD));
}

/* Puts a field into every second line of the whole frame, from the bottom up as in a bmp file; the odd one, the second,
   also saves the file. */
void cCaptureManager::capture2(CAPMAN_FIELD field)
{
    SYSTEM_WORK *sys = &Sys;
    char name[CAPTURE_NAME_SIZE];
    char unusedName[48]; /* not used */
    u8 *from = CAPTURE_IMAGE;
    BMP_COLOR *line;

    StoreImage(CAPTURE_IMAGE, sys->draw1Now->frame1.FBP * 32, CAPTURE_WIDTH / 64, SCE_GS_PSMCT32, 0, 0, CAPTURE_WIDTH, CAPTURE_HEIGHT);
    if (field == CAPMAN_FIELD_EVEN) {
        line = CAPTURE_FRAME->color[CAPTURE_HEIGHT * 2 - 2];
        for (u32 y = 0; y < CAPTURE_HEIGHT; y++) {
            BMP_COLOR *to = line;
            for (u32 x = 0; x < CAPTURE_WIDTH; x++) {
                to->r = *from++;
                to->g = *from++;
                to->b = *from++;
                from++;
                to++;
            }
            line -= CAPTURE_WIDTH * 2;
        }
    } else {
        CAPTURE_FRAME->header = BmpHeaderFrame;
        line = CAPTURE_FRAME->color[CAPTURE_HEIGHT * 2 - 1];
        for (u32 y = 0; y < CAPTURE_HEIGHT; y++) {
            BMP_COLOR *to = line;
            for (u32 x = 0; x < CAPTURE_WIDTH; x++) {
                to->r = *from++;
                to->g = *from++;
                to->b = *from++;
                from++;
                to++;
            }
            line -= CAPTURE_WIDTH * 2;
        }
        sceSnprintf(name, CAPTURE_NAME_SIZE, "d:/muhon/capture/combined/%08d.bmp", sys->frame / 2 - 1);
        Save_file(name, (u8 *)CAPTURE_FRAME, sizeof(BMP_FRAME));
    }
}
