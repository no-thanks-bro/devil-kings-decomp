/* What the samples share: basic types, and the few globals and classes that several of them use.
   Members that no sample touches stand as numbered stretches of bytes. */
#ifndef SAMPLE_H
#define SAMPLE_H

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long u64;
typedef float f32;

typedef f32 VEC[4] __attribute__((aligned(16)));

#ifdef __cplusplus

class cMemory
{
public:
    enum HEAP_KIND
    {
        HEAP_0 = 0,
        HEAP_14 = 14,
        HEAP_MAX = 0x7fffffff
    };
    void freeHeap(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line);
    void freeHeapKindCheck(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line);
    void set_heapKindCheckFlag(u32 on);
    void resetUserHeap(HEAP_KIND kind, u32 no);
};
extern cMemory Memory;

void *operator new(u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);
void *operator new[](u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);

struct SYSTEM_WORK
{
    u8 field_0x000[0xAC];
    u32 bufferNo; /* 0x0AC */
    u8 field_0x0B0[0xB54 - 0xB0];
    u32 flag[5];     /* 0xB54 */
    u32 stopFlag[2]; /* 0xB68 */
};
extern SYSTEM_WORK Sys;

/* Bit 0 is the highest bit of the first word. */
inline void Flg_on(u32 *flag, u32 no) { flag[no >> 5] |= 0x80000000 >> (no & 31); }
inline void Flg_off(u32 *flag, u32 no) { flag[no >> 5] &= ~(0x80000000 >> (no & 31)); }
inline u32 Flg_ck(u32 *flag, u32 no) { return flag[no >> 5] & (0x80000000 >> (no & 31)); }

struct SCR_SET_WORK
{
    u8 field_0x000[0x470];
    void *obj[0x1A3]; /* 0x470 */
    f32 clipDist;     /* 0xAFC */
};
extern SCR_SET_WORK *pScrSetWork;

class cIdObject;
class cIdPoly4F;
class cIdDrawManager
{
public:
    cIdPoly4F *ReqIdPoly4F();
    void ReturnIdObject(cIdObject *obj);
};
extern cIdDrawManager *grIdDrawManager;

class cActionCtrl
{
public:
    void setAction(u32 no);
    u32 getAction();
    f32 getFrame();
    u8 field_0x00[0x14];
};

#endif /* __cplusplus */

#endif
