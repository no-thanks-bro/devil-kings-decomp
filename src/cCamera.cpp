/* The camera: follows the player, and plays the camera sequences of cutscenes, super combos and special attacks. Also the
   matrices of the view. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cGame.h"
#include "cPlCtrl.h"
#include "em_sub.h"
#include "hdd.h"
#include "libc.h"
#include "global.h"
#include "pad.h"
#include "sub_draw.h"

#define RADIAN (PI / 180.0f)

/* The camera shows what is between these two distances. */
#define NEAR_Z 2.0f
#define FAR_Z 4096.0f

/* The file of a camera motion: the number of frames, and where the lists of its values start. */
struct CAMERA_MOTION
{
    enum
    {
        TRACK_POS = 0,    /* x, y, z one after the other */
        TRACK_TARGET = 1, /* x, y, z one after the other */
        TRACK_ROLL = 2,
        TRACK_FOV = 3,
        TRACK_MAX = 4
    };
    u16 frameNum;         /* 0x00 */
    u8 field_0x02[0x12];  /* 0x02: not used */
    u32 track[TRACK_MAX]; /* 0x14 */
};

namespace
{
void *pData_00 = NULL;
}

/* The frames at which the steps of the camera sequence of a super combo end. */
static u32 scdTimeTbl[] = {35, 65, 95};

/* The right stick moves the camera when it is pushed farther than this. */
#define FREE_STICK_MIN 96

/* By the number of the character: 0 = the right stick does not free the camera during the super combo. */
int freeCameraMoveTbl[] = {0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0};

/* By the number of the character: 1 = the camera goes behind the player when the super combo is skipped. */
int resetCameraSuperComboTbl[] = {0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

/* By cCamera::koyuuNo and the number of the character: 1 = during this special attack a free camera returns to the usual view. */
int koyuuCamFlgs[16][23] = {
    {0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 1, 1, 0, 1, 1, 0, 1, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1},
};

/* The same file as pData_00. */
static void *pScdMotion;

cCamera CamWork;
OFS_CAM_DATA cCamera::ofs_cam_data;

/* At the start of a battle: the camera stands behind the player and everything that moves it is off. */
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
    shakeSignY = 0;
    shakeSignX = 0;
    shakeSignZ = 0;
    shakeAmp[0] = 0.0f;
    shakeAmp[1] = 0.0f;
    shakeAmp[2] = 0.0f;
    shakeOfs[0] = 0.0f;
    shakeOfs[1] = 0.0f;
    shakeOfs[2] = 0.0f;
    shakeCountY = 0;
    shakeCountX = 0;
    shakeCountZ = 0;
    field_0x522 = 0;
    field_0x520 = 0;
    isShogai = 0;
    viewMode = VIEW_MODE_DEFAULT;
    viewModeOld = VIEW_MODE_DEFAULT;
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
    attackAhead = 0.0f;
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
    isTurned = 0;
    field_0x81c = 0.5f;
    isTurning = 0;
    isEvPl = 0;
    isBackRot = 0;
    reqBackRot = 0;
    viewKind = VIEW_NORMAL;
    memset(evTargetOfs, 0, sizeof(evTargetOfs));
    memset(evOfs, 0, sizeof(evOfs));
    memset(&plAction, 0, sizeof(plAction));
    memset(field_0x760, 0, sizeof(field_0x760));
    explPower = 0.0f;
    freeTurn = 0.0f;
    freeUp = 0.0f;
    isFree = 0;
    gatlingStep = GATLING_INIT;
    field_0x8b8 = 0;
    memset(beforeTarget, 0, sizeof(beforeTarget));
    memset(beforePos, 0, sizeof(beforePos));
    memset(field_0x830, 0, sizeof(field_0x830));
    memset(gatlingGoal, 0, sizeof(gatlingGoal));
    memset(field_0x850, 0, sizeof(field_0x850));
    memset(gatlingStart, 0, sizeof(gatlingStart));
    field_0x870 = 0;
    shakeReverse = 0;
    saveEvFrame = 0;
    saveEvData = NULL;
    memset(saveTarget, 0, sizeof(saveTarget));
    memset(savePos, 0, sizeof(savePos));
    memset(saveEvOfs, 0, sizeof(saveEvOfs));
    reqPlCamera = 0;
    mode = MODE_NORMAL;
    step = STEP_INIT;
    subStep = 0;
    explStep = EXPL_STEP_NONE;
    waitTime = 0;
    sideTime = 0;
}

void cCamera::load_motion_data()
{
    if (!pData_00) {
        pData_00 = FileReadAlloc("/muhon/data/ec/ec000_006.cam", cMemory::HEAP_MOVIE, NULL);
        pScdMotion = pData_00;
    }
}

/* Returns the number of frames of the motion. */
int cCamera::get_lastframe()
{
    return motionFrameNum;
}

/* Restores the mode from before prepare_event(). */
void cCamera::return_event()
{
    mode = saveMode;
    step = saveStep;
    explStep = saveExplStep;
    subStep = saveSubStep;
    fov = 50.0f;
}

/* Switches to MODE_EVENT; the previous mode is kept. */
void cCamera::prepare_event()
{
    saveMode = mode;
    saveStep = step;
    saveExplStep = explStep;
    saveSubStep = subStep;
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

/* Reads the value of this frame and moves on to the next list. A list: how many frames it has, their numbers, the values. */
#define MOTION_VALUE(result) \
    num = *(u16 *)p; \
    list = (u16 *)p + 1; \
    value = (u8 *)&list[num]; \
    value += motionPadding; \
    result = ((f32 *)value)[no]; \
    p = (u8 *)&((f32 *)value)[num]

/* Sets the camera to its position in this frame of the motion. */
int cCamera::set_motion_frame(u16 frame)
{
    VEC motionPos = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC motionTarget = {0.0f, 0.0f, 0.0f, 1.0f};
    CAMERA_MOTION *file = NULL;
    void *data = motion;
    u16 no = frame - motionFirstFrame;

    if (!data)
        return 1;
    if (frame < motionFrameNum) {
        file = (CAMERA_MOTION *)data;
        u32 track[CAMERA_MOTION::TRACK_MAX];
        track[0] = file->track[0];
        track[1] = file->track[1];
        track[2] = file->track[2];
        track[3] = file->track[3];
        u8 *pos = (u8 *)file + track[CAMERA_MOTION::TRACK_POS];
        u8 *target = (u8 *)file + track[CAMERA_MOTION::TRACK_TARGET];
        u8 *roll = (u8 *)file + track[CAMERA_MOTION::TRACK_ROLL];
        u8 *angleOfView = (u8 *)file + track[CAMERA_MOTION::TRACK_FOV];
        u32 num;
        u16 *list;
        u8 *value;
        u8 *p;

        p = pos;
        MOTION_VALUE(motionPos[0]);
        MOTION_VALUE(motionPos[1]);
        MOTION_VALUE(motionPos[2]);
        p = target;
        MOTION_VALUE(motionTarget[0]);
        MOTION_VALUE(motionTarget[1]);
        MOTION_VALUE(motionTarget[2]);
        p = roll;
        MOTION_VALUE(angle[2]);
        p = angleOfView;
        MOTION_VALUE(fov);
        /* The file has it in radians, for a screen 640 pixels wide. */
        fov = fov * 512.0f / 640.0f * (180.0f / PI);
        set_pos_view(motionPos, motionTarget);
    }
    return 1;
}

/* Applies a step of a camera sequence at once. */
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

/* Linear interpolation: the value at `frame` out of `time` frames. */
void cCamera::Liner(f32 *out, f32 from, f32 to, int frame, int time)
{
    *out = from + (to - from) / time * frame;
}

/* Stops the camera sequence and moves ofs_cam_data to these values within `time` frames. */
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

/* Moves ofs_cam_data evenly from its present values to those of the entry. */
void cCamera::SeqEventLiner(EV_CAMERA_WORK *work)
{
    OFS_CAM_DATA *ofs = &ofs_cam_data;
    switch (work->step) {
    case 0: /* keeps the start values */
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
        /* fall through */
    case 1: /* until the time is over: moves the values */
        Liner(&ofs->height, ofs->startHeight, work->height, work->frame, work->time);
        Liner(&ofs->dist, ofs->startDist, work->dist, work->frame, work->time);
        Liner(&ofs->targetY, ofs->startTargetY, work->targetY, work->frame, work->time);
        Liner(&ofs->field_0x14, ofs->startField_0x14, work->field_0x1c, work->frame, work->time);
        Liner(&ofs->fov, ofs->startFov, work->fov, work->frame, work->time);
        Liner(&ofs->fov, ofs->startFov, work->fov, work->frame, work->time); /* the same line again */
        Liner(&ofs->ofs[0], ofs->startOfs[0], work->ofs[0], work->frame, work->time);
        Liner(&ofs->ofs[1], ofs->startOfs[1], work->ofs[1], work->frame, work->time);
        Liner(&ofs->ofs[2], ofs->startOfs[2], work->ofs[2], work->frame, work->time);
        work->frame++;
        if (work->frame == work->time + 1)
            work->step++;
        break;
    case 2: /* the next entry */
        work->step = 0;
        seqIndex++;
        if (seqIndex == SEQ_WORK_MAX)
            seqIndex = 0;
        break;
    }
}

/* The camera does not move for a while. */
void cCamera::SeqEventStop(EV_CAMERA_WORK *work)
{
    switch (work->step) {
    case 0: /* fixes the camera */
        isFixed = 1;
        work->frame = 1;
        work->step++;
        /* fall through */
    case 1: /* until the time is over */
        work->frame++;
        if (work->frame == work->time + 1) {
            isFixed = 0;
            work->step++;
        }
        break;
    case 2: /* the next entry */
        work->step = 0;
        seqIndex++;
        if (seqIndex == SEQ_WORK_MAX) {
            seqIndex = 0;
            isEvPl = 0;
        }
        break;
    }
}

/* Only waits. */
void cCamera::SeqEventWait(EV_CAMERA_WORK *work)
{
    switch (work->step) {
    case 0: /* starts to wait */
        work->frame = 1;
        work->step = 1;
        /* fall through */
    case 1: /* until the time is over */
        work->frame++;
        if (work->frame == work->time + 1)
            work->step++;
        break;
    case 2: /* the next entry */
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

/* Keeps the camera sequence that a new one interrupts. */
void cCamera::SaveCameraEvent()
{
    saveEvFrame = evFrame;
    saveEvData = evData;
    copyVec(saveTarget, beforeTarget);
    copyVec(savePos, beforePos);
    copyVec(saveEvOfs, evOfs);
}

/* Restarts that sequence from its first step. It cannot work: evData points to the first step, not to the number of
   steps before it. Never called. */
void cCamera::ReqSaveEventCamera()
{
    copyVec(beforeTarget, saveTarget);
    copyVec(beforePos, savePos);
    ReqEventCameraAtPos((u8 *)saveEvData, saveEvOfs);
}

/* evOfs moves the target and the height of a step, but not EVCAM_DATA::pos. After the first step only
   EventCameraGL1() and EventCameraShake() apply it again. */
#define ADD_EV_OFS()                  \
    {                                 \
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

/* Starts a camera sequence whose targets and heights are relative to ofs. */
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

/* As ReqEventCameraAtPos(), but ofs moves only the target of KIND_TRACE. */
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
    ADD_EV_OFS(); /* evOfs is 0 */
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

/* As ReqEventCameraAtPos(), without an offset. */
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

/* As ReqEventCamera(u8 *), with the steps given directly; no is not used. A sequence that it interrupts is not kept, and evOfs stays as it was. */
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

/* KIND_PL: follows the player; the distance, height and offset change evenly to those of the next step. */
void cCamera::EventCameraPL(volatile EVCAM_DATA *data)
{
    OFS_CAM_DATA *ofs = &ofs_cam_data;
    switch (evStep) {
    case 0: /* starts; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* moves towards the values of the next step, then goes on to it */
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
                /* A step that waits has no values of its own: continue from those of the step before it. */
                CopyEVCAM_DATA(&evNow, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

/* KIND_PL_WAIT: the camera does not move. As the first step, or after KIND_GL0, KIND_GL1 and KIND_TRACE; after KIND_PL,
   EventCameraPL() waits itself. */
void cCamera::EventCameraPLWait(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0: /* fixes the camera; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* until the time of the next step is over */
        evFrame++;
        if (evFrame == evTime + 1) {
            evStep = 0;
            evIndex++;
            if (evIndex == evNum) {
                evIndex = 0;
                evPlaying = 0;
                isEvPl = 0;
            } else {
                /* One step back, as in EventCameraPL(). Here that is the waiting step itself, so the camera waits twice. */
                CopyEVCAM_DATA(&evNow, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evFrom, &evData[evIndex - 1]);
                CopyEVCAM_DATA(&evTo, &evData[evIndex + 1]);
            }
        }
        break;
    }
    set_pos_view(pos, target);
}

/* KIND_GL0: moves the position and the target evenly to those of the next step. */
void cCamera::EventCameraGL0(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0: /* starts; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* moves towards the values of the next step, then goes on to it */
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

/* KIND_GL1: moves the target, and the camera around it by an angle, a distance and a height. */
void cCamera::EventCameraGL1(volatile EVCAM_DATA *data)
{
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    f32 angY;

    switch (evStep) {
    case 0: /* starts; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* moves towards the values of the next step, then goes on to it */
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

/* KIND_TRACE: as KIND_GL1, but the target is the player, and the height is counted from him. */
void cCamera::EventCameraTrace(volatile EVCAM_DATA *data)
{
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    f32 angY;

    switch (evStep) {
    case 0: /* starts; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* moves towards the values of the next step, then goes on to it */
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

/* Waits, then shakes the camera. The step after it starts from the current target. */
void cCamera::EventCameraShake(volatile EVCAM_DATA *data)
{
    switch (evStep) {
    case 0: /* starts; a step without time ends the sequence */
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
        /* fall through */
    case 1: /* until the time is over: then the shaking and the next step start */
        evFrame++;
        if (evFrame == evTime + 1) {
            Start_Shake_Camera();
            explKind = EXPL_POWER;
            explStep = EXPL_STEP_START;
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

/* Runs the current step of the camera sequence. */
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

/* One frame of the movement that StopSeqEvent() started. */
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

/* Returns to the usual view within `time` frames. */
void cCamera::InterpolationDefaultCamera(int time)
{
    CamWork.StopSeqEvent(time, ofs_cam_data.defHeight, ofs_cam_data.defDist, ofs_cam_data.defTargetY,
                         ofs_cam_data.defField_0x14, ofs_cam_data.fov);
}

/* A cutscene or a super combo was skipped: moves the camera back to where it was before the sequence, or behind the
   player (resetCameraSuperComboTbl). time is not used. */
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

/* While the button is held: runs 30 frames at once, so that the camera is behind the player immediately. */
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

/* One frame of the camera: the sequences first, then the movement of the mode, unless the camera is fixed. */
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
        if (player->plFlag & PLFLG_FPS)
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

/* Copies all four values of a vector. */
static inline void setVec(VEC &to, VEC &from)
{
    to = from;
}

/* MODE_GATLING: turns behind the player and stays there; the sticks have no effect. */
void cCamera::move_gatling()
{
    VEC place = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC behind = {0.0f, 0.0f, 0.0f, 1.0f};
    behind[2] = -ofs_cam_data.dist;
    cPl *player = PlCtrl.pPl;
    cQUATERNION from;
    f32 oldAngle = 0.0f; /* always 0; in move_back_rot() this is the previous angle */
    cQUATERNION to;
    cQUATERNION now;

    if (Sys.pad[0].leftX == 0 && Sys.pad[0].leftY == 0)
        stickAngle = 0.0f;
    if (reqShake) {
        explStep = EXPL_STEP_START;
        explKind = EXPL_SHAKE;
        reqShake = 0;
    }
    switch (step) {
    case STEP_INIT: /* only at the start of the mode */
        turnSpeed = 0.0f;
        moveFlag &= ~MOVEFLG_RUN_START;
        step = STEP_TURN_INIT;
        waitTime = 0;
        break;
    case STEP_FOLLOW:
        switch (gatlingStep) {
        case GATLING_INIT: /* one frame in which the camera does not move */
            gatlingStep = GATLING_FOLLOW;
            field_0x8b8 = 0;
            break;
        case GATLING_FOLLOW: /* stays behind the player */
            angle[1] = player->ang[1];
            Set_CameraPosition();
            break;
        }
        break;
    case STEP_TURN_INIT: { /* keeps the start, calculates the goal */
        isTurning = 1;
        startDist = dist;
        rotFrame = 0;
        setVec(startTarget, target);
        setVec(startAngle, angle);
        goalAngle[0] = ofs_cam_data.angX;
        goalAngle[1] = Adjust_theta(pPl->ang[1]);
        goalAngle[2] = pPl->ang[2];
        goalAngle[3] = pPl->ang[3];
        startStickAngle = 0.0f;
        nowStickAngle = 0.0f;
        goalStickAngle = Sys.pad[0].angle;
        if (plAction.otherDir)
            rotTime = 24;
        else
            rotTime = 15;
        f32 diff = ofs_cam_data.height - ofs_cam_data.defHeight;
        if ((diff < 0.0f ? -diff : diff) > 5.0f)
            ofs_cam_data.height = ofs_cam_data.defHeight;
        step = STEP_TURN;
        copyVec(place, player->pos);
        place[1] += ofs_cam_data.targetY;
        copyVec(gatlingStart, target);
        field_0x870 = 0;
        copyVec(gatlingGoal, place);
    }
        /* fall through */
    case STEP_TURN: { /* turns, for 24 frames */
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
        if (nowStickAngle > 0.0f && angle[1] < oldAngle)
            nowStickAngle = -nowStickAngle;
        stickAngle = nowStickAngle;
        target[0] = gatlingStart[0] + (gatlingGoal[0] - gatlingStart[0]) / rotTime * rotFrame;
        target[1] = gatlingStart[1] + (gatlingGoal[1] - gatlingStart[1]) / rotTime * rotFrame;
        target[2] = gatlingStart[2] + (gatlingGoal[2] - gatlingStart[2]) / rotTime * rotFrame;
        rotFrame++;
        if (rotFrame == rotTime) {
            mode = MODE_GATLING;
            reqBackRot = 0;
            isTurning = 0;
            isTurned = 1;
            step = STEP_FOLLOW;
            subStep = 0;
            explStep = EXPL_STEP_NONE;
            waitTime = 0;
            sideTime = 0;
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
    if (Flg_ck(Sys.stopFlag, STOP_CAMERA))
        return;
    move();
    update();
    sceVu0Normalize(dir, view);
}

/* Objects that hide the player fade out, and fade in when they no longer hide him: the objects of CheckSeeThrough(),
   then those of umaList (horses and cEm25). In a cutscene it is the same (both arms of the first if). */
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

    cListCtrl<EM_MOVEING> *list = &EmCtrl.umaList;
    EM_MOVEING *moving = list->first;
    f32 yellow[4];
    f32 gray[4];
    /* the two colours are not used */
    yellow[0] = 255.0f;
    yellow[1] = 255.0f;
    yellow[2] = 0.0f;
    gray[0] = 128.0f;
    gray[1] = 128.0f;
    gray[2] = 128.0f;
    while (moving) {
        cEnemyHuman *em = moving->em;
        if (!(*em->getEmflg() & EMFLG_UMA) && !(*em->getEmflg() & EMFLG_OBJECT)) {
            moving = moving->next;
            if (em->isGetting() && em->IsCameraAlphaFadeOut()) {
                em->CameraHitAlphaFadeIn();
                em->ResetEmCameraAlphaFadeOutFlg();
            }
            continue;
        }
        int hit = 0;
        for (OBA_SUB *oba = em->oba.sub; oba; oba = oba->next) {
            VEC obaPos;
            copyVec(obaPos, oba->pos);
            obaPos[1] += oba->radius * 2.0f;
            if (BalltoLine_at_ck(pos, target, obaPos, 8.0f) >= 0.0f) {
                f32 targetDist = capVu0LengthAB(pos, target);
                if (capVu0LengthAB(pos, obaPos) <= targetDist)
                    hit = 1;
                break;
            }
        }
        if (hit) {
            if (!em->IsCameraAlphaFadeOut()) {
                em->CameraHitAlphaFadeOut();
                em->SetEmCameraAlphaFadeOutFlg();
            }
        } else {
            if (em->IsCameraAlphaFadeOut()) {
                em->CameraHitAlphaFadeIn();
                em->ResetEmCameraAlphaFadeOutFlg();
            }
        }
        if (em->isGetting() && em->IsCameraAlphaFadeOut()) {
            em->CameraHitAlphaFadeIn();
            em->ResetEmCameraAlphaFadeOutFlg();
        }
        moving = moving->next;
    }
}

/* Copies what the player is doing to plAction. When a super combo or a special attack is over, the camera returns to
   its normal height and distance within 20 frames. */
void cCamera::Check_PlAction()
{
    if (pPl->plFlag & PLFLG_UMA)
        plAction.isUma = 1;
    else
        plAction.isUma = 0;
    if (pPl->plFlag & PLFLG_KABE) {
        plAction.isKabe = 1;
        moveTime /= 2;
    } else {
        plAction.isKabe = 0;
    }
    if (pPl->plStatus & PL_STATUS_RYUHA) {
        plAction.isRyuha = 1;
        /* this special attack ends with a sequence of the player's own camera file */
        if (pPl->getId() == LORD_NOUHIME && (pPl->ckPlFlagBits & PL_CK_RYUHA1))
            reqPlCamera = 1;
    } else {
        plAction.isRyuha = 0;
    }
    if (pPl->plStatus & PL_STATUS_SP_COMBO)
        plAction.isSpCombo = 1;
    else
        plAction.isSpCombo = 0;
    if (pPl->dmStatus & PL_DMST_HUTTOBI)
        plAction.isHuttobi = 1;
    else
        plAction.isHuttobi = 0;
    if (pPl->dmStatus & PL_DMST_FLY)
        plAction.isFly = 1;
    else
        plAction.isFly = 0;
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
    if (pPl->plStatus & PL_STATUS_RUN)
        plAction.isRun = 1;
    else
        plAction.isRun = 0;
    if (pPl->plStatus & PL_STATUS_JUMP_LAND)
        plAction.isJumpLand = 1;
    else
        plAction.isJumpLand = 0;
    if (pPl->plStatus & PL_STATUS_ATTACK)
        plAction.isAttack = 1;
    else
        plAction.isAttack = 0;
    if (pPl->plStatus & PL_STATUS_L_ATTACK_BACK)
        plAction.isAttackBack = 1;
    else
        plAction.isAttackBack = 0;
    if (Muki_ck_y(angle[1], pPl->ang[1], PI / 4))
        plAction.otherDir = 0;
    plAction.otherDir = 1; /* always, the test above has no effect */
    if (pPl->plStatus & PL_STATUS_JUMP_U)
        plAction.jump = PL_ACTION::JUMP_U;
    else if (pPl->plStatus & PL_STATUS_JUMP_D)
        plAction.jump = PL_ACTION::JUMP_D;
    else if (pPl->plStatus & 0x200)
        plAction.jump = PL_ACTION::JUMP_1;
    else
        plAction.jump = PL_ACTION::JUMP_NONE;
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

/* The camera sequences of the super combos. Nothing sets scdPlaying, so they never start. */
void cCamera::Set_SCD_FirstContact()
{
    if (scdPlaying == 1)
        return;
    copyVec(scdTarget, target);
    copyVec(scdPos, pos);
    copyVec(target, pPl->pos);
    target[1] += ofs_cam_data.targetY;
}

void cCamera::StartSuperComboDirection()
{
}

/* Two positions around the player, then the one before the sequence. scdTimeTbl says when each one ends. scdStep rises
   twice for each: when the position is set, and when its time is over. */
void cCamera::MoveSuperComboDirection()
{
    if (!scdPlaying)
        return;
    MTX mat;
    VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
    scdFrame++;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, pPl->ang[1]);
    switch (scdStep) {
    case 0: /* the first position */
        sceVu0ApplyMatrix(ofs, mat[0], scdOfs1);
        capVu0AddVectorXYZ(pos, pPl->pos, ofs);
        scdStep++;
        break;
    case 1: /* until its time is over */
        break;
    case 2: /* the second position */
        sceVu0ApplyMatrix(ofs, mat[0], scdOfs2);
        capVu0AddVectorXYZ(pos, pPl->pos, ofs);
        scdStep++;
        break;
    case 3: /* until its time is over */
        break;
    case 4: /* the last position and target */
        copyVec(pos, scdPos);
        copyVec(target, scdTarget);
        scdStep++;
        break;
    case 5: /* until the end */
        break;
    }
    /* The camera shakes from frame 9 to 36. */
    if (scdFrame == 9 || scdFrame == 15) {
        explStep = EXPL_STEP_START;
        explKind = EXPL_SP_COMBO;
    } else if (scdFrame == 36) {
        explStep = EXPL_STEP_NONE;
    }
    set_pos_view(pos, target);
    move_expl();
    if (scdFrame >= scdTimeTbl[scdIndex]) {
        scdIndex++;
        scdStep++;
    }
    if (scdFrame >= scdTimeAll)
        scdPlaying = 0;
}

/* Looks from one position to another; mat rotates the up direction. pos and target do not change. */
void cCamera::SettingCamera(f32 *cameraPos, f32 *cameraTarget, f32 (*mat)[4])
{
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};

    capVu0SubVectorXYZ(diff, cameraTarget, cameraPos);
    copyVec(view, diff);
    sceVu0Normalize(view, view);
    sceVu0ApplyMatrix(up, mat[0], upBase);
    update();
}

/* Takes over the height and the distance of viewMode when it changes. Set_CameraPosition() finds the position itself. */
void cCamera::SetCameraPosition()
{
    if (viewMode == viewModeOld)
        return;
    if (viewMode == VIEW_MODE_NEAR && viewModeOld == VIEW_MODE_DEFAULT) {
        ofs_cam_data.height = ofs_cam_data.nearHeight;
        ofs_cam_data.dist = ofs_cam_data.nearDist;
    } else if (viewMode == VIEW_MODE_DEFAULT && viewModeOld == VIEW_MODE_NEAR) {
        ofs_cam_data.height = ofs_cam_data.defHeight;
        ofs_cam_data.dist = ofs_cam_data.defDist;
    }
    viewModeOld = viewMode;
}

void cCamera::terminate()
{
}

/* Sets the camera by its position and its target. */
void cCamera::set_pos_view(f32 *cameraPos, f32 *cameraTarget)
{
    MTX mat;
    cQUATERNION roll;

    copyVec(target, cameraTarget);
    target[3] = 1.0f;
    copyVec(pos, cameraPos);
    pos[3] = 1.0f;
    calc_rot();
    roll.quaternion_set(view, angle[2]);
    roll.q2m(mat);
    sceVu0ApplyMatrix(up, mat[0], upBase);
    update();
}

/* Sets the camera by its position and angle; target is dist away. */
void cCamera::set_pos_ang(f32 *cameraPos, f32 *cameraAngle)
{
    VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;

    copyVec(pos, cameraPos);
    pos[3] = 1.0f;
    copyVec(angle, cameraAngle);
    angle[3] = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, angle[0]);
    sceVu0RotMatrixY(mat, mat, angle[1]);
    ofs[2] = dist;
    sceVu0ApplyMatrix(target, mat[0], ofs);
    capVu0AddVectorXYZ(target, target, pos);
    target[3] = 1.0f;
    capVu0SubVectorXYZ(diff, target, pos);
    copyVec(view, diff);
    sceVu0Normalize(view, view);
    sceVu0ApplyMatrix(up, mat[0], upBase);
    update();
}

/* Sets the camera by its target and angle; pos is dist away. */
void cCamera::set_view_ang(f32 *cameraTarget, f32 *cameraAngle)
{
    VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};

    copyVec(target, cameraTarget);
    target[3] = 1.0f;
    copyVec(angle, cameraAngle);
    angle[3] = 1.0f;
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixX(mat, mat, angle[0]);
    sceVu0RotMatrixY(mat, mat, angle[1]);
    ofs[2] = -dist;
    sceVu0ApplyMatrix(pos, mat[0], ofs);
    capVu0AddVectorXYZ(pos, pos, target);
    pos[3] = 1.0f;
    capVu0SubVectorXYZ(diff, target, pos);
    copyVec(view, diff);
    sceVu0Normalize(view, view);
    sceVu0ApplyMatrix(up, mat[0], upBase);
    update();
}

/* Shakes the camera; power: how strongly. */
void cCamera::ReqExpl(int power)
{
    explPower = power;
    explStep = EXPL_STEP_START;
    explKind = EXPL_POWER;
}

/* One frame of the shaking: back and forth on each axis, a little weaker each time. */
void cCamera::move_expl()
{
    switch (explStep) {
    case EXPL_STEP_NONE:
        break;
    case EXPL_STEP_START: /* sets the strength, and how fast it gets weaker */
        switch (explKind) {
        case EXPL_SMALL:
            shakeAmp[0] = 0.71999997f;
            shakeAmp[1] = 0.84f;
            shakeAmp[2] = 0.71999997f;
            shakeRate[0] = 0.72f;
            shakeRate[1] = 0.86f;
            shakeRate[2] = 0.72f;
            shakeEnd = 0.00125f;
            shakeSignY = 0;
            explPower = 1.0f;
            break;
        case EXPL_MIDDLE:
            shakeAmp[0] = 1.98f;
            shakeAmp[1] = 2.3100002f;
            shakeAmp[2] = 1.98f;
            shakeRate[0] = 0.66f;
            shakeRate[1] = 0.78f;
            shakeRate[2] = 0.66f;
            shakeEnd = 0.125f;
            shakeSignY = 0;
            explPower = 1.0f;
            break;
        case EXPL_LARGE:
            shakeAmp[0] = 6.0f;
            shakeAmp[1] = 7.0f;
            shakeAmp[2] = 6.0f;
            shakeRate[0] = 0.6f;
            shakeRate[1] = 0.7f;
            shakeRate[2] = 0.6f;
            shakeEnd = 0.125f;
            shakeSignY = 0;
            explPower = 1.0f;
            break;
        case EXPL_SP_COMBO:
            shakeAmp[0] = 0.3f;
            shakeAmp[1] = 0.7f;
            shakeAmp[2] = 0.3f;
            shakeRate[0] = 0.59000003f;
            shakeRate[1] = 0.65999997f;
            shakeRate[2] = 0.59000003f;
            shakeEnd = 0.000125f;
            shakeSignY = 1;
            explPower = 1.0f;
            break;
        case EXPL_SHAKE:
            shakeAmp[0] = 0.6f;
            shakeAmp[1] = 0.7f;
            shakeAmp[2] = 0.6f;
            shakeRate[0] = 0.66f;
            shakeRate[1] = 0.78f;
            shakeRate[2] = 0.66f;
            shakeEnd = 0.00125f;
            shakeSignY = 0;
            explPower = 1.0f;
            break;
        case EXPL_POWER: /* explPower is already set */
            shakeAmp[0] = 0.6f;
            shakeAmp[1] = 0.7f;
            shakeAmp[2] = 0.6f;
            shakeRate[0] = 0.66f;
            shakeRate[1] = 0.78f;
            shakeRate[2] = 0.66f;
            shakeEnd = 0.0125f;
            shakeSignY = 0;
            break;
        }
        shakeSignX = 0;
        shakeSignZ = 0;
        if (shakeReverse)
            explPower = -explPower;
        shakeReverse ^= 1;
        explStep = EXPL_STEP_MOVE;
        /* fall through */
    case EXPL_STEP_MOVE: { /* shakes, until it is weaker than shakeEnd */
        setVec(shakeTarget, target);
        setVec(shakePos, pos);
        if (shakeCountY == 3) {
            shakeCountY = 0;
            shakeSignY ^= 1;
            shakeAmp[1] *= shakeRate[1];
        }
        shakeCountY++;
        if (shakeCountX == 2) {
            shakeCountX = 0;
            shakeSignX ^= 1;
            shakeAmp[0] *= shakeRate[0];
        }
        shakeCountX++;
        if (shakeCountZ == 2) {
            shakeCountZ = 0;
            shakeSignZ ^= 1;
            shakeAmp[2] *= shakeRate[0]; /* shakeRate[0], not [2], but both are always the same */
        }
        shakeCountZ++;
        if (shakeSignY)
            shakeOfs[1] = -shakeAmp[1];
        else
            shakeOfs[1] = shakeAmp[1];
        if (shakeSignX)
            shakeOfs[0] = -shakeAmp[0];
        else
            shakeOfs[0] = shakeAmp[0];
        if (shakeSignZ)
            shakeOfs[2] = -shakeAmp[2];
        else
            shakeOfs[2] = shakeAmp[2];
        target[0] = shakeTarget[0] + shakeOfs[0] * explPower;
        target[1] = shakeTarget[1] + shakeOfs[1] * explPower;
        target[2] = shakeTarget[2] + shakeOfs[2] * explPower;
        pos[0] = shakePos[0] + shakeOfs[0] * explPower;
        pos[1] = shakePos[1] + shakeOfs[1] * explPower;
        pos[2] = shakePos[2] + shakeOfs[2] * explPower;
        pos[3] = 1.0f;
        double amp = shakeAmp[1];
        if (amp < 0.0)
            amp = -amp;
        if (amp < shakeEnd)
            explStep = EXPL_STEP_NONE;
        break;
    }
    }
}

/* MODE_NORMAL: behind the player, or as the right stick wants it. */
void cCamera::move_back_rot()
{
    cQUATERNION from;
    f32 speed = 0.0f;
    cQUATERNION to;
    cQUATERNION now;
    VEC plAngle = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC plMove = {0.0f, 0.0f, 0.0f, 1.0f};

    if (isBackRot == 1 && !isEvPl && !Flg_ck(Sys.sysFlag, SYS_MOT_EVENT) && step == STEP_FOLLOW)
        step = STEP_TURN_INIT;
    if (Sys.pad[0].leftX == 0 && Sys.pad[0].leftY == 0)
        stickAngle = 0.0f;
    if (reqShake) {
        explStep = EXPL_STEP_START;
        explKind = EXPL_SHAKE;
        reqShake = 0;
    }
    if (step != STEP_FREE) {
        if (Sys.pad[0].rightX > FREE_STICK_MIN || Sys.pad[0].rightX < -FREE_STICK_MIN) {
            step = STEP_FREE;
            isFree = 1;
        }
        if (Sys.pad[0].rightY > FREE_STICK_MIN || Sys.pad[0].rightY < -FREE_STICK_MIN) {
            if (step != STEP_FREE) {
                step = STEP_FREE;
                isFree = 1;
            }
        }
    }
    if (!freeCameraMoveTbl[pPl->get_PlId()] && plAction.isSpCombo && isFree == 1) {
        step = STEP_INIT;
        isFree = 0;
    }
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT)) {
        step = STEP_INIT;
        isFree = 0;
    }
    switch (step) {
    case STEP_INIT: /* back to following */
        step = STEP_FOLLOW;
        moveFlag &= ~MOVEFLG_RUN_START;
        waitTime = 0;
        turnSpeed = 0.0f;
        /* fall through */
    case STEP_FOLLOW: /* follows the player and turns slowly behind him while he runs */
        stickAngle = 0.0f;
        Set_Pl_to_Cam();
        if (plAction.isRun) {
            checkOverPos(turnSpeed, 0.001f, ofs_cam_data.turnSpeedMax);
            speed = turnSpeed;
            sideTime = 0;
            waitTime++;
            if (waitTime < 5)
                moveFlag |= MOVEFLG_RUN_START;
            else
                moveFlag &= ~MOVEFLG_RUN_START;
        } else if (plAction.isSideTurn) {
            if (Muki_ck_y(angle[1], pPl->ang[1], PI / 3.0f) == 1) {
                speed = ofs_cam_data.turnSpeedMin;
                turnSpeed = speed;
                waitTime = 0;
                sideTime++;
                /* waits a second, then turns faster and faster */
                if (sideTime < 60) {
                    speed = 0.0f;
                } else {
                    speed = sideTime / 60.0f * 0.005f;
                    if (sideTime > 300)
                        sideTime = 300;
                }
                moveFlag &= ~MOVEFLG_RUN_START;
            }
        }
        if (Muki_ck_y(angle[1], pPl->ang[1], 160.0f * RADIAN) == 1) {
            setVec(plAngle, pPl->ang);
            plAngle[1] = Adjust_theta(plAngle[1]);
            from.quaternion_set(up, angle[1] - plAngle[1]);
            to.quaternion_set(up, 0.0f);
            now.Slerp_q(from, to, speed / 2.2f);
            angle[1] = now.q2r(up) + plAngle[1];
            angle[1] = Adjust_theta(angle[1]);
        }
        Set_ViewPosition();
        Set_CameraPosition();
        move_expl();
        break;
    case STEP_TURN_INIT: { /* the camera button was pressed: keeps the start, calculates the goal */
        isTurning = 1;
        startDist = dist;
        rotFrame = 0;
        setVec(startTarget, target);
        setVec(startAngle, angle);
        goalAngle[0] = ofs_cam_data.angX;
        goalAngle[1] = Adjust_theta(pPl->ang[1]);
        goalAngle[2] = pPl->ang[2];
        goalAngle[3] = pPl->ang[3];
        startStickAngle = 0.0f;
        nowStickAngle = 0.0f;
        goalStickAngle = Sys.pad[0].angle;
        if (plAction.otherDir)
            rotTime = 8;
        else
            rotTime = 5;
        f32 diff = ofs_cam_data.height - ofs_cam_data.defHeight;
        if ((diff < 0.0f ? -diff : diff) > 5.0f)
            ofs_cam_data.height = ofs_cam_data.defHeight;
        step = STEP_TURN;
    }
        /* fall through */
    case STEP_TURN: { /* turns, for rotTime frames */
        f32 oldAngle = angle[1];
        f32 rate = (f32)(rotFrame + 5) / (f32)rotTime;
        if (rate > 1.0f)
            rate = 1.0f;
        from.quaternion_set(up, Adjust_theta(startAngle[1] - goalAngle[1]));
        to.quaternion_set(up, 0.0f);
        now.Slerp_q(from, to, rate);
        angle[1] = Adjust_theta(now.q2r(up) + goalAngle[1]);
        capVu0SubVectorXYZ(plMove, pPl->pos, pPl->oldPos);
        if (plAction.jump)
            Set_ViewPosition();
        else
            capVu0AddVectorXYZ(target, target, plMove);
        nowStickAngle = startStickAngle + (goalStickAngle - startStickAngle) / rotTime * rotFrame;
        if (nowStickAngle > 0.0f && angle[1] < oldAngle)
            nowStickAngle = -nowStickAngle;
        stickAngle = nowStickAngle;
        rotFrame++;
        if (rotFrame == rotTime) {
            isTurning = 0;
            isTurned = 1;
            mode = MODE_NORMAL;
            step = STEP_INIT;
            subStep = 0;
            explStep = EXPL_STEP_NONE;
            waitTime = 0;
            sideTime = 0;
        }
        Set_CameraPosition();
        move_expl();
        break;
    }
    case STEP_FREE: /* turned and raised by the right stick, until it is not moved sideways any more */
        if (koyuuCamFlgs[koyuuNo][pPl->get_PlId()] == 1 && plAction.isRyuha && !isFixed &&
            !Flg_ck(Sys.sysFlag, SYS_MOT_EVENT)) {
            CamWork.StopSeqEvent(5, ofs_cam_data.defHeight, ofs_cam_data.defDist, ofs_cam_data.defTargetY,
                                 ofs_cam_data.defField_0x14, ofs_cam_data.fov);
        }
        Set_Pl_to_Cam();
        if (Sys.pad[0].rightX > FREE_STICK_MIN)
            freeTurn = 1.6f;
        else if (Sys.pad[0].rightX < -FREE_STICK_MIN)
            freeTurn = -1.6f;
        else
            freeTurn = 0.0f;
        if (reverseX == 1)
            freeTurn = -freeTurn;
        if (Sys.pad[0].rightY > FREE_STICK_MIN)
            freeUp = 1.2f;
        else if (Sys.pad[0].rightY < -FREE_STICK_MIN)
            freeUp = -1.2f;
        else
            freeUp = 0.0f;
        if (reverseY == 1)
            freeUp = -freeUp;
        angle[1] = Adjust_theta(angle[1] + freeTurn * RADIAN);
        ofs_cam_data.height += freeUp;
        if (ofs_cam_data.height >= ofs_cam_data.defHeight + 20.0f)
            ofs_cam_data.height = ofs_cam_data.defHeight + 20.0f;
        if (ofs_cam_data.height <= ofs_cam_data.defHeight - 5.0f)
            ofs_cam_data.height = ofs_cam_data.defHeight - 5.0f;
        Set_ViewPosition();
        Set_CameraPosition();
        move_expl();
        if (Sys.pad[0].rightX < FREE_STICK_MIN && Sys.pad[0].rightX > -FREE_STICK_MIN) {
            isFree = 0;
            step = STEP_INIT;
        }
        break;
    }
}

/* MODE_EVENT. */
void cCamera::move_ev()
{
    Set_Pl_to_Cam();
    Set_ViewPosition();
    Set_CameraPosition();
}

/* Follows the player without turning as long as he looks towards the camera, then switches to MODE_NORMAL. Never called. */
void cCamera::move_dolly()
{
    VEC plMove = {0.0f, 0.0f, 0.0f, 1.0f};
    cQUATERNION from;
    cQUATERNION to;
    cQUATERNION now;

    if (isBackRot == 1 && step == STEP_FOLLOW)
        step = STEP_TURN_INIT;
    if (reqShake) {
        explStep = EXPL_STEP_START;
        explKind = EXPL_SHAKE;
        reqShake = 0;
    }
    stickAngle = 0.0f;
    isTurned = 0;
    switch (step) {
    case STEP_INIT: /* back to following */
        step = STEP_FOLLOW;
        waitTime = 0;
        field_0x522 = 0;
        field_0x520 = 0;
        /* fall through */
    case STEP_FOLLOW: /* follows the player without turning */
        stickAngle = 0.0f;
        if (Sys.pad[0].leftX == 0 && Sys.pad[0].leftY == 0) {
            field_0x522 = 0;
            waitTime++;
            if (waitTime > ofs_cam_data.waitTimeMax) {
                if (Muki_ck_y(angle[1], pPl->ang[1], 126.0f * RADIAN) == 1) {
                    mode = MODE_NORMAL;
                    step = STEP_INIT;
                    subStep = 0;
                    explStep = EXPL_STEP_NONE;
                    waitTime = 0;
                    sideTime = 0;
                    return;
                }
            }
        }
        if (Muki_ck_y(angle[1], pPl->ang[1], 126.0f * RADIAN) == 1) {
            mode = MODE_NORMAL;
            step = STEP_INIT;
            subStep = 0;
            explStep = EXPL_STEP_NONE;
            waitTime = 0;
            sideTime = 0;
            return;
        }
        Set_Pl_to_Cam();
        Set_ViewPosition();
        Set_CameraPosition();
        move_expl();
        break;
    case STEP_TURN_INIT: /* keeps the start, calculates the goal */
        isTurning = 1;
        startDist = dist;
        rotFrame = 0;
        angle[1] += 5.0f * RADIAN;
        setVec(startTarget, target);
        setVec(startAngle, angle);
        goalAngle[0] = ofs_cam_data.angX;
        goalAngle[1] = Adjust_theta(pPl->ang[1]);
        goalAngle[2] = pPl->ang[2];
        goalAngle[3] = pPl->ang[3];
        startStickAngle = 0.0f;
        nowStickAngle = 0.0f;
        goalStickAngle = Sys.pad[0].angle;
        step = STEP_TURN;
        /* fall through */
    case STEP_TURN: { /* turns behind the player, for 10 frames */
        f32 rate = rotFrame / 10.0f;
        f32 oldAngle = angle[1];
        from.quaternion_set(up, Adjust_theta(startAngle[1] - goalAngle[1]));
        to.quaternion_set(up, 0.0f);
        now.Slerp_q(from, to, rate);
        angle[1] = Adjust_theta(now.q2r(up) + goalAngle[1]);
        capVu0SubVectorXYZ(plMove, pPl->pos, pPl->oldPos);
        capVu0AddVectorXYZ(target, target, plMove);
        nowStickAngle = startStickAngle + (goalStickAngle - startStickAngle) / 10.0f * rotFrame;
        if (nowStickAngle > 0.0f && angle[1] < oldAngle)
            nowStickAngle = -nowStickAngle;
        stickAngle = nowStickAngle;
        rotFrame++;
        if (rotFrame == 10) {
            isTurning = 0;
            isTurned = 1;
            mode = MODE_NORMAL;
            step = STEP_INIT;
            subStep = 0;
            explStep = EXPL_STEP_NONE;
            waitTime = 0;
            sideTime = 0;
        }
        dist = dist * 0.96f + ofs_cam_data.dist * 0.04f;
        Set_CameraPosition();
        move_expl();
        break;
    }
    }
}

void cCamera::SetNormalMode()
{
    SeqEventEnd(NULL);
    reqBackRot = 0;
    isTurning = 0;
    viewKind = VIEW_NORMAL;
    ofs_cam_data.height = 22.5f;
    ofs_cam_data.dist = 42.0f;
    ofs_cam_data.targetY = 13.5f;
    ofs_cam_data.field_0x14 = 20.0f;
    ofs_cam_data.fov = 40.0f;
    mode = MODE_NORMAL;
    step = STEP_INIT;
    subStep = 0;
    explStep = EXPL_STEP_NONE;
    waitTime = 0;
    sideTime = 0;
}

void cCamera::SetFPSMode()
{
    SeqEventEnd(NULL);
    reqBackRot = 1;
    viewKind = VIEW_FPS;
    ofs_cam_data.height = 16.5f;
    ofs_cam_data.dist = 27.5f;
    ofs_cam_data.targetY = 16.0f;
    ofs_cam_data.field_0x14 = 20.0f;
    ofs_cam_data.fov = 40.0f;
}

void cCamera::SetGatlingMode()
{
    SeqEventEnd(NULL);
    reqBackRot = 1;
    viewKind = VIEW_GATLING;
    ofs_cam_data.height = 15.0f;
    ofs_cam_data.dist = 40.5f;
    ofs_cam_data.targetY = 16.0f;
    ofs_cam_data.field_0x14 = 20.0f;
    ofs_cam_data.fov = 40.0f;
    mode = MODE_GATLING;
    gatlingStep = GATLING_INIT;
    field_0x8b8 = 0;
    step = STEP_INIT;
    subStep = 0;
    explStep = EXPL_STEP_NONE;
    waitTime = 0;
    sideTime = 0;
}

void cCamera::reset()
{
    VEC firstPos = {28.0f, -10.0f, 28.0f, 1.0f};
    VEC firstTarget = {0.0f, 0.0f, 0.0f, 1.0f};

    fov = 40.0f;
    field_0x7d4 = 0;
    field_0x554 = 0;
    set_pos_view(firstPos, firstTarget);
    memset(&ofs_cam_data, 0, sizeof(ofs_cam_data));
    ofs_cam_data.dist = 42.0f;
    ofs_cam_data.targetY = 13.5f;
    ofs_cam_data.field_0x14 = 20.0f;
    ofs_cam_data.height = 22.5f;
    ofs_cam_data.angX = 0.31f;
    ofs_cam_data.fov = 40.0f;
    ofs_cam_data.defHeight = 22.5f;
    ofs_cam_data.defDist = 42.0f;
    ofs_cam_data.defTargetY = 13.5f;
    ofs_cam_data.defField_0x14 = 20.0f;
    ofs_cam_data.nearHeight = 20.0f;
    ofs_cam_data.nearDist = 45.0f;
    ofs_cam_data.nearTargetY = 11.5f;
    ofs_cam_data.nearField_0x14 = 30.0f;
    ofs_cam_data.turnSpeedMax = 0.015f;
    ofs_cam_data.turnSpeedMin = 0.004f;
    ofs_cam_data.waitTimeMax = 20;
    ofs_cam_data.field_0x6e = 90;
    pPl = PlCtrl.pPl;
    copyVec(posOld, pos);
    copyVec(targetOld, target);
    field_0x878 = 600.0f;
    moveTime = 0;
    field_0x810 = 0;
    field_0x814 = 0;
    isTurned = 0;
    field_0x81c = 0.5f;
    isTurning = 0;
    isBackRot = 0;
    reqBackRot = 0;
    viewKind = VIEW_NORMAL;
}

/* Calculates angle, dist and view from pos and target. */
void cCamera::calc_rot()
{
    MTX mat;
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};

    capVu0SubVectorXYZ(diff, target, pos);
    copyVec(view, diff);
    angle[1] = atan2f(diff[0], diff[2]);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, -angle[1]);
    sceVu0ApplyMatrix(diff, mat[0], diff);
    angle[0] = -atan2f(diff[1], diff[2]);
    angle[2] = 0.0f;
    angle[3] = 1.0f;
    dist = capVu0Length(view);
    sceVu0Normalize(view, view);
}

void cCamera::set_view_mat()
{
    cQUATERNION roll;
    VEC rolledUp;
    MTX mat;

    roll.quaternion_set(view, angle[2]);
    roll.q2m(mat);
    sceVu0ApplyMatrix(rolledUp, mat[0], up);
    sceVu0CameraMatrix(worldView, pos, view, rolledUp);
}

/* Calculates the matrices. */
void cCamera::update()
{
    set_view_mat();
    sceVu0ViewScreenMatrix(viewScreen, 224.0f / tanf(fov * PI / 360.0f), 512.0f / 640.0f, 224.0f / 480.0f, 2048.0f,
                           2048.0f, 1.0f, 65535.0f, NEAR_Z, FAR_Z);
    capVu0MulMatrix2(worldScreen, viewScreen, worldView);
    copyMtx(viewCenter, viewScreen);
    viewCenter[2][0] = 256.0f;
    viewCenter[2][1] = 112.0f;
    capVu0MulMatrix2(viewCenter, viewCenter, viewScreen); /* viewScreen again, not worldView */

    MTX mat;
    copyMtx(mat, worldView);
    f32 width = 1600.0f / (224.0f / tanf(fov * PI / 360.0f));
    sceVu0UnitMatrix(worldClip);
    worldClip[0][0] = 4.0f / (width * 2.0f);
    worldClip[1][1] = 4.0f / (width * 2.0f);
    worldClip[2][2] = (FAR_Z + NEAR_Z) / (FAR_Z - NEAR_Z);
    worldClip[2][3] = 1.0f;
    worldClip[3][2] = -(2.0f * FAR_Z * NEAR_Z) / (FAR_Z - NEAR_Z);
    worldClip[3][3] = 0.0f;
    capVu0MulMatrix2(worldClip, worldClip, mat);
}

/* Adds to the value, but not beyond the limit. */
void cCamera::checkOverPos(f32 &value, f32 add, f32 limit)
{
    value += add;
    if (add < 0.0f) {
        if (value < limit)
            value = limit;
    } else {
        if (value > limit)
            value = limit;
    }
}

/* Moves the target a little closer to a point in front of the player (ahead). It stays where it is when he stands still
   and nothing else happens. */
void cCamera::Set_ViewPosition()
{
    VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC goal = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC before = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC flatPos = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC flatTarget = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 length = 0.0f;
    f32 (*plMat)[4] = pPl->getWMat2();
    f32 rate = 0.0f;

    switch (mode) {
    case MODE_EVENT:
        if (isShogai)
            checkOverPos(ahead, 0.3f, 10.0f);
        else if (plAction.otherDir)
            checkOverPos(ahead, -0.1f, 0.0f);
        else
            checkOverPos(ahead, -0.6f, 0.0f);
        ofs[2] = ahead;
        sceVu0ApplyMatrix(goal, plMat[0], ofs);
        goal[1] += ofs_cam_data.targetY;
        SetVectorCompound(target, target, goal, 0.8f, 0.0f);
        break;
    case MODE_NORMAL:
        if (viewMode != VIEW_MODE_DEFAULT)
            break;
        if (plAction.isMove) {
            if ((plAction.isRun || plAction.jump) && !plAction.isJumpLand) {
                copyVec(flatPos, pos);
                copyVec(flatTarget, target);
                flatTarget[1] = flatPos[1] = 0.0f;
                length = capVu0LengthAB(flatPos, flatTarget);
                if (plAction.otherDir)
                    checkOverPos(ahead, 0.45f, 11.0f);
                else
                    checkOverPos(ahead, 0.3f, 5.0f);
                if (plAction.isKabe)
                    checkOverPos(ahead, 0.3f, 4.0f);
                ofs[2] = ahead + ofs_cam_data.ofs[2];
                ofs[1] += ofs_cam_data.ofs[1];
                ofs[0] += ofs_cam_data.ofs[0];
                sceVu0ApplyMatrix(goal, plMat[0], ofs);
                goal[1] += ofs_cam_data.targetY;
                copyVec(before, target);
                rate = 0.95f - moveTime * 0.001f;
                if (rate <= 0.1f)
                    rate = 0.1f;
                SetVectorCompound(target, target, goal, rate, 0.0f);
                if (!plAction.isFly && plAction.jump) {
                    if (!plAction.isMoveX)
                        target[0] = before[0];
                    if (!plAction.isMoveY)
                        target[1] = before[1];
                    if (!plAction.isMoveZ)
                        target[2] = before[2];
                }
            } else if (plAction.isAttack || plAction.isAttackBack) {
                if (isShogai)
                    checkOverPos(ahead, 0.3f, 10.0f);
                else if (plAction.otherDir)
                    checkOverPos(ahead, 0.3f, 8.0f);
                else
                    checkOverPos(ahead, -0.6f, 0.0f);
                checkOverPos(ahead, 0.3f, 4.0f);
                ofs[2] = ahead + attackAhead + ofs_cam_data.ofs[2];
                ofs[1] += ofs_cam_data.ofs[1];
                ofs[0] += ofs_cam_data.ofs[0];
                sceVu0ApplyMatrix(goal, plMat[0], ofs);
                goal[1] += ofs_cam_data.targetY;
                if (plAction.otherDir)
                    SetVectorCompound(target, target, goal, 0.9f, 0.0f);
                else
                    SetVectorCompound(target, target, goal, 0.8f, 0.0f);
            } else {
                if (isShogai)
                    checkOverPos(ahead, 0.3f, 10.0f);
                else if (plAction.otherDir)
                    checkOverPos(ahead, 0.3f, 8.0f);
                else
                    checkOverPos(ahead, 0.3f, 5.0f);
                if (plAction.isKabe)
                    checkOverPos(ahead, 0.3f, 4.0f);
                ofs[2] = ahead + ofs_cam_data.ofs[2];
                ofs[1] += ofs_cam_data.ofs[1];
                ofs[0] += ofs_cam_data.ofs[0];
                sceVu0ApplyMatrix(goal, plMat[0], ofs);
                goal[1] += ofs_cam_data.targetY;
                SetVectorCompound(target, target, goal, 0.9f, 0.0f);
            }
        } else {
            if (isShogai)
                checkOverPos(ahead, 0.3f, 10.0f);
            else if (plAction.otherDir)
                checkOverPos(ahead, -0.1f, 0.0f);
            else
                checkOverPos(ahead, -0.6f, 0.0f);
            if (plAction.isKabe)
                checkOverPos(ahead, 0.3f, 4.0f);
            ofs[2] = ahead + ofs_cam_data.ofs[2];
            ofs[1] += ofs_cam_data.ofs[1];
            ofs[0] += ofs_cam_data.ofs[0];
            sceVu0ApplyMatrix(goal, plMat[0], ofs);
            goal[1] += ofs_cam_data.targetY;
            if (pPl->plStatus & PL_STATUS_RYUHA)
                SetVectorCompound(target, target, goal, 0.8f, 0.0f);
            else if (pPl->plStatus & PL_STATUS_SP_COMBO)
                SetVectorCompound(target, target, goal, 0.8f, 0.0f);
            else if (evPlaying == 1)
                SetVectorCompound(target, target, goal, 0.8f, 0.0f);
            else if (isEvPl == 1)
                SetVectorCompound(target, target, goal, 0.8f, 0.0f);
        }
        break;
    }
}

/* Moves dist step by step towards the one of ofs_cam_data; it ends 6.7 above it. */
void cCamera::Set_Pl_to_Cam()
{
    VEC flatPl = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC flatPos = {0.0f, 0.0f, 0.0f, 1.0f};

    f32 length = 0.0f;

    copyVec(flatPl, pPl->pos);
    copyVec(flatPos, pos);
    flatPos[1] = 0.0f;
    flatPl[1] = 0.0f;
    pPl->getWMat2();
    switch (mode) {
    case MODE_NORMAL:
    case MODE_GATLING:
        length = capVu0LengthAB(flatPl, flatPos);
        dist = dist * 0.7f + ofs_cam_data.dist * 0.3f + 2.0f;
        break;
    case MODE_EVENT:
        break;
    }
}

/* Mixes two values; rateB 0 = 1 - rateA. */
void cCamera::SetFloatCompound(f32 &value, f32 a, f32 b, f32 rateA, f32 rateB)
{
    if (rateB == 0.0f)
        rateB = 1.0f - rateA;
    value = a * rateA + b * rateB;
}

/* Mixes two vectors as SetFloatCompound() does with values. Also scales a and b themselves. */
void cCamera::SetVectorCompound(VEC &value, f32 *a, f32 *b, f32 rateA, f32 rateB)
{
    if (rateB == 0.0f)
        rateB = 1.0f - rateA;
    capVu0ScaleVector(a, a, rateA);
    capVu0ScaleVector(b, b, rateB);
    capVu0AddVectorXYZ(value, a, b);
}

/* Whether something is between the two points. If so, `to` is moved to just in front of it. Ceilings do not count. */
int cCamera::CheckShogai(f32 *from, f32 *to)
{
    VEC koten;
    VEC hosen;
    u32 num;
    u32 flag;

    if (Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY))
        return 0;
    flag = 0;
    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num) {
        u32 no = 0xFFFF;
        for (u32 i = 0; i < num; i++) {
            cAD.getFlag(hit, i, flag);
            if (!(flag & ATARI_CEILING)) {
                no = i;
                break;
            }
        }
        if (no != 0xFFFF) {
            cAD.getKoten(hit, no, koten);
            cAD.getHosen(hit, no, hosen);
            to[0] = koten[0] + hosen[0] * 2.5f;
            to[2] = koten[2] + hosen[2] * 2.5f;
            return 1;
        }
    }
    return 0;
}

/* Finds the objects between the two points that can become transparent, and stores them in hitObj. */
int cCamera::CheckSeeThrough(f32 *from, f32 *to)
{
    u32 num;

    if (Flg_ck(Sys.sysFlag, SYS_EVENT_PLAY))
        return 0;
    hitObjNum = 0;
    cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, ATARI_SEE_THROUGH, &hitObjNum, (cObj **)hitObj);
    return num != 0;
}

/* Moves the camera towards the point dist behind the target, in front of a wall that is in between, and above the ground. */
void cCamera::Set_CameraPosition()
{
    VEC ofs = {0.0f, 0.0f, 0.0f, 1.0f};
    MTX mat;
    VEC before;
    VEC plPos;
    VEC ceiling;
    VEC floor;
    f32 height;
    int isFloor;

    copyVec(before, pos);
    sceVu0UnitMatrix(mat);
    sceVu0RotMatrixY(mat, mat, angle[1]);
    ofs[2] = -dist;
    sceVu0ApplyMatrix(evPos, mat[0], ofs);
    capVu0AddVectorXYZ(evPos, evPos, target);
    /* The stage begins at 0. */
    if (evPos[0] < 0.0f || evPos[2] < 0.0f) {
        evPos[0] = 0.0f;
        evPos[2] = 0.0f;
    }
    evPos[3] = 1.0f;
    evPos[1] = pPl->pos[1] + ofs_cam_data.height + 5.0f;
    copyVec(plPos, pPl->pos);
    plPos[1] += ofs_cam_data.targetY;
    if (CheckShogai(plPos, evPos))
        isShogai = 1;
    else
        isShogai = 0;
    f32 rate = 0.7f;
    if (isShogai)
        rate = 0.9f;
    SetFloatCompound(pos[0], pos[0], evPos[0], rate, 0.0f);
    SetFloatCompound(pos[2], pos[2], evPos[2], rate, 0.0f);
    if (CheckShogai(pos, evPos)) {
        rate = 1.0f;
        SetFloatCompound(pos[0], pos[0], evPos[0], rate, 0.0f);
        SetFloatCompound(pos[2], pos[2], evPos[2], rate, 0.0f);
    }
    if (HitCheckFloor(pos, floor)) {
        height = floor[1];
        isFloor = 1;
    } else {
        height = -100.0f;
        isFloor = 0;
    }
    if (plAction.isUma == 1) {
        if (isFloor)
            height += ofs_cam_data.height + 8.0f;
        else
            height = pPl->pos[1] + ofs_cam_data.height;
    } else {
        if (!isFloor)
            height = pPl->pos[1] + ofs_cam_data.height;
        else
            height += ofs_cam_data.height;
    }
    if (height < pPl->pos[1] + 7.0f)
        height = pPl->pos[1] + 7.0f;
    if (isFree == 1)
        heightRate = 0.7f;
    else if (plAction.isUma == 1)
        heightRate = 0.6f;
    else if (plAction.isRun == 1)
        heightRate = 0.86f;
    else if (plAction.jump || plAction.isJumpLand)
        heightRate = 0.86f;
    else if (isEvPl == 1)
        heightRate = 0.9f;
    else
        heightRate = 0.99f;
    if (isTurning) {
        if (plAction.jump || plAction.isJumpLand) {
            pos[1] = pPl->pos[1] + ofs_cam_data.height;
            if (pos[1] < height)
                pos[1] = height;
            if (HitCheckCeiling(pos, ceiling)) {
                if (pos[1] >= ceiling[1] && pos[1] - ceiling[1] >= 0.0f)
                    pos[1] = ceiling[1] - 0.5f;
            }
            target[1] = pPl->pos[1] + ofs_cam_data.targetY;
        } else {
            SetFloatCompound(pos[1], pos[1], height, 0.6f, 0.0f);
        }
    } else {
        if (plAction.jump || plAction.isJumpLand) {
            pos[1] = pPl->pos[1] + ofs_cam_data.height;
            if (pos[1] < height)
                pos[1] = height;
            if (HitCheckCeiling(pos, ceiling)) {
                if (pos[1] >= ceiling[1] && pos[1] - ceiling[1] >= 0.0f)
                    pos[1] = ceiling[1] - 0.5f;
            }
            target[1] = pPl->pos[1] + ofs_cam_data.targetY;
        } else {
            if (isFloor == 1) {
                if (pos[1] - floor[1] < 5.0f)
                    pos[1] = floor[1] + 5.0f;
                else
                    SetFloatCompound(pos[1], pos[1], height, heightRate, 0.0f);
            } else {
                SetFloatCompound(pos[1], pos[1], height, heightRate, 0.0f);
            }
        }
    }
    CheckSeeThrough(plPos, pos);
    SettingCamera(pos, target, mat);
}

/* Returns the height of the surface at this position, -100 if there is none. */
f32 cCamera::setCameraYpos(f32 *place)
{
    VEC koten;
    VEC from;
    VEC to;
    u32 num;

    copyVec(from, place);
    copyVec(to, place);
    from[1] = evPos[1] + 100.0f;
    to[1] = evPos[1] - 100.0f;
    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num) {
        cAD.getKoten(hit, 0, koten);
        return koten[1];
    }
    return -100.0f;
}

/* These return 1 if something was hit, and store its position in out. */
int cCamera::HitCheckPoints(f32 *from, f32 *to, f32 *out)
{
    VEC koten;
    VEC hosen;
    u32 num;

    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num == 0)
        return 0;
    cAD.getKoten(hit, 0, koten);
    cAD.getHosen(hit, 0, hosen);
    out[0] = koten[0] + hosen[0] * 0.3f;
    out[1] = koten[1] + hosen[1] * 0.1f;
    out[2] = koten[2] + hosen[2] * 0.3f;
    return 1;
}

int cCamera::HitCheckCeiling(f32 *place, f32 *out)
{
    VEC from;
    VEC to;
    VEC koten;
    VEC hosen;
    u32 num;
    u32 flag;

    copyVec(from, place);
    copyVec(to, place);
    from[1] = place[1] - 50.0f;
    to[1] = place[1] + 50.0f;
    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CEILING, 0, 0, NULL, NULL);
    if (num) {
        flag = 0;
        cAD.getFlag(hit, 0, flag);
        if (flag & ATARI_CAMERA) {
            cAD.getKoten(hit, 0, koten);
            cAD.getHosen(hit, 0, hosen);
            out[0] = koten[0];
            out[1] = koten[1];
            out[2] = koten[2];
            return 1;
        }
    }
    return 0;
}

int cCamera::HitCheckWall(f32 *from, f32 *to, f32 *out)
{
    VEC start;
    VEC end;
    VEC koten;
    VEC hosen;
    u32 num;
    u32 flag = 0;

    copyVec(start, from);
    copyVec(end, to);
    u32 *hit = cAD.HitCheck(num, start, end, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num) {
        cAD.getFlag(hit, 0, flag);
        if (flag & ATARI_CEILING)
            return 0;
        cAD.getKoten(hit, 0, koten);
        cAD.getHosen(hit, 0, hosen);
        out[0] = koten[0] + hosen[0] * 0.5f;
        out[1] = koten[1];
        out[2] = koten[2] + hosen[0] * 0.5f; /* hosen[0] again, not [2] */
        return 1;
    }
    return 0;
}

int cCamera::HitCheckFloor(f32 *place, f32 *out)
{
    VEC from;
    VEC to;
    VEC koten;
    u32 num;
    u32 flag = 0;

    copyVec(from, place);
    copyVec(to, place);
    from[1] = place[1] + 10.0f;
    to[1] = place[1] - 100.0f;
    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num) {
        cAD.getKoten(hit, 0, out);
        cAD.getFlag(hit, 0, flag);
        if (flag & ATARI_CEILING)
            return 0;
        cAD.getKoten(hit, 0, koten);
        out[0] = koten[0];
        out[1] = koten[1];
        out[2] = koten[2];
        return 1;
    }
    return 0;
}

int cCamera::HitCheckCameraPosKabe(f32 *place, f32 *out)
{
    VEC from;
    VEC to;
    u32 num;
    int ret = 0;

    copyVec(from, place);
    copyVec(to, place);
    from[1] = evPos[1] + 100.0f;
    to[1] = evPos[1] - 100.0f;
    u32 *hit = cAD.HitCheck(num, from, to, ATARI_CAMERA, 0, 0, NULL, NULL);
    if (num) {
        cAD.getKoten(hit, 0, out);
        ret = 1;
    }
    return ret;
}

void cCamera::Start_Shake_Camera()
{
    reqShake = 1;
}

void cCamera::SetCamPos_view_ang(f32 *cameraTarget, f32 *cameraAngle, f32 cameraDist)
{
    dist = cameraDist;
    set_view_ang(cameraTarget, cameraAngle);
}

/* Whether something is in view. What is near always is; the farther it is from the middle of the view, the farther away it may be. */
int cCamera::CheckViewVolumeXZ(f32 *center, f32 radius, f32 nearDist, f32 addAngle)
{
    VEC viewDir = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC diffDir = {0.0f, 0.0f, 0.0f, 1.0f};

    sceVu0Normalize(viewDir, view);
    f32 ang = 0.0f;
    sceVu0SubVector(diff, center, pos);
    f32 length = diff[0] * diff[0] + diff[2] * diff[2];
    radius *= 10.0f;
    if (length <= radius * radius)
        return 1;
    sceVu0Normalize(diffDir, diff);
    f32 dirAng = capVu0Acos(sceVu0InnerProduct(diffDir, viewDir));
    if (dirAng < ang)
        ang = -dirAng;
    else
        ang = dirAng;
    f32 farDist = nearDist + ang / (fov * RADIAN) * 100.0f;
    if (diff[0] * diff[0] + diff[2] * diff[2] >= farDist * farDist)
        return 0;
    if (ang < (fov + addAngle) * RADIAN)
        return 1;
    return 0;
}

/* Whether an enemy is within the angle of view; one that is near enough always counts. kind 0: only if it is less than 600 away. */
int cCamera::CheckViewVolumeXZEm(f32 *place, f32 size, u8 kind)
{
    VEC viewDir = {0.0f, 0.0f, 0.0f, 1.0f};
    VEC diff = {0.0f, 0.0f, 0.0f, 1.0f};

    sceVu0Normalize(viewDir, view);
    sceVu0SubVector(diff, place, pos);
    f32 length = diff[0] * diff[0] + diff[2] * diff[2];
    size *= 10.0f;
    if (length <= size * size)
        return 1;
    if (kind == 0 && length >= 600.0f * 600.0f)
        return 0;
    sceVu0Normalize(diff, diff);
    if (capVu0Acos(sceVu0InnerProduct(diff, viewDir)) < fov * RADIAN)
        return 1;
    return 0;
}
