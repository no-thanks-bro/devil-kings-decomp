#include "r012.h"
#include "include_asm.h"

/* Akechi has been met. */
static u8 apprAkechi;

INCLUDE_ASM(Event_Init__17cEv012_BridgeOpen);

INCLUDE_ASM(Event_End__17cEv012_BridgeOpen);

INCLUDE_ASM(Event_End__15cEv012_GateOpen);

INCLUDE_ASM(Event_End__18cEv012_Akechi_Warp);

INCLUDE_ASM(Event_End__20cEv012_Akechi_Arrive);

void cEv012_ApprAkechi_0::Event_Init()
{
    Scenario->change_StageBGM(48, 60, 100, 1);
}

void cEv012_ApprAkechi_0::Event_End()
{
    apprAkechi = 1;
}

void cEv012_ApprAkechi_1::Event_Init()
{
    Scenario->change_StageBGM(48, 60, 100, 1);
}

void cEv012_ApprAkechi_1::Event_End()
{
}

INCLUDE_ASM(Event_End__17cEv012_DisaAkechi);

INCLUDE_ASM(Event_End__18cEv012_Mikata_Move);

INCLUDE_ASM(Event_End__18cEv012_Mikata_Appr);

r012::r012()
{
}

r012::~r012()
{
}

INCLUDE_ASM(r_Initialize__4r012);

void r012::r_Release()
{
}

INCLUDE_ASM(r_Move__4r012);

INCLUDE_ASM(setPanel__4r012);

INCLUDE_ASM(end_StMsg__4r012);

INCLUDE_ASM(SuisyaMove__4r012);
