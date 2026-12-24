//@ Event_RootCancel_Unit__12cEmGroupInfoUi Group_warp_uniq__12cEmGroupInfoUiPf Event_RootStart_uniq__12cEmGroupInfoUiUiUcf
#include "sample.h"

/* The begin and the end of a list of the C++ library. */
template <class T> class vector
{
public:
    T *begin() { return start; }
    T *end() { return finish; }

    T *start;        /* 0x00 */
    T *finish;       /* 0x04 */
    T *endOfStorage; /* 0x08 */
};

class cEnemy
{
public:
    u8 field_0x000[0x5C4];
    u32 flag; /* 0x5C4 */
    u8 field_0x5C8[0x75A - 0x5C8];
    s16 eventNo; /* 0x75A */
};

class cEmGroupInfo
{
public:
    enum
    {
        ROOT_MODE_CLIP_OUT = 3
    };
    enum
    {
        ROOT_STEP_CANCEL = 3
    };
    struct ROOT_WORK
    {
        u8 field_0x00[0x1E];
        u8 event; /* 0x1E */
    };
    struct GROUP_EM
    {
        cEnemy *em; /* 0x00 */
        u8 field_0x04[0x4C];
    };
    struct EM_GROUP_INFO
    {
        u8 field_0x00[0x10];
        u8 emNum; /* 0x10 */
        u8 field_0x11[2];
        s8 rootMode; /* 0x13 */
        u8 field_0x14[8];
        u32 flag;   /* 0x1C */
        u32 unitNo; /* 0x20 */
        u8 field_0x24[0xC];
        ROOT_WORK *root; /* 0x30 */
        u8 field_0x34[0x1C];
        u8 rootStep; /* 0x50 */
        u8 field_0x51[0x4F];
        GROUP_EM em[1]; /* 0xA0 */
    };
    struct UNIT_WORK
    {
        u8 field_0x00[0x84];
        vector<EM_GROUP_INFO *> group; /* 0x84 */
        u8 field_0x90[0xA0 - 0x90];
    };

    EM_GROUP_INFO *getEmGroupInfo_Unique_em_id(u32 id);
    void Set_GoalRoot_ClipOut(EM_GROUP_INFO *group);
    void Set_GoalRoot_ClipIn(EM_GROUP_INFO *group);
    void Group_warp_Group(EM_GROUP_INFO *group, f32 *pos);
    void Group_warp_uniq(u32 id, f32 *pos);
    void Event_RootStart_Unit(u32 unitNo, u32 rootNo, u8 kind, f32 speed);
    void Event_RootStart_uniq(u32 id, u32 rootNo, u8 kind, f32 speed);
    void Event_RootCancel_Unit(u32 unitNo);

    u8 field_0x000[0x898];
    UNIT_WORK *unitWork; /* 0x898 */
};
extern cEmGroupInfo *pEmGroupInfo;

void cEmGroupInfo::Event_RootCancel_Unit(u32 unitNo)
{
    for (EM_GROUP_INFO **it = unitWork[unitNo].group.begin(); it != unitWork[unitNo].group.end(); it++) {
        EM_GROUP_INFO *group = *it;
        if (group->rootMode == ROOT_MODE_CLIP_OUT)
            Set_GoalRoot_ClipOut(group);
        else
            Set_GoalRoot_ClipIn(group);
        group->rootStep = ROOT_STEP_CANCEL;
        group->root->event = 0;
        group->flag &= ~0x10000;
        for (int i = 0; i < group->emNum; i++) {
            cEnemy *em = group->em[i].em;
            if (em && em->eventNo == -1)
                em->flag &= ~0x10000;
        }
    }
}

void cEmGroupInfo::Group_warp_uniq(u32 id, f32 *pos)
{
    Group_warp_Group(getEmGroupInfo_Unique_em_id(id), pos);
}

void cEmGroupInfo::Event_RootStart_uniq(u32 id, u32 rootNo, u8 kind, f32 speed)
{
    Event_RootStart_Unit(pEmGroupInfo->getEmGroupInfo_Unique_em_id(id)->unitNo, rootNo, kind, speed);
}
