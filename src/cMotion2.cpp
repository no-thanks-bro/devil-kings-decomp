/* Plays the motions of a model: calculates the joints of each frame, blends two motions, and moves the model. */
#include "cMotion2.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "caplib.h"
#include "quaternion.h"

/* What cMotion2::GetPartsMotion() found for a joint. */
enum
{
    KEY_POS = 1 << 0,
    KEY_ANG = 1 << 1
};

/* cMotion2::liner2(): in place of the number of a joint */
enum
{
    MTN_ROOT = -1
};

static cQUATERNION Quaternion;

/* No movement: 0, 0, 0, 1 */
inline void SetNoMove(f32 *v)
{
    capVu0UnitVector(v);
    v[3] = 1.0f;
}

inline void SetNoTurn(f32 *v)
{
    capVu0UnitVector(v);
}

/* The rotation of a joint: around x first, then y and z. */
inline void MakeRotation(f32 (*m)[4], f32 *ang)
{
    sceVu0UnitMatrix(m);
    sceVu0RotMatrixX(m, m, ang[0]);
    sceVu0RotMatrixY(m, m, ang[1]);
    sceVu0RotMatrixZ(m, m, ang[2]);
}

inline void AdjustAngle(f32 *ang)
{
    ang[0] = Adjust_theta(ang[0]);
    ang[1] = Adjust_theta(ang[1]);
    ang[2] = Adjust_theta(ang[2]);
}

inline void MakePartsMatrix(f32 (*m)[4], f32 *ang, f32 *pos)
{
    AdjustAngle(ang);
    MakeRotation(m, ang);
    sceVu0TransMatrix(m, m, pos);
}

inline void SetVector(f32 *out, f32 x, f32 y, f32 z, f32 w)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
    out[3] = w;
}

inline void CopyFrameData(f32 *out, MtnPartsFrameData *data)
{
    SetVector(out, data->x, data->y, data->z, 0.0f);
}

inline f32 MaxF(f32 a, f32 b)
{
    return a > b ? a : b;
}

inline f32 MinF(f32 a, f32 b)
{
    return a < b ? a : b;
}

cMotion2::cMotion2()
{
    mirrorTbl = NULL;
    initMoveWorks(0.0f, false);
    initWorks(0.0f, MOTION_HALF_0, true);
    initFlags(MOTION_HALF_0);
    initLoopWork(MOTION_HALF_0);
    initSequenceWork(0.0f, MOTION_HALF_0);
    initSequenceWork_Loop(MOTION_HALF_0);
    initWorks(0.0f, MOTION_HALF_1, true);
    initFlags(MOTION_HALF_1);
    initLoopWork(MOTION_HALF_1);
    initSequenceWork(0.0f, MOTION_HALF_1);
    initSequenceWork_Loop(MOTION_HALF_1);
    motion[MOTION_HALF_0].speed = 1.0f;
    motion[MOTION_HALF_1].speed = 1.0f;
    motion[MOTION_HALF_0].oldSeqFlag = 0;
    motion[MOTION_HALF_1].oldSeqFlag = 0;
    isBlend = 0;
}

void cMotion2::initWorks_normal(f32 frame, MOTION_HALF half, bool setParts)
{
    _Motion *m = &motion[half];

    m->frame = 0.0f;
    m->oldFrame = m->frame - m->speed;
    if (setParts == true)
        m->partsBit = getPartsBitTable(m);
    if (half == MOTION_HALF_0) {
        rootPosKey = 0;
        rootAngKey = 0;
    }
    for (int i = 0; i < partsNum; i++) {
        if (m->isMoveParts(i) == true) {
            posKey[i] = 0;
            angKey[i] = 0;
        }
    }
}

void cMotion2::initWorks_reverse(f32 frame, MOTION_HALF half, bool setParts)
{
    _Motion *m = &motion[half];

    if (m->body.data != NULL) {
        m->frame = getFrameNum(half);
        m->oldFrame = m->frame - m->speed;
    } else {
        m->frame = 0.0f;
        m->oldFrame = 0.0f;
    }
    if (setParts == true)
        m->partsBit = getPartsBitTable(m);

    if (m->body.data != NULL) {
        MtnJoint *root = *m->body.rootJoint;
        if (half == MOTION_HALF_0) {
            rootPosKey = root->posNum - 1;
            rootAngKey = root->angNum - 1;
        }
        for (int i = 0; i < partsNum; i++) {
            if (m->isMoveParts(i) == true) {
                MtnJoint *joint = m->body.getJoint(i);
                if (joint != NULL) {
                    posKey[i] = joint->posNum - 1;
                    angKey[i] = joint->angNum - 1;
                } else {
                    posKey[i] = 0;
                    angKey[i] = 0;
                }
            }
        }
    } else {
        if (half == MOTION_HALF_0) {
            rootPosKey = 0;
            rootAngKey = 0;
        }
        for (int i = 0; i < partsNum; i++) {
            if (m->isMoveParts(i) == true) {
                posKey[i] = 0;
                angKey[i] = 0;
            }
        }
    }
}

/* Goes to the first frame, or to the last one if the motion is played backwards. */
void cMotion2::initWorks(f32 frame, MOTION_HALF half, bool setParts)
{
    if (!(motion[half].flag & _Motion::FLAG_REVERSE))
        initWorks_normal(frame, half, setParts);
    else
        initWorks_reverse(frame, half, setParts);
}

void cMotion2::initFlags(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    m->motionNo = 0;
    m->flag = 0;
    m->state = _Motion::STATE_PLAY;
}

void cMotion2::initMoveWorks0()
{
    SetNoMove(rootMove);
    capVu0UnitVector(rootTurn);
    SetNoMove(rootPos);
    capVu0UnitVector(rootAng);
    SetNoMove(lastMove);
}

void cMotion2::initMoveWorks_normal(f32 frame, bool isStart)
{
    VEC move;
    VEC turn;

    SetNoMove(rootPos);
    capVu0UnitVector(rootAng);
    SetNoMove(lastMove);
    if (motion[MOTION_HALF_0].body.data != NULL && frame > 0.0f) {
        _getNullMove(frame, motion[MOTION_HALF_0].flag, move, turn);
        copyVec(lastMove, move);
    }
}

void cMotion2::initMoveWorks_reverse(f32 frame, bool isStart)
{
    VEC move;
    VEC turn;

    SetNoMove(rootPos);
    capVu0UnitVector(rootAng);
    SetNoMove(lastMove);
    if (motion[MOTION_HALF_0].body.data != NULL) {
        _getNullMove(frame, motion[MOTION_HALF_0].flag, move, turn);
        copyVec(lastMove, move);
    }
}

void cMotion2::initMoveWorks(f32 frame, bool isStart)
{
    if (!(motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE))
        initMoveWorks_normal(frame, isStart);
    else
        initMoveWorks_reverse(frame, isStart);
}

void cMotion2::initLoopWork(MOTION_HALF half)
{
    motion[half].loopNum = 0;
}

void cMotion2::initBlendWork(f32 blendFrame, f32 startFrame, MOTION_HALF half)
{
    motion[half].blendFrame = blendFrame;
    motion[half].startFrame = startFrame;
}

void cMotion2::initSequenceWork(f32 frame, MOTION_HALF half)
{
    motion[half].seqFlag = 0;
    sequence[half].getFromFrameNo(frame, &motion[half].seqNo);
}

void cMotion2::initSequenceWork_Loop(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    m->seqFlag = 0;
    if (!sequence[half].isPlayedBackwards())
        m->seqNo = 0;
    else if (sequence[half].info == NULL)
        m->seqNo = 0;
    else
        m->seqNo = sequence[half].info->num != 0 ? sequence[half].info->num - 1 : 0;
}

/* Excludes the joint no from the blending. */
void cMotion2::setNotMatrixBlend(int no)
{
    cParts *parts = topParts;

    for (u32 i = 0; i < obj->mdb.getPartsNum(); i++) {
        if (i == no) {
            parts->setBlendSwitch(0);
            return;
        }
        parts = parts->child;
    }
}

/* The joints behind the last one of the motion, if the model has more, stay as they are in the model. */
void cMotion2::setNoMotionParts()
{
    cParts *parts = restParts;

    for (u32 i = 0; i < restPartsNum; i++) {
        f32 (*m)[4] = parts->getLMat2();
        sceVu0UnitMatrix(m);
        sceVu0RotMatrixX(m, m, parts->ang[0]);
        sceVu0RotMatrixY(m, m, parts->ang[1]);
        sceVu0RotMatrixZ(m, m, parts->ang[2]);
        capVu0AddVectorXYZ(m[3], m[3], parts->pos);
        parts = parts->child;
    }
}

void cMotion2::initPartsBlendSwitch()
{
    cParts *parts = topParts;

    for (u32 i = 0; i < obj->mdb.getPartsNum(); i++) {
        parts->setBlendSwitch(1);
        parts = parts->child;
    }
}

void cMotion2::init(cObj *model, void *data)
{
    obj = model;
    partsNum = model->numParts;
    rootParts = model;
    topParts = model->child;
    for (u32 i = 0; i < MOTION_HALF_MAX; i++) {
        motion[i].body.data = NULL;
        motion[i].body.header = NULL;
        motion[i].body.jointNum = 0;
        motion[i].body.joint = NULL;
        motion[i].body.rootJoint = NULL;
        initWorks(0.0f, (MOTION_HALF)i, true);
        initFlags((MOTION_HALF)i);
        initSequenceWork(0.0f, (MOTION_HALF)i);
        initSequenceWork_Loop((MOTION_HALF)i);
    }
    initMoveWorks(0.0f, false);

    cMdb mdb(obj->mdbData);
    mirrorTbl = (int *)mdb.getMirrorTblPtr();
    isBlend = 1;
}

/* Returns a motion of a package; the first one if the number is not in the package. */
void *cMotion2::getPackedMotion(void *pack, u8 no, u8 *realNo)
{
    MtnPackage *package = (MtnPackage *)pack;

    if (package == NULL)
        return NULL;
    if (no >= package->num)
        return package->motion[0];
    MtnHeader **motion = package->motion;
    if (motion[no] != NULL) {
        if (realNo != NULL)
            *realNo = no;
        return motion[no];
    }
    if (realNo != NULL)
        *realNo = 0;
    return package->motion[0];
}

bool cMotion2::isExistMotion(void *pack, u8 no)
{
    u8 realNo = 0;

    getPackedMotion(pack, no, &realNo);
    return no == realNo;
}

cMotion2::~cMotion2()
{
}

/* One bit for each joint that the motion has data for. */
u32 cMotion2::getPartsBitTable(_Motion *m)
{
    u32 bits = 0;

    if (m->body.data != NULL) {
        for (u32 i = 1; i < m->body.header->jointNum; i++) {
            MtnJoint *joint = m->body.getJoint(i - 1);
            if (joint != NULL && (joint->pos != NULL || joint->ang != NULL))
                bits |= 1 << (i - 1);
        }
    }
    return bits;
}

void cMotion2::getPartsInfo(void *data, _MotionBody *body)
{
    MtnHeader *header = (MtnHeader *)data;

    body->data = data;
    body->header = header;
    body->jointNum = header->jointNum - 1;
    body->rootJoint = &header->joint[0];
    body->joint = &header->joint[1];
}

/* Interpolates between two entries of the table. key: the entry where the search starts; returns the entry that was found. */
u16 cMotion2::liner_normal(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out)
{
    MtnPartsFrameData *from = NULL;
    MtnPartsFrameData *to = NULL;
    int fromTime = 0;
    int toTime = 0;

    if (num == 0)
        return key;
    if (num == 1) {
        CopyFrameData(out, data);
        return key;
    }

    if (time[key + 1] < frame) {
        for (int i = key + 1; i < num; i++) {
            if (time[i] >= frame) {
                from = &data[i - 1];
                to = &data[i];
                fromTime = time[i - 1];
                toTime = time[i];
                key = i - 1;
                break;
            }
        }
    } else if (time[key + 1] >= frame) {
        from = &data[key];
        to = &data[key + 1];
        fromTime = time[key];
        toTime = time[key + 1];
    } else if (time[num - 1] <= frame) { /* never: one of the two tests above is always true */
        from = &data[num - 2];
        to = &data[num - 1];
        fromTime = time[num - 2];
        toTime = time[num - 1];
        key = num - 2;
    }

    VEC a;
    VEC b;
    f32 rate = (toTime - frame) / (toTime - fromTime);
    f32 restRate = 1.0f - rate;
    CopyFrameData(a, from);
    CopyFrameData(b, to);
    sceVu0ScaleVectorXYZ(a, a, rate);
    sceVu0ScaleVectorXYZ(b, b, restRate);
    capVu0AddVectorXYZ(out, a, b);
    return key;
}

/* Interpolates between two keys of a joint, for a motion that is played backwards. time: the frame of each key; num:
   number of keys; key: index of the later one of the two keys. The search starts there, and the result is the index for
   the next call. */
u16 cMotion2::liner_reverse(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out)
{
    MtnPartsFrameData *from = NULL;
    MtnPartsFrameData *to = NULL;
    int fromTime = 0;
    int toTime = 0;

    if (num == 0)
        return key;
    if (num == 1) {
        CopyFrameData(out, data);
        return key;
    }

    if (time[0] >= frame) {
        from = &data[1];
        to = &data[0];
        fromTime = time[1];
        toTime = time[0];
        key = 1;
    } else if (time[key - 1] <= frame) {
        from = &data[key];
        to = &data[key - 1];
        fromTime = time[key];
        toTime = time[key - 1];
    } else if (time[key - 1] > frame) {
        for (int i = key - 1; i > -1; i--) {
            if (time[i] <= frame) {
                from = &data[i + 1];
                to = &data[i];
                fromTime = time[i + 1];
                toTime = time[i];
                key = i + 1;
                break;
            }
        }
    }

    VEC a;
    VEC b;
    f32 rate = (toTime - frame) / (toTime - fromTime);
    f32 restRate = 1.0f - rate;
    CopyFrameData(a, from);
    CopyFrameData(b, to);
    sceVu0ScaleVectorXYZ(a, a, rate);
    sceVu0ScaleVectorXYZ(b, b, restRate);
    capVu0AddVectorXYZ(out, a, b);
    return key;
}

u16 cMotion2::liner(MtnPartsFrameData *data, u16 *time, u16 num, u16 key, f32 frame, u32 flag, f32 *out)
{
    if (!(motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE))
        return liner_normal(data, time, num, key, frame, flag, out);
    else
        return liner_reverse(data, time, num, key, frame, flag, out);
}

/* The position and angles of a joint (MTN_ROOT = the root) at a frame. The result says which of them exist: KEY_... */
int cMotion2::liner2(s8 no, f32 frame, _Motion *m, u32 flag, f32 *pos, f32 *ang)
{
    int ret = 0;
    MtnJoint *joint;
    u16 *pPosKey;
    u16 *pAngKey;

    if (no == MTN_ROOT) {
        joint = *m->body.rootJoint;
        pPosKey = &rootPosKey;
        pAngKey = &rootAngKey;
    } else {
        joint = m->body.getJoint(no);
        pPosKey = &posKey[no];
        pAngKey = &angKey[no];
    }
    if (joint == NULL)
        return 0;

    MtnPartsFrameData *posData = joint->pos;
    u16 *posTime = joint->posTime;
    MtnPartsFrameData *angData = joint->ang;
    u16 *angTime = joint->angTime;
    if (posData != NULL) {
        *pPosKey = liner(posData, posTime, joint->posNum, *pPosKey, frame, flag, pos);
        pos[3] = 1.0f;
        ret |= KEY_POS;
    }
    if (angData != NULL) {
        *pAngKey = liner(angData, angTime, joint->angNum, *pAngKey, frame, flag, ang);
        ang[3] = 0.0f;
        ret |= KEY_ANG;
    }
    return ret;
}

int cMotion2::GetPartsMotion(cParts *parts, int no, f32 frame, f32 *pos, f32 *ang, MOTION_HALF half)
{
    _Motion *m = &motion[half];
    int ret = 0;
    int isMirror = 0;

    copyVec(pos, parts->pos);
    capVu0UnitVector(ang);
    if ((m->flag & _Motion::FLAG_MIRROR) && mirrorTbl != NULL) {
        no = mirrorTbl[no];
        isMirror = 1;
    }
    if (no < getJointNum() - 1)
        ret = liner2(no, frame, m, m->flag, pos, ang);
    if (isMirror == 1) {
        ang[1] = -ang[1];
        ang[2] = -ang[2];
    }
    sceVu0AddVector(ang, ang, parts->ang);
    return ret;
}

void cMotion2::updateLocalMatrix(f32 frame, u16 flag, MOTION_HALF half)
{
    VEC pos;
    VEC ang;
    _Motion *m = &motion[half];
    cParts *waist = obj->child;
    cParts *parts = waist->child;

    for (int i = 1; i < getJointNum() - 1; i++) {
        if (m->isMoveParts(i) == true) {
            int ret = GetPartsMotion(parts, i, frame, pos, ang, half);
            if (half == MOTION_HALF_0 && (ret & KEY_POS) && (i == 9 || i == 14))
                copyVec(waistPos, pos);
            MakePartsMatrix(parts->getLMat2(), ang, pos);
        }
        parts = parts->child;
    }

    GetPartsMotion(waist, 0, frame, pos, ang, half);
    if (half == MOTION_HALF_1 && m->body.data != NULL)
        copyVec(pos, waistPos);
    MakePartsMatrix(waist->getLMat2(), ang, pos);
}

/* How far the root moves and rotates from the previous frame to this one. */
void cMotion2::_getNullMove(f32 frame, u16 flag, f32 *outMove, f32 *outTurn)
{
    VEC pos;
    VEC ang;
    VEC move;
    VEC turn;
    MTX rot;

    copyVec(pos, rootPos);
    SetNoTurn(ang);
    _Motion *m = &motion[MOTION_HALF_0];
    liner2(MTN_ROOT, frame, m, m->flag, pos, ang);
    capVu0SubVectorXYZ(turn, ang, rootAng);
    if (flag & _Motion::FLAG_ROOT_MOVE) {
        capVu0SubVectorXYZ(move, pos, rootPos);
        if (flag & _Motion::FLAG_MIRROR)
            move[0] = -move[0];

        sceVu0UnitMatrix(rot);
        f32 *rotAng = rootParts->ang;
        sceVu0RotMatrixX(rot, rot, rotAng[0]);
        sceVu0RotMatrixY(rot, rot, rotAng[1]);
        sceVu0RotMatrixZ(rot, rot, rotAng[2]);
        sceVu0ApplyMatrix(move, rot[0], move);
    } else {
        SetNoMove(move);
    }
    copyVec(rootAng, ang);
    copyVec(rootPos, pos);
    AdjustAngle(rootAng);
    copyVec(outMove, move);
    copyVec(outTurn, turn);
}

void cMotion2::updateNullPartsMatrix(f32 *move, f32 *turn)
{
    VEC ang;

    capVu0AddVectorXYZ(rootParts->pos, rootParts->pos, move);
    sceVu0AddVector(ang, rootParts->ang, turn);
    MakePartsMatrix(rootParts->getLMat2(), ang, rootParts->pos);
}

void cMotion2::getNullMove(f32 *move, f32 *turn, bool noScale)
{
    if (!noScale)
        sceVu0ScaleVectorXYZ(move, rootMove, obj->scale[1]);
    else
        copyVec(move, rootMove);
    copyVec(turn, rootTurn);
}

int cMotion2::addNullMove(f32 *move, f32 *turn)
{
    copyVec(lastMove, move);
    updateNullPartsMatrix(move, turn);
    return motion[MOTION_HALF_0].state;
}

int cMotion2::isBlendNow(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    if (m->loopNum != 0 || m->blendFrame + m->startFrame <= m->frame || m->frame < m->startFrame)
        return 0;
    return 1;
}

/* Blends the joints with their matrices of the previous frame. */
int cMotion2::blendQ(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    if (m->body.data == NULL)
        return 0;
    if (m->loopNum != 0)
        return 0;
    if (m->blendFrame + m->startFrame <= m->frame || m->frame < m->startFrame)
        return 0;

    f32 rate = m->frame / (m->blendFrame + m->startFrame);
    cParts *parts = topParts;
    for (int i = 0; i < partsNum; i++) {
        f32 (*now)[4] = parts->getLMat2();
        f32 (*old)[4] = parts->get_oldLMat();
        if (parts->getBlendSwitch() == 1)
            Quaternion.Slerp_m(parts->getLMat2(), old, now, rate);
        parts = parts->child;
    }
    return 1;
}

void cMotion2::saveLocalMatrix()
{
    for (int i = 0; i < partsNum; i++) {
    }
}

void cMotion2::saveNullLocalMatrix()
{
}

/* Starts a motion from a package for each half, with one sequence for both. */
void cMotion2::setMotion(void *pack0, u8 no0, void *pack1, u8 no1, void *seqPack, u8 seqNo, f32 frame, f32 blendFrame,
                         u16 flag)
{
    u8 realNo0 = 0;
    u8 realNo1 = 0;
    void *data0 = getPackedMotion(pack0, no0, &realNo0);
    void *data1 = getPackedMotion(pack1, no1, &realNo1);
    void *seq = GetSeqDataFromPackage(seqPack, seqNo);

    setMotion2(data0, NULL, seq, frame, blendFrame, flag, MOTION_HALF_0);
    motion[MOTION_HALF_0].motionNo = realNo0;
    setMotion2(data1, NULL, seq, frame, blendFrame, flag, MOTION_HALF_1);
    if (data1 != NULL)
        motion[MOTION_HALF_1].motionNo = realNo1;
}

void cMotion2::setMotionHalf(void *pack, u8 no, void *seqPack, u8 seqNo, f32 frame, f32 blendFrame, u16 flag,
                             MOTION_HALF half)
{
    u8 realNo = 0;
    void *data = getPackedMotion(pack, no, &realNo);
    void *seq = GetSeqDataFromPackage(seqPack, seqNo);

    motion[half].motionNo = realNo;
    setMotion2(data, NULL, seq, frame, blendFrame, flag, half);
}

void cMotion2::setMotion2_normal(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag,
                                 MOTION_HALF half)
{
    _Motion *m = &motion[half];
    f32 start = frame;

    saveLocalMatrix();
    m->body.data = NULL;
    restPartsNum = 0;
    restParts = topParts;
    if (data == NULL) {
        initWorks(start, half, true);
        if (half == MOTION_HALF_0)
            initMoveWorks0();
        initLoopWork(half);
        initSequenceWork(0.0f, half);
        initPartsBlendSwitch();
        return;
    }

    getPartsInfo(data, &m->body);
    if (m->body.header->frameNum < start)
        start = 0.0f;
    u32 num = getJointNum() - 1;
    restParts = topParts;
    restPartsNum = partsNum - num;
    for (u32 i = 0; i < num; i++)
        restParts = restParts->child;

    m->flag = flag;
    sequence[half].set(seq, (flag & _Motion::FLAG_REVERSE) != 0);
    if (flag & _Motion::FLAG_STOP)
        m->speed = 0.0f;
    else {
        SeqInfo *info = sequence[half].info;
        m->speed = info != NULL ? info->interval : 1.0f;
    }
    initWorks(start, half, true);
    if (half == MOTION_HALF_0)
        initMoveWorks(start, true);
    initLoopWork(half);
    initSequenceWork(start, half);
    initPartsBlendSwitch();
    m->state = _Motion::STATE_PLAY;
    m->oldFrame = m->frame = start - m->speed;
    initBlendWork(blendFrame, start, half);
}

/* Starts a motion that is played backwards, from frame on; data = NULL: no motion. As setMotion2_normal(), but with a
   negative speed. */
void cMotion2::setMotion2_reverse(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag,
                                  MOTION_HALF half)
{
    _Motion *m = &motion[half];
    f32 start = frame;

    saveLocalMatrix();
    m->body.data = NULL;
    restPartsNum = 0;
    restParts = topParts;
    if (data == NULL) {
        initWorks(start, half, true);
        if (half == MOTION_HALF_0)
            initMoveWorks0();
        initLoopWork(half);
        initSequenceWork(0.0f, half);
        initPartsBlendSwitch();
        return;
    }

    getPartsInfo(data, &m->body);
    if (m->body.header->frameNum < start)
        start = 0.0f;
    u32 num = getJointNum() - 1;
    restParts = topParts;
    restPartsNum = partsNum - num;
    for (u32 i = 0; i < num; i++)
        restParts = restParts->child;

    m->flag = flag;
    sequence[half].set(seq, (flag & _Motion::FLAG_REVERSE) != 0);
    if (flag & _Motion::FLAG_STOP)
        m->speed = 0.0f;
    else {
        SeqInfo *info = sequence[half].info;
        m->speed = info != NULL ? info->interval : 1.0f;
    }
    initWorks(start, half, true);
    if (half == MOTION_HALF_0)
        initMoveWorks(start, true);
    initLoopWork(half);
    initSequenceWork(start, half);
    initPartsBlendSwitch();
    m->state = _Motion::STATE_PLAY;
    m->speed = -m->speed;
    m->oldFrame = m->frame = start - m->speed;
    initBlendWork(blendFrame, start, half);
}

void cMotion2::setMotion2(void *data, void *unused, void *seq, f32 frame, f32 blendFrame, u16 flag, MOTION_HALF half)
{
    if (!(flag & _Motion::FLAG_REVERSE))
        setMotion2_normal(data, unused, seq, frame, blendFrame, flag, half);
    else
        setMotion2_reverse(data, unused, seq, frame, blendFrame, flag, half);
}

/* One step; returns the new state. */
int cMotion2::moveMotion_normal(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    if (m->body.data == NULL) {
        initSequenceWork_Loop(half);
        m->state = _Motion::STATE_PLAY;
        return 0;
    }

    switch (m->state) {
    case _Motion::STATE_PLAY:
        m->oldFrame = m->frame;
        m->frame += m->speed;
        m->frame = MaxF(m->frame, 0.0f);
        m->frame = MinF(m->frame, m->body.header->frameNum);
        break;
    case _Motion::STATE_END:
        m->oldFrame = m->frame;
        m->frame = getFrameNum(half);
        break;
    case _Motion::STATE_LOOP:
        initWorks(0.0f, half, false);
        m->frame = 0.0f;
        m->oldFrame = 0.0f - m->speed;
        m->loopNum++;
        if (half == MOTION_HALF_0) {
            VEC move;
            copyVec(move, lastMove);
            initMoveWorks(0.0f, false);
            copyVec(lastMove, move);
        }
        initSequenceWork_Loop(half);
        break;
    }

    if (half == MOTION_HALF_0) {
        _getNullMove(m->frame, m->flag, rootMove, rootTurn);
        if (m->loopNum != 0 && m->state == _Motion::STATE_LOOP)
            capVu0AddVectorXYZ(rootMove, rootMove, lastMove);
    }
    if (!(m->flag & _Motion::FLAG_NO_UPDATE))
        updateLocalMatrix(m->frame, m->flag, half);

    u32 seqNo;
    m->oldSeqFlag = m->seqFlag;
    m->seqFlag = sequence[half].getFlag(m->oldFrame, m->frame, m->seqNo, &seqNo, &m->se);
    m->seqNo = seqNo;
    m->state = _Motion::STATE_PLAY;
    if (m->frame >= getFrameNum(half)) {
        if (m->flag & _Motion::FLAG_LOOP)
            m->state = _Motion::STATE_LOOP;
        else
            m->state = _Motion::STATE_END;
    }
    return m->state;
}

/* One step of a motion that is played backwards; returns the new state. At frame 0 the motion ends, or with FLAG_LOOP
   continues from its last frame in the next call. */
int cMotion2::moveMotion_reverse(MOTION_HALF half)
{
    _Motion *m = &motion[half];

    if (m->body.data == NULL) {
        initSequenceWork_Loop(half);
        m->state = _Motion::STATE_PLAY;
        return 0;
    }

    switch (m->state) {
    case _Motion::STATE_PLAY:
        m->oldFrame = m->frame;
        m->frame += m->speed;
        m->frame = MaxF(m->frame, 0.0f);
        m->frame = MinF(m->frame, m->body.header->frameNum);
        break;
    case _Motion::STATE_END_REVERSE:
        m->oldFrame = m->frame;
        m->frame = 0.0f;
        break;
    case _Motion::STATE_LOOP_REVERSE:
        initWorks(getFrameNum(half), half, false);
        m->frame = getFrameNum(half);
        m->oldFrame = m->frame - m->speed;
        m->loopNum++;
        if (half == MOTION_HALF_0) {
            VEC move;
            copyVec(move, lastMove);
            initMoveWorks(getFrameNum(MOTION_HALF_0), false);
            copyVec(lastMove, move);
        }
        initSequenceWork_Loop(half);
        break;
    }

    if (half == MOTION_HALF_0) {
        _getNullMove(m->frame, m->flag, rootMove, rootTurn);
        if (m->loopNum != 0 && m->state == _Motion::STATE_LOOP_REVERSE)
            capVu0AddVectorXYZ(rootMove, rootMove, lastMove);
    }
    if (!(m->flag & _Motion::FLAG_NO_UPDATE))
        updateLocalMatrix(m->frame, m->flag, half);

    u32 seqNo;
    m->oldSeqFlag = m->seqFlag;
    m->seqFlag = sequence[half].getFlag_Rev(m->oldFrame, m->frame, m->seqNo, &seqNo, &m->se);
    m->seqNo = seqNo;
    m->state = _Motion::STATE_PLAY;
    if (m->frame <= 0.0f) {
        if (m->flag & _Motion::FLAG_LOOP)
            m->state = _Motion::STATE_LOOP_REVERSE;
        else
            m->state = _Motion::STATE_END_REVERSE;
    }
    return m->state;
}

/* The second motion also uses the direction flag of the first one. */
int cMotion2::moveMotion()
{
    int ret;

    if (!(motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE))
        ret = moveMotion_normal(MOTION_HALF_0);
    else
        ret = moveMotion_reverse(MOTION_HALF_0);
    if (!(motion[MOTION_HALF_0].flag & _Motion::FLAG_REVERSE))
        moveMotion_normal(MOTION_HALF_1);
    else
        moveMotion_reverse(MOTION_HALF_1);
    return ret;
}

/* Updates the joints for the current frame of the motion, without a step. */
int cMotion2::stopMoveMotion()
{
    _Motion *m0 = &motion[MOTION_HALF_0];
    _Motion *m1 = &motion[MOTION_HALF_1];

    if (m0->body.data != NULL) {
        u32 seqNo;
        m0->frame = MaxF(m0->frame, 0.0f);
        m0->frame = MinF(m0->frame, m0->body.header->frameNum);
        updateLocalMatrix(m0->frame, m0->flag, MOTION_HALF_0);
        sequence[MOTION_HALF_0].getFlag(m0->oldFrame, m0->frame, m0->seqNo, &seqNo, &m0->se);
        m0->oldSeqFlag = 0;
        m0->seqFlag = 0;
        m0->se = SeqKey::NO_SE;
        m0->seqNo = seqNo;
    }
    if (m1->body.data != NULL) {
        u32 seqNo;
        m1->frame = MaxF(m1->frame, 0.0f);
        m1->frame = MinF(m1->frame, m1->body.header->frameNum);
        updateLocalMatrix(m1->frame, m1->flag, MOTION_HALF_1);
        sequence[MOTION_HALF_1].getFlag(m1->oldFrame, m1->frame, m1->seqNo, &seqNo, &m1->se);
        m1->oldSeqFlag = 0;
        m1->seqFlag = 0;
        m1->se = SeqKey::NO_SE;
        m1->seqNo = seqNo;
    }
    return 0;
}

void cMotion2::blendMotion()
{
    if (isBlend == 1) {
        blendQ(MOTION_HALF_0);
        blendQ(MOTION_HALF_1);
        saveLocalMatrix();
        saveNullLocalMatrix();
    }
}

/* The three functions below convert the offsets of a file to addresses. */
void MtnJointElementOffsetToPhysicalAddress(void *data)
{
    MtnJoint *joint = (MtnJoint *)data;

    if (joint == NULL)
        return;
    if (joint->posTime != NULL)
        joint->posTime = (u16 *)((u32)joint->posTime + (u32)joint);
    if (joint->pos != NULL)
        joint->pos = (MtnPartsFrameData *)((u32)joint->pos + (u32)joint);
    if (joint->angTime != NULL)
        joint->angTime = (u16 *)((u32)joint->angTime + (u32)joint);
    if (joint->ang != NULL)
        joint->ang = (MtnPartsFrameData *)((u32)joint->ang + (u32)joint);
}

void MtnOffsetToPhysicalAddress(void *data)
{
    MtnHeader *header = (MtnHeader *)data;

    if (header == NULL)
        return;
    MtnJoint **joint = header->joint;
    for (int i = 0; i < header->jointNum; i++)
        joint[i] = (MtnJoint *)((u32)joint[i] + (u32)header);
    for (int i = 0; i < header->jointNum; i++)
        MtnJointElementOffsetToPhysicalAddress(joint[i]);
}

void pkMtnALLOffsetToPhysicalAddress(void *data)
{
    MtnPackage *package = (MtnPackage *)data;

    if (package == NULL)
        return;
    MtnHeader **motion = package->motion;
    do { /* FAKE: an empty loop, such as a switched off macro for the developers leaves it */
    } while (0);
    for (int i = 0; i < package->num; i++) {
        if (motion[i] != NULL)
            motion[i] = (MtnHeader *)((u32)motion[i] + (u32)package);
    }
    for (int i = 0; i < package->num; i++) {
        if (motion[i] != NULL)
            MtnOffsetToPhysicalAddress(motion[i]);
    }
}
