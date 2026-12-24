//@ load__7cLoadIDUi release__9cLoadPack pauseStream__4cADXQ24cADX12ADXT_CHANNELUi
//@ addCalibrateALL__11cDrawNumberPfT1 moveMotion__8cMotion2 copy__7cStringPCc
#include "sample.h"

void *FileReadAlloc(int fileNo, cMemory::HEAP_KIND kind, u32 *size);

class cLoadID
{
public:
    int load(u32 no);
    void unload();
    void set(void *data);

    u8 field_0x000[0x184];
    int loaded; /* 0x184 */
    void *data; /* 0x188 */
    u8 field_0x18C[0x14];
    u32 fileNo; /* 0x1A0 */
};

int cLoadID::load(u32 no)
{
    unload();
    data = FileReadAlloc(no, cMemory::HEAP_14, 0);
    if (!data)
        return 0;
    set(data);
    loaded = 1;
    fileNo = no + 1;
    return 1;
}

class cLoadPack
{
public:
    void release();

    u32 fileNo;  /* 0x00 */
    u32 inUser;  /* 0x04 */
    void *data;  /* 0x08 */
    u32 size;    /* 0x0C */
    u32 fileNum; /* 0x10 */
};

void cLoadPack::release()
{
    if (inUser == 1) {
        if (data)
            Memory.resetUserHeap(cMemory::HEAP_0, 1);
    } else if (data) {
        Memory.freeHeap(data, cMemory::HEAP_14, 0, "D:/muhon/prog/sub_mori.cpp", 236);
    }
    fileNo = 0xFFFFFFFF;
    inUser = 0;
    data = 0;
    size = 0;
    fileNum = 0;
}

struct ADXT;
extern "C" void ADXT_Pause(ADXT *adxt, int on);

class cADX
{
public:
    enum ADXT_CHANNEL
    {
        CHANNEL_NUM = 4,
        CHANNEL_MAX = 0x7fffffff
    };
    struct CHANNEL_WORK
    {
        ADXT *adxt;
        u8 field_0x00004[0x3DA0C];
    };
    int isAlive(ADXT_CHANNEL no);
    void pauseStream(ADXT_CHANNEL no, u32 on);

    CHANNEL_WORK channel[CHANNEL_NUM];
};

void cADX::pauseStream(ADXT_CHANNEL no, u32 on)
{
    CHANNEL_WORK *work = &channel[no];
    if (isAlive(no)) {
        if (on == 1)
            ADXT_Pause(work->adxt, 1);
        else
            ADXT_Pause(work->adxt, 0);
    }
}

class cDrawNumber
{
public:
    void addCalibrate(u32 no, f32 *pos, f32 *size);
    void addCalibrateALL(f32 *pos, f32 *size);

    u8 field_0x00[0x50];
    u32 num; /* 0x50 */
};

void cDrawNumber::addCalibrateALL(f32 *pos, f32 *size)
{
    for (u32 i = 0; i < num; i++)
        addCalibrate(i, pos, size);
}

enum MOTION_HALF
{
    HALF_LOWER = 0,
    HALF_UPPER = 1
};

class cMotion2
{
public:
    enum
    {
        FLAG_REVERSE = 2
    };
    int moveMotion_normal(MOTION_HALF half);
    int moveMotion_reverse(MOTION_HALF half);
    int moveMotion();

    u8 field_0x00[0xE8];
    u32 flag; /* 0xE8 */
};

int cMotion2::moveMotion()
{
    int end;
    if (!(flag & FLAG_REVERSE))
        end = moveMotion_normal(HALF_LOWER);
    else
        end = moveMotion_reverse(HALF_LOWER);
    if (!(flag & FLAG_REVERSE))
        moveMotion_normal(HALF_UPPER);
    else
        moveMotion_reverse(HALF_UPPER);
    return end;
}

extern "C" {
u32 strlen(const char *text);
char *strcpy(char *dst, const char *src);
}

class cString
{
public:
    void copy(const char *text);

    int field_0x00;
    char *text; /* 0x04 */
};

void cString::copy(const char *src)
{
    char *buffer = new char[strlen(src) + 1];
    strcpy(buffer, src);
    text = buffer;
}
