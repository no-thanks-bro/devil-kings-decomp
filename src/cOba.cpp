/* The cylinders that bodies occupy: pushes bodies apart. */
#include "cObj.h"
#include "cEnemy.h"
#include "cEmCtrl.h"
#include "cOba.h"
#include "caplib.h"
#include "cEmBase.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "eeregs.h"
#include "global.h"
#include "stageGrid.h"

/* The stage as a grid: only bodies in the same or a neighbouring cell are checked, but the player always. */
#define OBA_BLOCK_SIZE 12.5f
#define OBA_BLOCK_NUM_X (BLOCK_LINE_NUM << 4) /* each cell of the stage divided by 16 */
#define OBA_BLOCK_NO(em) (((int)((em)->pos[2] / OBA_BLOCK_SIZE) * BLOCK_LINE_NUM << 4) + (int)((em)->pos[0] / OBA_BLOCK_SIZE))

#define SPR_VEC ((f32 *)SCRATCHPAD)
#define SPR_PUSH ((f32 *)(SCRATCHPAD + 0x40))
#define SPR_MAT ((f32 (*)[4])(SCRATCHPAD + 0x40))

void cOba::Oba_start_init_param()
{
}

/* Adds a cylinder that is attached to a joint. */
void cOba::Oba_init(cEnemy *owner, f32 radius, f32 height, u32 partsNo, f32 x, f32 y, f32 z, u16 flag)
{
    if (isInit == 0) {
        em = owner;
        emPos = owner->pos;
        emAng = owner->ang;
        hitNum = 0;
        for (int i = 0; i < HIT_EM_MAX; i++)
            hitEm[i] = NULL;
        isInit = 1;
    }
    Oba_start_init_param();

    OBA_SUB *work = sub;
    for (OBA_SUB *p = work; p; p = p->next)
        work = p;
    if (work)
        work = work->next = EmCtrl.getObaSub();
    else
        work = sub = EmCtrl.getObaSub();
    if (work) {
        work->radius = radius;
        work->height = height;
        work->flag = flag;
        work->next = NULL;
        work->mat = partsMat(owner->getPartsPtr(partsNo));
        work->ofs[0] = x;
        work->ofs[1] = y;
        work->ofs[2] = z;
        work->ofs[3] = 1.0f;
    }
}

void cOba::Oba_init_mat(cEnemy *owner, f32 radius, f32 height, f32 (*mat)[4][4], f32 x, f32 y, f32 z, u16 flag)
{
    if (isInit == 0) {
        em = owner;
        emPos = owner->pos;
        emAng = owner->ang;
        hitNum = 0;
        for (int i = 0; i < HIT_EM_MAX; i++)
            hitEm[i] = NULL;
        isInit = 1;
    }
    Oba_start_init_param();

    OBA_SUB *work = sub;
    for (OBA_SUB *p = work; p; p = p->next)
        work = p;
    if (work)
        work = work->next = EmCtrl.getObaSub();
    else
        work = sub = EmCtrl.getObaSub();
    if (work) {
        work->radius = radius;
        work->ofs[3] = 1.0f;
        work->height = height;
        work->flag = flag;
        work->mat = mat;
        work->ofs[0] = x;
        work->ofs[1] = y;
        work->ofs[2] = z;
        work->next = NULL;
    }
}

void cOba::Oba_free()
{
    OBA_SUB *p = sub;

    while (p) {
        OBA_SUB *work = p;
        p = p->next;
        work->mat = NULL;
        work->next = NULL;
        EmCtrl.freeObaSubWork(work);
    }
    sub = NULL;
    isInit = 0;
    em = NULL;
    emPos = NULL;
    emAng = NULL;
    hitNum = 0;
    field_0x31 = 0;
    flag = 0;
}

/* A row of the matrix of the last frame. */
inline f32 *lastRow(MTX *mat, int row, u32 bufferNo)
{
    if (bufferNo == 0)
        return mat[1][row];
    return mat[0][row];
}

/* The player checks before his joints are calculated, so his are those of the last frame. A soldier checks afterwards. */
void cOba::Oba_set_pos()
{
    f32 (*mat)[4] = SPR_MAT;

    for (OBA_SUB *p = sub; p; p = p->next) {
        copyVec(p->oldPos, p->pos);
        if (p->mat) {
            if (em != PlCtrl.get_pPl()) {
                copyVec(p->pos, p->mat[Sys.bufferNo][3]);
                u32 no = Sys.bufferNo;
                copyMtx(mat, p->mat[no]);
            } else {
                copyVec(p->pos, lastRow(p->mat, 3, Sys.bufferNo));
                u32 no = Sys.bufferNo;
                copyVec(mat[0], lastRow(p->mat, 0, no));
                copyVec(mat[1], lastRow(p->mat, 1, no));
                copyVec(mat[2], lastRow(p->mat, 2, no));
                copyVec(mat[3], lastRow(p->mat, 3, no));
            }
            *(u128 *)mat[3] = 0;
        } else {
            sceVu0UnitMatrix(SPR_MAT);
            copyVec(p->pos, emPos);
            sceVu0RotMatrixX(SPR_MAT, SPR_MAT, emAng[0]);
            sceVu0RotMatrixY(SPR_MAT, SPR_MAT, emAng[1]);
            sceVu0RotMatrixZ(SPR_MAT, SPR_MAT, emAng[2]);
            *(u128 *)mat[3] = 0;
        }
        capVu0ApplyMatrixXYZ(SPR_VEC, SPR_MAT, p->ofs);
        capVu0AddVectorXYZ(p->pos, SPR_VEC, p->pos);
        p->pos[3] = 1.0f;
    }
}

/* A slip in these three functions: i is never counted up, so only the first cylinder (no = 0) is found. */
void cOba::Oba_sub_flag_OR(u32 no, u16 flag)
{
    OBA_SUB *p = sub;
    u32 i = 0;

    if (p == NULL)
        return;
    while (i != no) {
        p = p->next;
        if (p == NULL)
            return;
    }
    if (p)
        p->flag |= flag;
}

void cOba::Oba_sub_flag_AND(u32 no, u16 flag)
{
    OBA_SUB *p = sub;
    u32 i = 0;

    if (p == NULL)
        return;
    while (i != no) {
        p = p->next;
        if (p == NULL)
            return;
    }
    if (p)
        p->flag &= flag;
}

void cOba::Oba_sub_flag_SET(u32 no, u16 flag)
{
    OBA_SUB *p = sub;
    u32 i = 0;

    if (p == NULL)
        return;
    while (i != no) {
        p = p->next;
        if (p == NULL)
            return;
    }
    if (p)
        p->flag = flag;
}

/* Pushes the body out of the others that it touches: the player only out of those with OBA_HEAVY, an enemy out of the
   player and of the other enemies. An enemy with OBA_HEAVY gives way only to others with it, one with OBA_ALONE only to
   the player. With noMove the body itself stays where it is. Returns whether it touches one. */
int cOba::Oba_ck_hit(u32 noMove)
{
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT))
        return 0;
    flag &= ~OBA_HIT;
    if (flag & OBA_OFF)
        return 0;
    if (em == NULL)
        return 0;
    Oba_set_pos();
    hitNum = 0;
    push[0] = 0.0f;
    push[1] = 0.0f;
    push[2] = 0.0f;
    isHitPl = 0;
    if (em != PlCtrl.get_pPl()) {
        cPl *pl = PlCtrl.get_pPl();
        if (!(pl->oba.flag & OBA_OFF) && !(flag & OBA_HEAVY)) {
            if (Oba_ck_hit_sub(&pl->oba, push))
                isHitPl = 1;
        }
        int blockNo = OBA_BLOCK_NO(em);
        if (!(flag & OBA_ALONE)) {
            if (flag & OBA_HEAVY) {
                for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
                    if (!(p->emflgOld & EMFLG_MOVED))
                        continue;
                    if (p->emBaseFlg & EMBASEFLG_CLIP)
                        continue;
                    if (!Oba_check_block_ck(p, blockNo))
                        continue;
                    if (p == em)
                        continue;
                    if ((p->oba.flag & OBA_OFF) || !(p->oba.flag & OBA_HEAVY))
                        continue;
                    if (Oba_ck_hit_sub(&p->oba, push) && hitNum < HIT_EM_MAX) {
                        hitEm[hitNum] = p;
                        hitNum++;
                    }
                }
            } else {
                for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
                    if (!(p->emflgOld & EMFLG_MOVED))
                        continue;
                    if (p->emBaseFlg & EMBASEFLG_CLIP)
                        continue;
                    if (!Oba_check_block_ck(p, blockNo))
                        continue;
                    if (p == em)
                        continue;
                    if (p->oba.flag & OBA_OFF)
                        continue;
                    if (Oba_ck_hit_sub(&p->oba, push) && hitNum < HIT_EM_MAX) {
                        hitEm[hitNum] = p;
                        hitNum++;
                    }
                }
            }
        }
    } else {
        int blockNo = OBA_BLOCK_NO(em);
        for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
            if (!(p->emflgOld & EMFLG_MOVED))
                continue;
            if (p->emBaseFlg & EMBASEFLG_CLIP)
                continue;
            if (!Oba_check_block_ck(p, blockNo))
                continue;
            if (p == em)
                continue;
            if ((p->oba.flag & OBA_OFF) || !(p->oba.flag & OBA_HEAVY))
                continue;
            Oba_ck_hit_sub(&p->oba, push);
        }
    }
    if (noMove == 0)
        capVu0AddVectorXYZ(emPos, emPos, push);
    for (OBA_SUB *p = sub; p; p = p->next)
        capVu0AddVectorXYZ(p->pos, p->pos, push);
    return flag & OBA_HIT;
}

/* Whether other is in the cell blockNo or next to it. */
int cOba::Oba_check_block_ck(cEnemyHuman *other, int blockNo)
{
    int no = OBA_BLOCK_NO(other);

    if (no == blockNo || no - 1 == blockNo || no + 1 == blockNo || no - OBA_BLOCK_NUM_X == blockNo || no - OBA_BLOCK_NUM_X - 1 == blockNo ||
        no - OBA_BLOCK_NUM_X + 1 == blockNo || no + OBA_BLOCK_NUM_X == blockNo || no + OBA_BLOCK_NUM_X - 1 == blockNo ||
        no + OBA_BLOCK_NUM_X + 1 == blockNo)
        return 1;
    return 0;
}

/* Adds to move how far oba pushes this body away. */
int cOba::Oba_ck_hit_sub(cOba *oba, f32 *move)
{
    for (OBA_SUB *own = sub; own; own = own->next) {
        for (OBA_SUB *other = oba->sub; other; other = other->next) {
            if (other->flag & OBA_SUB_OFF)
                continue;
            f32 depth = own->radius;
            f32 otherRadius = other->radius;
            capVu0SubVectorXYZ(SPR_VEC, own->pos, other->pos);
            depth += otherRadius;
            f32 dist = SPR_VEC[0] * SPR_VEC[0] + SPR_VEC[2] * SPR_VEC[2];
            if (depth * depth <= dist + 0.0001f)
                continue;
            if (own->pos[1] + own->height < other->pos[1])
                continue;
            if (other->pos[1] + other->height < own->pos[1])
                continue;
            if (dist == 0.0f) {
                SPR_PUSH[0] = depth;
                SPR_PUSH[2] = 0.0f;
            } else {
                dist = capVu0Sqrt(dist);
                depth -= dist;
                if (dist < 0.01f)
                    dist = 0.01f;
                SPR_PUSH[0] = SPR_VEC[0] * depth / dist;
                SPR_PUSH[2] = SPR_VEC[2] * depth / dist;
            }
            SPR_PUSH[1] = 0.0f;
            capVu0AddVectorXYZ(move, move, SPR_PUSH);
            if (!(other->flag & OBA_SUB_NO_HIT))
                flag |= OBA_HIT;
        }
    }
    return flag & OBA_HIT;
}
