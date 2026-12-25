/* Toshiie (cPl00), played by the AI. In the battle with both of them he is stronger while Matsu is near and weaker after her death. */
#include "cObj.h"
#include "cEPl00.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cRoom.h"
#include "cScroll.h"
#include "caplib.h"

/* The battle where he has a partner */
enum
{
    SCR_PARTNER = 13, /* cRoom::scrNo */
    EM_ID_PARTNER = 199 /* EM_INFO::emId: Matsu */
};

cEPl00::cEPl00()
{
}

cEPl00::~cEPl00()
{
}

void cEPl00::sub_move()
{
    if (rno1 != PL_RNO1_EVENT) {
        atkBasePowerRate = 1.0f;
        if (time == 0) {
            if (Game.get_pRoom()->scrNo == SCR_PARTNER) {
                cEmGroupInfo::EM_INFO *info = pEmGroupInfo->getEmGroup_Unique_em_id(EM_ID_PARTNER);
                partner = info->em;
                partnerInfo = info;
            }
            time++;
        }
        if (partner) {
            if (partnerInfo->flag & cEmGroupInfo::EM_INFO_DEAD) {
                plFlag &= ~PLFLG_FEVER_2;
                atkBasePowerRate = 0.8f;
            } else if (capVu0LengthAB(getWMat2()[3], partner->getWMat2()[3]) < 300.0f) {
                plFlag |= PLFLG_FEVER_2;
                atkBasePowerRate = 2.5f;
            }
        }
    }
    eplSubMove();
}

void cEPl00::EmPl_Only_Initialize()
{
    time = 0;
}
