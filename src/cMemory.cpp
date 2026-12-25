/* The heaps of the game: where each one lies, and their pieces. */
#include "cMemory.h"
#include "cDebug.h"
#include "cEffSys.h"
#include "cObj.h"
#include "cEmCtrl.h"
#include "cselib.h"
#include "himem.h"
#include "libc.h"

#define MB(size) Debug.ftoa((size) / (1024.0f * 1024.0f), 0, 1, 3)

enum
{
    MEMORY_SIZE = 0x2000000,
    DEFAULT_HEAP_TOP = 0x1D02000, /* the default heap starts here minus the size of the stack, which lies behind the heap */
    FIXED_HEAP_SIZE = 0x258000,
    DEFAULT_HEAP_SIZE = 0x2EE000,
    /* the sizes of the blocks in the heaps with blocks of one size, including their header */
    PARTS_PITCH = 0x290,
    ENEMY_PITCH = 0x990,
    ENEMY_WEAPON_PITCH = 0x7C0
};

/* set by the linker: the end of the program, and sizes stored as addresses */
extern "C" {
extern char _end[];
extern char _heap_size[];
extern char _stack_size[];
}

static u32 alloc_count = 0;

cMemory::cMemory()
{
    int i;

    heap_kind_check = 1;
    program_size = (u32)_end;
    program_rest = (u32)_heap_size;
    stack_size = (u32)_stack_size;
    other_size += 0x2C000;
    initialized = 0;
    for (i = 0; i < HEAP_NUM; i++)
        heap_size[i] = 0;
    heap_size[HEAP_FIXED] = FIXED_HEAP_SIZE;
    heap_size[HEAP_DEFAULT] = DEFAULT_HEAP_SIZE;
    field_0x894 = 0;
    field_0x898 = 0;
}

cMemory::~cMemory()
{
}

void cMemory::initMemory()
{
    work[HEAP_DEFAULT].start = work[HEAP_DEFAULT].now = (u8 *)(DEFAULT_HEAP_TOP - stack_size);
    work[HEAP_DEFAULT].size = DEFAULT_HEAP_SIZE;
    work[HEAP_DEFAULT].list.next = work[HEAP_DEFAULT].list.prev = 0;
    sceHiMemInit(work[HEAP_DEFAULT].start, work[HEAP_DEFAULT].size);
    work[HEAP_FIXED].start = work[HEAP_FIXED].now = work[HEAP_DEFAULT].start - FIXED_HEAP_SIZE;
    work[HEAP_FIXED].size = FIXED_HEAP_SIZE;
    work[HEAP_FIXED].list.next = work[HEAP_FIXED].list.prev = 0;
    memset(work[HEAP_FIXED].start, 0, work[HEAP_FIXED].size);
    setupUserHeapAllExceptFixedArea();
    initialized = 1;
}

/* Reserves a block and returns the address behind its header. Most heaps only grow until they are emptied as a whole,
   and their blocks are not cleared; three heaps have blocks of one size, which can be used again. It does not check
   whether there is enough space. */
void *cMemory::allocHeap(u32 size, HEAP_KIND kind, u32 no, int align, const char *file, int line)
{
    MEMORY_WORK *heap;
    MEMORY_HEADER *head;
    u8 *ptr;
    u32 pitch;

    if (!initialized)
        initMemory();
    heap = &work[kind];
    ptr = 0;
    switch (kind) {
    case HEAP_ROOM:
    case HEAP_TEXTURE:
    case HEAP_MOTION:
    case HEAP_PLAYER:
    case HEAP_EM_PLAYER:
    case HEAP_EFFECT:
    case HEAP_SOUND:
    case HEAP_MOVIE:
    case HEAP_11:
    case HEAP_12:
    case HEAP_FIXED:
        heap->now = (u8 *)ALIGN(heap->now, align);
        ptr = heap->now + sizeof(MEMORY_HEADER);
        chainMemoryList(heap, size, no, kind, file, line, alloc_count);
        heap->now = heap->now + size + sizeof(MEMORY_HEADER);
        break;
    /* three heaps with blocks of one size: they differ only in that size */
    case HEAP_PARTS:
        pitch = PARTS_PITCH;
        goto pieces;
    case HEAP_ENEMY:
        pitch = ENEMY_PITCH;
        goto pieces;
    case HEAP_ENEMY_WEAPON:
        pitch = ENEMY_WEAPON_PITCH;
    pieces:
        /* The first free block. */
        head = (MEMORY_HEADER *)heap->start;
        while (head->next)
            head = (MEMORY_HEADER *)((u8 *)head + pitch);
        memset(head, 0, size + sizeof(MEMORY_HEADER));
        ptr = (u8 *)head + sizeof(MEMORY_HEADER);
        heap->now = (u8 *)head;
        chainMemoryList(heap, size, no, kind, file, line, alloc_count);
        break;
    case HEAP_DEFAULT:
        heap->now = (u8 *)sceHiMemAlign(align, size + sizeof(MEMORY_HEADER));
        memset(heap->now, 0, size + sizeof(MEMORY_HEADER));
        chainMemoryList(heap, size, no, kind, file, line, alloc_count);
        ptr = heap->now + sizeof(MEMORY_HEADER);
        break;
    }
    alloc_count++;
    return ptr;
}

void cMemory::chainMemoryList(MEMORY_WORK *heap, u32 size, u32 no, HEAP_KIND kind, const char *file, int line, u32 count)
{
    MEMORY_HEADER *head = (MEMORY_HEADER *)heap->now;

    head->kind = kind;
    head->no = no;
    if (heap->list.next == 0) {
        heap->list.next = head;
        heap->list.prev = head;
        head->prev = head->next = &heap->list;
    } else {
        head->next = heap->list.next;
        heap->list.next = head;
        head->prev = head->next->prev;
        head->next->prev = head;
    }
}

/* Frees one block; in most heaps this does nothing, they are only emptied as a whole. Without heap_kind_check the kind comes
   from the block itself. */
void cMemory::freeHeap(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line)
{
    if (ptr) {
        MEMORY_HEADER *head = (MEMORY_HEADER *)((u8 *)ptr - sizeof(MEMORY_HEADER));
        if (!heap_kind_check)
            kind = head->kind;
        switch (kind) {
        case HEAP_ROOM:
        case HEAP_TEXTURE:
        case HEAP_MOTION:
        case HEAP_PLAYER:
        case HEAP_EM_PLAYER:
        case HEAP_EFFECT:
        case HEAP_SOUND:
        case HEAP_MOVIE:
        case HEAP_11:
        case HEAP_12:
        case HEAP_FIXED:
            break;
        case HEAP_PARTS:
        case HEAP_ENEMY:
        case HEAP_ENEMY_WEAPON:
            head->prev->next = head->next;
            head->next->prev = head->prev;
            head->next = head->prev = 0;
            break;
        case HEAP_DEFAULT:
            head->prev->next = head->next;
            head->next->prev = head->prev;
            head->next = head->prev = 0;
            sceHiMemFree(head);
            break;
        }
    }
}

void cMemory::freeHeapKindCheck(void *ptr, HEAP_KIND kind, u32 no, const char *file, int line)
{
}

void cMemory::set_heapKindCheckFlag(u32 flag)
{
    heap_kind_check = flag;
}

void cMemory::setupUserHeapAllExceptFixedArea()
{
    int i;
    u32 start;

    start = program_size;
    start += program_rest;
    start = ALIGN(start, 0x80);
    work[0].start = work[0].now = (u8 *)start;
    work[0].size = heap_size[0];
    work[0].list.next = work[0].list.prev = 0;
    memset(work[0].start, 0, work[0].size);
    for (i = 1; i < HEAP_USER_NUM; i++) {
        work[i].start = work[i].now = work[i - 1].start + work[i - 1].size;
        work[i].size = heap_size[i];
        work[i].list.next = work[i].list.prev = 0;
        memset(work[i].start, 0, work[i].size);
    }
}

void cMemory::resetUserHeap(HEAP_KIND kind, u32 clear)
{
    work[kind].now = work[kind].start;
    work[kind].list.next = work[kind].list.prev = 0;
    if (clear & 1)
        memset(work[kind].start, 0, work[kind].size);
}

u32 cMemory::getHeapRest(HEAP_KIND kind)
{
    MEMORY_WORK *heap = &work[kind];
    u32 rest = 0;
    u32 pitch;
    u8 *head;

    switch (kind) {
    case HEAP_ROOM:
    case HEAP_TEXTURE:
    case HEAP_MOTION:
    case HEAP_PLAYER:
    case HEAP_EM_PLAYER:
    case HEAP_EFFECT:
    case HEAP_SOUND:
    case HEAP_MOVIE:
    case HEAP_11:
    case HEAP_12:
    case HEAP_FIXED:
        rest = heap->size - (heap->now - heap->start);
        break;
    /* three heaps with blocks of one size: they differ only in that size */
    case HEAP_PARTS:
        pitch = PARTS_PITCH;
        goto pieces;
    case HEAP_ENEMY:
        pitch = ENEMY_PITCH;
        goto pieces;
    case HEAP_ENEMY_WEAPON:
        pitch = ENEMY_WEAPON_PITCH;
    pieces:
        for (head = heap->start; head + pitch < heap->start + heap->size; head += pitch) {
            if (((MEMORY_HEADER *)head)->next == 0)
                rest += pitch;
        }
        break;
    case HEAP_DEFAULT:
        sceHiMemGetNousedSize(&rest);
        break;
    }
    return rest;
}

void cMemory::setupRoomHeap(int room)
{
    heap_size[HEAP_ROOM] = 0x700000;
    heap_size[HEAP_TEXTURE] = 0x2FA800;
    heap_size[HEAP_MOTION] = 0x4E2000;
    heap_size[HEAP_PARTS] = 0x196510;
    heap_size[HEAP_ENEMY] = 0x32340;
    heap_size[HEAP_ENEMY_WEAPON] = 0x3E7C0;
    heap_size[HEAP_PLAYER] = 0xC800;
    heap_size[HEAP_EM_PLAYER] = 0x25800;
    heap_size[HEAP_EFFECT] = effect_sys.getWorkSize() + 0x25800;
    heap_size[HEAP_SOUND] = 0x25800;
    heap_size[HEAP_MOVIE] = 0;
    heap_size[HEAP_11] = 0;
    heap_size[HEAP_12] = 0x32000;
    setupUserHeapAllExceptFixedArea();
}

void cMemory::setupIdHeap()
{
    int i;

    for (i = 0; i < HEAP_USER_NUM; i++)
        heap_size[i] = 0;
    heap_size[HEAP_ROOM] = 0x500000;
    heap_size[HEAP_TEXTURE] = 0;
    heap_size[HEAP_MOTION] = 0;
    heap_size[HEAP_PARTS] = 0x196510;
    heap_size[HEAP_ENEMY] = 0;
    heap_size[HEAP_ENEMY_WEAPON] = 0;
    heap_size[HEAP_PLAYER] = 0;
    heap_size[HEAP_EM_PLAYER] = 0;
    heap_size[HEAP_EFFECT] = effect_sys.getWorkSize();
    heap_size[HEAP_SOUND] = 0x25800;
    heap_size[HEAP_MOVIE] = 0x800000;
    heap_size[HEAP_11] = 0;
    heap_size[HEAP_12] = 0x200000;
    setupUserHeapAllExceptFixedArea();
}

void cMemory::memorySizeOverCheck()
{
    int i;
    int other;

    total_size = 0;
    heap_total_size = 0;
    scePrintf("========================================\n");
    scePrintf("PROGRAM SIZE           : [%dbytes(%sMB)]\n", program_size, MB(program_size));
    total_size += program_size;
    scePrintf("STACK SIZE             : [%dbytes(%sMB)]\n", stack_size, MB(stack_size));
    total_size += stack_size;
    other = program_rest + other_size;
    scePrintf("OTHER REQUESTED SIZE   : [%dbytes(%sMB)]\n", other, MB(other));
    total_size += other;
    for (i = 0; i < HEAP_NUM; i++)
        heap_total_size += work[i].size;
    scePrintf("USER DEFINED HEAP SIZE : [%dbytes(%sMB)]\n", heap_total_size, MB(heap_total_size));
    total_size += heap_total_size;
    scePrintf("TOTAL SIZE             : [%dbytes(%sMB)]\n", total_size, MB(total_size));
    scePrintf("REST  SIZE             : [%dbytes(%sMB)]\n", MEMORY_SIZE - total_size, MB((f32)MEMORY_SIZE - total_size));
    scePrintf("========================================\n");
}
