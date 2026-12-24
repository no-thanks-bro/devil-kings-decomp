#ifndef CEMGROUPINFO_H
#define CEMGROUPINFO_H

#include "types.h"

/* All groups of enemies and friends of a room, and the units (armies) they belong to. */
class cEmGroupInfo
{
public:
    void setNaviMapEffect(u8 unitNo, u8 effect);
    void unitDispSet(u32 unitNo, u32 on);
    void unitNaviMapDispSet(u32 unitNo, u32 on, u8 effect);
    void Event_RootStart_Unit(u32 unitNo, u32 rootNo, u8 kind, f32 range);
    void Event_RootCancel_Unit(u32 unitNo);
    void Unit_warp_Unit(u32 unitNo, f32 *pos);
    int Set_MaviWall(u32 no, u8 on, bool blink);
    int Set_MaviWall_Pos(u32 no, u8 on, f32 *pos, f32 angle, bool blink);
    int Set_MaviGoal(u32 no, f32 *pos, u8 on);
};

extern cEmGroupInfo *pEmGroupInfo;

#endif
