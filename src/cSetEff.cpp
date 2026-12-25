/* The effects that belong to the scenery, such as fires; they run only near the camera. */
#include "cSetEff.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cCamera.h"
#include "cEffSys.h"
#include "cEvent.h"
#include "cGame.h"
#include "cMemory.h"
#include "cRoom.h"
#include "cScenario.h"
#include "cScroll.h"
#include "RoomBase.h"
#include "caplib.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"

#define SOURCE_FILE "D:/muhon/prog/cSetEff.cpp"

enum
{
    FILE_SET_EFF_TOP = 5503, /* one for each scenery */
    SCENERY_MAX = 32
};

/* The effects of a block run while its centre is nearer than this. */
#define EFF_DISTANCE 500.0f

cSetEff cSEF;

cSetEff::cSetEff()
{
}

cSetEff::~cSetEff()
{
}

void cSetEff::Initialize()
{
    int i;

    blockData = NULL;
    FileRead();
    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        drawBlock[i][0].blockNo = -1;
        drawBlock[i][1].blockNo = -1;
        drawBlock[i][0].isDraw = 0;
        drawBlock[i][1].isDraw = 0;
    }
    for (i = 0; i < 9; i++) {
        field_0xb4[i] = -1;
        field_0xd8[i] = -1;
    }
    for (i = 0; i < TIMER_MAX; i++)
        timerEff[i] = NULL;
}

void cSetEff::Release()
{
    if (blockData != NULL) {
        Memory.freeHeap(blockData, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 97);
        blockData = NULL;
    }
    if (effData != NULL) {
        Memory.freeHeap(effData, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 102);
        effData = NULL;
    }
}

void cSetEff::clrSetEff()
{
    int i;
    SEF_BLOCK_DATA *block;

    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (drawBlock[i][0].isDraw == 1) {
            block = Get_SetEffData(drawBlock[i][0].blockNo);
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, (cObj *)block, 0);
            check_TimerEffect(block);
        }
        if (drawBlock[i][1].isDraw == 1) {
            block = Get_SetEffData(drawBlock[i][1].blockNo);
            effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, (cObj *)block, 0);
            check_TimerEffect(block);
        }
    }
    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        drawBlock[i][0].blockNo = -1;
        drawBlock[i][1].blockNo = -1;
        drawBlock[i][0].isDraw = 0;
        drawBlock[i][1].isDraw = 0;
    }
}

SEF_BLOCK_DATA *cSetEff::Get_SetEffData(u16 blockNo)
{
    return &blockData[blockNo];
}

u16 cSetEff::getBlockNo_pos(f32 x, f32 z)
{
    u16 blockZ = (int)(z / BLOCK_SIZE);
    u16 blockX = (int)(x / BLOCK_SIZE);
    u16 blockNo = blockX + blockZ * BLOCK_LINE_NUM;

    return blockNo;
}

void cSetEff::FileRead()
{
    SEF_FILE *file = NULL;
    u8 scrNo = Game.get_pRoom()->scrNo;

    if (scrNo < SCENERY_MAX)
        file = (SEF_FILE *)FileReadAlloc(scrNo + FILE_SET_EFF_TOP, cMemory::HEAP_DEFAULT, NULL);
    if (file == NULL)
        return;

    SEF_EFF_DATA *eff = (SEF_EFF_DATA *)(file + 1);
    s16 oldNo = -1;

    effNum = file->num;
    effData = (SEF_EFF_DATA *)Memory.allocHeap(file->num * sizeof(SEF_EFF_DATA), cMemory::HEAP_DEFAULT, 0, 128, SOURCE_FILE, 237);
    memcpy(effData, eff, file->num * sizeof(SEF_EFF_DATA));
    blockData = (SEF_BLOCK_DATA *)Memory.allocHeap(BLOCK_NUM * sizeof(SEF_BLOCK_DATA), cMemory::HEAP_DEFAULT, 0, 128, SOURCE_FILE, 250);
    for (int i = 0; i < file->num; i++) {
        int blockNo = getBlockNo_pos(eff[i].pos[0], eff[i].pos[2]);

        blockData[blockNo].num++;
        if (blockNo != oldNo) {
            oldNo = blockNo;
            blockData[blockNo].eff = &effData[i];
        }
    }
    Memory.freeHeap(file, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 283);
}

int cSetEff::ckEffDraw(int blockNo)
{
    if (blockNo != -1) {
        VEC center;
        VEC camPos;
        int blockX = blockNo % BLOCK_LINE_NUM;
        int blockZ = blockNo / BLOCK_LINE_NUM;

        center[0] = blockX * BLOCK_SIZE + BLOCK_SIZE / 2.0f;
        center[1] = 0.0f;
        center[2] = blockZ * BLOCK_SIZE + BLOCK_SIZE / 2.0f;
        copyVec(camPos, CamWork.get_pos());
        camPos[1] = 0.0f;
        if (capVu0LengthAB(center, camPos) < EFF_DISTANCE)
            return 1;
    }
    return 0;
}

/* Runs the effects of the blocks near the camera: compares the blocks of this frame with those of the previous one (Sys.bufferNo ^ 1), ends
   the effects of blocks that have been left and starts those of new ones. block stands in for the object of the effects, so that eff_del()
   finds them. */
void cSetEff::setEffMove()
{
    int i;
    int j;

    if (blockData == NULL)
        return;

    VEC camPos;
    copyVec(camPos, CamWork.get_pos());
    int blockX = (int)(camPos[0] / BLOCK_SIZE);
    int blockZ = (int)(camPos[2] / BLOCK_SIZE);
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        drawBlock[i][Sys.bufferNo].blockNo = g_rScr->GetDrawBlockIndexByIndex(i, blockX, blockZ);
        drawBlock[i][Sys.bufferNo].isDraw = ckEffDraw(drawBlock[i][Sys.bufferNo].blockNo);
    }

    /* the blocks that are no longer near */
    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (drawBlock[i][Sys.bufferNo ^ 1].isDraw == 1) {
            int isRunning = 0;
            for (j = 0; j < DRAW_BLOCK_MAX; j++) {
                if (drawBlock[i][Sys.bufferNo ^ 1].blockNo == drawBlock[j][Sys.bufferNo].blockNo) {
                    if (drawBlock[j][Sys.bufferNo].isDraw != 0)
                        isRunning = 1;
                    break;
                }
            }
            if (isRunning == 0) {
                SEF_BLOCK_DATA *block = Get_SetEffData(drawBlock[i][Sys.bufferNo ^ 1].blockNo);
                effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, (cObj *)block, 0);
                check_TimerEffect(block);
            }
        }
    }

    /* the new ones */
    for (i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (drawBlock[i][Sys.bufferNo].isDraw != 0) {
            int isRunning = 0;
            for (j = 0; j < DRAW_BLOCK_MAX; j++) {
                if (drawBlock[i][Sys.bufferNo].blockNo == drawBlock[j][Sys.bufferNo ^ 1].blockNo) {
                    if (drawBlock[j][Sys.bufferNo ^ 1].isDraw == 1)
                        isRunning = 1;
                    break;
                }
            }
            if (isRunning != 1) {
                SEF_BLOCK_DATA *block = Get_SetEffData(drawBlock[i][Sys.bufferNo].blockNo);
                SEF_EFF_DATA *eff = block->eff;
                if (eff != NULL) {
                    for (int j = 0; j < block->num; j++) {
                        if (eff->flag >= SEF_TIMER_TOP && eff->flag < SEF_EVENT_TOP) {
                            set_TimerEffect(eff);
                            eff++;
                        } else {
                            int isSet = 1;

                            if (eff->flag >= SEF_EVENT_TOP)
                                isSet = Scenario->room_EventEffect(eff->flag);
                            if (isSet != 0 && !(eff->flag & SEF_NOT_SET) && Event.plEventCk() == 0)
                                effect_sys.emi_set(eff->emiNo, eff->pos, eff->ang, NULL, (cObj *)block, EFF_CORE_PRIORITY,
                                                   (cEFF_SYSTEM::EFF_KIND)(EFF_KIND_BLOCK + i), 0, 2);
                            eff++;
                        }
                    }
                }
            }
        }
    }

    for (int i = 0; i < TIMER_MAX; i++) {
        if (timerEff[i] != NULL && Scenario.room != 0 && Event.plEventCk() == 0) {
            if (Scenario->room_TimeEffect(timerEff[i]->flag, timerEff[i]->frame))
                effect_sys.emi_set(timerEff[i]->emiNo, timerEff[i]->pos, timerEff[i]->ang, NULL,
                                   (cObj *)Get_SetEffData(timerEff[i]->blockNo), 0, cEFF_SYSTEM::EFF_KIND_ROOM, 0, 2);
        }
    }
}

void cSetEff::check_TimerEffect(SEF_BLOCK_DATA *block)
{
    if (block == NULL)
        return;

    SEF_EFF_DATA *eff = block->eff;
    for (int i = 0; i < block->num; i++) {
        if (eff->flag >= SEF_TIMER_TOP && eff->flag < SEF_EVENT_TOP)
            del_TimerEffect(eff);
        eff++;
    }
}

void cSetEff::del_TimerEffect(SEF_EFF_DATA *eff)
{
    if (eff == NULL)
        return;
    for (int i = 0; i < TIMER_MAX; i++) {
        if (timerEff[i] != NULL && timerEff[i] == eff) {
            timerEff[i] = NULL;
            return;
        }
    }
}

void cSetEff::set_TimerEffect(SEF_EFF_DATA *eff)
{
    if (eff == NULL)
        return;
    for (int i = 0; i < TIMER_MAX; i++) {
        if (timerEff[i] == NULL) {
            timerEff[i] = eff;
            return;
        }
    }
}

void cSetEff::reset_SetEffect()
{
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        if (drawBlock[i][Sys.bufferNo].blockNo != -1 && drawBlock[i][Sys.bufferNo].isDraw != 0) {
            SEF_BLOCK_DATA *block = Get_SetEffData(drawBlock[i][Sys.bufferNo].blockNo);

            if (block != NULL) {
                effect_sys.eff_del(cEFF_SYSTEM::EFF_NONE, cEFF_SYSTEM::EFF_NONE, NULL, (cObj *)block, 0);
                check_TimerEffect(block);
            }
        }
    }
    reset_setBlockNo();
}

void cSetEff::reset_setBlockNo()
{
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        drawBlock[i][0].blockNo = -1;
        drawBlock[i][1].blockNo = -1;
        drawBlock[i][0].isDraw = 0;
        drawBlock[i][1].isDraw = 0;
    }
}
