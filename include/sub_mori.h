#ifndef SUB_MORI_H
#define SUB_MORI_H

#include <new>
#include "cMemory.h"
#include "types.h"
#include "vec.h"

class cEnemyHuman;

/* A ring buffer with the last n elements: a new one replaces the oldest. */
template <class T>
class cRingBuffer
{
public:
    cRingBuffer();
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
cRingBuffer<T>::cRingBuffer() : buffer(NULL), num(0), pos(0)
{
}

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
    if (buffer) {
        Memory.set_heapKindCheckFlag(0);
        delete[] buffer;
    }
    buffer = NULL;
    num = 0;
    pos = 0;
}

/* i = 0: the newest element */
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

/* The alignment of a row of images relative to its reference point. */
enum LayoutType
{
    LAYOUT_LEFT = 0,
    LAYOUT_CENTER = 1,
    LAYOUT_RIGHT = 2
};

/* One state of an animated image. */
struct ActionPeace
{
    VEC rect; /* 0x00: x, y, width, height */
    VEC rgba; /* 0x10 */
};

/* An image appears, stays and disappears: the three states and the duration of each. */
struct Action3
{
    ActionPeace start; /* 0x00 */
    ActionPeace wait;  /* 0x20 */
    ActionPeace end;   /* 0x40 */
    f32 startTime;     /* 0x60 */
    f32 waitTime;      /* 0x64 */
    f32 endTime;       /* 0x68 */
};

struct ShakeParam
{
    VEC power;    /* 0x00: strength on each axis */
    VEC damping;  /* 0x10: the power is multiplied by it at every change of direction */
    IVEC interval; /* 0x20: frames between two changes of direction */
    f32 scale;    /* 0x30 */
};

struct Hermite3Data
{
    VEC start;        /* 0x00 */
    VEC end;          /* 0x10 */
    VEC startTangent; /* 0x20 */
    VEC endTangent;   /* 0x30 */
};

/* The current animation of an image and its progress. */
class cActionCtrl
{
public:
    enum ACTION
    {
        ACTION_STOP = 0,     /* followed by ACTION_END */
        ACTION_START = 1,
        ACTION_IN = 2,
        ACTION_WAIT = 3,
        ACTION_OUT = 4,
        ACTION_LOOP_START = 5,
        ACTION_LOOP = 6,
        ACTION_END = 99
    };

    cActionCtrl();
    ~cActionCtrl();
    void setAction(u32 no);
    u32 getAction();
    u32 getPrevAction();
    f32 getFrame();
    f32 getFrameEnable();
    f32 addFrame();
    void clearFrame();

    u32 action;      /* 0x00 */
    u32 prevAction;  /* 0x04 */
    f32 frame;       /* 0x08: frames since the start of the action */
    f32 frameEnable; /* 0x0C: frames since the image appeared or disappeared */
    int pause;       /* 0x10: 1 = the frame counters are paused */
};

/* An archive file that contains several files. */
class cLoadPack
{
public:
    enum
    {
        FILE_NONE = 0xFFFFFFFF
    };
    struct FILE_ENTRY
    {
        u32 offset; /* 0x0 */
        u32 size;   /* 0x4 */
    };
    struct FILE_HEADER
    {
        char mark[4]; /* 0x0: "#fpk" */
        u32 num;      /* 0x4 */
        u32 entry;    /* 0x8: offset of the entry table */
    };

    cLoadPack();
    ~cLoadPack();
    int load(u32 no, bool toRoomHeap);
    void release();
    void *get(u32 no);
    int getFileSize(u32 no);
    int getPackDataNum();

    u32 fileNo;          /* 0x00 */
    bool roomHeap;       /* 0x04: 1 = allocated in the room heap, which is freed as a whole */
    u8 *data;            /* 0x08 */
    FILE_HEADER *header; /* 0x0C */
    FILE_ENTRY *entry;   /* 0x10 */
};

/* An option in a menu: a number or a switch. */
class cSelect
{
public:
    enum KIND
    {
        KIND_INT = 0,
        KIND_SWITCH = 1
    };

    cSelect();
    virtual ~cSelect();
    void init(int min, int max, int step, int value);
    void init(bool on);
    int getInt();
    int getSwitch();
    int add();
    int sub();
    int switching();
    void reset();
    void setLoop(bool on);

    int kind;         /* 0x00: KIND */
    int value;        /* 0x04 */
    int min;          /* 0x08: of a switch: its initial value */
    int max;          /* 0x0C */
    int step;         /* 0x10 */
    int defaultValue; /* 0x14 */
    bool loop;        /* 0x18: 1 = the first value follows the last one */
    /* 0x1C: virtual table */
};

/* The options of a menu. */
class cSelectList
{
public:
    enum
    {
        SELECT_NOW = 0xFFFF, /* for no: the current line */
        SELECT_MAX = 20
    };

    cSelectList();
    virtual ~cSelectList();
    void init(u32 num, u32 now);
    void initSelect_Int(u32 no, int min, int max, int step, int value);
    void initSelect_Switch(u32 no, bool on);
    int getInt(u32 no);
    int getSwitch(u32 no);
    int selectItem(int no);
    int nextItem();
    int prevItem();
    int add(u32 no);
    int sub(u32 no);
    int switching(u32 no);
    void reset(u32 no);
    void resetALL();
    void setLoop(u32 no, bool on);
    void setListLoop(bool on);
    u32 getSelectItem() { return now; }

    cSelect select[SELECT_MAX]; /* 0x000 */
    int num;                    /* 0x280 */
    int now;                    /* 0x284 */
    bool loop;                  /* 0x288: 1 = the first line follows the last one */
    /* 0x28C: virtual table */
};

/* Shakes an image. */
class cShake
{
public:
    enum
    {
        AXIS_MAX = 4
    };

    cShake();
    ~cShake() {}
    void init(f32 *power, f32 *damping, int *interval, f32 scale, u32 axisNum);
    void init(ShakeParam *param, u32 axisNum);
    f32 *shake(f32 *out, bool stop);

    VEC pos;                /* 0x00 */
    VEC dir;                /* 0x10: offset without the scale */
    VEC power;              /* 0x20 */
    int time[AXIS_MAX];     /* 0x30 */
    int minus[AXIS_MAX];    /* 0x40: current direction on each axis */
    VEC damping;            /* 0x50 */
    int interval[AXIS_MAX]; /* 0x60 */
    f32 scale;              /* 0x70 */
    u32 axisNum;            /* 0x74 */
};

/* Loads a file in the background. */
class cLoadAsync
{
public:
    enum
    {
        FILE_NONE = 0xFFFFFFFF
    };

    cLoadAsync();
    ~cLoadAsync();
    int load(u32 no);
    int loading();
    int isEndLoad();
    int isStartLoad();
    void unload();
    void *getDataPtr();
    int getDataSize();
    int getFilecode();

    u32 fileNo;    /* 0x00 */
    int asyncId;   /* 0x04: handle in cADX, -1 = none */
    void *dataPtr; /* 0x08 */
    u32 dataSize;  /* 0x0C */
    int startLoad; /* 0x10 */
    int endLoad;   /* 0x14 */
};

/* A message, and the index of the next one. */
union QUE_ITEM
{
    enum
    {
        CODE_FREE = 0xFFFFFFFF
    };

    void clear()
    {
        code[0] = CODE_FREE;
        code[1] = CODE_FREE;
    }

    struct
    {
        u16 id;      /* 0x0 */
        s8 priority; /* 0x2 */
        u8 next;     /* 0x3 */
        u16 param0;  /* 0x4 */
        u16 param1;  /* 0x6 */
    };
    u32 code[2];
};

/* A priority queue of messages, highest priority first. */
class cQue
{
public:
    enum
    {
        ITEM_MAX = 64,
        ITEM_NONE = 0xFF,
        PRIORITY_TOP = 127
    };

    cQue();
    ~cQue();
    void init();
    int push(u16 id, s8 priority, u16 param0, u16 param1);
    QUE_ITEM pop();
    QUE_ITEM *getQueItem(u16 no);
    int isStackData(u16 id);
    int getRegistNum();

    QUE_ITEM item[ITEM_MAX]; /* 0x000 */
    u8 first;                /* 0x200 */
    int registNum;           /* 0x204 */
};

struct TIME
{
    s8 minute;
    s8 second;
    s8 centisecond;
    s8 field_0x3; /* 0x3: not used */
};

f32 *Hermite3(f32 *out, Hermite3Data *data, f32 rate);
TIME getTime(f32 frame);
int IsArea(f32 x, f32 min, f32 max);
/* Returns one digit of a number, digit 0 = the last one. */
int getDecimal(int number, int digit);
/* Returns whether this digit differs between a and b. */
int IsChangeNumber(int a, int b, u8 digit);
/* Converts world coordinates. Screen: GS coordinates; display: relative to the upper left corner of the screen. */
void WorldToScreen(f32 *world, int *screen);
void WorldToScreen(f32 *world, f32 *screen);
void ScreenToWorld(int *screen, f32 *world);
void DisplayToScreen(int *display, int *screen);
void DisplayToScreen(f32 *display, f32 *screen);
void ScreenToDisplay(int *screen, int *display);
void ScreenToDisplay(f32 *screen, f32 *display);
/* Returns 1 if the point is on the screen. */
int ScreenToDisplay2(f32 *screen, f32 *display);
int WorldToDisplay(f32 *world, f32 *display);
int IsScreenInDisplay(int *screen);
int IsScreenInDisplay(f32 *screen);
/* Returns the height of the joint partsNo above the enemy's position. */
f32 GetEmPartsOffsetY(cEnemyHuman *em, int partsNo);
int EmBasePosToDisplay(cEnemyHuman *em, int partsNo, f32 offsetX, f32 offsetY, f32 *display);
void vRGBAtoU32RGBA(u32 *out, f32 *rgba);
void U32RGBAtovRGBA(f32 *out, u32 rgba);
/* Returns a value from -1 to 1. */
f32 StickValueToFactor(s8 value);
int IsOverGrade(int number, int digit);
/* Places num images of the same size side by side. */
void SetLayoutString(f32 **rect, u32 num, f32 x, f32 y, f32 stepX, f32 stepY, f32 width, f32 height, LayoutType type);
int Layout3Number(f32 *rect0, f32 *rect1, f32 *rect2, f32 x, f32 y, f32 stepX, f32 width, f32 height);
f32 *LimitRect(f32 *rect, f32 *limit);
/* Converts x, y, width, height to left, top, right, bottom, and back. */
f32 *SetRectFVEC(f32 *out, f32 *size);
f32 *SetSizeFVEC(f32 *out, f32 *rect);
/* rate = 1: returns a */
f32 *VectorBlend(f32 *out, f32 *a, f32 *b, f32 rate);
f32 *VectorBlend2(f32 *out, f32 *a, f32 *b, f32 *rate);
f32 FloatBlend(f32 a, f32 b, f32 rate);
f32 *ColorBlend(f32 *out, f32 *a, f32 *b);
void *GetPtrAddOffset(void *ptr, u32 offset);
/* Returns the height of the ground. */
f32 GetMapPosY(f32 *pos);
u32 SetAction_Reverse(cActionCtrl *ctrl, ActionPeace *out, f32 startTime, ActionPeace *start, f32 waitTime, ActionPeace *wait, f32 endTime,
                      ActionPeace *end, bool loop, bool stop);
u32 SetAction_Reverse(cActionCtrl *ctrl, ActionPeace *out, Action3 *action, bool loop, bool stop);
u32 SetAction_Loop(cActionCtrl *ctrl, ActionPeace *out, f32 time, ActionPeace *a, ActionPeace *b);

#endif
