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
#include "include_asm.h"

/* The stage in squares: only bodies in the same or a neighbouring one are looked at. */
#define BLOCK_SIZE 12.5f
#define BLOCK_NUM_X (60 << 4)
#define BLOCK_NO(em) (((int)((em)->pos[2] / BLOCK_SIZE) * 60 << 4) + (int)((em)->pos[0] / BLOCK_SIZE))

#define SPR_VEC ((f32 *)SCRATCHPAD)
#define SPR_PUSH ((f32 *)(SCRATCHPAD + 0x40))
#define SPR_MAT ((f32 (*)[4])(SCRATCHPAD + 0x40))

void cOba::Oba_start_init_param()
{
}

/* Adds a cylinder that hangs on a joint. */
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

INCLUDE_ASM(Oba_free__4cOba);

INCLUDE_ASM(Oba_set_pos__4cOba);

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

/* Pushes the body out of all others that it touches. */
int cOba::Oba_ck_hit(u32 noMove)
{
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT))
        return 0;
    field_0x04 &= ~OBA_HIT;
    if (field_0x04 & OBA_OFF)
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
        if (!(pl->oba.field_0x04 & OBA_OFF) && !(field_0x04 & OBA_HEAVY)) {
            if (Oba_ck_hit_sub(&pl->oba, push))
                isHitPl = 1;
        }
        int blockNo = BLOCK_NO(em);
        if (!(field_0x04 & OBA_ALONE)) {
            if (field_0x04 & OBA_HEAVY) {
                for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
                    if (!(p->emflgOld & EMFLG_ON_MAT_KEEP))
                        continue;
                    if (p->emBaseFlg & EMBASEFLG_CLIP)
                        continue;
                    if (!Oba_check_block_ck(p, blockNo))
                        continue;
                    if (p == em)
                        continue;
                    if ((p->oba.field_0x04 & OBA_OFF) || !(p->oba.field_0x04 & OBA_HEAVY))
                        continue;
                    if (Oba_ck_hit_sub(&p->oba, push) && hitNum < HIT_EM_MAX) {
                        hitEm[hitNum] = p;
                        hitNum++;
                    }
                }
            } else {
                for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
                    if (!(p->emflgOld & EMFLG_ON_MAT_KEEP))
                        continue;
                    if (p->emBaseFlg & EMBASEFLG_CLIP)
                        continue;
                    if (!Oba_check_block_ck(p, blockNo))
                        continue;
                    if (p == em)
                        continue;
                    if (p->oba.field_0x04 & OBA_OFF)
                        continue;
                    if (Oba_ck_hit_sub(&p->oba, push) && hitNum < HIT_EM_MAX) {
                        hitEm[hitNum] = p;
                        hitNum++;
                    }
                }
            }
        }
    } else {
        int blockNo = BLOCK_NO(em);
        for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
            if (!(p->emflgOld & EMFLG_ON_MAT_KEEP))
                continue;
            if (p->emBaseFlg & EMBASEFLG_CLIP)
                continue;
            if (!Oba_check_block_ck(p, blockNo))
                continue;
            if (p == em)
                continue;
            if ((p->oba.field_0x04 & OBA_OFF) || !(p->oba.field_0x04 & OBA_HEAVY))
                continue;
            Oba_ck_hit_sub(&p->oba, push);
        }
    }
    if (noMove == 0)
        capVu0AddVectorXYZ(emPos, emPos, push);
    for (OBA_SUB *p = sub; p; p = p->next)
        capVu0AddVectorXYZ(p->pos, p->pos, push);
    return field_0x04 & OBA_HIT;
}

/* Is other in the square blockNo or next to it? */
int cOba::Oba_check_block_ck(cEnemyHuman *other, int blockNo)
{
    int no = BLOCK_NO(other);

    if (no == blockNo || no - 1 == blockNo || no + 1 == blockNo || no - BLOCK_NUM_X == blockNo || no - BLOCK_NUM_X - 1 == blockNo ||
        no - BLOCK_NUM_X + 1 == blockNo || no + BLOCK_NUM_X == blockNo || no + BLOCK_NUM_X - 1 == blockNo ||
        no + BLOCK_NUM_X + 1 == blockNo)
        return 1;
    return 0;
}

/* Adds to move how far oba pushes this one away. */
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
                field_0x04 |= OBA_HIT;
        }
    }
    return field_0x04 & OBA_HIT;
}
