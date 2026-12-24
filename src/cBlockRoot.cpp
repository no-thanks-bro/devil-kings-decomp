#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cRoot.h"
#include "cBlockRoot.h"
#include "cGame.h"
#include "cMemory.h"
#include "cRoom.h"
#include "caplib.h"
#include "hdd.h"
#include "vec.h"

#define SOURCE_FILE "D:/muhon/prog/cBlockRoot.cpp"

enum
{
    ROOM_TEST = 32,         /* cGame::roomNo: from here on for tests */
    ATARI_GROUND = 0x200000 /* for cAtariData: only what one can stand on */
};

cBlockRoot cBR;

cBlockRoot::cBlockRoot()
{
}

cBlockRoot::~cBlockRoot()
{
}

void cBlockRoot::Initialize()
{
    FileRead_URoot();
}

void cBlockRoot::Release()
{
    if (data) {
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 54);
        data = NULL;
    }
}

int cBlockRoot::FileRead_URoot()
{
    if (Game.roomNo < ROOM_TEST)
        data = FileReadAlloc(FILE_UNIT_ROOT + Game.get_pRoom()->scrNo, cMemory::HEAP_DEFAULT, NULL);
    else
        data = NULL;
    if (data == NULL)
        return 1;
    file = (UNIT_ROOT_FILE *)data;
    info = (UNIT_ROOT_INFO *)((u8 *)data + sizeof(UNIT_ROOT_FILE));
    pos = (UNIT_ROOT_POS *)((u8 *)data + sizeof(UNIT_ROOT_FILE) + file->num * sizeof(UNIT_ROOT_INFO));
    return 0;
}

int cBlockRoot::get_RootPoint_Base(UNIT_ROOT_POS *pos, u16 no, u16 num, f32 *out)
{
    if (pos == NULL)
        return 0;
    if (no >= num)
        return 0;
    out[0] = pos[no].x;
    out[1] = 0.0f;
    out[2] = pos[no].z;
    out[3] = 1.0f;
    f32 y = out[1];
    if (CheckHit(y, out))
        out[1] = y;
    return 1;
}

int cBlockRoot::get_RootPoint(UNIT_ROOT_DATA *root, u16 no, f32 *out)
{
    return get_RootPoint_Base(root->pos, no, root->posNum, out);
}

int cBlockRoot::get_NearRootPoint(UNIT_ROOT_DATA *root, f32 *pos, u16 &no)
{
    if (root == NULL)
        return 1;

    VEC from;
    copyVec(from, pos);
    VEC point = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 nearest = 99999.0f;
    u16 nearestNo = 0;
    from[1] = 0.0f;
    for (u16 i = 0; i < root->posNum; i++) {
        point[0] = root->pos[i].x;
        point[2] = root->pos[i].z;
        f32 length = capVu0LengthAB(from, point);
        if (length < nearest) {
            nearest = length;
            nearestNo = i;
        }
    }
    no = nearestNo;
    return 0;
}

int cBlockRoot::CheckHit(f32 &y, f32 *pos)
{
    VEC start;
    VEC end;
    VEC hitPos;
    u32 hitNum;

    copyVec(start, pos);
    copyVec(end, pos);
    start[1] = 2000.0f;
    end[1] = -200.0f;
    u32 *poly = cAD.HitCheck(hitNum, start, end, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hitNum == 0)
        return 0;
    cAD.getKoten(poly, 0, hitPos);
    y = hitPos[1];
    return 1;
}

int cBlockRoot::SetBase_RootData(UNIT_ROOT_DATA *root, u8 no)
{
    if (file == NULL || file->num == 0)
        return 1;
    for (int i = 0; i < file->num; i++) {
        if (info[i].no == no) {
            root->no = info[i].no;
            root->posNum = info[i].posNum;
            root->speed = 0.5f;
            root->pos = (UNIT_ROOT_POS *)((u8 *)file + info[i].posOffset);
            return 0;
        }
    }
    return 1;
}
