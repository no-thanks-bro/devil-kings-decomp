/* GS memory: how it is divided, and the textures in it. */
#include "cVram.h"
#include "cMemory.h"
#include "libc.h"
#include "libgs.h"

const char *VinfoStrTbl[VRAM_KIND_MAX] = {
    "VINFO_FRAME0",
    "VINFO_FRAME1",
    "VINFO_ZBUFF",
    "VINFO_STENCIL",
    "VINFO_BLUR",
    "VINFO_CLUT",
    "VINFO_SYS",
    "VINFO_RTRANS0",
    "VINFO_EFF",
    "VINFO_SCR",
    "VINFO_PL",
    "VINFO_EM",
    "VINFO_COCKPIT",
    "VINFO_RESERVED",
};
const char *VinfoIDStrTbl[VRAM_ID_KIND_MAX] = {
    VinfoStrTbl[0], VinfoStrTbl[1], VinfoStrTbl[2], VinfoStrTbl[3], VinfoStrTbl[4], VinfoStrTbl[5], VinfoStrTbl[6],
    VinfoStrTbl[7], "VINFO_EFF", "VINFO_ID_TEX", "VINFO_ID_RESERVED"
};

classVRAM cVram_work;

classVRAM::classVRAM()
{
    init();
}

classVRAM::~classVRAM()
{
}

void classVRAM::InitClutInfo()
{
    memset(clutInfo, 0, sizeof(clutInfo));
}

void classVRAM::init()
{
    InitClutInfo();
    initCommonMap();
    initStageMap();
    initIDMap();
}

/* The areas of GS memory that the menus and the battles share: frame buffers, palettes, textures of the system. addr
   and size are in units of 256 bytes; texMax is the number of textures, clutMax the number of slots for palettes. */
void classVRAM::initCommonMap()
{
    u32 i;
    u32 no;

    VinfoSub[VRAM_FRAME0].texMax = 1;
    VinfoSub[VRAM_FRAME1].texMax = 1;
    VinfoSub[VRAM_ZBUFF].texMax = 1;
    VinfoSub[VRAM_STENCIL].texMax = 1;
    VinfoSub[VRAM_BLUR].texMax = 1;
    VinfoSub[VRAM_CLUT].texMax = 1;
    VinfoSub[VRAM_SYSTEM].texMax = 5;
    VinfoSub[VRAM_RTRANS0].texMax = 34;
    VinfoSub[VRAM_FRAME0].texStart = 0;
    VinfoSub[VRAM_FRAME0].texNo = 0;
    no = VinfoSub[VRAM_FRAME0].texMax;
    for (i = 1; i < VRAM_COMMON_MAX; i++) {
        VinfoSub[i].texStart = no;
        VinfoSub[i].texNo = no;
        no += VinfoSub[i].texMax;
    }
    VinfoSub[VRAM_FRAME0].addr = 0x0;
    VinfoSub[VRAM_FRAME0].size = 0x800;
    VinfoSub[VRAM_FRAME1].addr = 0x800;
    VinfoSub[VRAM_FRAME1].size = 0x800;
    VinfoSub[VRAM_ZBUFF].addr = 0x1000;
    VinfoSub[VRAM_ZBUFF].size = 0x400;
    VinfoSub[VRAM_STENCIL].addr = 0x1400;
    VinfoSub[VRAM_STENCIL].size = 0x600;
    VinfoSub[VRAM_BLUR].addr = 0x1A00;
    VinfoSub[VRAM_BLUR].size = 0x200;
    VinfoSub[VRAM_CLUT].addr = 0x1C00;
    VinfoSub[VRAM_CLUT].size = 0x300;
    VinfoSub[VRAM_SYSTEM].addr = 0x1F00;
    VinfoSub[VRAM_SYSTEM].size = 0x100;
    VinfoSub[VRAM_RTRANS0].addr = 0x2000;
    VinfoSub[VRAM_RTRANS0].size = 0x100;
    for (i = 0; i < VRAM_COMMON_MAX; i++)
        VinfoSub[i].texAddr = VinfoSub[i].addr;
    VinfoSub[VRAM_FRAME0].clutNo = 0x0;
    VinfoSub[VRAM_FRAME0].clutMax = 0x0;
    VinfoSub[VRAM_FRAME1].clutNo = 0x0;
    VinfoSub[VRAM_FRAME1].clutMax = 0x0;
    VinfoSub[VRAM_ZBUFF].clutNo = 0x0;
    VinfoSub[VRAM_ZBUFF].clutMax = 0x0;
    VinfoSub[VRAM_STENCIL].clutNo = 0x0;
    VinfoSub[VRAM_STENCIL].clutMax = 0x0;
    VinfoSub[VRAM_BLUR].clutNo = 0x0;
    VinfoSub[VRAM_BLUR].clutMax = 0x0;
    VinfoSub[VRAM_CLUT].clutNo = 0x0;
    VinfoSub[VRAM_CLUT].clutMax = 0x0;
    VinfoSub[VRAM_SYSTEM].clutNo = 0x0;
    VinfoSub[VRAM_SYSTEM].clutMax = 0xC;
    VinfoSub[VRAM_RTRANS0].clutNo = 0xC;
    VinfoSub[VRAM_RTRANS0].clutMax = 0x4;
    for (i = 0; i < VRAM_COMMON_MAX; i++)
        VinfoSub[i].loadClutNo = VinfoSub[i].clutNo;
    count = 0;
    memset(Vinfo, 0, sizeof(Vinfo));
}

/* The areas of GS memory in a battle, behind those of initCommonMap(). Their textures are forgotten. */
void classVRAM::initStageMap()
{
    u32 i;
    u32 no;

    map = MAP_STAGE;
    nameTbl = VinfoStrTbl;
    VinfoSub[VRAM_EFF].texMax = 20;
    VinfoSub[VRAM_SCR].texMax = 70;
    VinfoSub[VRAM_PL].texMax = 10;
    VinfoSub[VRAM_EM].texMax = 104;
    VinfoSub[VRAM_COCKPIT].texMax = 40;
    VinfoSub[VRAM_RESERVED].texMax = 50;
    for (i = 0, no = 0; i < VRAM_COMMON_MAX; i++)
        no += VinfoSub[i].texMax;
    VinfoSub[VRAM_EFF].texNo = VinfoSub[VRAM_EFF].texStart = no;
    no += VinfoSub[VRAM_EFF].texMax;
    memset(&Vinfo[VinfoSub[VRAM_EFF].texStart], 0, VinfoSub[VRAM_EFF].texMax * sizeof(VRAM_INFO));
    for (i = VRAM_EFF + 1; i < VRAM_KIND_MAX; i++) {
        VinfoSub[i].texStart = no;
        VinfoSub[i].texNo = no;
        no += VinfoSub[i].texMax;
        memset(&Vinfo[VinfoSub[i].texStart], 0, VinfoSub[i].texMax * sizeof(VRAM_INFO));
    }
    for (i = VinfoSub[VRAM_RTRANS0].texStart; i < VinfoSub[VRAM_RTRANS0].texStart + VinfoSub[VRAM_RTRANS0].texMax; i++)
        memset(&Vinfo[i], 0, sizeof(VRAM_INFO));
    VinfoSub[VRAM_RTRANS0].texNo = VinfoSub[VRAM_RTRANS0].texStart;
    VinfoSub[VRAM_EFF].addr = 0x2100;
    VinfoSub[VRAM_EFF].size = 0x800;
    VinfoSub[VRAM_SCR].addr = 0x2900;
    VinfoSub[VRAM_SCR].size = 0xA00;
    VinfoSub[VRAM_PL].addr = 0x3300;
    VinfoSub[VRAM_PL].size = 0x200;
    VinfoSub[VRAM_EM].addr = 0x3500;
    VinfoSub[VRAM_EM].size = 0x600;
    VinfoSub[VRAM_COCKPIT].addr = 0x3B00;
    VinfoSub[VRAM_COCKPIT].size = 0x500;
    VinfoSub[VRAM_RESERVED].addr = 0x4000;
    VinfoSub[VRAM_RESERVED].size = 0x0;
    for (i = VRAM_EFF; i < VRAM_KIND_MAX; i++)
        VinfoSub[i].texAddr = VinfoSub[i].addr;
    VinfoSub[VRAM_EFF].clutNo = 0x10;
    VinfoSub[VRAM_EFF].clutMax = 0x130;
    VinfoSub[VRAM_SCR].clutNo = 0x140;
    VinfoSub[VRAM_SCR].clutMax = 0x78;
    VinfoSub[VRAM_PL].clutNo = 0x1B8;
    VinfoSub[VRAM_PL].clutMax = 0xC;
    VinfoSub[VRAM_EM].clutNo = 0x1C4;
    VinfoSub[VRAM_EM].clutMax = 0x78;
    VinfoSub[VRAM_COCKPIT].clutNo = 0x23C;
    VinfoSub[VRAM_COCKPIT].clutMax = 0x64;
    VinfoSub[VRAM_RESERVED].clutNo = 0x2A0;
    VinfoSub[VRAM_RESERVED].clutMax = 0x60;
    for (i = VRAM_EFF; i < VRAM_KIND_MAX; i++)
        VinfoSub[i].loadClutNo = VinfoSub[i].clutNo;
}

void classVRAM::initIDMap()
{
    u32 i;
    u32 no;

    nameTbl = VinfoIDStrTbl;
    map = MAP_ID;
    VinfoSub[VRAM_EFF].texMax = 20;
    VinfoSub[VRAM_ID_TEX].texMax = 200;
    VinfoSub[VRAM_ID_RESERVED].texMax = 59;
    for (i = 0, no = 0; i < VRAM_COMMON_MAX; i++)
        no += VinfoSub[i].texMax;
    VinfoSub[VRAM_EFF].texNo = VinfoSub[VRAM_EFF].texStart = no;
    no += VinfoSub[VRAM_EFF].texMax;
    memset(&Vinfo[VinfoSub[VRAM_EFF].texStart], 0, VinfoSub[VRAM_EFF].texMax * sizeof(VRAM_INFO));
    for (i = VRAM_EFF + 1; i < VRAM_ID_KIND_MAX; i++) {
        VinfoSub[i].texStart = no;
        VinfoSub[i].texNo = no;
        no += VinfoSub[i].texMax;
        memset(&Vinfo[VinfoSub[i].texStart], 0, VinfoSub[i].texMax * sizeof(VRAM_INFO));
    }
    for (i = VinfoSub[VRAM_RTRANS0].texStart; i < VinfoSub[VRAM_RTRANS0].texStart + VinfoSub[VRAM_RTRANS0].texMax; i++)
        memset(&Vinfo[i], 0, sizeof(VRAM_INFO));
    VinfoSub[VRAM_RTRANS0].texNo = VinfoSub[VRAM_RTRANS0].texStart;
    VinfoSub[VRAM_EFF].addr = 0x2100;
    VinfoSub[VRAM_EFF].size = 0x800;
    VinfoSub[VRAM_ID_TEX].addr = 0x2900;
    VinfoSub[VRAM_ID_TEX].size = 0x1600;
    VinfoSub[VRAM_ID_RESERVED].addr = 0x3F00;
    VinfoSub[VRAM_ID_RESERVED].size = 0x100;
    for (i = VRAM_EFF; i < VRAM_ID_KIND_MAX; i++)
        VinfoSub[i].texAddr = VinfoSub[i].addr;
    VinfoSub[VRAM_EFF].clutNo = 0x10;
    VinfoSub[VRAM_EFF].clutMax = 0x130;
    VinfoSub[VRAM_ID_TEX].clutNo = 0x140;
    VinfoSub[VRAM_ID_TEX].clutMax = 0x128;
    VinfoSub[VRAM_ID_RESERVED].clutNo = 0x268;
    VinfoSub[VRAM_ID_RESERVED].clutMax = 0x98;
    for (i = VRAM_EFF; i < VRAM_ID_KIND_MAX; i++)
        VinfoSub[i].loadClutNo = VinfoSub[i].clutNo;
}

/* Loads the textures of a file, if they are not loaded yet or flag has SEND_AGAIN. kind: VRAM_..., the part of the
   memory for them. Returns the first entry in Vinfo. */
u32 classVRAM::Mem2vram_addr_id(int fileNo, u32 *file, VRAM_SEND_TYPE type, u32 addr, u32 clutNo, int kind, u32 flag)
{
    int sent = 0;
    int addOn; /* 1 = the file is added after the others of its kind */
    int no;
    int texNo;

    if (type == VRAM_SEND_T32_OT) {
        if (fileNo != -1) {
            int found = Tex_dat_ck(fileNo, file);
            if (found != -1)
                return found;
        }
    }
    if (type != VRAM_SEND_T32_OT) {
        if (isAddOnArea(kind) == 1) {
            addOn = 1;
            texNo = VinfoSub[kind].texNo;
            if (addr == NEXT_FREE)
                addr = VinfoSub[kind].texAddr;
            if (clutNo == NEXT_FREE)
                clutNo = VinfoSub[kind].loadClutNo;
        } else {
            addOn = 0;
            texNo = VinfoSub[kind].texStart;
        }
    } else {
        texNo = GetUsefulVramInfoNo(VRAM_RTRANS0);
        addOn = 1;
    }
    if (file == NULL)
        return texNo;
    if (type == VRAM_SEND_TIM2) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            LoadImageTim2(texNo, file, addr, clutNo);
            sent = 1;
        } else {
            texNo = no;
        }
    } else if (type == VRAM_SEND_T32) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            MappingT32(fileNo, kind, texNo, file, addr, clutNo, kind == VRAM_EFF ? T32_CLUT_AS_FILE : T32_CLUT_AUTO, flag);
            sent = 1;
            LoadImageT32s(texNo);
        } else {
            texNo = no;
        }
    } else if (type == VRAM_SEND_T32_OT) {
        no = Tex_dat_ck(fileNo, file);
        if (no == -1 || (flag & SEND_AGAIN)) {
            MappingT32(fileNo, kind, texNo, file, addr, clutNo, kind == VRAM_EFF ? T32_CLUT_AS_FILE : T32_CLUT_AUTO, flag);
            sent = 1;
        } else {
            texNo = no;
        }
    }
    if (sent == 1) {
        if (kind == VRAM_SYSTEM) {
            Vinfo[texNo].fileNo = -1;
            Vinfo[texNo].file = NULL;
        }
        /* FAKE: all three do the same; only the first test is in the code, without the second other registers are used */
        if (kind == VRAM_EM) {
            count++;
        } else if (type == VRAM_SEND_TIM2) {
            count++;
        } else {
            count++;
        }
        if (addOn == sent) {
            if (type == VRAM_SEND_T32_OT) {
                VinfoSub[kind].texNo += Vinfo[texNo].num;
            } else {
                VinfoSub[kind].texNo += Vinfo[texNo].num;
                VinfoSub[kind].loadClutNo += Vinfo[texNo].clutTotal;
                VinfoSub[kind].texAddr += Vinfo[texNo].totalSize;
            }
        }
    }
    return texNo;
}

/* Whether a new file is added after the last one. In the other parts it replaces the old one. */
int classVRAM::isAddOnArea(int kind)
{
    int addOn;

    if (kind < VRAM_COMMON_MAX) {
        if (kind >= VRAM_SYSTEM)
            return 1;
    }
    addOn = 0;
    if (map == MAP_STAGE) {
        if (kind < VRAM_KIND_MAX) {
            if (kind >= VRAM_COMMON_MAX)
                addOn = 1;
            else
                addOn = 0;
        }
    } else if (map == MAP_ID) {
        if (kind < VRAM_ID_KIND_MAX) {
            if (kind >= VRAM_COMMON_MAX)
                addOn = 1;
            else
                addOn = 0;
        }
    }
    return addOn;
}

int classVRAM::IsTexSend(int fileNo)
{
    int num = VRAM_INFO_MAX;
    int sent = 0;
    int i = 0;

    do {
        if (Vinfo[i].fileNo == fileNo) {
            sent = 1;
            break;
        }
        i++;
    } while (--num);
    return sent;
}

void classVRAM::SetTexFreeEnd(int fileNo)
{
    VRAM_INFO *info = Vinfo;
    int num = VRAM_INFO_MAX;

    do {
        if (info->fileNo == fileNo) {
            if (info->fileFreed == 0)
                info->fileFreed = 1;
            break;
        }
        info++;
    } while (--num);
}

int classVRAM::IsTexFreeEnd(int fileNo)
{
    VRAM_INFO *info = Vinfo;
    int num = VRAM_INFO_MAX;
    int freed = 0;

    do {
        if (info->fileNo == fileNo) {
            if (info->fileFreed)
                freed = 1;
            else
                freed = 0;
            break;
        }
        info++;
    } while (--num);
    return freed;
}

void classVRAM::FreeTexture(void *file, int fileNo)
{
    if (cVram_work.IsTexSend(fileNo) && !cVram_work.IsTexFreeEnd(fileNo)) {
        Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, "D:/muhon/prog/cVram.cpp", 1308);
        cVram_work.SetTexFreeEnd(fileNo);
    }
}

void classVRAM::ResetVramInfo(int kind, int fileNo)
{
    int num = VRAM_INFO_MAX;

    if (fileNo != -1) {
        VRAM_INFO *info = Vinfo;
        do {
            if (info->fileNo == fileNo) {
                VinfoSub[kind].texNo -= info->num;
                memset(info, 0, sizeof(VRAM_INFO));
                break;
            }
            info++;
        } while (--num);
    }
}

/* The entry of a texture that is already loaded, or -1 */
s16 classVRAM::Tex_dat_ck(int fileNo, u32 *file)
{
    VRAM_INFO *info = Vinfo;
    int num = VRAM_INFO_MAX;
    int no = 0;

    do {
        if (info->file == file && info->fileNo == fileNo)
            return no;
        info++;
        no++;
    } while (--num);
    return -1;
}

/* A free entry of Vinfo in one part, or -1 */
int classVRAM::GetUsefulVramInfoNo(int kind)
{
    VRAM_INFO *info = NULL;
    int no = -1;
    int end = VinfoSub[kind].texStart + VinfoSub[kind].texMax;

    for (int i = VinfoSub[kind].texStart; i < end; i++) {
        info = &Vinfo[i];
        if (info->callImage[0].w[0] == 0 && info->image == 0 && info->clut == 0) {
            no = i;
            break;
        }
    }
    return no;
}
