#ifndef CCAMERA_H
#define CCAMERA_H

#include <new>
#include "vec.h"
#include "types.h"

class cPl;

struct EVCAM_DATA
{
    int field_0x00; /* 0x000 */
    int field_0x04;     /* 0x004 */
    u8 field_0x08[0x8]; /* 0x008 */
    f32 field_0x10;     /* 0x010 */
    f32 field_0x14;     /* 0x014 */
    f32 field_0x18;     /* 0x018 */
    f32 field_0x1c;     /* 0x01C ? */
    VEC field_0x20;     /* 0x020 */
    VEC field_0x30;     /* 0x030 */
    u8 field_0x40[0x4]; /* 0x040 */
    int field_0x44;     /* 0x044 ? */
    /* size 0x50 or more */
};

class cCamera
{
public:
    struct EV_CAMERA_WORK
    {
        int field_0x00; /* 0x000 */
        int field_0x04; /* 0x004 */
        int field_0x08; /* 0x008 */
        int field_0x0c; /* 0x00C */
        int field_0x10; /* 0x010 ? */
        int field_0x14; /* 0x014 ? */
        int field_0x18; /* 0x018 ? */
        f32 field_0x1c; /* 0x01C ? */
        int field_0x20; /* 0x020 ? */
        f32 field_0x24; /* 0x024 ? */
        int field_0x28; /* 0x028 ? */
        f32 field_0x2c; /* 0x02C */
        /* size 0x30 or more */
    };

    void initialize();
    void load_motion_data();
    int get_lastframe();
    void return_event();
    void prepare_event();
    void set_motion(void *);
    int set_motion_frame(u16);
    void ReflectEvCamData(EVCAM_DATA *);
    void SetSeqEventWorkLiner(int, int, f32, f32, f32, f32, f32, f32, f32, f32);
    void SetSeqEventWorkStop(int, int);
    void SetSeqEventWorkWait(int, int);
    void SetSeqEventWorkEnd(int);
    void Liner(f32 *, f32, f32, int, int);
    void StopSeqEvent(int, f32, f32, f32, f32, f32);
    void ReqSeqEvent(int);
    void SeqEventLiner(EV_CAMERA_WORK *);
    void SeqEventStop(EV_CAMERA_WORK *);
    void SeqEventWait(EV_CAMERA_WORK *);
    void SeqEventEnd(EV_CAMERA_WORK *);
    int IsEvCamPlaying();
    int IsEventPlaying();
    int IsStopPlayng();
    void EventStopPlaying();
    void EventRestart();
    void SaveCameraEvent();
    void ReqSaveEventCamera(); /* return type ? */
    void ReqEventCameraAtPos(u8 *data, f32 *pos);
    void ReqEventCameraViewOffset(u8 *data, f32 *offset);
    void ReqEventCamera(u8 *data);
    void ReqEventCamera(int, int, EVCAM_DATA *);
    void StopEventCamera();
    void CopyEVCAM_DATA(EVCAM_DATA *, EVCAM_DATA *);
    void EventCameraPL(volatile EVCAM_DATA *);
    void EventCameraPLWait(volatile EVCAM_DATA *);
    void EventCameraGL0(volatile EVCAM_DATA *);
    void EventCameraGL1(volatile EVCAM_DATA *);
    void EventCameraTrace(volatile EVCAM_DATA *);
    void EventCameraShake(volatile EVCAM_DATA *);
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
    void SettingCamera(f32 *, f32 *, MTX);
    void SetCameraPosition();
    void terminate();
    void set_pos_view(f32 *, f32 *);
    void set_pos_ang(f32 *, f32 *);
    void set_view_ang(f32 *, f32 *);
    void ReqExpl(int);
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
    void checkOverPos(f32 &, f32, f32);
    void Set_ViewPosition();
    void Set_Pl_to_Cam();
    void SetFloatCompound(f32 &, f32, f32, f32, f32);
    void SetVectorCompound(VEC &, f32 *, f32 *, f32, f32);
    int CheckShogai(f32 *, f32 *);
    int CheckSeeThrough(f32 *, f32 *);
    void Set_CameraPosition();
    f32 setCameraYpos(f32 *);
    int HitCheckPoints(f32 *, f32 *, f32 *);
    int HitCheckCeiling(f32 *, f32 *);
    int HitCheckWall(f32 *, f32 *, f32 *);
    int HitCheckFloor(f32 *, f32 *);
    int HitCheckCameraPosKabe(f32 *, f32 *);
    void Start_Shake_Camera();
    void SetCamPos_view_ang(f32 *, f32 *, f32);
    int CheckViewVolumeXZ(f32 *center, f32 radius, f32 farDist, f32 nearDist);
    int CheckViewVolumeXZEm(f32 *pos, f32 size, u8 kind);
    virtual ~cCamera() {}
    f32 *get_pos() { return pos; }
    f32 (*get_worldScreen())[4] { return worldScreen; }
    f32 *get_dir() { return dir; }
    static f32 ofs_cam_data[28];

    EV_CAMERA_WORK field_0x00; /* 0x000 */
    EVCAM_DATA field_0x30;              /* 0x030 */
    VEC field_0x80;                     /* 0x080 */
    VEC field_0x90;                     /* 0x090 */
    VEC field_0xa0;                     /* 0x0A0 */
    EVCAM_DATA field_0xb0;              /* 0x0B0 */
    VEC field_0x100;                    /* 0x100 ? */
    VEC field_0x110;                    /* 0x110 ? */
    f32 field_0x120;                    /* 0x120 */
    u8 field_0x124[0xC];                /* 0x124 */
    MTX worldScreen;                    /* 0x130: from the world to the screen */
    MTX field_0x170;                    /* 0x170 */
    f32 field_0x1b0;                    /* 0x1B0 ? */
    f32 field_0x1b4;                    /* 0x1B4 ? */
    f32 field_0x1b8;                    /* 0x1B8 ? */
    f32 field_0x1bc;                    /* 0x1BC ? */
    f32 field_0x1c0;                    /* 0x1C0 ? */
    int field_0x1c4;                    /* 0x1C4 ? */
    int field_0x1c8;                    /* 0x1C8 ? */
    f32 field_0x1cc;                    /* 0x1CC ? */
    int field_0x1d0;                    /* 0x1D0 ? */
    f32 field_0x1d4;                    /* 0x1D4 ? */
    int field_0x1d8;                    /* 0x1D8 ? */
    f32 field_0x1dc;                    /* 0x1DC */
    int field_0x1e0;                    /* 0x1E0 ? */
    int field_0x1e4;                    /* 0x1E4 ? */
    int field_0x1e8;                    /* 0x1E8 */
    int field_0x1ec;                    /* 0x1EC */
    int field_0x1f0;                    /* 0x1F0 */
    f32 field_0x1f4;                    /* 0x1F4 */
    f32 field_0x1f8;                    /* 0x1F8 */
    int field_0x1fc;                    /* 0x1FC */
    int reverseY;                       /* 0x200 GUESS: the options set both the same */
    int reverseX;                       /* 0x204 */
    u8 field_0x208[480];                /* 0x208 ?: 10 of 0x30 bytes, int first in each */
    int eventPlaying;                   /* 0x3E8 */
    int field_0x3ec;                    /* 0x3EC */
    int field_0x3f0;                    /* 0x3F0 ? */
    int field_0x3f4;                    /* 0x3F4 */
    void *field_0x3f8;                  /* 0x3F8 */
    void *field_0x3fc[9];               /* 0x3FC */
    int field_0x420;                    /* 0x420 */
    void *field_0x424;                  /* 0x424 */
    void *field_0x428[9];               /* 0x428 */
    cPl *field_0x44c;                   /* 0x44C */
    u8 field_0x450;                     /* 0x450 */
    u8 field_0x451;                     /* 0x451 */
    u8 field_0x452;                     /* 0x452 */
    u8 field_0x453;                     /* 0x453 */
    u8 field_0x454;                     /* 0x454 ? */
    u8 field_0x455;                     /* 0x455 */
    u8 field_0x456[0x1];                /* 0x456 */
    u8 field_0x457;                     /* 0x457 */
    u8 field_0x458;                     /* 0x458 */
    u8 field_0x459;                     /* 0x459 */
    u8 field_0x45a;                     /* 0x45A */
    u8 field_0x45b;                     /* 0x45B */
    u8 field_0x45c;                     /* 0x45C */
    u8 field_0x45d;                     /* 0x45D */
    u8 field_0x45e;                     /* 0x45E ? */
    u8 field_0x45f;                     /* 0x45F ? */
    u8 field_0x460;                     /* 0x460 */
    u8 field_0x461;                     /* 0x461 */
    u8 field_0x462;                     /* 0x462 ? */
    u8 field_0x463;                     /* 0x463 */
    u8 field_0x464[0x14];               /* 0x464 */
    int field_0x478;                    /* 0x478 */
    u8 field_0x47c;                     /* 0x47C */
    u8 field_0x47d;                     /* 0x47D */
    u8 field_0x47e[0x32];               /* 0x47E */
    u8 field_0x4b0;                     /* 0x4B0 */
    u8 field_0x4b1[0xB];                /* 0x4B1 */
    int field_0x4bc;                    /* 0x4BC */
    int field_0x4c0;                    /* 0x4C0 ? */
    int field_0x4c4;                    /* 0x4C4 ? */
    int field_0x4c8;                    /* 0x4C8 ? */
    u8 field_0x4cc[0x4];                /* 0x4CC */
    VEC field_0x4d0;                    /* 0x4D0 ? */
    u8 field_0x4e0[0x20];               /* 0x4E0 */
    int field_0x500;                    /* 0x500 ? */
    u8 field_0x504[0xC];                /* 0x504 */
    VEC field_0x510;                    /* 0x510 ? */
    u8 field_0x520;                     /* 0x520 ? */
    u8 field_0x521[0x1];                /* 0x521 */
    u16 field_0x522;                    /* 0x522 ? */
    u8 field_0x524[0xC];                /* 0x524 */
    f32 field_0x530;                    /* 0x530 */
    f32 field_0x534;                    /* 0x534 */
    f32 field_0x538;                    /* 0x538 */
    f32 field_0x53c;                    /* 0x53C */
    u8 field_0x540[0x10];               /* 0x540 */
    u8 field_0x550;                     /* 0x550 ? */
    u8 field_0x551;                     /* 0x551 */
    u8 field_0x552[0x2];                /* 0x552 */
    int field_0x554;                    /* 0x554 ? */
    u8 field_0x558[0x8];                /* 0x558 */
    MTX field_0x560;                    /* 0x560 */
    MTX worldView;                      /* 0x5A0: from the world to the camera */
    MTX field_0x5e0;                    /* 0x5E0 */
    VEC target;                         /* 0x620: where it looks */
    f32 field_0x630;                    /* 0x630 */
    u8 field_0x634[0xC];                /* 0x634 */
    VEC pos;                            /* 0x640 */
    f32 field_0x650;                    /* 0x650 */
    u8 field_0x654[0xC];                /* 0x654 */
    f32 field_0x660;                    /* 0x660 */
    f32 field_0x664;                    /* 0x664 */
    f32 field_0x668;                    /* 0x668 */
    f32 field_0x66c;                    /* 0x66C */
    f32 field_0x670;                    /* 0x670 */
    u8 field_0x674[0xC];                /* 0x674 */
    f32 field_0x680;                    /* 0x680 */
    u8 field_0x684[0xC];                /* 0x684 */
    f32 field_0x690;                    /* 0x690 */
    f32 field_0x694[3];                 /* 0x694 */
    f32 field_0x6a0;                    /* 0x6A0 */
    u8 field_0x6a4[0xC];                /* 0x6A4 */
    f32 field_0x6b0;                    /* 0x6B0 */
    f32 field_0x6b4[3];                 /* 0x6B4 */
    f32 field_0x6c0;                    /* 0x6C0 */
    f32 field_0x6c4;                    /* 0x6C4 */
    f32 field_0x6c8;                    /* 0x6C8 */
    f32 field_0x6cc;                    /* 0x6CC */
    u16 field_0x6d0;                    /* 0x6D0 */
    u16 field_0x6d2;                    /* 0x6D2 */
    f32 stickAngle;                     /* 0x6D4 GUESS: taken from the direction of the stick */
    f32 field_0x6d8;                    /* 0x6D8 */
    f32 field_0x6dc;                    /* 0x6DC */
    f32 field_0x6e0;                    /* 0x6E0 */
    u8 field_0x6e4[0xC];                /* 0x6E4 */
    f32 field_0x6f0;                    /* 0x6F0 */
    f32 field_0x6f4;                    /* 0x6F4 ? */
    f32 field_0x6f8;                    /* 0x6F8 ? */
    u8 field_0x6fc[0x4];                /* 0x6FC */
    f32 field_0x700;                    /* 0x700 */
    f32 field_0x704;                    /* 0x704 ? */
    f32 field_0x708;                    /* 0x708 ? */
    u8 field_0x70c[0x4];                /* 0x70C */
    int field_0x710;                    /* 0x710 */
    int field_0x714;                    /* 0x714 */
    int field_0x718;                    /* 0x718 */
    f32 field_0x71c;                    /* 0x71C */
    f32 field_0x720;                    /* 0x720 */
    f32 field_0x724;                    /* 0x724 */
    f32 field_0x728;                    /* 0x728 */
    f32 field_0x72c;                    /* 0x72C */
    f32 field_0x730;                    /* 0x730 */
    f32 field_0x734;                    /* 0x734 ? */
    f32 field_0x738;                    /* 0x738 ? */
    f32 field_0x73c;                    /* 0x73C ? */
    int field_0x740;                    /* 0x740 */
    int field_0x744;                    /* 0x744 */
    int field_0x748;                    /* 0x748 */
    int field_0x74c;                    /* 0x74C */
    int field_0x750;                    /* 0x750 */
    f32 field_0x754;                    /* 0x754 ? */
    u8 field_0x758[0x18];               /* 0x758 */
    f32 field_0x770;                    /* 0x770 */
    u8 field_0x774[0xC];                /* 0x774 */
    f32 field_0x780;                    /* 0x780 */
    u8 field_0x784[0xC];                /* 0x784 */
    f32 field_0x790;                    /* 0x790 */
    u8 field_0x794[0xC];                /* 0x794 */
    VEC dir;                            /* 0x7A0 GUESS: the direction in which it looks */
    f32 field_0x7b0;                    /* 0x7B0 */
    u8 field_0x7b4[0xC];                /* 0x7B4 */
    f32 field_0x7c0;                    /* 0x7C0 */
    u8 field_0x7c4[0xC];                /* 0x7C4 */
    f32 fov;                            /* 0x7D0: in degrees */
    int field_0x7d4;                    /* 0x7D4 ? */
    f32 field_0x7d8;                    /* 0x7D8 */
    int field_0x7dc;                    /* 0x7DC */
    u8 field_0x7e0;                     /* 0x7E0 */
    u8 field_0x7e1;                     /* 0x7E1 */
    u8 field_0x7e2;                     /* 0x7E2 */
    u8 field_0x7e3[0x1];                /* 0x7E3 */
    int field_0x7e4;                    /* 0x7E4 */
    u8 field_0x7e8;                     /* 0x7E8 */
    u8 field_0x7e9;                     /* 0x7E9 */
    u8 field_0x7ea;                     /* 0x7EA */
    u8 field_0x7eb[0x1];                /* 0x7EB */
    u16 field_0x7ec;                    /* 0x7EC */
    u16 field_0x7ee;                    /* 0x7EE */
    u8 field_0x7f0;                     /* 0x7F0 */
    u8 field_0x7f1[0x3];                /* 0x7F1 */
    f32 field_0x7f4;                    /* 0x7F4 */
    f32 field_0x7f8;                    /* 0x7F8 */
    u8 field_0x7fc[0x4];                /* 0x7FC */
    void *field_0x800;                  /* 0x800 */
    u16 lastframe;                      /* 0x804 */
    u16 field_0x806;                    /* 0x806 */
    u16 field_0x808;                    /* 0x808 */
    u8 field_0x80a[0x2];                /* 0x80A */
    f32 field_0x80c;                    /* 0x80C ? */
    int field_0x810;                    /* 0x810 ? */
    int field_0x814;                    /* 0x814 ? */
    int field_0x818;                    /* 0x818 ? */
    f32 field_0x81c;                    /* 0x81C */
    int field_0x820;                    /* 0x820 */
    int field_0x824;                    /* 0x824 */
    u8 field_0x828[0x18];               /* 0x828 */
    VEC field_0x840;                    /* 0x840 ? */
    u8 field_0x850[0x10];               /* 0x850 */
    VEC field_0x860;                    /* 0x860 ? */
    int field_0x870;                    /* 0x870 ? */
    f32 field_0x874;                    /* 0x874 ? */
    f32 field_0x878;                    /* 0x878 */
    u8 field_0x87c[0x14];               /* 0x87C */
    VEC field_0x890;                    /* 0x890 ? */
    VEC field_0x8a0;                    /* 0x8A0 ? */
    int field_0x8b0;                    /* 0x8B0 ? */
    int field_0x8b4;                    /* 0x8B4 */
    int field_0x8b8;                    /* 0x8B8 ? */
    /* 0x8BC: virtual table */
    /* size 0x8C0 or more */
};

extern cCamera CamWork;

extern u8 freeCameraMoveTbl[0x60]; /* 0x2A8118 ? */
extern u8 resetCameraSuperComboTbl[0x60]; /* 0x2A8178 ? */
extern u8 koyuuCamFlgs[0x648]; /* 0x2A81D8 ? */

#endif
