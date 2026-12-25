/* The spheres of a model that an attack can hit. */
#include "cEnemy.h"
#include "cEmCtrl.h"
#include "cYarare.h"

/* This and setYarareToObj() put the sphere at the end of the list of its owner, if it is not there yet. */
void cYarare::setYarareToSetYarare(SET_YARARE &obj)
{
    cYarare *last = obj.yarare;

    for (cYarare *work = last; work; work = work->next) {
        if (work == this)
            return;
        last = work;
    }
    if (last == NULL)
        obj.yarare = this;
    else
        last->next = this;
    next = NULL;
}

void cYarare::setYarareToObj(cEnemy &obj)
{
    cYarare *last = obj.yarare;

    for (cYarare *work = last; work; work = work->next) {
        if (work == this)
            return;
        last = work;
    }
    if (last == NULL)
        obj.yarare = this;
    else
        last->next = this;
    next = NULL;
}

void cYarare::setYarareParam(u16 partsNo, u16 kind, f32 radius, f32 *pos)
{
    this->partsNo = partsNo;
    this->kind = kind;
    this->radius = radius;
    radiusSq = radius * radius;
    this->pos[0] = pos[0];
    this->pos[1] = pos[1];
    this->pos[2] = pos[2];
    this->pos[3] = pos[3];
}

void cYarare::setYarareParam(u16 partsNo, u16 kind, f32 radius, f32 x, f32 y, f32 z)
{
    this->partsNo = partsNo;
    this->kind = kind;
    this->radius = radius;
    radiusSq = radius * radius;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
}

cYarare::cYarare(u16 partsNo, u16 kind, f32 radius, f32 x, f32 y, f32 z)
{
    next = NULL;
    this->partsNo = partsNo;
    this->kind = kind;
    this->radius = radius;
    radiusSq = radius * radius;
    pos[0] = x;
    pos[1] = y;
    pos[2] = z;
    pos[3] = 1.0f;
}
