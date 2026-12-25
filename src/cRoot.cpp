/* Finds the shortest route between two points of a stage, with Dijkstra's algorithm. */
#include "cMemory.h"
#include "cRoot.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cDebug.h"
#include "caplib.h"
#include "vec.h"

#define SOURCE_FILE "D:/muhon/prog/cRoot.cpp"

void cRoot::UpdataScrollInfos_root()
{
    blockNumX = 15;
    blockNumZ = 15;
    blockSize = 800.0f;
}

void InitRootHeader(RootHeader *header)
{
    header->id[0] = 'r';
    header->id[1] = 'o';
    header->id[2] = 'o';
    header->id[3] = 't';
    header->version = 1.0f;
    header->pointNum = 0;
    header->blockJumpNum = 0;
    header->linkNum = 0;
    header->blockJump = NULL;
    header->point = NULL;
    header->link = NULL;
}

void InitBlockJump(BlockJump *jump)
{
    jump->direction = cRoot::DIR_NONE;
    jump->pointNo = cRoot::NO_POINT;
}

void InitRootPoint(RootPoint *point)
{
    point->x = 0;
    point->z = 0;
    point->linkNum = 0;
    point->field_0x05 = 0;
}

void InitRootLink(RootLink *link)
{
    link->pointNo = cRoot::NO_POINT;
    link->field_0x01 = 0;
    link->distance = 0;
}

void InitRootWork(RootWork *work)
{
    work->field_0x00 = 0xFFFFFFFF;
    for (int i = 0; i < 8; i++)
        work->field_0x04[i] = 0xFFFFFFFF;
}

void Dijkstra_AllocWork(Dijkstra_Work *work)
{
    int pointMax = cRoot::POINT_MAX;
    Dijkstra_FreeWork(work);
    work->node = NULL;
    work->fixedNo = NULL;
    work->node = (Dijkstra_Node *)Memory.allocHeap(sizeof(Dijkstra_Node) * cRoot::POINT_MAX, cMemory::HEAP_DEFAULT, 0, 0x80,
                                                   SOURCE_FILE, 97);
    work->fixedNo = (u8 *)Memory.allocHeap(cRoot::POINT_MAX, cMemory::HEAP_DEFAULT, 0, 0x80, SOURCE_FILE, 100);
    work->num = pointMax;
    Dijkstra_InitWork(work);
    work->num = 0;
}

void Dijkstra_InitWork(Dijkstra_Work *work)
{
    work->fixedNum = 0;
    for (u32 i = 0; i < work->num; i++) {
        work->node[i].distance = 0xFFFF;
        work->node[i].prevNo = cRoot::NO_POINT;
        work->node[i].isFixed = 0;
        work->fixedNo[i] = cRoot::NO_POINT;
    }
}

void Dijkstra_FreeWork(Dijkstra_Work *work)
{
    if (work->node) {
        Memory.freeHeap(work->node, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 128);
        work->node = NULL;
    }
    if (work->fixedNo) {
        Memory.freeHeap(work->fixedNo, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 134);
        work->fixedNo = NULL;
    }
}

cRoot::cRoot()
{
    UpdataScrollInfos_root();
    header = NULL;
    point = NULL;
    link = NULL;
    startNo = 0;
    endNo = 0;
    work.node = NULL;
    work.fixedNo = NULL;
    Dijkstra_AllocWork(&work);
    rootStepNum = 0;
}

void cRoot::init()
{
    header = NULL;
    point = NULL;
    link = NULL;
    startNo = 0;
    endNo = 0;
    Dijkstra_InitWork(&work);
    rootStepNum = 0;
    UpdataScrollInfos_root();
}

cRoot::~cRoot()
{
    Dijkstra_FreeWork(&work);
}

/* Finds the shortest way from the point no to every other one (Dijkstra's algorithm). */
int cRoot::setStartRoot(u8 no)
{
    if (!header || no >= header->pointNum)
        return 0;
    work.num = header->pointNum;
    startNo = no;
    Dijkstra_InitWork(&work);
    work.node[no].distance = 0;
    work.node[no].prevNo = NO_POINT;
    work.node[no].isFixed = 1;
    work.fixedNo[work.fixedNum] = no;
    while (++work.fixedNum < work.num) {
        u8 nextNo = no;
        u16 min = 0xFFFF;
        Dijkstra_Node *next = NULL;
        for (u8 i = 0; i < work.fixedNum; i++) {
            RootPoint from;
            u8 fromNo = work.fixedNo[i];
            Dijkstra_Node *fromNode = &work.node[fromNo];
            getPoint(fromNo, &from);
            for (u8 j = 0; j < from.linkNum; j++) {
                RootLink link;
                getLink(fromNo, j, &link);
                u8 toNo = link.pointNo;
                Dijkstra_Node *node = &work.node[toNo];
                u16 distance = link.distance + fromNode->distance;
                if (!node->isFixed) {
                    if (distance < node->distance) {
                        node->distance = distance;
                        node->prevNo = fromNo;
                    }
                    if (node->distance < min) {
                        min = node->distance;
                        nextNo = toNo;
                        next = node;
                    }
                }
            }
        }
        if (!next)
            break;
        next->isFixed = 1;
        work.fixedNo[work.fixedNum] = nextNo;
    }
    return 1;
}

/* A slip: it hands on what the search returns (1), not the number of the point. */
int cRoot::setStartRoot(f32 *pos)
{
    RootPoint nearPoint;
    u8 no;
    return setStartRoot(getPointFromNearPos(&nearPoint, pos, &no));
}

int cRoot::setRoot(void *data)
{
    RootHeader *root = (RootHeader *)data;
    if (!IsRootData(root))
        return 0;
    init();
    header = root;
    blockJump = root->blockJump;
    point = root->point;
    link = root->link;
    return 1;
}

int cRoot::setRootPack(void *data, u8 no)
{
    UpdataScrollInfos_root();
    if (!IsRootPackData(data))
        return 0;
    setRoot(GetRootDataFromPackage(data, no));
    return 1;
}

int cRoot::setEndRoot(u8 no)
{
    if (!isExistPoint(no))
        return 0;
    endNo = no;
    for (u32 i = 0; i < rootStepNum; i++)
        rootStep[i] = NO_POINT;
    rootStepNum = 0;
    u8 stepNo = endNo;
    while (stepNo != startNo) {
        rootStep[rootStepNum] = stepNo;
        stepNo = work.node[stepNo].prevNo;
        if (stepNo == NO_POINT)
            return 0;
        rootStepNum++;
    }
    rootStep[rootStepNum] = stepNo;
    rootStepNum++;
    return 1;
}

int cRoot::setEndRoot2(u32 direction)
{
    if (!header)
        return 0;
    if (header->blockJumpNum == 0)
        return 0;
    BlockJump nearJump;
    nearJump.pointNo = NO_POINT;
    for (int i = 0; i < header->blockJumpNum; i++) {
        BlockJump jump;
        getBlockJump(i, &jump);
        if (jump.direction & direction) {
            if (nearJump.pointNo == NO_POINT)
                nearJump = jump;
            else if (work.node[nearJump.pointNo].distance > work.node[jump.pointNo].distance)
                nearJump = jump;
        }
    }
    if (nearJump.pointNo == NO_POINT)
        return 0;
    setEndRoot(nearJump.pointNo);
    return 1;
}

int cRoot::setEndRoot(f32 *pos)
{
    RootPoint nearPoint;
    u8 no;
    getPointFromNearPos(&nearPoint, pos, &no);
    return setEndRoot(no);
}

int cRoot::getRootStepNum()
{
    return rootStepNum;
}

int cRoot::getRootPos(u8 stepNo, f32 *pos)
{
    if (rootStepNum == 0)
        return 0;
    u8 no = rootStep[(u8)(rootStepNum - stepNo - 1)];
    pos[0] = point[no].x;
    pos[1] = 0.0f;
    pos[2] = point[no].z;
    pos[3] = 1.0f;
    return 1;
}

int cRoot::isExistPoint(u8 no)
{
    if (!header)
        return 0;
    return no < header->pointNum;
}

int cRoot::isExistLink(u8 no, u8 linkNo)
{
    if (!header)
        return 0;
    if (!isExistPoint(no))
        return 0;
    RootPoint data;
    getPoint(no, &data);
    return linkNo < data.linkNum;
}

int cRoot::isExistBlockJump(u8 no)
{
    if (!header)
        return 0;
    return no < header->blockJumpNum;
}

int cRoot::getHeader(RootHeader *data)
{
    if (!header)
        return 0;
    *data = *header;
    return 1;
}

int cRoot::getBlockJump(u8 no, BlockJump *data)
{
    if (!isExistBlockJump(no))
        return 0;
    *data = blockJump[no];
    return 1;
}

int cRoot::getPoint(u8 no, RootPoint *data)
{
    if (!isExistPoint(no))
        return 0;
    *data = point[no];
    return 1;
}

int cRoot::getPointFromBlockJump(u8 no, RootPoint *data, u8 *pointNo)
{
    BlockJump jump;
    if (!getBlockJump(no, &jump))
        return 0;
    getPoint(jump.pointNo, data);
    *pointNo = jump.pointNo;
    return 1;
}

u8 cRoot::getPointFromNearPos(RootPoint *data, f32 *pos, u8 *pointNo)
{
    if (!header)
        return 0;
    if (header->pointNum == 0)
        return 0;
    VEC from;
    VEC to;
    RootPoint now;
    RootPoint nearPoint;
    u8 nearNo = NO_POINT;
    f32 min = 1000000.0f;
    copyVec(from, pos);
    from[1] = 0.0f;
    for (u8 i = 0; i < header->pointNum; i++) {
        getPoint(i, &now);
        to[0] = now.x;
        to[1] = 0.0f;
        to[2] = now.z;
        f32 length = capVu0LengthAB(from, to);
        if (length < min) {
            nearPoint = now;
            min = length;
            nearNo = i;
        }
    }
    *data = nearPoint;
    *pointNo = nearNo;
    return 1;
}

int cRoot::getLink(u8 no, u8 linkNo, RootLink *data)
{
    if (!isExistLink(no, linkNo))
        return 0;
    RootPoint from;
    getPoint(no, &from);
    *data = link[from.linkTop + linkNo];
    return 1;
}

u8 cRoot::getBlockDirection(u8 from, u8 to)
{
    u8 dir;
    s8 diff = to % blockNumX - from % blockNumX;
    if (diff < 0)
        dir = 0;
    else if (diff > 0)
        dir = 2;
    else
        dir = 1;
    diff = to / blockNumX - from / blockNumX;
    if (diff < 0)
        dir += 0;
    else if (diff > 0)
        dir += 6;
    else
        dir += 3;
    switch (dir) {
    case 0:
        return DIR_UP_LEFT;
    case 1:
        return DIR_UP;
    case 2:
        return DIR_UP_RIGHT;
    case 3:
        return DIR_LEFT;
    case 4:
        return DIR_NONE;
    case 5:
        return DIR_RIGHT;
    case 6:
        return DIR_DOWN_LEFT;
    case 7:
        return DIR_DOWN;
    case 8:
        return DIR_DOWN_RIGHT;
    }
    return DIR_NONE;
}

int cRoot::getBlockDirection(f32 *from, f32 *to)
{
    int fromZ = (int)(from[2] / blockSize);
    int toZ = (int)(to[2] / blockSize);
    int fromX = (int)(from[0] / blockSize);
    int toX = (int)(to[0] / blockSize);
    return getBlockDirection(fromX + fromZ * blockNumX, toX + toZ * blockNumX);
}

void cRoot::getRootBlock(u8 &next, u8 blockNo, u8 direction)
{
    switch (direction) {
    case DIR_UP_LEFT:
        next = blockNo - blockNumX - 1;
        break;
    case DIR_UP:
        next = blockNo - blockNumX;
        break;
    case DIR_UP_RIGHT:
        next = blockNo - blockNumX + 1;
        break;
    case DIR_LEFT:
        next = blockNo - 1;
        break;
    case DIR_NONE:
        next = blockNo;
        break;
    case DIR_RIGHT:
        next = blockNo + 1;
        break;
    case DIR_DOWN_LEFT:
        next = blockNo + blockNumX - 1;
        break;
    case DIR_DOWN:
        next = blockNo + blockNumX;
        break;
    case DIR_DOWN_RIGHT:
        next = blockNo + blockNumX + 1;
        break;
    }
}

int IsRootData(void *data)
{
    char *id = (char *)data;
    if (!id)
        return 0;
    if (id[0] == 'r' && id[1] == 'o' && id[2] == 'o' && id[3] == 't')
        return 1;
    return 0;
}

int IsRootPackData(void *data)
{
    char *id = (char *)data;
    if (!id)
        return 0;
    if (id[0] == 'p' && id[1] == 'k' && id[2] == 'r' && id[3] == 't')
        return 1;
    return 0;
}

void RootOffsetToPhysicalAddress(void *data)
{
    RootHeader *header = (RootHeader *)data;
    if (!header)
        return;
    if (!IsRootData(header))
        return;
    if (header->blockJump)
        header->blockJump = (BlockJump *)((u32)header->blockJump + (u32)header);
    if (header->point)
        header->point = (RootPoint *)((u32)header->point + (u32)header);
    if (header->link)
        header->link = (RootLink *)((u32)header->link + (u32)header);
}

void pkRootOffsetToPhysicalAddress(void *data)
{
    RootPack *pack = (RootPack *)data;
    if (!pack)
        return;
    RootHeader **root = pack->data;
    char *id = pack->id;
    if (id[0] != 'p' || id[1] != 'k' || id[2] != 'r' || id[3] != 't')
        Debug.debugBreak("Packed Root以外のファイルがpkrファイルのオフセット->実アドレス変換関数に渡されました。");
    for (int i = 0; i < pack->num; i++) {
        if (root[i])
            root[i] = (RootHeader *)((u32)root[i] + (u32)pack);
    }
    for (int i = 0; i < pack->num; i++) {
        if (root[i])
            RootOffsetToPhysicalAddress(root[i]);
    }
}

RootPack *GetRootInfoFromPackage(void *data)
{
    return (RootPack *)data;
}

void *GetRootDataFromPackage(void *data, u32 no)
{
    if (!data)
        return NULL;
    if (no >= GetRootInfoFromPackage(data)->num)
        return NULL;
    return ((RootPack *)data)->data[no];
}
