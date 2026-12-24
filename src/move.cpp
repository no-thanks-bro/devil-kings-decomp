/* What moves in one frame of a battle. */
#include "move.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cEmCtrl.h"
#include "cCamera.h"
#include "cCockpit.h"
#include "cComboRewardCtrl.h"
#include "cEffSys.h"
#include "cEvent.h"
#include "cFilter.h"
#include "cGame.h"
#include "cIdDrawManager.h"
#include "cPadWarning.h"
#include "cPartsMangager.h"
#include "cPlCtrl.h"
#include "cRoom.h"
#include "cScenario.h"
#include "cScroll.h"
#include "cSetEff.h"
#include "cWorldLight.h"
#include "eeregs.h"
#include "global.h"
#include "main.h"

void Move()
{
    g_numDrawCObj = 0;
    g_numDrawEfm = 0;
    hit_check_num = 0;
    g_haiti_num = 0;
    g_poly_num = 0;

    CamWork.execute();
    WorldLight.Move();
    Scenario.Move();

    Objmove_tick = *T0_COUNT;
    EmCtrl.emArrayInit();
    g_rScr->Move();
    Event.evtMove(1);
    EmCtrl.EmMovePreparation();
    if (!Flg_ck(Sys.sysFlag, SYS_MOT_EVENT)) {
        PlCtrl.move();
        EmCtrl.EmMove();
    }
    ComboRewardCtrl.move();
    Game.get_pRoom()->pCockpit->main();
    grPadWarning_Cockpit->move();
    cSEF.setEffMove();
    effect_sys.eff_move();
    grPartsManager->PrepareTrans();
    filter_sys.Move();
    Objmove_tick -= *T0_COUNT;

    Espmove_tick = *T0_COUNT;
    grIdDrawManager->Trans();
    Espmove_tick -= *T0_COUNT;
}
