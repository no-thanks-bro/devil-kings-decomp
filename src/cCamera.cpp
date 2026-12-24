#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cPlCtrl.h"
#include "em_sub.h"
#include "hdd.h"
#include "libc.h"
#include "global.h"
#include "pad.h"
#include "sub_draw.h"
#include "include_asm.h"

#define RADIAN (PI / 180.0f)

/* The file of a camera motion: how many frames it has and where the lists of its values begin. */
struct CAMERA_MOTION
{
    enum
    {
        TRACK_POS = 0,    /* x, y, z one after the other */
        TRACK_TARGET = 1, /* the same */
        TRACK_ROLL = 2,
        TRACK_FOV = 3,
        TRACK_MAX = 4
    };
    u16 frameNum;         /* 0x00 */
    u8 field_0x02[0x12];
    u32 track[TRACK_MAX]; /* 0x14 */
};

namespace
{
void *pData_00 = NULL;
}

/* When the steps of the ride of a super combo end. */
static u32 scdTimeTbl[] = {35, 65, 95};

extern int resetCameraSuperComboTbl[];

/* The same file as pData_00. */
static void *pScdMotion;

void cCamera::initialize()
{
    VEC firstUp = {0.0f, -1.0f, 0.0f, 1.0f};
    VEC firstView = {0.0f, 0.0f, -1.0f, 1.0f};

    memset(&ofs_cam_data, 0, sizeof(ofs_cam_data));
    copyVec(up, firstUp);
    copyVec(view, firstView);
    copyVec(upBase, firstUp);
    copyVec(viewBase, firstView);
    reset();

    cPl *player = PlCtrl.pPl;
    VEC origin = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC place = {0.0f, 0.0f, 0.0f, 1.0f};
    if (player) {
        VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
        MTX mat;
        behind[2] = -ofs_cam_data.dist;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, player->ang[1]);
        sceVu0ApplyMatrix(behind, mat[0], behind);
        capVu0AddVectorXYZ(behind, player->pos, behind);
        behind[1] += ofs_cam_data.height;
        copyVec(place, player->pos);
        place[1] += ofs_cam_data.targetY;
        set_pos_view(behind, place);
    } else {
        place[0] = 0.0f;
        place[1] = 0.0f;
        place[2] = 80.0f;
        set_pos_view(place, origin);
    }
    motion = NULL;
    motionFrameNum = 0;
    motionFirstFrame = 0;
    rotFrame = 0;
    stickAngle = 0.0f;
    startStickAngle = 0.0f;
    nowStickAngle = 0.0f;
    goalStickAngle = 0.0f;
    field_0x710 = 0;
    field_0x714 = 0;
    field_0x718 = 0;
    field_0x71c = 0.0f;
    field_0x720 = 0.0f;
    field_0x724 = 0.0f;
    field_0x728 = 0.0f;
    field_0x72c = 0.0f;
    field_0x730 = 0.0f;
    field_0x740 = 0;
    field_0x744 = 0;
    field_0x748 = 0;
    field_0x522 = 0;
    field_0x520 = 0;
    field_0x47d = 0;
    viewMode = 0;
    viewModeOld = 0;
    hitObjNum = 0;
    hitObjNumOld = 0;
    for (int i = 0; i < HIT_OBJ_MAX; i++) {
        hitObj[i] = NULL;
        hitObjOld[i] = NULL;
    }
    field_0x1c0 = 5.0f;
    field_0x1cc = 5.0f;
    field_0x1b0 = -3.5f;
    field_0x1b4 = 8.5f;
    field_0x1b8 = -1.0f;
    field_0x1bc = 5.5f;
    field_0x1d4 = -4.0f;
    field_0x1c4 = 0.0f;
    field_0x1c8 = 0.0f;
    field_0x1d0 = 0.0f;
    field_0x1d8 = 0.0f;
    field_0x1dc = 0.0f;
    field_0x1e0 = 0.0f;
    field_0x1e4 = 0.0f;
    scdTime = scdTimeTbl[0];
    scdTimeAll = 0;
    seqPlaying = 0;
    seqIndex = 0;
    isFixed = 0;
    evPlaying = 0;
    copyVec(posOld, pos);
    copyVec(targetOld, target);
    field_0x878 = 600.0f;
    memset(seqWork, 0, sizeof(seqWork));
    moveTime = 0;
    field_0x810 = 0;
    field_0x814 = 0;
    field_0x818 = 0;
    field_0x81c = 0.5f;
    field_0x820 = 0;
    isEvPl = 0;
    isBackRot = 0;
    reqBackRot = 0;
    field_0x8b0 = 0;
    memset(evTargetOfs, 0, sizeof(evTargetOfs));
    memset(evOfs, 0, sizeof(evOfs));
    memset(&plAction, 0, sizeof(plAction));
    memset(field_0x760, 0, sizeof(field_0x760));
    explPower = 0.0f;
    field_0x1f4 = 0.0f;
    field_0x1f8 = 0.0f;
    field_0x1fc = 0;
    field_0x8b4 = 0;
    field_0x8b8 = 0;
    memset(beforeTarget, 0, sizeof(beforeTarget));
    memset(beforePos, 0, sizeof(beforePos));
    memset(field_0x830, 0, sizeof(field_0x830));
    memset(gatlingGoal, 0, sizeof(gatlingGoal));
    memset(field_0x850, 0, sizeof(field_0x850));
    memset(gatlingStart, 0, sizeof(gatlingStart));
    field_0x870 = 0;
    field_0x750 = 0;
    saveEvFrame = 0;
    saveEvData = NULL;
    memset(saveTarget, 0, sizeof(saveTarget));
    memset(savePos, 0, sizeof(savePos));
    memset(saveEvOfs, 0, sizeof(saveEvOfs));
    reqPlCamera = 0;
    mode = MODE_NORMAL;
    step = 0;
    field_0x7e2 = 0;
    explStep = 0;
    field_0x7ec = 0;
    field_0x7ee = 0;
}

void cCamera::load_motion_data()
{
    if (!pData_00) {
        pData_00 = FileReadAlloc("/muhon/data/ec/ec000_006.cam", cMemory::HEAP_MOVIE, NULL);
        pScdMotion = pData_00;
    }
}

int cCamera::get_lastframe()
{
    return motionFrameNum;
}

void cCamera::return_event()
{
    mode = saveMode;
    step = saveStep;
    explStep = saveExplStep;
    field_0x7e2 = field_0x7ea;
    fov = 50.0f;
}

void cCamera::prepare_event()
{
    saveMode = mode;
    saveStep = step;
    saveExplStep = explStep;
    field_0x7ea = field_0x7e2;
    mode = MODE_EVENT;
    field_0x3f0 = 0;
}

void cCamera::set_motion(void *data)
{
    CAMERA_MOTION *file = (CAMERA_MOTION *)data;
    u32 track[CAMERA_MOTION::TRACK_MAX];
    u16 *list;
    u16 size;

    motion = data;
    motionFrameNum = file->frameNum;
    track[0] = file->track[0];
    track[1] = file->track[1];
    track[2] = file->track[2];
    track[3] = file->track[3];
    list = (u16 *)((u8 *)data + track[0]);
    size = list[0] * 2 + 2;
    motionPadding = 0;
    if (size % 4)
        motionPadding = 4 - size % 4;
    motionFirstFrame = list[1];
}

INCLUDE_ASM(set_motion_frame__7cCameraUs);

void cCamera::ReflectEvCamData(EVCAM_DATA *data)
{
    OFS_CAM_DATA *ofs = &ofs_cam_data;
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    f32 angY;

    if (evPlaying == 1)
        return;
    switch (data->kind) {
    case EVCAM_DATA::KIND_PL:
        ofs->dist = data->dist;
        ofs->height = data->height;
        ofs->ofs[0] = data->target[0];
        ofs->ofs[1] = data->target[1];
        ofs->ofs[2] = data->target[2];
        isEvPl = 1;
        CamWork.isFixed = 0;
        break;
    case EVCAM_DATA::KIND_PL_WAIT:
        isEvPl = 1;
        CamWork.isFixed = 1;
        break;
    case EVCAM_DATA::KIND_GL0:
        isEvPl = 0;
        target[0] = data->target[0];
        target[1] = data->target[1];
        target[2] = data->target[2];
        pos[0] = data->pos[0];
        pos[1] = data->pos[1];
        pos[2] = data->pos[2];
        CamWork.isFixed = 1;
        break;
    case EVCAM_DATA::KIND_GL1:
        isEvPl = 0;
        angY = Adjust_theta(data->angY * RADIAN);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, angY);
        behind[2] = -data->dist;
        evPos[0] = 0.0f;
        evPos[1] = 0.0f;
        evPos[2] = 0.0f;
        evPos[3] = 1.0f;
        sceVu0ApplyMatrix(evPos, mat[0], behind);
        capVu0AddVectorXYZ(evPos, evPos, data->target);
        evPos[3] = 1.0f;
        target[0] = data->target[0];
        target[1] = data->target[1];
        target[2] = data->target[2];
        pos[0] = evPos[0];
        pos[1] = data->height;
        pos[2] = evPos[2];
        CamWork.isFixed = 1;
        break;
    case EVCAM_DATA::KIND_TRACE:
        isEvPl = 0;
        angY = Adjust_theta(data->angY * RADIAN);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, angY);
        behind[2] = -data->dist;
        sceVu0ApplyMatrix(evPos, mat[0], behind);
        capVu0AddVectorXYZ(evPos, evPos, pPl->pos);
        evPos[3] = 1.0f;
        target[0] = pPl->pos[0];
        target[1] = pPl->pos[1];
        target[2] = pPl->pos[2];
        pos[0] = evPos[0];
        pos[1] = data->height;
        pos[2] = evPos[2];
        CamWork.isFixed = 1;
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::SetSeqEventWorkLiner(int no, int time, f32 height, f32 dist, f32 targetY, f32 d, f32 fov, f32 ofsX, f32 ofsY,
                                   f32 ofsZ)
{
    EV_CAMERA_WORK *work = &seqWork[no];
    work->time = time;
    work->height = height;
    work->dist = dist;
    work->targetY = targetY;
    work->field_0x1c = d;
    work->fov = fov;
    work->ofs[0] = ofsX;
    work->ofs[1] = ofsY;
    work->ofs[2] = ofsZ;
    work->kind = EV_CAMERA_WORK::KIND_LINER;
}

void cCamera::SetSeqEventWorkStop(int no, int time)
{
    EV_CAMERA_WORK *work = &seqWork[no];
    work->time = time;
    work->kind = EV_CAMERA_WORK::KIND_STOP;
}

void cCamera::SetSeqEventWorkWait(int no, int time)
{
    EV_CAMERA_WORK *work = &seqWork[no];
    work->time = time;
    work->kind = EV_CAMERA_WORK::KIND_WAIT;
}

void cCamera::SetSeqEventWorkEnd(int no)
{
    seqWork[no].kind = EV_CAMERA_WORK::KIND_END;
}

void cCamera::Liner(f32 *out, f32 from, f32 to, int frame, int time)
{
    *out = from + (to - from) / time * frame;
}

void cCamera::StopSeqEvent(int time, f32 height, f32 dist, f32 targetY, f32 d, f32 fov)
{
    memset(seqWork, 0, sizeof(seqWork));
    seqPlaying = 1;
    seqIndex = 0;
    SetSeqEventWorkLiner(0, time, height, dist, targetY, d, fov, 0.0f, 0.0f, 0.0f);
    SetSeqEventWorkEnd(1);
    evPlaying = 0;
    evFrame = 0;
    evStep = 0;
    evIndex = 0;
    isEvPl = 0;
    CamWork.isFixed = 0;
}

void cCamera::ReqSeqEvent(int no)
{
}

void cCamera::SeqEventLiner(EV_CAMERA_WORK *work)
{
    OFS_CAM_DATA *ofs = &ofs_cam_data;
    switch (work->step) {
    case 0:
        ofs->startHeight = ofs->height;
        ofs->startDist = ofs->dist;
        ofs->startTargetY = ofs->targetY;
        ofs->startField_0x14 = ofs->field_0x14;
        ofs->startFov = ofs->fov;
        ofs->startOfs[0] = ofs->ofs[0];
        ofs->startOfs[1] = ofs->ofs[1];
        ofs->startOfs[2] = ofs->ofs[2];
        work->frame = 1;
        work->step++;
    case 1:
        Liner(&ofs->height, ofs->startHeight, work->height, work->frame, work->time);
        Liner(&ofs->dist, ofs->startDist, work->dist, work->frame, work->time);
        Liner(&ofs->targetY, ofs->startTargetY, work->targetY, work->frame, work->time);
        Liner(&ofs->field_0x14, ofs->startField_0x14, work->field_0x1c, work->frame, work->time);
        Liner(&ofs->fov, ofs->startFov, work->fov, work->frame, work->time);
        Liner(&ofs->fov, ofs->startFov, work->fov, work->frame, work->time);
        Liner(&ofs->ofs[0], ofs->startOfs[0], work->ofs[0], work->frame, work->time);
        Liner(&ofs->ofs[1], ofs->startOfs[1], work->ofs[1], work->frame, work->time);
        Liner(&ofs->ofs[2], ofs->startOfs[2], work->ofs[2], work->frame, work->time);
        work->frame++;
        if (work->frame == work->time + 1)
            work->step++;
        break;
    case 2:
        work->step = 0;
        seqIndex++;
        if (seqIndex == SEQ_WORK_MAX)
            seqIndex = 0;
        break;
    }
}

void cCamera::SeqEventStop(EV_CAMERA_WORK *work)
{
    switch (work->step) {
    case 0:
        isFixed = 1;
        work->frame = 1;
        work->step++;
    case 1:
        work->frame++;
        if (work->frame == work->time + 1) {
            isFixed = 0;
            work->step++;
        }
        break;
    case 2:
        work->step = 0;
        seqIndex++;
        if (seqIndex == SEQ_WORK_MAX) {
            seqIndex = 0;
            isEvPl = 0;
        }
        break;
    }
}

void cCamera::SeqEventWait(EV_CAMERA_WORK *work)
{
    switch (work->step) {
    case 0:
        work->frame = 1;
        work->step = 1;
    case 1:
        work->frame++;
        if (work->frame == work->time + 1)
            work->step++;
        break;
    case 2:
        work->step = 0;
        seqIndex++;
        if (seqIndex == SEQ_WORK_MAX)
            seqIndex = 0;
        break;
    }
}

void cCamera::SeqEventEnd(EV_CAMERA_WORK *work)
{
    seqPlaying = 0;
    seqIndex = 0;
}

int cCamera::IsEvCamPlaying()
{
    return evPlaying;
}

int cCamera::IsEventPlaying()
{
    return seqPlaying;
}

int cCamera::IsStopPlayng()
{
    return evStop;
}

void cCamera::EventStopPlaying()
{
    evStop = 1;
}

void cCamera::EventRestart()
{
    evStop = 0;
}

void cCamera::SaveCameraEvent()
{
    saveEvFrame = evFrame;
    saveEvData = evData;
    copyVec(saveTarget, beforeTarget);
    copyVec(savePos, beforePos);
    copyVec(saveEvOfs, evOfs);
}

void cCamera::ReqSaveEventCamera()
{
    copyVec(beforeTarget, saveTarget);
    copyVec(beforePos, savePos);
    ReqEventCameraAtPos((u8 *)saveEvData, saveEvOfs);
}

/* Moves every place of the ride. */
#define ADD_EV_OFS()                \
    {                               \
        evNow.target[0] += evOfs[0];  \
        evNow.target[1] += evOfs[1];  \
        evNow.target[2] += evOfs[2];  \
        evNow.height += evOfs[1];     \
        evFrom.target[0] += evOfs[0]; \
        evFrom.target[1] += evOfs[1]; \
        evFrom.target[2] += evOfs[2]; \
        evFrom.height += evOfs[1];    \
        evTo.target[0] += evOfs[0];   \
        evTo.target[1] += evOfs[1];   \
        evTo.target[2] += evOfs[2];   \
        evTo.height += evOfs[1];      \
    }

void cCamera::ReqEventCameraAtPos(u8 *data, f32 *ofs)
{
    if (evPlaying == 1)
        SaveCameraEvent();
    else
        saveEvData = NULL;
    u32 num = *(u32 *)data;
    data += 4;
    evPlaying = 1;
    copyVec(beforeTarget, target);
    copyVec(beforePos, pos);
    evFrame = 0;
    evStep = 0;
    evData = (EVCAM_DATA *)data;
    evNow = ((EVCAM_DATA *)data)[0];
    evFrom = ((EVCAM_DATA *)data)[0];
    evTo = ((EVCAM_DATA *)data)[1];
    evTargetOfs[0] = 0.0f;
    evTargetOfs[1] = 0.0f;
    evTargetOfs[2] = 0.0f;
    evTargetOfs[3] = 0.0f;
    copyVec(evOfs, ofs);
    ADD_EV_OFS();
    evTime = evTo.time;
    evNum = num - 1;
    evIndex = 0;
    evStop = 0;
    evFrameAll = 0;
    evTimeAll = 0;
    for (u32 i = 0; i < num; i++)
        evTimeAll += ((EVCAM_DATA *)data)[i].time;
    switch (evData[0].kind) {
    case EVCAM_DATA::KIND_PL:
    case EVCAM_DATA::KIND_PL_WAIT:
        isEvPl = 1;
        break;
    default:
        isEvPl = 0;
        break;
    }
}

void cCamera::ReqEventCameraViewOffset(u8 *data, f32 *ofs)
{
    if (evPlaying == 1)
        SaveCameraEvent();
    else
        saveEvData = NULL;
    u32 num = *(u32 *)data;
    data += 4;
    evPlaying = 1;
    copyVec(beforeTarget, target);
    copyVec(beforePos, pos);
    evFrame = 0;
    evStep = 0;
    evData = (EVCAM_DATA *)data;
    evNow = ((EVCAM_DATA *)data)[0];
    evFrom = ((EVCAM_DATA *)data)[0];
    evTo = ((EVCAM_DATA *)data)[1];
    evOfs[0] = 0.0f;
    evOfs[1] = 0.0f;
    evOfs[2] = 0.0f;
    evOfs[3] = 0.0f;
    copyVec(evTargetOfs, ofs);
    ADD_EV_OFS();
    evTime = evTo.time;
    evNum = num - 1;
    evIndex = 0;
    evStop = 0;
    evFrameAll = 0;
    evTimeAll = 0;
    for (u32 i = 0; i < num; i++)
        evTimeAll += ((EVCAM_DATA *)data)[i].time;
    switch (evData[0].kind) {
    case EVCAM_DATA::KIND_PL:
    case EVCAM_DATA::KIND_PL_WAIT:
        isEvPl = 1;
        break;
    default:
        isEvPl = 0;
        break;
    }
}

void cCamera::ReqEventCamera(u8 *data)
{
    if (evPlaying == 1)
        SaveCameraEvent();
    else
        saveEvData = NULL;
    u32 num = *(u32 *)data;
    data += 4;
    evPlaying = 1;
    copyVec(beforeTarget, target);
    copyVec(beforePos, pos);
    evFrame = 0;
    evStep = 0;
    evData = (EVCAM_DATA *)data;
    evNow = ((EVCAM_DATA *)data)[0];
    evFrom = ((EVCAM_DATA *)data)[0];
    evTo = ((EVCAM_DATA *)data)[1];
    evOfs[0] = 0.0f;
    evOfs[1] = 0.0f;
    evOfs[2] = 0.0f;
    evOfs[3] = 0.0f;
    evTargetOfs[0] = 0.0f;
    evTargetOfs[1] = 0.0f;
    evTargetOfs[2] = 0.0f;
    evTargetOfs[3] = 0.0f;
    evTime = evTo.time;
    evNum = num - 1;
    evIndex = 0;
    evStop = 0;
    evFrameAll = 0;
    evTimeAll = 0;
    for (u32 i = 0; i < num; i++)
        evTimeAll += ((EVCAM_DATA *)data)[i].time;
    switch (evData[0].kind) {
    case EVCAM_DATA::KIND_PL:
    case EVCAM_DATA::KIND_PL_WAIT:
        isEvPl = 1;
        break;
    default:
        isEvPl = 0;
        break;
    }
}

void cCamera::ReqEventCamera(int no, int num, EVCAM_DATA *data)
{
    if (num < 2)
        return;
    copyVec(beforeTarget, target);
    copyVec(beforePos, pos);
    evPlaying = 1;
    evFrame = 0;
    evStep = 0;
    evData = data;
    CopyEVCAM_DATA(&evNow, &data[0]);
    CopyEVCAM_DATA(&evFrom, &data[0]);
    CopyEVCAM_DATA(&evTo, &data[1]);
    evTargetOfs[0] = 0.0f;
    evTargetOfs[1] = 0.0f;
    evTargetOfs[2] = 0.0f;
    evTargetOfs[3] = 0.0f;
    evTime = evTo.time;
    evNum = num - 1;
    evIndex = 0;
    evStop = 0;
    evFrameAll = 0;
    evTimeAll = 0;
    for (int i = 0; i < num; i++)
        evTimeAll += data[i].time;
    switch (evData[0].kind) {
    case EVCAM_DATA::KIND_PL:
    case EVCAM_DATA::KIND_PL_WAIT:
        isEvPl = 1;
        break;
    default:
        isEvPl = 0;
        break;
    }
}

void cCamera::StopEventCamera()
{
    evStop = 0;
    evPlaying = 0;
    evFrame = 0;
    evStep = 0;
    evTime = 0;
    evIndex = 0;
    evNum = 0;
    isEvPl = 0;
}

void cCamera::CopyEVCAM_DATA(EVCAM_DATA *to, EVCAM_DATA *from)
{
    to->target[0] = from->target[0];
    to->target[1] = from->target[1];
    to->target[2] = from->target[2];
    to->target[3] = from->target[3];
    to->pos[0] = from->pos[0];
    to->pos[1] = from->pos[1];
    to->pos[2] = from->pos[2];
    to->pos[3] = from->pos[3];
    to->time = from->time;
    to->height = from->height;
    to->dist = from->dist;
    to->kind = from->kind;
    to->angY = from->angY;
}

void cCamera::EventCameraPL(volatile EVCAM_DATA *data)
{
    OFS_CAM_DATA *ofs = &ofs_cam_data;
    switch (evStep) {
    case 0:
        if (evTo.kind != EVCAM_DATA::KIND_PL_WAIT) {
            CamWork.isFixed = 0;
        } else {
            ofs->dist = evNow.dist;
            ofs->height = evNow.height;
        }
        evStep++;
        evFrame = 1;
        evTime = evTo.time;
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
    case 1:
        if (evTo.kind != EVCAM_DATA::KIND_PL_WAIT) {
            Liner(&evNow.height, evFrom.height, evTo.height, evFrame, evTime);
            Liner(&evNow.dist, evFrom.dist, evTo.dist, evFrame, evTime);
            Liner(&evNow.target[0], evFrom.target[0], evTo.target[0], evFrame, evTime);
            Liner(&evNow.target[1], evFrom.target[1], evTo.target[1], evFrame, evTime);
            Liner(&evNow.target[2], evFrom.target[2], evTo.target[2], evFrame, evTime);
            ofs->dist = evNow.dist;
            ofs->height = evNow.height;
            ofs->ofs[0] = evNow.target[0];
            ofs->ofs[1] = evNow.target[1];
            ofs->ofs[2] = evNow.target[2];
        } else if (evFrame == 2) {
            CamWork.isFixed = 1;
        }
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
                isEvPl = 0;
            } else if (evTo.kind != EVCAM_DATA::KIND_PL_WAIT) {
                CopyEVCAM_DATA(&evNow, &evData[evIndex]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            } else {
                CopyEVCAM_DATA(&evNow, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::EventCameraPLWait(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0:
        CamWork.isFixed = 1;
        evFrame = 1;
        evStep++;
        evTime = evTo.time;
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
    case 1:
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
                isEvPl = 0;
            } else {
                CopyEVCAM_DATA(&evNow, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::EventCameraGL0(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0:
        CamWork.isFixed = 1;
        evTime = evTo.time;
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
        evStep++;
        evFrame = 1;
    case 1:
        Liner(&evNow.target[0], evFrom.target[0], evTo.target[0], evFrame, evTime);
        Liner(&evNow.target[1], evFrom.target[1], evTo.target[1], evFrame, evTime);
        Liner(&evNow.target[2], evFrom.target[2], evTo.target[2], evFrame, evTime);
        Liner(&evNow.pos[0], evFrom.pos[0], evTo.pos[0], evFrame, evTime);
        Liner(&evNow.pos[1], evFrom.pos[1], evTo.pos[1], evFrame, evTime);
        Liner(&evNow.pos[2], evFrom.pos[2], evTo.pos[2], evFrame, evTime);
        target[0] = evNow.target[0];
        target[1] = evNow.target[1];
        target[2] = evNow.target[2];
        pos[0] = evNow.pos[0];
        pos[1] = evNow.pos[1];
        pos[2] = evNow.pos[2];
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
            } else {
                CopyEVCAM_DATA(&evNow, &evData[evIndex]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::EventCameraGL1(volatile EVCAM_DATA *data)
{
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    f32 angY;

    switch (evStep) {
    case 0:
        CamWork.isFixed = 1;
        evTime = evTo.time;
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
        evStep++;
        evFrame = 1;
    case 1:
        Liner(&evNow.height, evFrom.height, evTo.height, evFrame, evTime);
        Liner(&evNow.dist, evFrom.dist, evTo.dist, evFrame, evTime);
        Liner(&evNow.angY, evFrom.angY, evTo.angY, evFrame, evTime);
        Liner(&evNow.target[0], evFrom.target[0], evTo.target[0], evFrame, evTime);
        Liner(&evNow.target[1], evFrom.target[1], evTo.target[1], evFrame, evTime);
        Liner(&evNow.target[2], evFrom.target[2], evTo.target[2], evFrame, evTime);
        angY = Adjust_theta(evNow.angY * RADIAN);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, angY);
        behind[2] = -evNow.dist;
        evPos[0] = 0.0f;
        evPos[1] = 0.0f;
        evPos[2] = 0.0f;
        evPos[3] = 1.0f;
        sceVu0ApplyMatrix(evPos, mat[0], behind);
        capVu0AddVectorXYZ(evPos, evPos, evNow.target);
        evPos[3] = 1.0f;
        target[0] = evNow.target[0];
        target[1] = evNow.target[1];
        target[2] = evNow.target[2];
        pos[0] = evPos[0];
        pos[1] = evNow.height;
        pos[2] = evPos[2];
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
            } else {
                CopyEVCAM_DATA(&evNow, &evData[evIndex]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
                ADD_EV_OFS();
                if (evTo.kind == EVCAM_DATA::KIND_SHAKE)
                    CopyEVCAM_DATA(&evNow, &evTo);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::EventCameraTrace(volatile EVCAM_DATA *data)
{
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    f32 angY;

    switch (evStep) {
    case 0:
        CamWork.isFixed = 1;
        evTime = evTo.time;
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
        evStep++;
        evFrame = 1;
    case 1:
        Liner(&evNow.height, evFrom.height, evTo.height, evFrame, evTime);
        Liner(&evNow.dist, evFrom.dist, evTo.dist, evFrame, evTime);
        Liner(&evNow.angY, evFrom.angY, evTo.angY, evFrame, evTime);
        angY = Adjust_theta(evNow.angY * RADIAN);
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, angY);
        behind[2] = -evNow.dist;
        sceVu0ApplyMatrix(evPos, mat[0], behind);
        capVu0AddVectorXYZ(evPos, evPos, pPl->pos);
        evPos[3] = 1.0f;
        target[0] = pPl->pos[0] + evTargetOfs[0];
        target[1] = pPl->pos[1] + evTargetOfs[1];
        target[2] = pPl->pos[2] + evTargetOfs[2];
        pos[0] = evPos[0];
        pos[1] = evPos[1] + evNow.height;
        pos[2] = evPos[2];
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
            } else {
                CopyEVCAM_DATA(&evNow, &evData[evIndex]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

void cCamera::EventCameraShake(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0:
        CamWork.isFixed = 1;
        evTime = evTo.time;
        explPower = evTo.pos[0];
        if (evTime == 0) {
            evIndex = 0;
            evPlaying = 0;
            isEvPl = 0;
            return;
        }
        evStep++;
        evFrame = 1;
    case 1:
        evFrame++;
        if (evFrame == evTime + 1) {
            Start_Shake_Camera();
            explKind = 5;
            explStep = 1;
            evStep = 0;
            evIndex++;
            if (evIndex != evNum) {
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
                evNow.kind = evTo.kind;
                copyVec(evNow.target, target);
                evFrom.kind = evTo.kind;
                copyVec(evFrom.target, target);
                evTo.target[0] += evOfs[0];
                evTo.target[1] += evOfs[1];
                evTo.target[2] += evOfs[2];
                evTo.height += evOfs[1];
                return;
            }
            evIndex = 0;
            evPlaying = 0;
        }
        break;
    }
    move_expl();
}

void cCamera::EventCameraMain()
{
    switch (evNow.kind) {
    case EVCAM_DATA::KIND_PL:
        EventCameraPL(&evData[evIndex]);
        break;
    case EVCAM_DATA::KIND_PL_WAIT:
        EventCameraPLWait(&evData[evIndex]);
        break;
    case EVCAM_DATA::KIND_GL0:
        EventCameraGL0(&evData[evIndex]);
        break;
    case EVCAM_DATA::KIND_GL1:
        EventCameraGL1(&evData[evIndex]);
        break;
    case EVCAM_DATA::KIND_TRACE:
        EventCameraTrace(&evData[evIndex]);
        break;
    case EVCAM_DATA::KIND_SHAKE:
        EventCameraShake(&evData[evIndex]);
        break;
    }
    evFrameAll++;
}

void cCamera::EventCameraMove()
{
    if (evPlaying == 0)
        return;
    if (evStop == 1)
        return;
    EventCameraMain();
    move_expl();
}

void cCamera::SeqEventExecute()
{
    if (seqPlaying == 0)
        return;
    EV_CAMERA_WORK *work = &seqWork[seqIndex];
    switch (work->kind) {
    case EV_CAMERA_WORK::KIND_NONE:
        break;
    case EV_CAMERA_WORK::KIND_LINER:
        SeqEventLiner(work);
        break;
    case EV_CAMERA_WORK::KIND_STOP:
        SeqEventStop(work);
        break;
    case EV_CAMERA_WORK::KIND_WAIT:
        SeqEventWait(work);
        break;
    case EV_CAMERA_WORK::KIND_END:
        SeqEventEnd(work);
        break;
    }
}

void cCamera::Sequence()
{
    SeqEventExecute();
    EventCameraMove();
}

void cCamera::InterpolationDefaultCamera(int time)
{
    CamWork.StopSeqEvent(time, ofs_cam_data.defHeight, ofs_cam_data.defDist, ofs_cam_data.defTargetY,
                         ofs_cam_data.defField_0x14, ofs_cam_data.fov);
}

void cCamera::ResetCameraPosByFastForwarding(int time)
{
    cPl *player = PlCtrl.pPl;

    if (plAction.isSpCombo == 1 && resetCameraSuperComboTbl[player->get_PlId()]) {
        VEC place = {0.0f, 0.0f, 0.0f, 1.0f};
        VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
        MTX mat;
        ofs_cam_data.height = ofs_cam_data.defHeight;
        ofs_cam_data.dist = ofs_cam_data.defDist;
        ofs_cam_data.targetY = ofs_cam_data.defTargetY;
        ofs_cam_data.field_0x14 = ofs_cam_data.defField_0x14;
        behind[2] = -ofs_cam_data.dist;
        sceVu0UnitMatrix(mat);
        sceVu0RotMatrixY(mat, mat, player->ang[1]);
        sceVu0ApplyMatrix(behind, mat[0], behind);
        capVu0AddVectorXYZ(behind, player->pos, behind);
        behind[1] += ofs_cam_data.height;
        copyVec(place, player->pos);
        place[1] += ofs_cam_data.targetY;
        set_pos_view(behind, place);
    } else {
        set_pos_view(beforePos, beforeTarget);
    }
    ofs_cam_data.ofs[0] = 0.0f;
    ofs_cam_data.ofs[1] = 0.0f;
    ofs_cam_data.ofs[2] = 0.0f;
    ofs_cam_data.startOfs[0] = 0.0f;
    ofs_cam_data.startOfs[1] = 0.0f;
    ofs_cam_data.startOfs[2] = 0.0f;
    reqShake = 0;
    evPlaying = 0;
    evFrame = 0;
    evStep = 0;
    evIndex = 0;
    isEvPl = 0;
    CamWork.isFixed = 0;
}

void cCamera::DoFirstPerson()
{
    if (Sys.pad[0].on & SCE_PADRright) {
        reqBackRot = 1;
        for (int i = 0; i < 30; i++)
            execute();
    } else {
        reqBackRot = 0;
    }
}

void cCamera::move()
{
    copyVec(posOld, pos);
    copyVec(targetOld, target);
    Check_PlAction();
    Set_Obj_Translucent();
    Sequence();
    if (isFixed == 1)
        return;
    cPl *player = PlCtrl.pPl;
    if (PadCheck.checkPad(cPadCheck::BUTTON_CAMERA, cPadCheck::TIMING_PUSH)) {
        if (player->plFlag & 0x8000000)
            isBackRot = 0;
        else
            isBackRot = 1;
    } else {
        isBackRot = 0;
    }
    if (reqBackRot == 1) {
        isBackRot = 1;
        reqBackRot = 0;
    }
    if (fov != ofs_cam_data.fov)
        fov = fov * 0.9f + ofs_cam_data.fov * 0.1f;
    if (scdPlaying) {
        MoveSuperComboDirection();
    } else {
        switch (mode) {
        case MODE_EVENT:
            move_ev();
            break;
        case MODE_NORMAL:
            move_back_rot();
            break;
        case MODE_GATLING:
            move_gatling();
            break;
        }
    }
    SetCameraPosition();
}

/* All four values of a vector. */
static inline void setVec(VEC &to, VEC &from)
{
    to = from;
}

void cCamera::move_gatling()
{
    VEC place = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    behind[2] = -ofs_cam_data.dist;
    cPl *player = PlCtrl.pPl;
    cQUATERNION from;
    f32 zero = 0.0f;
    cQUATERNION to;
    cQUATERNION now;

    if (Sys.pad[0].leftX == 0 && Sys.pad[0].leftY == 0)
        stickAngle = zero;
    if (reqShake) {
        explStep = 1;
        explKind = 4;
        reqShake = 0;
    }
    switch (step) {
    case 0:
        field_0x7f8 = zero;
        field_0x7f0 &= ~1;
        step = 2;
        field_0x7ec = 0;
        break;
    case 1:
        switch (field_0x8b4) {
        case 0:
            field_0x8b4 = 1;
            field_0x8b8 = 0;
            break;
        case 1:
            angle[1] = player->ang[1];
            Set_CameraPosition();
            break;
        }
        break;
    case 2: {
        field_0x820 = 1;
        startDist = dist;
        rotFrame = 0;
        setVec(startTarget, target);
        setVec(startAngle, angle);
        goalAngle[0] = ofs_cam_data.field_0x04;
        goalAngle[1] = Adjust_theta(pPl->ang[1]);
        goalAngle[2] = pPl->ang[2];
        goalAngle[3] = pPl->ang[3];
        startStickAngle = 0.0f;
        nowStickAngle = 0.0f;
        goalStickAngle = Sys.pad[0].angle;
        if (plAction.sameDir)
            rotTime = 24;
        else
            rotTime = 15;
        f32 diff = ofs_cam_data.height - ofs_cam_data.defHeight;
        if ((diff < 0.0f ? -diff : diff) > 5.0f)
            ofs_cam_data.height = ofs_cam_data.defHeight;
        step = 3;
        copyVec(place, player->pos);
        place[1] += ofs_cam_data.targetY;
        copyVec(gatlingStart, target);
        field_0x870 = 0;
        copyVec(gatlingGoal, place);
    }
    case 3: {
        f32 rate = (f32)(rotFrame + 5) / (f32)rotTime;
        if (rate > 1.0f)
            rate = 1.0f;
        from.quaternion_set(up, Adjust_theta(startAngle[1] - goalAngle[1]));
        to.quaternion_set(up, 0.0f);
        now.Slerp_q(from, to, rate);
        angle[1] = Adjust_theta(now.q2r(up) + goalAngle[1]);
        capVu0SubVectorXYZ(place, pPl->pos, pPl->oldPos);
        capVu0AddVectorXYZ(target, target, place);
        nowStickAngle = startStickAngle + (goalStickAngle - startStickAngle) / rotTime * rotFrame;
        if (nowStickAngle > 0.0f && angle[1] < zero)
            nowStickAngle = -nowStickAngle;
        stickAngle = nowStickAngle;
        target[0] = gatlingStart[0] + (gatlingGoal[0] - gatlingStart[0]) / rotTime * rotFrame;
        target[1] = gatlingStart[1] + (gatlingGoal[1] - gatlingStart[1]) / rotTime * rotFrame;
        target[2] = gatlingStart[2] + (gatlingGoal[2] - gatlingStart[2]) / rotTime * rotFrame;
        rotFrame++;
        if (rotFrame == rotTime) {
            mode = MODE_GATLING;
            reqBackRot = 0;
            field_0x820 = 0;
            field_0x818 = 1;
            step = 1;
            field_0x7e2 = 0;
            explStep = 0;
            field_0x7ec = 0;
            field_0x7ee = 0;
        }
        Set_Pl_to_Cam();
        Set_CameraPosition();
        move_expl();
        break;
    }
    }
}

void cCamera::execute()
{
    if (!PlCtrl.pPl)
        return;
    if (Flg_ck(Sys.debugFlag, DBG_DEBUG_CAMERA))
        return;
    if (Flg_ck(Sys.stopFlag, 5))
        return;
    move();
    update();
    sceVu0Normalize(dir, view);
}

void cCamera::Set_Obj_Translucent()
{
    int i;

    if (!Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY)) {
        for (i = 0; i < hitObjNumOld; i++)
            hitObjOld[i]->CameraHitAlphaFadeIn();
        for (i = 0; i < hitObjNum; i++)
            hitObj[i]->CameraHitAlphaFadeOut();
    } else {
        for (i = 0; i < hitObjNumOld; i++)
            hitObjOld[i]->CameraHitAlphaFadeIn();
        for (i = 0; i < hitObjNum; i++)
            hitObj[i]->CameraHitAlphaFadeOut();
    }
    hitObjNumOld = hitObjNum;
    hitObjOld = hitObj;

    cListCtrl<EM_MOVEING> *list = &EmCtrl.field_0xd6c;
    EM_MOVEING *moving = list->first;
    f32 yellow[4];
    f32 gray[4];
    yellow[0] = 255.0f;
    yellow[1] = 255.0f;
    yellow[2] = 0.0f;
    gray[0] = 128.0f;
    gray[1] = 128.0f;
    gray[2] = 128.0f;
    while (moving) {
        cEnemyHuman *em = moving->em;
        if (!(*em->getEmflg() & 0x100000) && !(*em->getEmflg() & 0x20000)) {
            moving = moving->next;
            if (em->isGetting() && (*em->getEmflg() & EMFLG_CAMERA_ALPHA_OUT)) {
                em->CameraHitAlphaFadeIn();
                *em->getEmflg() &= ~EMFLG_CAMERA_ALPHA_OUT;
            }
            continue;
        }
        int hit = 0;
        for (OBA_SUB *oba = em->oba.sub; oba; oba = oba->next) {
            VEC obaPos;
            copyVec(obaPos, oba->field_0x00);
            obaPos[1] += oba->height * 2.0f;
            if (BalltoLine_at_ck(pos, target, obaPos, 8.0f) >= 0.0f) {
                f32 targetDist = capVu0LengthAB(pos, target);
                if (capVu0LengthAB(pos, obaPos) <= targetDist)
                    hit = 1;
                break;
            }
        }
        if (hit) {
            if (!(*em->getEmflg() & EMFLG_CAMERA_ALPHA_OUT)) {
                em->CameraHitAlphaFadeOut();
                *em->getEmflg() |= EMFLG_CAMERA_ALPHA_OUT;
            }
        } else {
            if (*em->getEmflg() & EMFLG_CAMERA_ALPHA_OUT) {
                em->CameraHitAlphaFadeIn();
                *em->getEmflg() &= ~EMFLG_CAMERA_ALPHA_OUT;
            }
        }
        if (em->isGetting() && (*em->getEmflg() & EMFLG_CAMERA_ALPHA_OUT)) {
            em->CameraHitAlphaFadeIn();
            *em->getEmflg() &= ~EMFLG_CAMERA_ALPHA_OUT;
        }
        moving = moving->next;
    }
}

void cCamera::Check_PlAction()
{
    if (pPl->plFlag & PLFLG_UMA)
        plAction.isUma = 1;
    else
        plAction.isUma = 0;
    if (pPl->plFlag & 0x10) {
        plAction.field_0x10 = 1;
        moveTime /= 2;
    } else {
        plAction.field_0x10 = 0;
    }
    if (pPl->plStatus & PL_STATUS_RYUHA) {
        plAction.isRyuha = 1;
        if (pPl->getId() == 4 && (pPl->field_0x7cc & 2))
            reqPlCamera = 1;
    } else {
        plAction.isRyuha = 0;
    }
    if (pPl->plStatus & PL_STATUS_SP_COMBO)
        plAction.isSpCombo = 1;
    else
        plAction.isSpCombo = 0;
    if (pPl->field_0x7bc & 1)
        plAction.field_0x12 = 1;
    else
        plAction.field_0x12 = 0;
    if (pPl->field_0x7bc & 0x80)
        plAction.field_0x13 = 1;
    else
        plAction.field_0x13 = 0;
    if (!isFixed && !Flg_ck(Sys.sysFlag, SYS_MOT_EVENT)) {
        if (!plAction.isSpCombo && !plAction.isRyuha && plAction.isRyuhaOld == 1) {
            if (reqPlCamera) {
                pPl->plCameraReq(1, 0);
                reqPlCamera = 0;
            } else {
                CamWork.StopSeqEvent(20, ofs_cam_data.defHeight, ofs_cam_data.defDist, ofs_cam_data.defTargetY,
                                     ofs_cam_data.defField_0x14, ofs_cam_data.fov);
            }
        } else if (!plAction.isSpCombo && plAction.isSpComboOld == 1) {
            CamWork.StopSeqEvent(20, ofs_cam_data.defHeight, ofs_cam_data.defDist, ofs_cam_data.defTargetY,
                                 ofs_cam_data.defField_0x14, ofs_cam_data.fov);
        }
    }
    plAction.isSpComboOld = plAction.isSpCombo;
    plAction.isRyuhaOld = plAction.isRyuha;
    if (pPl->plStatus & 1)
        plAction.field_0x00 = 1;
    else
        plAction.field_0x00 = 0;
    if (pPl->plStatus & 0x4000000)
        plAction.field_0x05 = 1;
    else
        plAction.field_0x05 = 0;
    if (pPl->plStatus & 8)
        plAction.field_0x01 = 1;
    else
        plAction.field_0x01 = 0;
    if (pPl->plStatus & 0x40000000)
        plAction.field_0x0b = 1;
    else
        plAction.field_0x0b = 0;
    if (Muki_ck_y(angle[1], pPl->ang[1], PI / 4))
        plAction.sameDir = 0;
    plAction.sameDir = 1; /* the game has no else here */
    if (pPl->plStatus & 0x80)
        plAction.field_0x02 = 2;
    else if (pPl->plStatus & 0x100)
        plAction.field_0x02 = 3;
    else if (pPl->plStatus & 0x200)
        plAction.field_0x02 = 1;
    else
        plAction.field_0x02 = 0;
    if (pPl->pos[0] == pPl->oldPos[0] && pPl->pos[1] == pPl->oldPos[1] && pPl->pos[2] == pPl->oldPos[2]) {
        plAction.isMove = 0;
        moveTime = 0;
    } else {
        if (pPl->pos[0] == pPl->oldPos[0])
            plAction.isMoveX = 0;
        else
            plAction.isMoveX = 1;
        if (pPl->pos[1] == pPl->oldPos[1])
            plAction.isMoveY = 0;
        else
            plAction.isMoveY = 1;
        if (pPl->pos[2] == pPl->oldPos[2])
            plAction.isMoveZ = 0;
        else
            plAction.isMoveZ = 1;
        plAction.isMove = 1;
        moveTime++;
    }
}

INCLUDE_ASM(Set_SCD_FirstContact__7cCamera);

INCLUDE_ASM(StartSuperComboDirection__7cCamera);

INCLUDE_ASM(MoveSuperComboDirection__7cCamera);

INCLUDE_ASM(SettingCamera__7cCameraPfT1PA3_f);

INCLUDE_ASM(SetCameraPosition__7cCamera);

INCLUDE_ASM(terminate__7cCamera);

INCLUDE_ASM(set_pos_view__7cCameraPfT1);

INCLUDE_ASM(set_pos_ang__7cCameraPfT1);

INCLUDE_ASM(set_view_ang__7cCameraPfT1);

INCLUDE_ASM(ReqExpl__7cCamerai);

INCLUDE_ASM(move_expl__7cCamera);

INCLUDE_ASM(move_back_rot__7cCamera);

INCLUDE_ASM(move_ev__7cCamera);

INCLUDE_ASM(move_dolly__7cCamera);

INCLUDE_ASM(SetNormalMode__7cCamera);

INCLUDE_ASM(SetFPSMode__7cCamera);

INCLUDE_ASM(SetGatlingMode__7cCamera);

INCLUDE_ASM(reset__7cCamera);

INCLUDE_ASM(calc_rot__7cCamera);

INCLUDE_ASM(set_view_mat__7cCamera);

INCLUDE_ASM(update__7cCamera);

INCLUDE_ASM(checkOverPos__7cCameraRfff);

INCLUDE_ASM(Set_ViewPosition__7cCamera);

INCLUDE_ASM(Set_Pl_to_Cam__7cCamera);

INCLUDE_ASM(SetFloatCompound__7cCameraRfffff);

INCLUDE_ASM(SetVectorCompound__7cCameraRA3_fPfT2ff);

INCLUDE_ASM(CheckShogai__7cCameraPfT1);

INCLUDE_ASM(CheckSeeThrough__7cCameraPfT1);

INCLUDE_ASM(Set_CameraPosition__7cCamera);

INCLUDE_ASM(setCameraYpos__7cCameraPf);

INCLUDE_ASM(HitCheckPoints__7cCameraPfN21);

INCLUDE_ASM(HitCheckCeiling__7cCameraPfT1);

INCLUDE_ASM(HitCheckWall__7cCameraPfN21);

INCLUDE_ASM(HitCheckFloor__7cCameraPfT1);

INCLUDE_ASM(HitCheckCameraPosKabe__7cCameraPfT1);

INCLUDE_ASM(Start_Shake_Camera__7cCamera);

INCLUDE_ASM(SetCamPos_view_ang__7cCameraPfT1f);

INCLUDE_ASM(CheckViewVolumeXZ__7cCameraPffff);

INCLUDE_ASM(CheckViewVolumeXZEm__7cCameraPffUc);

INCLUDE_ASM(__static_initialization_and_destruction_0$cCamera);

INCLUDE_ASM(_GLOBAL_$I$D__muhon_prog_cCamera.cppPXbaaa);

INCLUDE_ASM(_GLOBAL_$D$D__muhon_prog_cCamera.cpphOcaaa);
