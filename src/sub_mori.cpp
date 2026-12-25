/* Helpers of the menus and the display: the states of an animated image, archives, options, shaking, blending, and screen
   coordinates. */
#include "sub_mori.h"
#include "cObj.h"
#include "cEnemyHuman.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cADX.h"
#include "cCamera.h"
#include "caplib.h"
#include "hdd.h"
#include "libc.h"
#include "libgraph.h"
#include "sub.h"

#define SOURCE_FILE "D:/muhon/prog/sub_mori.cpp"

#define IS_IN(x, min, max) ((x) >= (min) && (x) <= (max))

cActionCtrl::cActionCtrl()
{
    pause = 0;
    setAction(ACTION_END);
    prevAction = ACTION_END;
}

cActionCtrl::~cActionCtrl()
{
}

void cActionCtrl::setAction(u32 no)
{
    prevAction = action;
    action = no;
    frame = 0.0f;
    switch (no) {
    case ACTION_START:
    case ACTION_END:
        frameEnable = 0.0f;
        break;
    }
}

u32 cActionCtrl::getAction()
{
    return action;
}

u32 cActionCtrl::getPrevAction()
{
    return prevAction;
}

f32 cActionCtrl::getFrame()
{
    return frame;
}

f32 cActionCtrl::getFrameEnable()
{
    return frameEnable;
}

f32 cActionCtrl::addFrame()
{
    if (!pause) {
        frame += 1.0f;
        frameEnable += 1.0f;
    }
    return frame;
}

void cActionCtrl::clearFrame()
{
    frame = 0.0f;
    frameEnable = 0.0f;
}

cLoadPack::cLoadPack()
{
    fileNo = FILE_NONE;
    roomHeap = false;
    data = NULL;
    header = NULL;
    entry = NULL;
}

cLoadPack::~cLoadPack()
{
    release();
}

int cLoadPack::load(u32 no, bool toRoomHeap)
{
    release();
    roomHeap = toRoomHeap;
    if (toRoomHeap == true)
        data = (u8 *)FileReadAlloc(no, cMemory::HEAP_ROOM, NULL);
    else
        data = (u8 *)FileReadAlloc(no, cMemory::HEAP_DEFAULT, NULL);
    if (!data)
        return 0;
    fileNo = no;
    header = (FILE_HEADER *)data;
    entry = (FILE_ENTRY *)((u8 *)header + header->entry);
    if (strncmp(header->mark, "#fpk", 4)) {
        release();
        return 0;
    }
    return 1;
}

void cLoadPack::release()
{
    if (roomHeap == true) {
        if (data)
            Memory.resetUserHeap(cMemory::HEAP_ROOM, 1);
    } else if (data) {
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 236);
    }
    fileNo = FILE_NONE;
    roomHeap = false;
    data = NULL;
    header = NULL;
    entry = NULL;
}

void *cLoadPack::get(u32 no)
{
    if (no >= header->num)
        return NULL;
    return data + entry[no].offset;
}

int cLoadPack::getFileSize(u32 no)
{
    if (no >= header->num)
        return -1;
    return entry[no].size;
}

int cLoadPack::getPackDataNum()
{
    return header->num;
}

cSelect::cSelect()
{
    kind = KIND_SWITCH;
    min = 0;
    value = 0;
}

cSelect::~cSelect()
{
}

void cSelect::init(int min, int max, int step, int value)
{
    kind = KIND_INT;
    this->min = min;
    this->max = max;
    this->step = step;
    defaultValue = value;
    this->value = value;
    setLoop(false);
}

void cSelect::init(bool on)
{
    kind = KIND_SWITCH;
    min = on;
    value = on;
    setLoop(false);
}

int cSelect::getInt()
{
    if (kind != KIND_INT)
        return 0;
    return value;
}

int cSelect::getSwitch()
{
    if (kind != KIND_SWITCH)
        return 0;
    return value;
}

int cSelect::add()
{
    if (kind == KIND_INT) {
        int old = value;
        value = old + step;
        if (loop == true && max < value)
            value = value - max - step;
        value = MAX(MIN(value, max), min);
        return old != value;
    }
    if (loop == true)
        return switching();
    bool changed = false;
    if (value == false)
        changed = true;
    value = true;
    return changed;
}

int cSelect::sub()
{
    if (kind == KIND_INT) {
        int old = value;
        value = old - step;
        if (loop == true && value < min)
            value = max - (min - value) + step;
        value = MAX(MIN(value, max), min);
        return old != value;
    }
    if (loop == true)
        return switching();
    bool changed = false;
    if (value == true)
        changed = true;
    value = false;
    return changed;
}

int cSelect::switching()
{
    if (kind != KIND_SWITCH)
        return 0;
    value ^= 1;
    return 1;
}

void cSelect::reset()
{
    switch (kind) {
    case KIND_INT:
        value = defaultValue;
        break;
    case KIND_SWITCH:
        value = min;
        break;
    }
}

void cSelect::setLoop(bool on)
{
    loop = on;
}

cSelectList::cSelectList()
{
    num = 0;
    now = 0;
}

cSelectList::~cSelectList()
{
}

void cSelectList::init(u32 num, u32 now)
{
    this->num = num;
    this->now = now;
    loop = false;
}

void cSelectList::initSelect_Int(u32 no, int min, int max, int step, int value)
{
    select[no].init(min, max, step, value);
}

void cSelectList::initSelect_Switch(u32 no, bool on)
{
    select[no].init(on);
}

int cSelectList::getInt(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].getInt();
}

int cSelectList::getSwitch(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].getSwitch();
}

int cSelectList::selectItem(int no)
{
    now = no;
    return 1;
}

int cSelectList::nextItem()
{
    int old = now;
    now = old + 1;
    if (loop != true) {
        if (old >= num - 1) {
            now = old;
            return 0;
        }
    } else if (now > num - 1) {
        now = 0;
    }
    return 1;
}

int cSelectList::prevItem()
{
    int old = now;
    now = old - 1;
    if (loop != true) {
        if (old <= 0) {
            now = old;
            return 0;
        }
    } else if (now < 0) {
        now = num - 1;
    }
    return 1;
}

int cSelectList::add(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].add();
}

int cSelectList::sub(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].sub();
}

int cSelectList::switching(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    return select[no].switching();
}

void cSelectList::reset(u32 no)
{
    if (no == SELECT_NOW)
        no = now;
    select[no].reset();
}

void cSelectList::resetALL()
{
    for (int i = 0; i < num; i++)
        select[i].reset();
}

void cSelectList::setLoop(u32 no, bool on)
{
    if (no == SELECT_NOW)
        no = now;
    select[no].setLoop(on);
}

void cSelectList::setListLoop(bool on)
{
    loop = on;
}

cShake::cShake()
{
    axisNum = 1;
}

void cShake::init(f32 *power, f32 *damping, int *interval, f32 scale, u32 axisNum)
{
    capVu0UnitVector(dir);
    memset(time, 0, sizeof(time));
    minus[0] = Rand_set0_1() > 0.5f ? 1 : 0;
    minus[1] = Rand_set0_1() > 0.5f ? 1 : 0;
    minus[2] = Rand_set0_1() > 0.5f ? 1 : 0;
    minus[3] = 0;
    copyVec(this->power, power);
    copyVec(this->damping, damping);
    copyVec(this->interval, interval);
    this->scale = scale;
    u32 num = MAX(1, axisNum);
    this->axisNum = MIN(num, AXIS_MAX);
}

void cShake::init(ShakeParam *param, u32 axisNum)
{
    init(param->power, param->damping, param->interval, param->scale, axisNum);
}

f32 *cShake::shake(f32 *out, bool stop)
{
    if (!stop) {
        for (u32 i = 0; i < axisNum; i++) {
            if (time[i] == interval[i]) {
                power[i] *= damping[i];
                time[i] = 0;
                minus[i] ^= 1;
            }
            if (minus[i])
                dir[i] = -power[i];
            else
                dir[i] = power[i];
            time[i]++;
        }
    }
    for (u32 i = axisNum; i < AXIS_MAX; i++)
        dir[i] = 0.0f;
    sceVu0ScaleVector(pos, dir, scale);
    if (out)
        copyVec(out, pos);
    return pos;
}

cLoadAsync::cLoadAsync()
{
    fileNo = FILE_NONE;
    asyncId = -1;
    dataPtr = NULL;
    dataSize = 0;
    startLoad = 0;
    endLoad = 0;
}

cLoadAsync::~cLoadAsync()
{
    unload();
}

int cLoadAsync::load(u32 no)
{
    unload();
    asyncId = Adx.asyncReadAlloc(no, cMemory::HEAP_DEFAULT);
    if (asyncId < 0) {
        asyncId = -1;
        fileNo = FILE_NONE;
        return 0;
    }
    fileNo = no;
    startLoad = 1;
    return 1;
}

int cLoadAsync::loading()
{
    if (asyncId < 0)
        return 0;
    if (endLoad)
        return 1;
    if (Adx.isAsyncReadAllocEnd(asyncId, &dataPtr, &dataSize) != 1)
        return 0;
    endLoad = 1;
    return 1;
}

int cLoadAsync::isEndLoad()
{
    return endLoad;
}

int cLoadAsync::isStartLoad()
{
    return startLoad;
}

void cLoadAsync::unload()
{
    if (dataPtr)
        Memory.freeHeap(dataPtr, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 980);
    asyncId = -1;
    fileNo = FILE_NONE;
    dataPtr = NULL;
    dataSize = 0;
    startLoad = 0;
    endLoad = 0;
}

void *cLoadAsync::getDataPtr()
{
    return dataPtr;
}

int cLoadAsync::getDataSize()
{
    return dataSize;
}

int cLoadAsync::getFilecode()
{
    return fileNo;
}

cQue::cQue()
{
    first = 0;
    registNum = 0;
    init();
}

cQue::~cQue()
{
}

void cQue::init()
{
    first = 0;
    registNum = 0;
    for (u32 i = 0; i < ITEM_MAX; i++)
        item[i].clear();
}

/* Adds an item behind those with the same or a higher priority; pop() takes the first item. Returns 0 if the queue is
   full. */
int cQue::push(u16 id, s8 priority, u16 param0, u16 param1)
{
    if (registNum >= ITEM_MAX)
        return 0;

    u8 no = ITEM_NONE;
    for (int i = 0; i < ITEM_MAX; i++) {
        if (item[i].code[0] == QUE_ITEM::CODE_FREE) {
            item[i].id = id;
            item[i].priority = priority;
            item[i].next = ITEM_NONE;
            item[i].param0 = param0;
            item[i].param1 = param1;
            no = i;
            break;
        }
    }

    u8 now = first;
    u8 prev = ITEM_NONE;
    if (registNum > 0) {
        if (item[no].priority == PRIORITY_TOP)
            goto put_at_head; /* the highest priority goes to the head of the queue, without a search */
        for (int i = 0; i < registNum; i++) {
            if (item[now].priority < item[no].priority)
                break;
            prev = now;
            now = item[now].next;
        }
        if (now == first) {
        put_at_head: /* in front of the first item, or right behind it if both have the same priority. A slip: in the
                        second case the items that were behind the first are lost */
            if (item[first].priority == item[no].priority) {
                item[first].next = no; /* a slip: the other items behind the first are lost */
            } else {
                item[no].next = first;
                first = no;
            }
        } else if (now == ITEM_NONE) {
            item[prev].next = no;
        } else {
            item[prev].next = no;
            item[no].next = now;
        }
    } else {
        first = no;
    }
    registNum++;
    return 1;
}

QUE_ITEM cQue::pop()
{
    if (registNum <= 0) {
        QUE_ITEM none;
        none.clear();
        return none;
    }
    QUE_ITEM *top = &item[first];
    if (registNum >= 2)
        first = top->next;
    else
        first = 0;
    registNum--;
    QUE_ITEM out = *top;
    top->clear();
    return out;
}

QUE_ITEM *cQue::getQueItem(u16 no)
{
    u8 now = first;
    for (int i = 0; i < no; i++)
        now = item[now].next;
    return &item[now];
}

int cQue::isStackData(u16 id)
{
    for (int i = 0; i < ITEM_MAX; i++) {
        if (item[i].code[0] != QUE_ITEM::CODE_FREE && item[i].id == id)
            return 1;
    }
    return 0;
}

int cQue::getRegistNum()
{
    return registNum;
}

f32 *Hermite3(f32 *out, Hermite3Data *data, f32 rate)
{
    VEC start;
    VEC startTangent;
    VEC endTangent;
    VEC end;
    sceVu0ScaleVector(start, data->start, (2.0f * rate + 1.0f) * (1.0f - rate) * (1.0f - rate));
    sceVu0ScaleVector(startTangent, data->startTangent, rate * (1.0f - rate) * (1.0f - rate));
    sceVu0ScaleVector(endTangent, data->endTangent, -rate * rate * (1.0f - rate));
    sceVu0ScaleVector(end, data->end, rate * rate * (3.0f - 2.0f * rate));
    sceVu0AddVector(out, start, startTangent);
    sceVu0AddVector(out, out, endTangent);
    sceVu0AddVector(out, out, end);
    return out;
}

TIME getTime(f32 frame)
{
    TIME time;
    f32 rest = frame * (1.0f / 60.0f);
    time.minute = MAX(0, (s8)(rest / 60.0f));
    rest -= time.minute * 60.0f;
    time.second = MAX(0, (s8)rest);
    time.centisecond = MAX(0, (s8)((rest - time.second) * 100.0f));
    return time;
}

int IsArea(f32 x, f32 min, f32 max)
{
    if (min <= x && x <= max)
        return 1;
    return 0;
}

int getDecimal(int number, int digit)
{
    if (digit == 0)
        return abs(number) % 10;
    return abs(number) / (int)powf(10.0f, digit) % 10;
}

int IsChangeNumber(int a, int b, u8 digit)
{
    return getDecimal(a, digit) != getDecimal(b, digit);
}

void WorldToScreen(f32 *world, int *screen)
{
    RotTransPers(screen, world);
}

void WorldToScreen(f32 *world, f32 *screen)
{
    IVEC pos;
    WorldToScreen(world, pos);
    sceVu0ITOF4Vector(screen, pos);
}

void ScreenToWorld(int *screen, f32 *world)
{
    MTX screenWorld;
    VEC pos;
    InverseMatrix(3, screenWorld, CamWork.get_worldScreen());
    sceVu0ITOF4Vector(pos, screen);
    sceVu0ApplyMatrix(world, screenWorld[0], pos);
}

/* where the display begins in screen coordinates; the integers have four bits behind the point */
static IVEC displayOffset = { SCREEN_LEFT << 4, SCREEN_TOP << 4, 0, 0 };
static VEC displayOffsetF = { SCREEN_LEFT, SCREEN_TOP, 0.0f, 0.0f };

void DisplayToScreen(int *display, int *screen)
{
    copyVec(screen, display);
    screen[0] += displayOffset[0];
    screen[1] += displayOffset[1];
}

void DisplayToScreen(f32 *display, f32 *screen)
{
    copyVec(screen, display);
    screen[0] += displayOffsetF[0];
    screen[1] += displayOffsetF[1];
}

void ScreenToDisplay(int *screen, int *display)
{
    copyVec(display, screen);
    display[0] -= displayOffset[0];
    display[1] -= displayOffset[1];
}

void ScreenToDisplay(f32 *screen, f32 *display)
{
    copyVec(display, screen);
    display[0] -= displayOffsetF[0];
    display[1] -= displayOffsetF[1];
}

int ScreenToDisplay2(f32 *screen, f32 *display)
{
    if (screen[2] > 0.0f) {
        ScreenToDisplay(screen, display);
        if (IS_IN(display[0], 0.0f, SCREEN_WIDTH) && IS_IN(display[1], 0.0f, SCREEN_HEIGHT)) {
            display[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}

int WorldToDisplay(f32 *world, f32 *display)
{
    IVEC pos;
    IVEC screen;
    WorldToScreen(world, screen);
    if ((screen[2] >> 4) > 0) {
        ScreenToDisplay(screen, pos);
        if (IS_IN(pos[0] >> 4, 0, SCREEN_WIDTH) && IS_IN(pos[1] >> 4, 0, SCREEN_HEIGHT)) {
            sceVu0ITOF4Vector(display, pos);
            display[3] = 1.0f;
            return 1;
        }
    }
    return 0;
}

int IsScreenInDisplay(int *screen)
{
    IVEC pos;
    if ((screen[2] >> 4) > 0) {
        ScreenToDisplay(screen, pos);
        if (IS_IN(pos[0] >> 4, 0, SCREEN_WIDTH) && IS_IN(pos[1] >> 4, 0, SCREEN_HEIGHT))
            return 1;
    }
    return 0;
}

int IsScreenInDisplay(f32 *screen)
{
    VEC pos;
    if (screen[2] > 0.0f) {
        ScreenToDisplay(screen, pos);
        if (IS_IN(pos[0], 0.0f, SCREEN_WIDTH) && IS_IN(pos[1], 0.0f, SCREEN_HEIGHT))
            return 1;
    }
    return 0;
}

f32 GetEmPartsOffsetY(cEnemyHuman *em, int partsNo)
{
    f32(*base)[4] = em->getWMat2();
    f32(*parts)[4];
    if (partsNo >= 0)
        parts = em->getPartsPtr(partsNo)->getWMat2();
    else
        parts = em->getWMat2();
    return parts[3][1] - base[3][1];
}

int EmBasePosToDisplay(cEnemyHuman *em, int partsNo, f32 offsetX, f32 offsetY, f32 *display)
{
    cParts *parts;
    if (partsNo >= 0)
        parts = em->getPartsPtr(partsNo);
    else
        parts = em;
    f32 y = parts->getWMat2()[3][1];
    VEC pos;
    copyVec(pos, em->pos);
    pos[0] += offsetX;
    pos[1] = y + offsetY;
    pos[3] = 1.0f;
    if (WorldToDisplay(pos, display)) {
        display[1] *= 2.0f;
        return 1;
    }
    return 0;
}

void vRGBAtoU32RGBA(u32 *out, f32 *rgba)
{
    *out = ((u32)rgba[3] << 24) + ((u32)rgba[2] << 16) + ((u32)rgba[1] << 8) + (u32)rgba[0];
}

void U32RGBAtovRGBA(f32 *out, u32 rgba)
{
    out[0] = rgba & 0xFF;
    out[1] = (rgba >> 8) & 0xFF;
    out[2] = (rgba >> 16) & 0xFF;
    out[3] = (rgba >> 24) & 0xFF;
}

f32 StickValueToFactor(s8 value)
{
    if (value >= 0)
        return value / 127.0f;
    return value / 128.0f;
}

int IsOverGrade(int number, int digit)
{
    int rest;
    if (digit != 0)
        rest = number / (int)powf(10.0f, abs(digit));
    else
        rest = number;
    return rest > 0;
}

void SetLayoutString(f32 **rect, u32 num, f32 x, f32 y, f32 stepX, f32 stepY, f32 width, f32 height, LayoutType type)
{
    f32 total = num * stepX;
    f32 offset = 0.0f;
    switch (type) {
    case LAYOUT_LEFT:
        offset = stepX * 0.5f + offset;
        break;
    case LAYOUT_CENTER:
        offset = -(total * 0.5f) + stepX * 0.5f;
        break;
    case LAYOUT_RIGHT:
        offset = -total + stepX * 0.5f;
        break;
    }
    for (u32 i = 0; i < num; i++) {
        rect[i][0] = x + offset + stepX * i;
        rect[i][1] = y;
        rect[i][2] = width;
        rect[i][3] = height;
    }
}

int Layout3Number(f32 *rect0, f32 *rect1, f32 *rect2, f32 x, f32 y, f32 stepX, f32 width, f32 height)
{
    f32 *rect[3];
    int num = 0;
    if (rect0) {
        rect[0] = rect0;
        rect[1] = rect1;
        rect[2] = rect2;
        num = 3;
    } else if (rect1) {
        rect[0] = rect1;
        rect[1] = rect2;
        rect[2] = NULL;
        num = 2;
    } else if (rect2) {
        rect[0] = rect2;
        rect[1] = NULL;
        rect[2] = NULL;
        num = 1;
    } else {
        rect[0] = NULL;
        rect[1] = NULL;
        rect[2] = NULL;
    }
    SetLayoutString(rect, num, x, y, stepX, height, width, height, LAYOUT_CENTER);
    return num;
}

f32 *LimitRect(f32 *rect, f32 *limit)
{
    rect[0] = MAX(rect[0], limit[0]);
    rect[0] = MIN(rect[0], limit[2]);
    rect[1] = MAX(rect[1], limit[1]);
    rect[1] = MIN(rect[1], limit[3]);
    rect[2] = MAX(rect[2], limit[0]);
    rect[2] = MIN(rect[2], limit[2]);
    rect[3] = MAX(rect[3], limit[1]);
    rect[3] = MIN(rect[3], limit[3]);
    return rect;
}

f32 *SetRectFVEC(f32 *out, f32 *size)
{
    out[0] = size[0];
    out[1] = size[1];
    out[2] = out[0] + size[2];
    out[3] = out[1] + size[3];
    return out;
}

f32 *SetSizeFVEC(f32 *out, f32 *rect)
{
    out[0] = rect[0];
    out[1] = rect[1];
    out[2] = rect[2] - rect[0];
    out[3] = rect[3] - rect[1];
    return out;
}

f32 *VectorBlend(f32 *out, f32 *a, f32 *b, f32 rate)
{
    VEC partA;
    VEC partB;
    sceVu0ScaleVector(partA, a, rate);
    sceVu0ScaleVector(partB, b, 1.0f - rate);
    sceVu0AddVector(out, partA, partB);
    return out;
}

f32 *VectorBlend2(f32 *out, f32 *a, f32 *b, f32 *rate)
{
    VEC one;
    VEC rateB;
    VEC partA;
    VEC partB;
    one[0] = 1.0f;
    one[1] = 1.0f;
    one[2] = 1.0f;
    one[3] = 1.0f;
    sceVu0SubVector(rateB, one, rate);
    sceVu0MulVector(partA, a, rate);
    sceVu0MulVector(partB, b, rateB);
    sceVu0AddVector(out, partA, partB);
    return out;
}

f32 FloatBlend(f32 a, f32 b, f32 rate)
{
    return a * rate + b * (1.0f - rate);
}

f32 *ColorBlend(f32 *out, f32 *a, f32 *b)
{
    sceVu0MulVector(out, a, b);
    sceVu0DivVectorXYZ(out, out, 255.0f);
    out[3] *= 1.0f / 127.0f;
    return out;
}

void *GetPtrAddOffset(void *ptr, u32 offset)
{
    return (u8 *)ptr + offset;
}

f32 GetMapPosY(f32 *pos)
{
    VEC bottom;
    VEC top;
    u32 hit;
    copyVec(bottom, pos);
    copyVec(top, pos);
    top[1] = 100000.0f;
    bottom[1] = -100000.0f;
    u32 *poly = cAD.HitCheck(hit, top, bottom, ATARI_GROUND, 0, 0, NULL, NULL);
    if (hit) {
        cAD.getKoten(poly, 0, top);
        return top[1];
    }
    return -100000000.0f;
}

/* One frame of the animation of an image: from start to wait in startTime frames, waitTime frames there, then to end in
   endTime frames. out: its position and colour now; stop: the time stands still. Returns the action. loop makes no
   difference. */
u32 SetAction_Reverse(cActionCtrl *ctrl, ActionPeace *out, f32 startTime, ActionPeace *start, f32 waitTime, ActionPeace *wait, f32 endTime,
                      ActionPeace *end, bool loop, bool stop)
{
    f32 time;
    f32 rate;
    switch (ctrl->getAction()) {
    case cActionCtrl::ACTION_START:
        *out = *start;
        ctrl->setAction(cActionCtrl::ACTION_IN);
        /* fall through */
    case cActionCtrl::ACTION_IN:
    case cActionCtrl::ACTION_OUT:
        time = ctrl->getAction() == cActionCtrl::ACTION_IN ? startTime : endTime;
        rate = ctrl->getFrame() / time;
        rate = MAX(rate, 0.0f);
        rate = MIN(rate, 1.0f);
        if (ctrl->getAction() == cActionCtrl::ACTION_IN) {
            VectorBlend(out->rect, wait->rect, start->rect, rate);
            VectorBlend(out->rgba, wait->rgba, start->rgba, rate);
        } else {
            VectorBlend(out->rect, end->rect, wait->rect, rate);
            VectorBlend(out->rgba, end->rgba, wait->rgba, rate);
        }
        if (!stop)
            ctrl->addFrame();
        if (ctrl->getFrame() > time) {
            if (ctrl->getAction() == cActionCtrl::ACTION_IN)
                ctrl->setAction(cActionCtrl::ACTION_WAIT);
            else if (ctrl->getAction() == cActionCtrl::ACTION_OUT)
                ctrl->setAction(cActionCtrl::ACTION_STOP);
        }
        break;
    case cActionCtrl::ACTION_WAIT:
        if (!stop)
            ctrl->addFrame();
        *out = *wait;
        if (ctrl->getFrame() > waitTime)
            ctrl->setAction(cActionCtrl::ACTION_OUT);
        break;
    case cActionCtrl::ACTION_STOP:
        ctrl->setAction(cActionCtrl::ACTION_END);
        if (loop == true) {
            *out = *end;
            break;
        }
        /* fall through */
    case cActionCtrl::ACTION_END:
        *out = *end;
        break;
    }
    return ctrl->getAction();
}

u32 SetAction_Reverse(cActionCtrl *ctrl, ActionPeace *out, Action3 *action, bool loop, bool stop)
{
    return SetAction_Reverse(ctrl, out, action->startTime, &action->start, action->waitTime, &action->wait, action->endTime, &action->end, loop, stop);
}

/* One frame of the animation of an image from a to b in time frames; begun with ACTION_LOOP_START it repeats itself. */
u32 SetAction_Loop(cActionCtrl *ctrl, ActionPeace *out, f32 time, ActionPeace *a, ActionPeace *b)
{
    f32 rate;
    switch (ctrl->getAction()) {
    case cActionCtrl::ACTION_START:
    case cActionCtrl::ACTION_LOOP_START:
        *out = *a;
        if (ctrl->getAction() == cActionCtrl::ACTION_LOOP_START)
            ctrl->setAction(cActionCtrl::ACTION_LOOP);
        else
            ctrl->setAction(cActionCtrl::ACTION_IN);
        break;
    case cActionCtrl::ACTION_IN:
    case cActionCtrl::ACTION_LOOP:
        rate = ctrl->getFrame() / time;
        VectorBlend(out->rect, b->rect, a->rect, rate);
        VectorBlend(out->rgba, b->rgba, a->rgba, rate);
        if (ctrl->getFrame() >= time) {
            if (ctrl->getAction() == cActionCtrl::ACTION_LOOP)
                ctrl->setAction(cActionCtrl::ACTION_LOOP_START);
            else
                ctrl->setAction(cActionCtrl::ACTION_STOP);
        } else {
            ctrl->addFrame();
        }
        break;
    case cActionCtrl::ACTION_STOP:
        ctrl->setAction(cActionCtrl::ACTION_END);
        /* fall through */
    case cActionCtrl::ACTION_END:
        *out = *b;
        break;
    }
    return ctrl->getAction();
}
