#ifndef CCAMERA_H
#define CCAMERA_H

#include <new>
#include "caplib.h"
#include "quaternion.h"
#include "types.h"
#include "vec.h"

class cPl;
class cEnemyHuman;

/* One step of a camera ride (the files *.cam: their number, then the steps). */
struct EVCAM_DATA
{
    enum KIND
    {
        KIND_PL = 0,      /* behind the player, moves on evenly */
        KIND_PL_WAIT = 1, /* the same, stands still */
        KIND_GL0 = 2,     /* from a point of the stage to the next */
        KIND_GL1 = 3,     /* around a point of the stage */
        KIND_TRACE = 4,   /* around the player */
        KIND_SHAKE = 5    /* shakes, pos[0] says how much */
    };

    int kind;       /* 0x00 */
    int time;       /* 0x04: in frames */
    u8 field_0x08[0x8]; /* 0x08: not used, 0 in every file */
    f32 target[4];  /* 0x10: where it looks; KIND_PL: added to the place of the player */
    f32 dist;       /* 0x20 */
    f32 angY;       /* 0x24: in degrees */
    f32 height;     /* 0x28: of the camera */
    f32 field_0x2c; /* 0x2C: not used, 0 in every file */
    f32 pos[4];     /* 0x30: where the camera is */
};

/* How the camera stands behind the player. */
struct OFS_CAM_DATA
{
    f32 dist;            /* 0x00 */
    f32 angX;            /* 0x04: of the camera behind the player; goes into goalAngle, where nothing reads it */
    f32 turnSpeedMax;    /* 0x08 */
    f32 turnSpeedMin;    /* 0x0C: turnSpeed begins again with it when the player looks to the side */
    f32 targetY;         /* 0x10: it looks at a place so much above the feet */
    f32 field_0x14;      /* 0x14: moves along with the others, but nothing else reads it */
    f32 height;          /* 0x18: of the camera */
    f32 fov;             /* 0x1C: cCamera::fov goes there step by step */
    f32 ofs[3];          /* 0x20: moves the target */
    /* what a ride began with */
    f32 startHeight;     /* 0x2C */
    f32 startDist;       /* 0x30 */
    f32 startTargetY;    /* 0x34 */
    f32 startField_0x14; /* 0x38 */
    f32 startFov;        /* 0x3C */
    f32 startOfs[3];     /* 0x40 */
    /* the usual view */
    f32 defDist;         /* 0x4C */
    f32 defTargetY;      /* 0x50 */
    f32 defHeight;       /* 0x54 */
    f32 defField_0x14;   /* 0x58 */
    /* the one of cCamera::viewMode 1 */
    f32 nearDist;        /* 0x5C */
    f32 nearTargetY;     /* 0x60: set like defTargetY, but nothing reads it */
    f32 nearHeight;      /* 0x64 */
    f32 nearField_0x14;  /* 0x68: the same for defField_0x14 */
    u16 waitTimeMax;     /* 0x6C: move_dolly(): so many frames without the left stick, then it may go back to MODE_NORMAL */
    u16 field_0x6e;      /* 0x6E: only set to 90 */
};

class cCamera
{
public:
    enum MODE
    {
        MODE_NORMAL = 0,
        MODE_EVENT = 2,
        MODE_GATLING = 3
    };
    enum VIEW_KIND
    {
        VIEW_NORMAL = 0,
        VIEW_FPS = 1,
        VIEW_GATLING = 2
    };
    enum VIEW_MODE
    {
        VIEW_MODE_DEFAULT = 0,
        VIEW_MODE_NEAR = 1
    };
    /* step, in every mode */
    enum STEP
    {
        STEP_INIT = 0,
        STEP_FOLLOW = 1,
        STEP_TURN_INIT = 2, /* MODE_GATLING begins with it */
        STEP_TURN = 3,      /* turns behind the player */
        STEP_FREE = 4       /* the right stick moves it */
    };
    enum GATLING_STEP
    {
        GATLING_INIT = 0,
        GATLING_FOLLOW = 1
    };
    enum MOVEFLG
    {
        MOVEFLG_RUN_START = 0x1 /* the player has been running for less than 5 frames */
    };
    /* explKind: how it shakes */
    enum EXPL_KIND
    {
        EXPL_SMALL = 0, /* nothing asks for the first three */
        EXPL_MIDDLE = 1,
        EXPL_LARGE = 2,
        EXPL_SP_COMBO = 3,
        EXPL_SHAKE = 4, /* Start_Shake_Camera() */
        EXPL_POWER = 5  /* so much as explPower says */
    };
    enum EXPL_STEP
    {
        EXPL_STEP_NONE = 0,
        EXPL_STEP_START = 1,
        EXPL_STEP_MOVE = 2
    };
    enum
    {
        HIT_OBJ_MAX = 10,
        SEQ_WORK_MAX = 10
    };
    /* What Check_PlAction() finds out about the player in each frame. */
    struct PL_ACTION
    {
        enum JUMP
        {
            JUMP_NONE = 0,
            JUMP_1 = 1, /* PL_STATUS 0x200, which nothing sets */
            JUMP_U = 2, /* on the way up */
            JUMP_D = 3  /* on the way down */
        };
        u8 isRun;         /* 0x00 */
        u8 isAttack;      /* 0x01: PL_STATUS_ATTACK */
        u8 jump;          /* 0x02: JUMP */
        u8 otherDir;      /* 0x03: meant for a player who does not look where the camera looks, but it is always 1 */
        u8 isSideTurn;    /* 0x04: the camera turns behind a player who looks to the side; nothing sets it */
        u8 isJumpLand;    /* 0x05: lands after a jump */
        u8 field_0x06;    /* 0x06: not used */
        u8 isMove;        /* 0x07: is no longer where it was in the last frame */
        u8 isMoveX;       /* 0x08 */
        u8 isMoveY;       /* 0x09 */
        u8 isMoveZ;       /* 0x0A */
        u8 isAttackBack;  /* 0x0B: on the way back from a light attack */
        u8 isSpCombo;     /* 0x0C */
        u8 isRyuha;       /* 0x0D */
        u8 isSpComboOld;  /* 0x0E: in the last frame */
        u8 isRyuhaOld;    /* 0x0F */
        u8 isKabe;        /* 0x10: a wall is in its way */
        u8 isUma;         /* 0x11: sits on a horse */
        u8 isHuttobi;     /* 0x12: a blow throws it away or pulls it near */
        u8 isFly;         /* 0x13: a blow lets it fly */
    };
    /* One step of what StopSeqEvent() begins: brings the values of ofs_cam_data to new ones. */
    struct EV_CAMERA_WORK
    {
        enum KIND
        {
            KIND_NONE = 0,
            KIND_LINER = 1,
            KIND_STOP = 2,
            KIND_WAIT = 3,
            KIND_END = 4
        };
        int kind;       /* 0x00: KIND */
        int frame;      /* 0x04 */
        int time;       /* 0x08 */
        int step;       /* 0x0C */
        f32 height;     /* 0x10 */
        f32 dist;       /* 0x14 */
        f32 targetY;    /* 0x18 */
        f32 field_0x1c; /* 0x1C: for OFS_CAM_DATA::field_0x14 */
        f32 fov;        /* 0x20 */
        f32 ofs[3];     /* 0x24 */
    };

    cCamera()
    {
        reverseY = 0;
        reverseX = 0;
    }
    virtual ~cCamera()
    {
        sceVu0UnitMatrix(worldScreen);
        sceVu0UnitMatrix(worldClip);
        sceVu0UnitMatrix(viewScreen);
        sceVu0UnitMatrix(worldView);
        sceVu0UnitMatrix(viewCenter);
        capVu0UnitVector(target);
        capVu0UnitVector(targetOld);
        capVu0UnitVector(pos);
        capVu0UnitVector(posOld);
        capVu0UnitVector(angle);
        capVu0UnitVector(startTarget);
        capVu0UnitVector(startAngle);
        capVu0UnitVector(goalAngle);
        capVu0UnitVector(shakeTarget);
        capVu0UnitVector(shakePos);
        capVu0UnitVector(up);
        capVu0UnitVector(view);
        capVu0UnitVector(upBase);
        capVu0UnitVector(viewBase);
    }
    void initialize();
    void load_motion_data();
    int get_lastframe();
    void return_event();
    void prepare_event();
    void set_motion(void *data);
    int set_motion_frame(u16 frame);
    void ReflectEvCamData(EVCAM_DATA *data);
    void SetSeqEventWorkLiner(int no, int time, f32 height, f32 dist, f32 targetY, f32 d, f32 fov, f32 ofsX, f32 ofsY,
                              f32 ofsZ);
    void SetSeqEventWorkStop(int no, int time);
    void SetSeqEventWorkWait(int no, int time);
    void SetSeqEventWorkEnd(int no);
    void Liner(f32 *out, f32 from, f32 to, int frame, int time);
    void StopSeqEvent(int time, f32 height, f32 dist, f32 targetY, f32 d, f32 fov);
    void ReqSeqEvent(int no);
    void SeqEventLiner(EV_CAMERA_WORK *work);
    void SeqEventStop(EV_CAMERA_WORK *work);
    void SeqEventWait(EV_CAMERA_WORK *work);
    void SeqEventEnd(EV_CAMERA_WORK *work);
    int IsEvCamPlaying();
    int IsEventPlaying();
    int IsStopPlayng();
    void EventStopPlaying();
    void EventRestart();
    void SaveCameraEvent();
    void ReqSaveEventCamera();
    void ReqEventCameraAtPos(u8 *data, f32 *ofs);
    void ReqEventCameraViewOffset(u8 *data, f32 *ofs);
    void ReqEventCamera(u8 *data);
    void ReqEventCamera(int no, int num, EVCAM_DATA *data);
    void StopEventCamera();
    void CopyEVCAM_DATA(EVCAM_DATA *to, EVCAM_DATA *from);
    void EventCameraPL(volatile EVCAM_DATA *data);
    void EventCameraPLWait(volatile EVCAM_DATA *data);
    void EventCameraGL0(volatile EVCAM_DATA *data);
    void EventCameraGL1(volatile EVCAM_DATA *data);
    void EventCameraTrace(volatile EVCAM_DATA *data);
    void EventCameraShake(volatile EVCAM_DATA *data);
    void EventCameraMain();
    void EventCameraMove();
    void SeqEventExecute();
    void Sequence();
    void InterpolationDefaultCamera(int time);
    void ResetCameraPosByFastForwarding(int time);
    void DoFirstPerson();
    void move();
    void move_gatling();
    void execute();
    void Set_Obj_Translucent();
    void Check_PlAction();
    void Set_SCD_FirstContact();
    void StartSuperComboDirection();
    void MoveSuperComboDirection();
    void SettingCamera(f32 *cameraPos, f32 *cameraTarget, f32 (*mat)[4]);
    void SetCameraPosition();
    void terminate();
    void set_pos_view(f32 *cameraPos, f32 *cameraTarget);
    void set_pos_ang(f32 *cameraPos, f32 *cameraAngle);
    void set_view_ang(f32 *cameraTarget, f32 *cameraAngle);
    void ReqExpl(int power);
    void move_expl();
    void move_back_rot();
    void move_ev();
    void move_dolly();
    void SetNormalMode();
    void SetFPSMode();
    void SetGatlingMode();
    void reset();
    void calc_rot();
    void set_view_mat();
    void update();
    void checkOverPos(f32 &value, f32 add, f32 limit);
    void Set_ViewPosition();
    void Set_Pl_to_Cam();
    void SetFloatCompound(f32 &value, f32 a, f32 b, f32 rateA, f32 rateB);
    void SetVectorCompound(VEC &value, f32 *a, f32 *b, f32 rateA, f32 rateB);
    int CheckShogai(f32 *from, f32 *to);
    int CheckSeeThrough(f32 *from, f32 *to);
    void Set_CameraPosition();
    f32 setCameraYpos(f32 *place);
    int HitCheckPoints(f32 *from, f32 *to, f32 *out);
    int HitCheckCeiling(f32 *place, f32 *out);
    int HitCheckWall(f32 *from, f32 *to, f32 *out);
    int HitCheckFloor(f32 *place, f32 *out);
    int HitCheckCameraPosKabe(f32 *place, f32 *out);
    void Start_Shake_Camera();
    void SetCamPos_view_ang(f32 *cameraTarget, f32 *cameraAngle, f32 cameraDist);
    int CheckViewVolumeXZ(f32 *center, f32 radius, f32 nearDist, f32 addAngle);
    int CheckViewVolumeXZEm(f32 *pos, f32 size, u8 kind);
    f32 *get_pos() { return pos; }
    f32 *get_target() { return target; }
    f32 *get_ang() { return angle; }
    f32 (*get_worldScreen())[4] { return worldScreen; }
    f32 *get_dir() { return dir; }

    static OFS_CAM_DATA ofs_cam_data;

    /* a ride along the steps of a file */
    int evStep;                         /* 0x000: 0 = the step begins */
    int evFrameAll;                     /* 0x004 */
    int evTimeAll;                      /* 0x008: of all steps */
    int evFrame;                        /* 0x00C */
    int evTime;                         /* 0x010 */
    int evIndex;                        /* 0x014 */
    int evNum;                          /* 0x018: without the last one, which is only the goal */
    int evStop;                         /* 0x01C */
    int evPlaying;                      /* 0x020 */
    int koyuuNo;                        /* 0x024: row of koyuuCamFlgs; nothing sets it, so it is always 0 */
    EVCAM_DATA *evData;                 /* 0x028 */
    u8 field_0x02c[0x4]; /* 0x02C: not used */
    EVCAM_DATA evNow;                   /* 0x030 */
    EVCAM_DATA evFrom;                  /* 0x070 */
    EVCAM_DATA evTo;                    /* 0x0B0 */
    int saveEvFrame;                    /* 0x0F0: SaveCameraEvent(); nothing reads it */
    EVCAM_DATA *saveEvData;             /* 0x0F4 */
    VEC saveTarget;                     /* 0x100 */
    VEC savePos;                        /* 0x110 */
    VEC saveEvOfs;                      /* 0x120 */

    MTX worldScreen;                    /* 0x130: from the world to the screen */
    MTX worldClip;                      /* 0x170: from the world to a box from -1 to 1 that is larger than the picture, for clipping */
    /* numbers that initialize() sets; of these only attackAhead is read */
    f32 field_0x1b0;                    /* 0x1B0: only set to -3.5 */
    f32 field_0x1b4;                    /* 0x1B4: only set to 8.5 */
    f32 field_0x1b8;                    /* 0x1B8: only set to -1 */
    f32 field_0x1bc;                    /* 0x1BC: only set to 5.5 */
    f32 field_0x1c0;                    /* 0x1C0: only set to 5 */
    f32 field_0x1c4;                    /* 0x1C4: only set to 0 */
    f32 field_0x1c8;                    /* 0x1C8: only set to 0 */
    f32 field_0x1cc;                    /* 0x1CC: only set to 5 */
    f32 field_0x1d0;                    /* 0x1D0: only set to 0 */
    f32 field_0x1d4;                    /* 0x1D4: only set to -4 */
    f32 field_0x1d8;                    /* 0x1D8: only set to 0 */
    f32 attackAhead;                    /* 0x1DC: added to ahead while the player strikes, always 0 */
    f32 field_0x1e0;                    /* 0x1E0: only set to 0 */
    f32 field_0x1e4;                    /* 0x1E4: only set to 0 */
    int isFixed;                        /* 0x1E8: a ride moves it, not the player */
    int isBackRot;                      /* 0x1EC: the button that turns it behind the player */
    int reqBackRot;                     /* 0x1F0: the same without the button */
    f32 freeTurn;                       /* 0x1F4: what the right stick adds, in degrees */
    f32 freeUp;                         /* 0x1F8: the same for the height */
    int isFree;                         /* 0x1FC: the right stick moves it */
    int reverseY;                       /* 0x200: 1 = the right stick moves it up and down the other way */
    int reverseX;                       /* 0x204: the same to the sides; the options set both together */
    EV_CAMERA_WORK seqWork[SEQ_WORK_MAX]; /* 0x208 */
    int seqPlaying;                     /* 0x3E8 */
    int seqIndex;                       /* 0x3EC */
    int field_0x3f0;                    /* 0x3F0: only set to 0, when an event begins */
    /* what stands between the camera and the player and becomes transparent */
    int hitObjNum;                      /* 0x3F4 */
    cEnemyHuman *hitObj[HIT_OBJ_MAX];   /* 0x3F8 */
    int hitObjNumOld;                   /* 0x420 */
    cEnemyHuman *hitObjOld[HIT_OBJ_MAX]; /* 0x424 */
    cPl *pPl;                           /* 0x44C */
    PL_ACTION plAction;                 /* 0x450 */
    u8 field_0x464[0x14]; /* 0x464: not used */
    int reqPlCamera;                    /* 0x478: 1 = at the end of the ryuha comes plCameraReq(1), not the usual view */
    u8 reqShake;                        /* 0x47C */
    u8 isShogai;                        /* 0x47D: CheckShogai() found something between it and the player */
    u8 field_0x47e[0x32]; /* 0x47E: not used */

    /* the ride of a super combo (SCD) */
    u8 scdPlaying;                      /* 0x4B0: nothing sets it */
    u8 field_0x4b1[0xB]; /* 0x4B1: not used */
    u32 scdTimeAll;                     /* 0x4BC */
    u32 scdTime;                        /* 0x4C0 */
    u32 scdFrame;                       /* 0x4C4 */
    int scdStep;                        /* 0x4C8 */
    VEC scdPos;                         /* 0x4D0: where it was before */
    VEC scdOfs1;                        /* 0x4E0: from the player */
    VEC scdOfs2;                        /* 0x4F0 */
    int scdIndex;                       /* 0x500 */
    VEC scdTarget;                      /* 0x510 */
    u8 field_0x520;                     /* 0x520: only set to 0 */
    u16 field_0x522;                    /* 0x522: only set to 0: move_dolly(), while nobody touches the stick */
    VEC evPos;                          /* 0x530: around the point of a ride */
    VEC field_0x540;                    /* 0x540: not used */
    u8 viewMode;                        /* 0x550: VIEW_MODE, the two places of ofs_cam_data; nothing changes it */
    u8 viewModeOld;                     /* 0x551 */
    int field_0x554;                    /* 0x554: only set to 0 */

    MTX viewScreen;                     /* 0x560: from the camera to the screen */
    MTX worldView;                      /* 0x5A0: from the world to the camera */
    MTX viewCenter;                     /* 0x5E0: viewScreen around 256, 112, the middle of the picture, times viewScreen; nothing reads it */
    VEC target;                         /* 0x620: where it looks */
    VEC targetOld;                      /* 0x630: in the last frame */
    VEC pos;                            /* 0x640 */
    VEC posOld;                         /* 0x650 */
    VEC angle;                          /* 0x660 */
    VEC beforeTarget;                   /* 0x670: before a ride began */
    VEC beforePos;                      /* 0x680 */
    VEC startTarget;                    /* 0x690: these are for turning it in some frames */
    f32 startDist;                      /* 0x6A0 */
    VEC startAngle;                     /* 0x6B0 */
    VEC goalAngle;                      /* 0x6C0 */
    u16 rotTime;                        /* 0x6D0 */
    u16 rotFrame;                       /* 0x6D2 */
    f32 stickAngle;                     /* 0x6D4: taken from the direction of the left stick while it turns behind the player */
    f32 startStickAngle;                /* 0x6D8 */
    f32 nowStickAngle;                  /* 0x6DC */
    f32 goalStickAngle;                 /* 0x6E0 */

    /* shaking it */
    VEC shakeTarget;                    /* 0x6F0: without the shaking */
    VEC shakePos;                       /* 0x700 */
    int shakeSignY;                     /* 0x710: 1 = to the other side */
    int shakeSignX;                     /* 0x714 */
    int shakeSignZ;                     /* 0x718 */
    f32 shakeAmp[3];                    /* 0x71C: how far */
    f32 shakeOfs[3];                    /* 0x728: where it is now */
    f32 shakeRate[3];                   /* 0x734: shakeAmp gets smaller with every change of the side */
    int shakeCountY;                    /* 0x740: frames on one side */
    int shakeCountX;                    /* 0x744 */
    int shakeCountZ;                    /* 0x748 */
    int explKind;                       /* 0x74C: EXPL_KIND */
    int shakeReverse;                   /* 0x750: every second one begins to the other side */
    f32 shakeEnd;                       /* 0x754: it ends when shakeAmp is smaller */
    VEC field_0x760;                    /* 0x760: only set to 0 */
    f32 explPower;                      /* 0x770: of KIND_SHAKE */

    VEC up;                             /* 0x780 */
    VEC view;                           /* 0x790: from the camera to the target */
    VEC dir;                            /* 0x7A0: the same with the length 1 */
    VEC upBase;                         /* 0x7B0: before the camera is turned */
    VEC viewBase;                       /* 0x7C0 */
    f32 fov;                            /* 0x7D0: in degrees */
    int field_0x7d4;                    /* 0x7D4: only set to 0 */
    f32 dist;                           /* 0x7D8: from the camera to the target */
    int mode;                           /* 0x7DC: MODE */
    u8 step;                            /* 0x7E0: STEP, of the mode */
    u8 explStep;                        /* 0x7E1: EXPL_STEP */
    u8 subStep;                         /* 0x7E2: GUESS: only set to 0, together with step; an event keeps it too */
    int saveMode;                       /* 0x7E4: prepare_event() */
    u8 saveStep;                        /* 0x7E8 */
    u8 saveExplStep;                    /* 0x7E9 */
    u8 saveSubStep;                     /* 0x7EA: subStep */
    s16 waitTime;                       /* 0x7EC: frames in which the player runs, in move_dolly() those without the left stick */
    s16 sideTime;                       /* 0x7EE: frames in which he looks to the side; needs PL_ACTION::isSideTurn, so it stays 0 */
    u8 moveFlag;                        /* 0x7F0: MOVEFLG; nothing tests it */
    f32 ahead;                          /* 0x7F4: it looks at a place so much in front of the player */
    f32 turnSpeed;                      /* 0x7F8 */
    u8 field_0x7fc[0x4]; /* 0x7FC: not used */
    void *motion;                       /* 0x800 */
    u16 motionFrameNum;                 /* 0x804 */
    u16 motionFirstFrame;               /* 0x806 */
    u16 motionPadding;                  /* 0x808: bytes behind each list of frames, so that the values begin at 4 */
    int moveTime;                       /* 0x80C: frames in which the player moves; a wall halves it */
    int field_0x810;                    /* 0x810: only set to 0 */
    int field_0x814;                    /* 0x814: only set to 0 */
    int isTurned;                       /* 0x818: the turn behind the player is over */
    f32 field_0x81c;                    /* 0x81C: only set to 0.5 */
    int isTurning;                      /* 0x820 */
    int isEvPl;                         /* 0x824: the ride stays with the player */
    VEC field_0x830;                    /* 0x830: only set to 0 */
    VEC gatlingGoal;                    /* 0x840: where the target goes */
    VEC field_0x850;                    /* 0x850: only set to 0 */
    VEC gatlingStart;                   /* 0x860 */
    int field_0x870;                    /* 0x870: only set to 0, when MODE_GATLING begins to turn */
    f32 heightRate;                     /* 0x874: how much of its height it keeps in a frame */
    f32 field_0x878;                    /* 0x878: only set to 600 */
    u8 field_0x87c[0x14]; /* 0x87C: not used */
    VEC evOfs;                          /* 0x890: added to the target and the height of a step */
    VEC evTargetOfs;                    /* 0x8A0: KIND_TRACE: added to the place of the player */
    int viewKind;                       /* 0x8B0: VIEW_KIND */
    int gatlingStep;                    /* 0x8B4: GATLING_STEP, in STEP_FOLLOW of MODE_GATLING */
    int field_0x8b8;                    /* 0x8B8: only set to 0, with gatlingStep */
    /* 0x8BC: virtual table */
}; /* size 0x8C0 */

extern cCamera CamWork;

#endif
