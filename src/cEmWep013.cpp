/* What some enemies have on their backs: the kite or the wings of a flying ninja, wings of a general, a banner. */
#include "cObj.h"
#include "cEmWep013.h"
#include "caplib.h"
#include "cEmBase.h"
#include "cGame.h"
#include "cRoom.h"

/* How the wings and the banner move: see wingPlus and wingAccl */
static f32 houAcclUp = 1.0f;
static f32 houAcclDown = 0.4f;
static f32 houRateY = 0.6f;
static f32 houPlusMax = 10.0f;
static f32 akeAcclUp = 0.3f;
static f32 akeAcclDown = 0.1f;
static f32 akePlusMax = 3.5f;
static f32 hataPlusMax = 2.5f;
static f32 hataPlusMin = -1.9f;
static f32 hataAccl = 0.06f;

void cEmWep013::move()
{
    switch (rno0) {
    case R0_INIT:
        r0_init();
        break;
    case R0_MOVE:
        emWepR0_move();
        break;
    case R0_DIE:
        emWepR0_die();
        break;
    }
}

/* Chooses what it is by its owner (WING_KIND), then moves it. When a flying ninja no longer flies, his kite flies away
   and his wings are hidden. */
void cEmWep013::emWepR0_move()
{
    if (!oyaPtr)
        return;
    switch (rno2) {
    case 0:
        owner = NULL;
        if (oyaPtr->getEmType() == EM_TYPE_BUSYOU_14 || oyaPtr->getEmType() == EM_TYPE_BUSYOU_15) {
            wingKind = WING_KIND_AKE;
        } else if (oyaPtr->getEmType() == EM_TYPE_HORN) {
            wingKind = WING_KIND_HATA;
        } else {
            owner = oyaPtr;
            if (Game.get_pRoom()->armyTeki == ARMY_HOUJO)
                wingKind = WING_KIND_HOU;
            else
                wingKind = WING_KIND_FLY;
        }
        if (wingKind != WING_KIND_FLY) {
            wingPlus = 0.0f;
            wingAccl = -0.2f;
            copyVec(wingPos, getPartsPtr(1)->get_oldLMat()[3]);
        }
        rno2++;
        /* fall through */
    case 1:
        switch (wingKind) {
        case WING_KIND_FLY:
            if (owner) {
                kageY = oyaPtr->kageY;
                if (owner->shinobi_type == cEmBase::SHINOBI_TYPE_NORMAL) {
                    detachParent();
                    copyVec(ang, owner->ang);
                    capVu0AddVectorXYZ(pos, owner->pos, owner->getPartsPtr(PARTS_ROOT)->pos);
                    PartsWorldCalc();
                    setRno01(R0_DIE, 0);
                }
            }
            break;
        case WING_KIND_HOU:
            WingMove_Hou();
            if (owner->shinobi_type == cEmBase::SHINOBI_TYPE_NORMAL) {
                Hide();
                setRno01(R0_DIE, 0);
            }
            break;
        case WING_KIND_AKE:
            WingMove_Ake();
            break;
        case WING_KIND_HATA:
            HataMove_Mae();
            break;
        }
        break;
    }
}

/* The ninja has landed: the kite flies away on its own. */
void cEmWep013::emWepR0_die()
{
    switch (rno1) {
    case 0: /* leaves the back; WING_KIND_HOU is hidden already and continues with 2 */
        flyMove[0] = 0.0f;
        flyMove[1] = 0.0f;
        flyMove[2] = -0.02f;
        flyMove[3] = 1.0f;
        timer = 0;
        rno1++;
        if (wingKind == WING_KIND_HOU)
            rno1 = 2;
        /* fall through */
    case 1: /* flies up and backwards; after 60 frames it is hidden */
        VEC move;
        MTX rot;

        flyMove[1] += 0.03f;
        flyMove[2] += -0.03f;
        sceVu0UnitMatrix(rot);
        sceVu0RotMatrixY(rot, rot, ang[1]);
        sceVu0ApplyMatrix(move, rot[0], flyMove);
        capVu0AddVectorXYZ(pos, pos, move);
        if (timer > 60) {
            Hide();
            rno1++;
        }
        PartsWorldCalc();
        timer++;
        break;
    case 2: /* is hidden */
        break;
    }
}

void cEmWep013::WingMove_Hou()
{
    cParts *parts = getPartsPtr(1);

    parts->getLMat2()[3][1] = wingPos[1] - wingPlus * houRateY;
    parts->get_oldLMat()[3][1] = wingPos[1] - wingPlus * houRateY;
    parts->getLMat2()[3][2] = wingPos[2] + wingPlus;
    parts->get_oldLMat()[3][2] = wingPos[2] + wingPlus;
    wingPlus += wingAccl;
    if (wingPlus < 0.0f) {
        wingPlus = 0.0f;
        wingAccl = houAcclUp;
    } else if (wingPlus > houPlusMax) {
        wingPlus = houPlusMax;
        wingAccl = -houAcclDown;
    }
    PartsWorldCalc();
}

void cEmWep013::WingMove_Ake()
{
    cParts *parts = getPartsPtr(1);

    parts->getLMat2()[3][2] = wingPos[2] + wingPlus;
    parts->get_oldLMat()[3][2] = wingPos[2] + wingPlus;
    wingPlus += wingAccl;
    if (wingPlus < 0.0f) {
        wingPlus = 0.0f;
        wingAccl = akeAcclUp;
    } else if (wingPlus > akePlusMax) {
        wingPlus = akePlusMax;
        wingAccl = -akeAcclDown;
    }
    PartsWorldCalc();
}

void cEmWep013::HataMove_Mae()
{
    cParts *parts = getPartsPtr(1);

    parts->getLMat2()[3][0] = wingPos[0] + wingPlus;
    parts->get_oldLMat()[3][0] = wingPos[0] + wingPlus;
    parts->getLMat2()[3][2] = wingPos[2] + wingPlus * 0.5f;
    parts->get_oldLMat()[3][2] = wingPos[2] + wingPlus * 0.5f;
    wingPlus += wingAccl;
    if (wingPlus < hataPlusMin) {
        wingPlus = hataPlusMin;
        wingAccl = hataAccl;
    } else if (wingPlus > hataPlusMax) {
        wingPlus = hataPlusMax;
        wingAccl = -hataAccl;
    }
}
