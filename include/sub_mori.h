#ifndef SUB_MORI_H
#define SUB_MORI_H

#include <new>
#include "cMemory.h"
#include "types.h"
#include "vec.h"

class Hermite3Data;
struct ShakeParam;
struct _PLAYER_PARAM;
class cEnemyHuman;
class cIdObject;

/* The last n things that were put in: a new one takes the place of the oldest. */
template <class T>
class cRingBuffer
{
public:
    cRingBuffer() : buffer(0), num(0), pos(0) {}
    virtual ~cRingBuffer();
    void init(u32 n);
    void release();
    T *get(int i);
    void set(const T &x);
    void fill(T &x);

    T *buffer; /* 0x0 */
    int num;   /* 0x4 */
    int pos;   /* 0x8 */
    /* 0xC: virtual table */
};

template <class T>
cRingBuffer<T>::~cRingBuffer()
{
    release();
}

template <class T>
void cRingBuffer<T>::init(u32 n)
{
    release();
    buffer = new (cMemory::HEAP_DEFAULT, 1, "D:/muhon/prog/sub_mori.h", 95) T[n];
    num = n;
    pos = 0;
}

template <class T>
void cRingBuffer<T>::release()
{
    if (buffer)
    {
        Memory.set_heapKindCheckFlag(0);
        delete[] buffer;
    }
    buffer = 0;
    num = 0;
    pos = 0;
}

/* i = 0: the newest one */
template <class T>
T *cRingBuffer<T>::get(int i)
{
    int no = (pos + num - ++i) % num;
    return no < 0 ? &buffer[num - no] : &buffer[no];
}

template <class T>
void cRingBuffer<T>::set(const T &x)
{
    buffer[(pos + num) % num] = x;
    if (++pos >= num)
        pos = 0;
}

template <class T>
void cRingBuffer<T>::fill(T &x)
{
    for (int i = 0; i < num; i++)
        buffer[i] = x;
}

enum LayoutType
{
    LayoutType_0
};

struct ActionPeace
{
    VEC field_0x00; /* 0x000 ? */
    f32 field_0x10; /* 0x010 */
    /* size 0x20 or more */
};

struct Action3
{
    ActionPeace field_0x00; /* 0x000 */
    ActionPeace field_0x20; /* 0x020 */
    ActionPeace field_0x40; /* 0x040 */
    VEC field_0x60;         /* 0x060 ? */
    int field_0x70;         /* 0x070 ? */
    u8 field_0x74[0x3C];    /* 0x074 */
    f32 field_0xb0;         /* 0x0B0 ? */
    u8 field_0xb4[0x7C];    /* 0x0B4 */
    /* size 0x130 or more */
};

struct ShakeParam
{
    VEC field_0x00; /* 0x000 ? */
    f32 field_0x10;     /* 0x010 */
    u8 field_0x14[0xC]; /* 0x014 */
    int field_0x20;     /* 0x020 */
    u8 field_0x24[0xC]; /* 0x024 */
    f32 field_0x30;     /* 0x030 */
    /* size 0x40 or more */
};

class cSelect
{
public:
    cSelect();
    virtual ~cSelect();
    void init(int, int, int, int);
    void init(bool);
    int getInt();
    int getSwitch();
    int add();
    int sub();
    int switching();
    void reset();
    void setLoop(bool);

    int field_0x00; /* 0x000 */
    int field_0x04; /* 0x004 */
    int field_0x08; /* 0x008 */
    int field_0x0c; /* 0x00C */
    int field_0x10; /* 0x010 */
    int field_0x14; /* 0x014 */
    int loop;       /* 0x018 */
    /* 0x01C: virtual table */
    /* size 0x20 */
};

class cSelectList
{
public:
    cSelectList();
    virtual ~cSelectList();
    void init(u32, u32);
    void initSelect_Int(u32, int, int, int, int);
    void initSelect_Switch(u32, bool);
    int getInt(u32);
    int getSwitch(u32);
    int selectItem(int);
    int nextItem();
    int prevItem();
    int add(u32);
    int sub(u32);
    void switching(u32); /* return type ? */
    void reset(u32);
    void resetALL();
    void setLoop(u32, bool);
    void setListLoop(bool);
    int getSelectItem() { return field_0x284; }

    cSelect field_0x00;     /* 0x000 */
    cSelect field_0x20[18]; /* 0x020 */
    u8 field_0x260[0x1C];   /* 0x260 */
    void *field_0x27c;      /* 0x27C ? */
    int field_0x280;        /* 0x280 */
    int field_0x284;        /* 0x284 */
    int listLoop;           /* 0x288 */
    /* 0x28C: virtual table */
    /* size 0x290 */
};

class cActionCtrl
{
public:
    cActionCtrl();
    ~cActionCtrl();
    void setAction(u32);
    int getAction();
    int getPrevAction();
    f32 getFrame();
    f32 getFrameEnable();
    f32 addFrame();
    void clearFrame();

    cIdObject *field_0x00; /* 0x000 */
    cIdObject *field_0x04; /* 0x004 */
    f32 frame;             /* 0x008 */
    f32 frameEnable;       /* 0x00C */
    int field_0x10;        /* 0x010 */
    int field_0x14;        /* 0x014 */
    int field_0x18;        /* 0x018 */
    f32 field_0x1c;        /* 0x01C ? */
    /* size 0x20 or more */
};

class cLoadPack
{
public:
    cLoadPack();
    ~cLoadPack();
    int load(u32, bool);
    void release();
    _PLAYER_PARAM *get(u32);
    int getFileSize(u32);
    int getPackDataNum();

    int field_0x00;            /* 0x000 ? */
    int field_0x04;            /* 0x004 */
    _PLAYER_PARAM *field_0x08; /* 0x008 */
    void *field_0x0c;          /* 0x00C */
    _PLAYER_PARAM *field_0x10; /* 0x010 ? */
    /* size 0x14 or more */
};

class cShake
{
public:
    cShake();
    void init(f32 *, f32 *, int *, f32, u32);
    void init(ShakeParam *, u32);
    cShake *shake(f32 *, bool);

    VEC field_0x00;    /* 0x000 ? */
    f32 field_0x10;    /* 0x010 */
    int field_0x14[3]; /* 0x014 ? */
    f32 field_0x20[4]; /* 0x020 */
    int field_0x30;    /* 0x030 ? */
    int field_0x34[3]; /* 0x034 ? */
    int field_0x40;    /* 0x040 */
    int field_0x44;    /* 0x044 ? */
    int field_0x48;    /* 0x048 ? */
    int field_0x4c;    /* 0x04C ? */
    f32 field_0x50[4]; /* 0x050 */
    int field_0x60;    /* 0x060 */
    int field_0x64[3]; /* 0x064 ? */
    f32 field_0x70;    /* 0x070 */
    int field_0x74;    /* 0x074 */
    /* size 0x80 or more */
};

class cLoadAsync
{
public:
    cLoadAsync();
    ~cLoadAsync();
    int load(u32);
    int loading();
    int isEndLoad();
    int isStartLoad();
    void unload();
    int getDataPtr();
    int getDataSize();
    int getFilecode();

    int field_0x00; /* 0x000 ? */
    int field_0x04; /* 0x004 */
    void *dataPtr;  /* 0x008 */
    u32 dataSize;   /* 0x00C */
    int startLoad;  /* 0x010 */
    int endLoad;    /* 0x014 */
    /* size 0x18 or more */
};

class cQue
{
public:
    cQue();
    ~cQue();
    void init();
    int push(u16, s8, u16, u16);
    int pop();
    cQue *getQueItem(u16);
    int isStackData(u16);
    int getRegistNum();

    int field_0x00;      /* 0x000 ? */
    u16 field_0x04;      /* 0x004 ? */
    u16 field_0x06;      /* 0x006 ? */
    int field_0x08;      /* 0x008 */
    u8 field_0x0c[496];  /* 0x00C ?: 62 of 0x8 bytes, int first in each */
    u8 field_0x1fc[0x4]; /* 0x1FC */
    u8 field_0x200;      /* 0x200 */
    u8 field_0x201[0x3]; /* 0x201 */
    int registNum;       /* 0x204 */
    /* size 0x208 or more */
};

int Hermite3(f32 *, Hermite3Data *, f32);
int getTime(f32);
int IsArea(f32, f32, f32);
int getDecimal(int, int);
int IsChangeNumber(int, int, u8);
void WorldToScreen(f32 *, int *);
void WorldToScreen(f32 *, f32 *);
void ScreenToWorld(int *, f32 *);
void DisplayToScreen(int *, int *);
void DisplayToScreen(f32 *, f32 *);
void ScreenToDisplay(int *, int *);
void ScreenToDisplay(f32 *, f32 *);
int ScreenToDisplay2(f32 *, f32 *);
int WorldToDisplay(f32 *, f32 *);
int IsScreenInDisplay(int *);
int IsScreenInDisplay(f32 *);
f32 GetEmPartsOffsetY(cEnemyHuman *, int);
int EmBasePosToDisplay(cEnemyHuman *, int, f32, f32, f32 *);
void vRGBAtoU32RGBA(u32 *, f32 *);
void U32RGBAtovRGBA(f32 *, u32);
f32 StickValueToFactor(s8);
int IsOverGrade(int, int);
void SetLayoutString(f32 **, u32, f32, f32, f32, f32, f32, f32, LayoutType);
int Layout3Number(f32 *, f32 *, f32 *, f32, f32, f32, f32, f32);
void LimitRect(f32 *, f32 *);
int SetRectFVEC(f32 *, f32 *);
int SetSizeFVEC(f32 *, f32 *);
int VectorBlend(f32 *, f32 *, f32 *, f32);
int VectorBlend2(f32 *, f32 *, f32 *, f32 *);
f32 FloatBlend(f32, f32, f32);
int ColorBlend(f32 *, f32 *, f32 *);
void *GetPtrAddOffset(void *ptr, u32 offset);
f32 GetMapPosY(f32 *);
int SetAction_Reverse(cActionCtrl *, ActionPeace *, f32, ActionPeace *, f32, ActionPeace *, f32, ActionPeace *, bool, bool);
int SetAction_Reverse(cActionCtrl *, ActionPeace *, Action3 *, bool, bool);
void SetAction_Loop(cActionCtrl *, ActionPeace *, f32, ActionPeace *, ActionPeace *);

#endif
