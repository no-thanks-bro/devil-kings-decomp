/* Loads and unloads the modules: rooms, menus, characters, weapons. */
#include "cDLLManager.h"
#include "cMemory.h"
#include "eekernel.h"
#include "hdd.h"
#include "libsn.h"

#define SOURCE_FILE "D:/muhon/prog/cDLLManager.cpp"

cDLLManager DLLManager;

cDLLManager::cDLLManager()
{
}

cDLLManager::~cDLLManager()
{
}

void cDLLManager::init()
{
    u32 i = 0;

    snInitDllSystem(NULL);
    num = 0;
    for (; i < DLL_MAX; i++)
        dll[i].data = NULL;
}

/* A slip: with DLL_MAX modules loaded it writes behind the end of the list. */
void cDLLManager::loadDLL(u32 fileNo)
{
    u32 i;

    for (i = 0; i < DLL_MAX; i++) {
        if (dll[i].data && dll[i].fileNo == fileNo)
            return;
    }
    for (i = 0; i < DLL_MAX; i++) {
        if (dll[i].data == NULL)
            break;
    }
    dll[i].data = FileReadAlloc(fileNo, cMemory::HEAP_DEFAULT, NULL);
    snDllLoaded(dll[i].data, NULL);
    FlushCache(WRITEBACK_DCACHE);
    dll[i].fileNo = fileNo;
    num++;
}

void cDLLManager::unloadDLL(u32 fileNo)
{
    u32 i;

    for (i = 0; i < DLL_MAX; i++) {
        if (dll[i].data && dll[i].fileNo == fileNo)
            break;
    }
    if (i < DLL_MAX) {
        snDllUnload(dll[i].data);
        Memory.freeHeap(dll[i].data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 200);
        dll[i].data = NULL;
        num--;
    }
}
