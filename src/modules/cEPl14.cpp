/* Matsu (cPl14), played by the AI. In the battle with both of them she gets items and health while she charges up,
   and shares them with Toshiie when he is near. */
#include "cObj.h"
#include "cEPl14.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cComboRewardCtrl.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cRoom.h"
#include "cScroll.h"
#include "caplib.h"

/* The battle where she has a partner */
enum
{
    SCR_PARTNER = 13, /* cRoom::scrNo */
    EM_ID_PARTNER = 200 /* EM_INFO::emId: Toshiie */
};

enum
{
    ITEM_TIME = 46, /* frames until the items and the health start */
    ITEM_HP = 50    /* from then on this much health every frame */
};

cEPl14::cEPl14()
{
}

cEPl14::~cEPl14()
{
}

/* While she charges up she gets items and health; when the partner is near, both get the health and take turns with
   the items. Only in the room with the partner: nothing sets partner in the others, not even to NULL. */
void cEPl14::sub_move()
{
    if (rno1 != PL_RNO1_EVENT && time == 0 && Game.get_pRoom()->scrNo == SCR_PARTNER) {
        cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_ID_PARTNER);
        partner = (cPl *)info->em;
        partnerInfo = info;
    }
    eplSubMove();
    if (rno1 != PL_RNO1_EVENT && partner) {
        f32 dist = capVu0LengthAB(getWMat2()[3], partner->getWMat2()[3]);
        if ((plFlag & PLFLG_FEVER) && rno1 == PL_RNO1_TAME) {
            itemTimer++;
            if (dist < 300.0f) {
                if (itemTimer >= ITEM_TIME) {
                    if (itemPartner == 0) {
                        if (ComboRewardCtrl.create_Matu_Item(this))
                            itemPartner = 1;
                    } else {
                        if (ComboRewardCtrl.create_Matu_Item(partner))
                            itemPartner = 0;
                    }
                    hpAdd(ITEM_HP);
                    partner->hpAdd(ITEM_HP);
                }
            } else if (itemTimer >= ITEM_TIME) {
                ComboRewardCtrl.create_Matu_Item(this);
                hpAdd(ITEM_HP);
            }
        } else {
            itemTimer = 0;
        }
    }
}

void cEPl14::EmPl_Only_Initialize()
{
    time = 0;
    itemPartner = 0;
    itemTimer = 0;
}
