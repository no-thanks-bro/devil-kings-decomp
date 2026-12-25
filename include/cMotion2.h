#ifndef CMOTION2_H
#define CMOTION2_H

#include "types.h"
#include "cSequence.h"
#include "vec.h"

class cObj;
class cParts;
struct _Motion;

/* A model can play two motions at once: the first moves the whole body, the second one the parts that it has data for. */
enum MOTION_HALF
{
    MOTION_HALF_0,
    MOTION_HALF_1,
    MOTION_HALF_MAX
};

/* The value of one part at one frame: a place or three angles. */
struct MtnPartsFrameData
{
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
}; /* size 0x0C */

/* The motion of one part as it lies in the file; the offsets become addresses when it is loaded. */
struct MtnJoint
{
    u8 field_0x00[4];       /* 0x00: nothing reads it */
    u16 posNum;             /* 0x04: number of places */
    u16 angNum;             /* 0x06: number of angles */
    u16 *posTime;           /* 0x08: the frame of each place */
    MtnPartsFrameData *pos; /* 0x0C */
    u16 *angTime;           /* 0x10: the frame of each angle */
    MtnPartsFrameData *ang; /* 0x14 */
}; /* size 0x18 */

/* A motion as it lies in the file */
struct MtnHeader
{
    s8 id[4];           /* 0x00 */
    u8 jointNum;        /* 0x04: the root is counted as well */
    u8 field_0x05;      /* 0x05: nothing reads it */
    u16 frameNum;       /* 0x06: number of the last frame */
    MtnJoint *joint[1]; /* 0x08: jointNum entries, the root first */
};

/* Several motions in one file */
struct MtnPackage
{
    s8 id[4];             /* 0x00 */
    u8 num;               /* 0x04 */
    u8 field_0x05[3];     /* 0x05: nothing reads it */
    MtnHeader *motion[1]; /* 0x08: num entries, NULL = none */
};

/* Where the data of a motion is */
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

/* A motion that is being played */
struct _Motion
{
    enum
    {
        STATE_PLAY = 0,
        STATE_LOOP = 1,        /* begins again at the first frame */
        STATE_LOOP_REVERSE = 2, /* begins again at the last one */
        STATE_END = 4,
        STATE_END_REVERSE = 8
    };

    enum
    {
        FLAG_ROOT_MOVE = 0x1, /* the motion moves the model itself */
        FLAG_REVERSE = 0x2,   /* played backwards */
        FLAG_LOOP = 0x4,
        FLAG_STOP = 0x8,      /* stays at its first frame */
        FLAG_MIRROR = 0x10,   /* left and right exchanged */
        FLAG_NO_UPDATE = 0x20 /* the parts are not moved */
    };

    _MotionBody body; /* 0x00 */
    f32 frame;        /* 0x14 */
    f32 oldFrame;     /* 0x18 */
    f32 speed;        /* 0x1C: frames for each call; negative when played backwards */
    u32 state;        /* 0x20: STATE_... */
    int flag;         /* 0x24: FLAG_... */
    int loopNum;      /* 0x28: how often it began again */
    f32 blendFrame;   /* 0x2C: so many frames long it is mixed with the motion before */
    f32 startFrame;   /* 0x30 */
    u16 se;           /* 0x34: from the sequence */
    u32 seqFlag;      /* 0x38: the same */
    u32 oldSeqFlag;   /* 0x3C */
    u32 seqNo;        /* 0x40: the entry of the sequence that comes next */
    u32 partsBit;     /* 0x44: the parts that the motion has data for */
    int motionNo;     /* 0x48: number in its package */

    bool isMoveParts(int no)
    {
        u32 bits = partsBit;
        return (bits & (1 << no)) != 0;
    }
}; /* size 0x4C */

/* Plays the motions of a model: moves its parts and the model itself, frame by frame. */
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
    /* The frame that is shown now. */
    f32 getFrame(MOTION_HALF half) { return motion[half].frame; }
    /* The number of the last frame. */
    u32 getFrameNum(MOTION_HALF half) { return motion[half].body.header->frameNum; }
    /* The number of parts, with the root, of the longer one of both motions. */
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
    cParts *topParts;                    /* 0x034: the first part of the model */
    u16 posKey[32];                      /* 0x038: the place in the data that each part has reached */
    u16 angKey[32];                      /* 0x078 */
    cParts *rootParts;                   /* 0x0B8: the model itself */
    u16 rootPosKey;                      /* 0x0BC */
    u16 rootAngKey;                      /* 0x0BE */
    int *mirrorTbl;                      /* 0x0C0: for each part the one on the other side */
    _Motion motion[MOTION_HALF_MAX];     /* 0x0C4 */
    VEC rootMove;                        /* 0x160: how far the model moves in this frame */
    VEC rootTurn;                        /* 0x170 */
    VEC rootPos;                         /* 0x180: where the motion has the model */
    VEC rootAng;                         /* 0x190 */
    VEC lastMove;                        /* 0x1A0: added when the motion begins again */
    cObj *obj;                           /* 0x1B0 */
    cParts *restParts;                   /* 0x1B4: the first part that the motion has no data for */
    u32 restPartsNum;                    /* 0x1B8 */
    VEC waistPos;                        /* 0x1C0: where the first motion has part 9 or 14; the second one takes it for the waist */
    int isBlend;                         /* 0x1D0: the parts are mixed with the motion before */
}; /* size 0x1E0 */

void MtnJointElementOffsetToPhysicalAddress(void *joint);
void MtnOffsetToPhysicalAddress(void *motion);
void pkMtnALLOffsetToPhysicalAddress(void *pack);

#endif
