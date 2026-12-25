#ifndef CMEMORY_H
#define CMEMORY_H

#include <new>
#include "types.h"

/* The heaps of the game. They follow each other behind the program; their sizes are different for the stages and for
   the menus. The default heap at the end of the memory is Sony's (sceHiMem). */
class cMemory
{
public:
    enum HEAP_KIND
    {
        HEAP_ROOM = 0, /* data loaded by a room or a menu; freed as a whole */
        HEAP_TEXTURE = 1,
        HEAP_MOTION = 2, /* motions and sequences (cObjLoad) */
        HEAP_PARTS = 3, /* cParts, in blocks of equal size */
        HEAP_ENEMY = 4, /* the same for cEnemy objects */
        HEAP_ENEMY_WEAPON = 5, /* the same for their weapons */
        HEAP_PLAYER = 6, /* the players, with their weapons and cloth */
        HEAP_EM_PLAYER = 7, /* the same for player characters that appear as an enemy or an ally */
        HEAP_EFFECT = 8,
        HEAP_SOUND = 9, /* the headers and tables of the sound banks (cSndSE) */
        HEAP_MOVIE = 10,
        HEAP_11 = 11, /* this and the next heap are not used */
        HEAP_12 = 12,
        HEAP_USER_NUM = 13, /* the heaps before this one follow each other in memory */
        HEAP_FIXED = 13, /* at a fixed address, below the default heap */
        HEAP_DEFAULT = 14, /* what the plain operators new and delete use */
        HEAP_NUM = 15,
        HEAP_MAX = 0x7fffffff
    };

    /* in front of each allocated block */
    struct MEMORY_HEADER
    {
        MEMORY_HEADER *next; /* 0x00: 0 = this block is free */
        MEMORY_HEADER *prev; /* 0x04 */
        HEAP_KIND kind; /* 0x08 */
        u8 field_0x0c[0xC]; /* 0x0C: not used, GUESS: once size, file and line, which chainMemoryList() still takes as arguments */
        u8 no; /* 0x18 */
        u8 field_0x19[0x67]; /* 0x19: not used */
        /* size 0x80 */
    };

    struct MEMORY_WORK
    {
        u8 *start; /* 0x00 */
        u8 *now; /* 0x04: address of the next block */
        u32 size; /* 0x08 */
        MEMORY_HEADER list; /* 0x0C: list of the allocated blocks */
        /* size 0x8C */
    };

    cMemory();
    virtual ~cMemory();
    void initMemory();
    void *allocHeap(u32 size, HEAP_KIND kind, u32 no, int align, const char *file, int line);
    void chainMemoryList(MEMORY_WORK *work, u32 size, u32 no, HEAP_KIND kind, const char *file, int line, u32 count);
    void freeHeap(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line);
    void freeHeapKindCheck(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line);
    void set_heapKindCheckFlag(u32 flag);
    void setupUserHeapAllExceptFixedArea();
    void resetUserHeap(HEAP_KIND kind, u32 clear);
    u32 getHeapRest(HEAP_KIND kind);
    void setupRoomHeap(int room);
    void setupIdHeap();
    void memorySizeOverCheck();

    MEMORY_WORK work[HEAP_NUM]; /* 0x000 */
    u32 heap_size[HEAP_NUM]; /* 0x834 */
    int initialized; /* 0x870 */
    u32 heap_kind_check; /* 0x874: 0 = freeHeap() takes the heap from the block itself */
    u32 program_size; /* 0x878 */
    u32 program_rest; /* 0x87C: free bytes behind the program */
    u32 stack_size; /* 0x880 */
    u32 other_size; /* 0x884 */
    u32 total_size; /* 0x888 */
    u32 heap_total_size; /* 0x88C */
    u8 field_0x890[4]; /* 0x890: not used */
    int field_0x894; /* 0x894: only set to 0 */
    int field_0x898; /* 0x898: only set to 0 */
    /* 0x89C: virtual table */
    /* size 0x8A0 */
};

extern cMemory Memory;

/* Asks freeHeapKindCheck() whether the block belongs to the heap, then deletes it; that function is empty in this version. */
#define DELETE_CHECKED(p, kind, line)                            \
    {                                                            \
        Memory.set_heapKindCheckFlag(1);                         \
        Memory.freeHeapKindCheck(p, kind, 0, SOURCE_FILE, line); \
        Memory.set_heapKindCheckFlag(0);                         \
        delete p;                                                \
    }

void *operator new(u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);
void *operator new[](u32 size, cMemory::HEAP_KIND kind, u32 no, const char *file, int line);

#endif
