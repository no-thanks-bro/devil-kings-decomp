#ifndef CMOTION2_H
#define CMOTION2_H

#include "types.h"
#include "cSequence.h"
#include "vec.h"

class cObj;
class cParts;
struct _Motion;

/* A model can play two motions at once: the first moves the whole body, the second one only the joints that it has data for. */
enum MOTION_HALF
{
    MOTION_HALF_0,
    MOTION_HALF_1,
    MOTION_HALF_MAX
};

/* A key of one joint: a position or three angles. */
struct MtnPartsFrameData
{
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
}; /* size 0x0C */

/* The motion of one joint, as stored in the file; the offsets become addresses when it is loaded. */
struct MtnJoint
{
    u8 field_0x00[4];       /* 0x00: not used */
    u16 posNum;             /* 0x04: number of position keys */
    u16 angNum;             /* 0x06: number of angle keys */
    u16 *posTime;           /* 0x08: the frame of each position key */
    MtnPartsFrameData *pos; /* 0x0C */
    u16 *angTime;           /* 0x10: the frame of each angle key */
    MtnPartsFrameData *ang; /* 0x14 */
}; /* size 0x18 */

/* A motion, as stored in the file */
struct MtnHeader
{
    s8 id[4];           /* 0x00 */
    u8 jointNum;        /* 0x04: including the root */
    u8 field_0x05;      /* 0x05: padding */
    u16 frameNum;       /* 0x06: number of the last frame */
    MtnJoint *joint[1]; /* 0x08: jointNum entries, the root first */
};

/* A file with several motions */
struct MtnPackage
{
    s8 id[4];             /* 0x00 */
    u8 num;               /* 0x04 */
    u8 field_0x05[3];     /* 0x05: padding */
    MtnHeader *motion[1]; /* 0x08: num entries, NULL = none */
};

/* The data of a motion */
struct _MotionBody
{
    void *data;           /* 0x00: NULL = no motion */
    MtnHeader *header;    /* 0x04 */
    s8 jointNum;          /* 0x08: without the root */
    MtnJoint **joint;     /* 0x0C: jointNum entries */
    MtnJoint **rootJoint; /* 0x10 */

    MtnJoint *getJoint(u8 no)
    {
        if (no >= jointNum)
            return NULL;
        return joint[no];
    }
}; /* size 0x14 */

/* A motion that is playing */
struct _Motion
{
    enum
    {
        STATE_PLAY = 0,
        STATE_LOOP = 1,        /* restarts at the first frame */
        STATE_LOOP_REVERSE = 2, /* restarts at the last frame */
        STATE_END = 4,
        STATE_END_REVERSE = 8
    };

    enum
    {
        FLAG_ROOT_MOVE = 0x1, /* the root of the motion moves the model */
        FLAG_REVERSE = 0x2,   /* played backwards */
        FLAG_LOOP = 0x4,
        FLAG_STOP = 0x8,      /* stays at the frame where it starts */
        FLAG_MIRROR = 0x10,   /* left and right are swapped */
        FLAG_NO_UPDATE = 0x20 /* the joints are not updated */
    };

    _MotionBody body; /* 0x00 */
    f32 frame;        /* 0x14 */
    f32 oldFrame;     /* 0x18 */
    f32 speed;        /* 0x1C: frames per call; negative when played backwards */
    u32 state;        /* 0x20: STATE_... */
    int flag;         /* 0x24: FLAG_... */
    int loopNum;      /* 0x28: number of restarts */
    f32 blendFrame;   /* 0x2C: duration of the blend with the previous motion, in frames */
    f32 startFrame;   /* 0x30 */
    u16 se;           /* 0x34: sound number from the sequence */
    u32 seqFlag;      /* 0x38: flags from the sequence */
    u32 oldSeqFlag;   /* 0x3C */
    u32 seqNo;        /* 0x40: the entry of the sequence where getFlag() begins: the last one that was reached */
    u32 partsBit;     /* 0x44: the joints that the motion has data for, one bit each */
    int motionNo;     /* 0x48: index in its package */

    bool isMoveParts(int no)
    {
        u32 bits = partsBit;
        return (bits & (1 << no)) != 0;
    }
}; /* size 0x4C */

/* Plays the motions of a model: updates its joints and moves the model, frame by frame. */
class cMotion2
{
public:
    cMotion2();
    ~cMotion2();
    void initWorks_normal(f32 frame, MOTION_HALF half, bool setParts);
    void initWorks_reverse(f32 frame, MOTION_HALF half, bool setParts);
    void initWorks(f32 frame, MOTION_HALF half, bool setParts);
    void initFlags(MOTION_HALF half);
    void initMoveWorks0();
    void initMoveWorks_normal(f32 frame, bool isStart);
    void initMoveWorks_reverse(f32 frame, bool isStart);
    void initMoveWorks(f32 frame, bool isStart);
    void initLoopWork(MOTION_HALF half);
    void initBlendWork(f32 blendFrame, f32 startFrame, MOTION_HALF half);
    void initSequenceWork(f32 frame, MOTION_HALF half);
    void initSequenceWork_Loop(MOTION_HALF half);
    void setNotMatrixBlend(int no);
    void setNoMotionParts();
    void initPartsBlendSwitch();
    void init(cObj *model, void *data);
    void *getPackedMotion(void *pack, u8 no, u8 *realNo);
    bool isExistMotion(void *pack, u8 no);
    u32 getPartsBitTable(_Motion *m);
    void getPartsInfo(void *data, _MotionBody *body);
    u16 liner_normal(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out);
    u16 liner_reverse(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out);
    u16 liner(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out);
    int liner2(s8 no, f32 frame, _Motion *m, u32 flag, f32 *pos, f32 *ang);
    int GetPartsMotion(cParts *parts, int no, f32 frame, f32 *pos, f32 *ang, MOTION_HALF half);
    void updateLocalMatrix(f32 frame, u16 flag, MOTION_HALF half);
    void _getNullMove(f32 frame, u16 flag, f32 *outMove, f32 *outTurn);
    void updateNullPartsMatrix(f32 *move, f32 *turn);
    void getNullMove(f32 *move, f32 *turn, bool noScale);
    int addNullMove(f32 *move, f32 *turn);
    int isBlendNow(MOTION_HALF half);
    int blendQ(MOTION_HALF half);
    void saveLocalMatrix();
    void saveNullLocalMatrix();
    void setMotion(void *pack0, u8 no0, void *pack1, u8 no1, void *seqPack, u8 seqNo, f32 frame, f32 blendFrame, u16 flag);
    void setMotionHalf(void *pack, u8 no, void *seqPack, u8 seqNo, f32 frame, f32 blendFrame, u16 flag,
                       MOTION_HALF half);
    void setMotion2_normal(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag, MOTION_HALF half);
    void setMotion2_reverse(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag, MOTION_HALF half);
    void setMotion2(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag, MOTION_HALF half);
    int moveMotion_normal(MOTION_HALF half);
    int moveMotion_reverse(MOTION_HALF half);
    int moveMotion();
    int stopMoveMotion();
    void blendMotion();

    int getMotionNo(MOTION_HALF half) { return motion[half].motionNo; }
    u32 getState(MOTION_HALF half) { return motion[half].state; }
    u32 getSeqFlag(MOTION_HALF half) { return motion[half].seqFlag; }
    /* The current frame. */
    f32 getFrame(MOTION_HALF half) { return motion[half].frame; }
    /* The number of the last frame. */
    u32 getFrameNum(MOTION_HALF half) { return motion[half].body.header->frameNum; }
    /* The number of joints, including the root, of the motion that has more of them. */
    int getJointNum()
    {
        if (motion[MOTION_HALF_1].body.data == NULL)
            return motion[MOTION_HALF_0].body.header->jointNum;
        return motion[MOTION_HALF_0].body.header->jointNum > motion[MOTION_HALF_1].body.header->jointNum
                   ? motion[MOTION_HALF_0].body.header->jointNum
                   : motion[MOTION_HALF_1].body.header->jointNum;
    }

    cSequence sequence[MOTION_HALF_MAX]; /* 0x000 */
    s8 partsNum;                         /* 0x030 */
    cParts *topParts;                    /* 0x034: the first joint of the model */
    u16 posKey[32];                      /* 0x038: the current key of each joint */
    u16 angKey[32];                      /* 0x078 */
    cParts *rootParts;                   /* 0x0B8: the model itself */
    u16 rootPosKey;                      /* 0x0BC */
    u16 rootAngKey;                      /* 0x0BE */
    int *mirrorTbl;                      /* 0x0C0: for each joint the index of its counterpart on the other side */
    _Motion motion[MOTION_HALF_MAX];     /* 0x0C4 */
    VEC rootMove;                        /* 0x160: movement of the model in this frame */
    VEC rootTurn;                        /* 0x170 */
    VEC rootPos;                         /* 0x180: position of the model in the motion */
    VEC rootAng;                         /* 0x190 */
    VEC lastMove;                        /* 0x1A0: added when the motion restarts */
    cObj *obj;                           /* 0x1B0 */
    cParts *restParts;                   /* 0x1B4: the first joint that the motion has no data for */
    u32 restPartsNum;                    /* 0x1B8 */
    VEC waistPos;                        /* 0x1C0: position of joint 9 or 14 in the first motion; the second motion uses it for the waist */
    int isBlend;                         /* 0x1D0: the joints are blended with the previous motion */
}; /* size 0x1E0 */

void MtnJointElementOffsetToPhysicalAddress(void *joint);
void MtnOffsetToPhysicalAddress(void *motion);
void pkMtnALLOffsetToPhysicalAddress(void *pack);

#endif
