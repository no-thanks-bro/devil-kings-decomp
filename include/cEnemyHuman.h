#ifndef CENEMYHUMAN_H
#define CENEMYHUMAN_H

#include "cOba.h"
#include "cEnemy.h"
#include "cEmGroupInfo.h"
#include "em_sub.h"

class cAtmPoly;
class cEm35;

/* cEnemyHuman::emBaseFlg */
enum EMBASE_FLG
{
    EMBASEFLG_TARGET_PL = 0x1,      /* its target is the player */
    EMBASEFLG_DM_PUSHED = 0x2,      /* one that was hit has fallen against it */
    EMBASEFLG_PIYO = 0x4,           /* it is dizzy */
    EMBASEFLG_HIT_SE = 0x8,         /* the sound and the spark of a blow are still to come */
    EMBASEFLG_GAMAN = 0x10,         /* it bears blows: most of them do not make it reel */
    EMBASEFLG_ATTR_EFF = 0x20,      /* fire, ice... is on it (attrEff) */
    EMBASEFLG_WALL_HIT = 0x40,      /* it has walked against a wall */
    EMBASEFLG_OBA_HIT = 0x80,       /* another body has pushed it */
    EMBASEFLG_FIXED = 0x100,        /* nobody pushes it away: something holds it, or it is too heavy */
    EMBASEFLG_GUARD = 0x200,        /* it guards in this frame */
    EMBASEFLG_HAJIKI = 0x400,       /* it turns the blow away */
    EMBASEFLG_GROUND = 0x800,       /* it stands on the ground */
    EMBASEFLG_NO_PUSH = 0x1000,     /* it does not push others when it is hit */
    EMBASEFLG_NO_DEL = 0x2000,      /* its model stays in this frame */
    EMBASEFLG_PL_OKKAKE = 0x4000,   /* it runs after the player, however far away */
    EMBASEFLG_OLD_POS = 0x8000,     /* oldPos and oldAng catch up with it: it was set to a place, or its walls were looked at */
    EMBASEFLG_STAY = 0x10000,       /* it does not go for a target, but to its own place */
    EMBASEFLG_ROOT = 0x20000,       /* on the way along the points of the stage */
    EMBASEFLG_GENE = 0x40000,       /* its group comes from a place where groups are made */
    EMBASEFLG_RELEASED = 0x80000,
    EMBASEFLG_EVENT_ROOT = 0x100000, /* it follows the way of its unit */
    EMBASEFLG_DIE_SOON = 0x200000,  /* when it dies it is gone at once */
    EMBASEFLG_ATK_UP = 0x800000,    /* with cEmBase::atkUpTime */
    EMBASEFLG_FEVER = 0x400000,     /* the damage rate of cEmCtrl::getFeverDamageRate() */
    EMBASEFLG_BUKA_ATK = 0x1000000, /* a general has given the sign to attack together (cEmCtrl::bukaAtkOn) */
    EMBASEFLG_2000000 = 0x2000000,  /* a cEm24 that has fallen and blows up; nothing reads it */
    EMBASEFLG_CLIP = 0x4000000,     /* the camera does not see it */
    EMBASEFLG_NO_FADE = 0x8000000,  /* it stays visible close to the camera */
    EMBASEFLG_YUKIDAMA = 0x10000000, /* it sticks to a snowball */
    EMBASEFLG_SUITORI = 0x20000000, /* it is held by one that sucks its life out */
    EMBASEFLG_ON_MAT = 0x40000000,  /* one of the two */
    EMBASEFLG_NO_FALL = 0x80000000  /* its height stays as it is */
};

/* cEnemyHuman::emBaseFlg2: only for one frame */
enum EMBASE_FLG2
{
    EMBASEFLG2_MOVE = 0x4,          /* it walks */
    EMBASEFLG2_UKAGAI = 0x8,        /* it walks around its target and waits for its chance */
    EMBASEFLG2_ATK_STEP = 0x10,     /* it does one of its blows */
    EMBASEFLG2_JUMP = 0x20,         /* it is in the air by itself */
    EMBASEFLG2_NO_POS_Y = 0x40,     /* its height stays as it is */
    EMBASEFLG2_ATTACK = 0x80,       /* it strikes */
    EMBASEFLG2_DEVIL_EFF = 0x200,   /* the effect of one in devil mode */
    EMBASEFLG2_ATK_DASH = 0x400,    /* it throws itself at its target and follows it out of its block */
    EMBASEFLG2_NO_OBA = 0x800,      /* other bodies do not push it */
    EMBASEFLG2_NO_PUSHED = 0x1000   /* one that falls against it does nothing */
};

/* cEnemyHuman::lifeBarType: the bar over its head */
enum LIFE_BAR_TYPE
{
    LIFE_BAR_NONE = 0,
    LIFE_BAR_ZAKO = 1,          /* a soldier */
    LIFE_BAR_BUSYOU = 2,        /* one with a name */
    LIFE_BAR_EMPL = 3,          /* one of the characters that the player can be too */
    LIFE_BAR_FRIEND_ZAKO = 4,   /* the same three on the player's side; a soldier has none */
    LIFE_BAR_FRIEND_BUSYOU = 5,
    LIFE_BAR_FRIEND_EMPL = 6
};

/* What the file of the enemies says about each kind. */
struct EM_EXT
{
    int hp;         /* 0x00 */
    u8 field_0x04[0x4]; /* 0x04: not used */
    f32 atkPower;   /* 0x08 */
    u8 field_0x0c[0x4]; /* 0x0C: not used */
    f32 spAtkPower; /* 0x10: of the blow with which it spins through the air */
    f32 defence;    /* 0x14 */
    f32 searchDist; /* 0x18: how far it sees */
    f32 battleDist; /* 0x1C: how near it goes in battle */
    f32 fleeDist;   /* 0x20: one that shoots goes back when its target is nearer */
    u8 atkFreq;     /* 0x24: how often it strikes, up to 10 */
    u8 guardRate;   /* 0x25: how often it guards when the player strikes */
    u8 atkUpRate;   /* 0x26: how often it gathers its strength */
    u8 bukaAtkRate; /* 0x27: how often it sends its men forward */
    u8 dmGuardRate; /* 0x28: how often it guards while it still reels from a blow */
    u8 field_0x29[0x7]; /* 0x29: not used */
    int exp;        /* 0x30: what the player learns when he beats it */
};

/* Everything that walks: soldiers, generals, horses, the player. */
class cEnemyHuman : public cEnemy
{
public:
    enum
    {
        GROUP_MEMBER_MAX = 4
    };
    /* Where Search_Target() lets it go. */
    enum
    {
        GO_TARGET = 0,
        GO_EVENT_ROOT = 1,
        GO_BASE = 2
    };

    cEnemyHuman()
    {
        groupManager = NULL;
        criticalRate = 0;
        camDist = 0.0f;
        onMatFlag = NULL;
        nameId = -1;
        allClearGroupMemberPtr();
    }
    virtual ~cEnemyHuman() {}
    /* The height of the ground under it; floorFlag says what the ground is. */
    f32 getPosY(u32 kind)
    {
        VEC end;
        VEC start;
        u32 hit;

        copyVec(end, pos);
        copyVec(start, pos);
        start[1] += 30.0f;
        end[1] -= 1000.0f;
        u32 *poly = cAD.HitCheckPointerSave(hit, start, end, kind, 0, hitPoly, 0, NULL, NULL);
        if (hit) {
            cAD.getKoten(poly, 0, start);
            cAD.getFlag(poly, 0, floorFlag);
            return start[1];
        }
        return POS_Y_NONE;
    }
    virtual void Dm_ck() {}
    virtual void r0_init() {}
    virtual void r0_move() {}
    /* The next point on the way through the block blockNo; 1 = it is the last one, -1 = there is no way. */
    int getRoot(f32 *out, f32 *from, f32 *to, u8 blockNo);
    /* The next point of the leader of a group: straight on, or by getRoot() around walls; 1 = the way has ended. */
    int SetTarget_Captain(f32 *out, f32 *from, f32 *to);
    /* That of the others: their place in the group, or the goal itself when it is near. */
    int SetTarget_Member(f32 *out, f32 *to);
    /* Sets movePos on the way to that place; 1 = the way has ended. */
    int SearchRoot(f32 *to);
    void plus_randam_pos(f32 *p);
    /* It goes with its unit along the way of that. */
    void Search_EventRoot();
    /* Whom it goes for and where it walks; one of eight looks for it in each frame. */
    virtual void Search_Target();
    /* Whether p lies at most range blocks away from basePos. */
    int emSearchBlockCk(f32 *p, int range);
    /* A sound, but not again before interval is over. */
    void EH_call_Timing_SE(u32 bankNo, u32 no, f32 *p, u32 interval);
    /* The leader is dead: the first one that lives takes his place. */
    void changeGroupManager();
    void setGroupManagerPtr_2(cEnemyHuman *em);
    void allClearGroupMemberPtr();
    /* The first one that lives. */
    cEnemyHuman *getGroupMemberPtr();
    cEnemyHuman *getGroupMemberPtr(s8 no);
    void setGroupMemberPtr(cEnemyHuman *em);
    void ckCamDist();
    /* A part swings after a blow that it bears (gamanAng). */
    void gamanDm();
    /* What fire, ice, darkness and thunder do when they hit it, and then in each frame. */
    void zokusei_mark_eff_call();
    void zokusei_mark_eff_move();
    /* Before and after it moves: it goes with its horse, or with what it sticks to. */
    void umaMaeProc();
    void yukidamaEndSet();
    void yukidamaStartSet();
    void suitoriEndSet();
    void suitoriStartSet();
    void umaAtoProc();
    virtual void kageDispSet(u8 on);
    void groupSetPlOkkake();
    /* Life for one that has struck with darkness. */
    void addDarkHitHP(int add);
    void setOnMat(cObj *obj, u32 partsNo, f32 *p, f32 *angle, u8 *flag);
    void setYukidama(cObj *obj, u32 partsNo, u8 *flag);
    int setSuitori(cObj *obj, u32 partsNo, u8 *flag);
    /* The distance along the ground. */
    f32 get_Vu0LengthAB(f32 *a, f32 *b);
    virtual void moveBasaraUpTimer();
    EM_EXT *getEmExt() { return emExt; }
    void setBattleDist(f32 battleDist_) { battleDist = battleDist_; }
    u32 *getEmBaseFlg() { return &emBaseFlg; }
    u32 *getEmBaseFlg2() { return &emBaseFlg2; }
    u32 *getEmBaseFlg2Old() { return &emBaseFlg2Old; }
    void setItemTblNo(u8 no) { itemTblNo = no; }
    int getEmBlockNo() const { return emBlockNo; }
    int getEmBlockNoOld() const { return emBlockNoOld; }
    void setEmBlockNo(int no)
    {
        emBlockNoOld = emBlockNo;
        emBlockNo = no;
    }
    void set_vsync_count(u32 vsyncCount_) { vsyncCount = vsyncCount_; }
    u32 get_vsync_count() { return vsyncCount; }
    cEnemyHuman *getGroupManagerPtr() { return groupManager; }
    void setGroupManagerPtr(cEnemyHuman *em) { groupManager = em; }
    cEmGroupInfo::EM_GROUP_INFO *get_Group() { return group; }
    void set_Group(cEmGroupInfo::EM_GROUP_INFO *group_) { group = group_; }
    void setNameId(s16 no) { nameId = no; }
    s16 getNameId() { return nameId; }
    void em_Hide_On() { hide = 1; }
    void em_Hide_Off() { hide = 0; }
    void em_Hide_OldSet() { hideOld = hide; }
    bool check_em_Hide() { return hide != 0; }
    bool check_em_Hide_Old() { return hideOld != 0; }
    /* It panics for time frames: it runs away, and each blow does four times the damage. */
    void setKyoukou(int time)
    {
        kyoukouTime = time;
        if (time > 0)
            kyoukou = 1;
    }
    u8 ckKyoukou() { return kyoukou; }
    void moveKyoukou()
    {
        if (kyoukouTime > 0) {
            kyoukouTime--;
            if (kyoukouTime > 0)
                return;
        }
        kyoukou = 0;
    }
    u8 getLifeBarType() { return lifeBarType; }
    void setLifeBarType(u8 lifeBarType_) { lifeBarType = lifeBarType_; }
    virtual void setScrSetTimeMax(s16) {}
    void setDrawTime(s8 drawTime_) { drawTime = drawTime_; }
    s8 getDrawTime() { return drawTime; }
    void moveDrawTime()
    {
        if (drawTime > 0)
            drawTime--;
    }
    f32 get_Height() { return height; }
    void setMoveArea(u8 no) { moveArea = no; }
    u8 getMoveArea() { return moveArea; }
    virtual u8 isGetting() { return getting; }
    virtual void hit_mark_eff_call();
    u16 getBasaraUpKeizokuTime() { return basaraUpKeizokuTime; }
    s16 getDevilTimer() { return devilTimer; }

    VEC groupOfs;             /* 0x640: its place in the group, seen from the leader */
    VEC basePos;              /* 0x650: the place that it goes to or guards */
    VEC movePos;              /* 0x660: the next point on the way */
    VEC targetPos;            /* 0x670 */
    cOba oba;                 /* 0x680 */
    int emBlockNo;            /* 0x6C0 */
    int emBlockNoOld;         /* 0x6C4 */
    f32 targetDist;           /* 0x6C8 */
    cEnemyHuman *target;      /* 0x6CC: the nearest one of the other side */
    int baseBlockNo;          /* 0x6D0: the block of basePos */
    u32 emBaseFlg;            /* 0x6D4: EMBASE_FLG */
    u32 emBaseFlg2;           /* 0x6D8 */
    u32 emBaseFlg2Old;        /* 0x6DC */
    u8 rootBlockNo;           /* 0x6E0: in which block it is on its way */
    u8 field_0x6e1;           /* 0x6E1: only set to 0 */
    u8 plFirst;               /* 0x6E2: it goes for the player, even when another one is nearer (cEmCtrl::EmSearchNear) */
    u8 targetOn;              /* 0x6E3: it has a target */
    s16 guardWait;            /* 0x6E4: frames until it may guard */
    u8 field_0x6e6[0x2];      /* 0x6E6: padding */
    EM_EXT *emExt;            /* 0x6E8 */
    f32 battleDist;           /* 0x6EC */
    f32 searchDist;           /* 0x6F0 */
    u8 itemTblNo;             /* 0x6F4 */
    u8 canBattle;             /* 0x6F5: it is one of those that may attack in this frame (cEmCtrl::battleNumMax) */
    u8 firstSet;              /* 0x6F6: it is there for the first time: some kinds then take a spType */
    u8 spType;                /* 0x6F7: a ninja: 1 = in the air, 2 = will fly up (cEm06); an archer: 1 = at a fixed place (cEm02) */
    f32 camDist;              /* 0x6F8 */
    cEm35 *uma;               /* 0x6FC: the horse it sits on */
    cEnemyHuman *next;        /* 0x700: list of cEmCtrl::emArrayMovePushBack */
    cEnemyHuman *prev;        /* 0x704 */
    cAtmPoly *hitPoly[2];     /* 0x708: where the ground was found last */
    u8 field_0x710[0xC];      /* 0x710: not used */
    s16 devilTimer;           /* 0x71C */
    u8 field_0x71e[0x2];      /* 0x71E: padding */
    u32 vsyncCount;           /* 0x720: when it made its last sound */
    f32 gamanAng;             /* 0x724: how far a part still swings after a blow that it bears */
    u8 gamanPartsNo;          /* 0x728 */
    s8 drawTime;              /* 0x729 */
    u8 hide;                  /* 0x72A */
    u8 hideOld;               /* 0x72B */
    u8 *onMatFlag;            /* 0x72C: a flag of what it sticks to */
    cObj *onMatObj;           /* 0x730: what it sticks to */
    u8 onMatPartsNo;          /* 0x734 */
    u8 moveArea;              /* 0x735: so many blocks away from basePos it goes for a target */
    u8 getting;               /* 0x736: somebody gets on it */
    u8 field_0x737[0x1];      /* 0x737: padding */
    s16 wallHitTime;          /* 0x738: frames that it has walked against a wall */
    s16 wallTurnWait;         /* 0x73A: frames until it may turn back from a wall again */
    s16 attrEffTime;          /* 0x73C: how long the fire, ice... stays */
    u8 lifeBarType;           /* 0x73E: LIFE_BAR_TYPE */
    u8 kyoukou;               /* 0x73F: it is in panic */
    s16 kyoukouTime;          /* 0x740 */
    u16 basaraUpKeizokuTime;  /* 0x742: for how long basaraUpTime has been running without a break; the combo counts more then */
    cEnemyHuman *groupManager; /* 0x744: the leader of its group; NULL for the leader */
    cEnemyHuman *groupMember[GROUP_MEMBER_MAX]; /* 0x748 */
    u8 criticalRate;          /* 0x758: how many of 100 blows are critical ones */
    u8 guardTimer;            /* 0x759: runs down from 10 when it begins to guard or gets out of the way */
    s16 nameId;               /* 0x75A: -1 = a soldier without a name */
    f32 gravityDef;           /* 0x75C: what gravity is on the ground */
    f32 gravity;              /* 0x760: what speedY loses in a frame */
    f32 jumpSpeed;            /* 0x764: speedY at the start of a jump */
    f32 speedY;               /* 0x768 */
    f32 field_0x76c;          /* 0x76C: padding */
    VEC dmMove;               /* 0x770: where a blow pushes it, seen from itself */
    f32 groundY;              /* 0x780: the ground under one that jumps */
    f32 height;               /* 0x784 */
    u32 floorFlag;            /* 0x788: what kind of ground it stands on, FLOOR_... */
    u32 wallFlag;             /* 0x78C: what kind of wall the player walks against, 0 = none */
    u8 field_0x790[0x2];      /* 0x790: not used */
    s16 dieTime;              /* 0x792: frames since it has no life left */
    s16 dmComboNum;           /* 0x794: how many blows it took one soon after the other */
    s16 dmComboTime;          /* 0x796: frames since the last one */
    s16 guardCnt;             /* 0x798: how many blows it has guarded */
    s16 guardTime;            /* 0x79A: frames since the last one */
    s8 dmRepeat;              /* 0x79C: the motion for reeling starts once more (EFF_DM_REPEAT) */
    u8 field_0x79d[0x3];      /* 0x79D: padding */
    cEmGroupInfo::EM_GROUP_INFO *group; /* 0x7A0 */
    u8 field_0x7a4[0xC];      /* 0x7A4: padding */
};

#endif
