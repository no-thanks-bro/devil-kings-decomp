/* The base class of all parts of the display. */
#include "cCockpitParts.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cGame.h"
#include "cIdObject.h"
#include "cPl.h"

cCockpitParts::cCockpitParts()
{
}

cCockpitParts::~cCockpitParts()
{
}

void cCockpitParts::setNullInfo(PolyData *data)
{
    base.set(data->xywh, data->rgba, data->rot, BASE_PRIORITY, 0, 0);
}

void cCockpitParts::commonInit()
{
    PolyData data;

    pCockpit = Game.get_pRoom()->get_pCockpit();
    pPl = PlCtrl.pPl;
    initPolyF(&data);
    setNullInfo(&data);
    base.SetPriority(BASE_PRIORITY);
    base.setParent(NULL);
    setAction(ACTION_END);
    field_0x114 = 0;
}
