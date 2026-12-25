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
    EMBASEFLG_DM_PUSHED = 0x2,      /* a character that was hit has fallen against it */
    EMBASEFLG_PIYO = 0x4,           /* stunned */
    EMBASEFLG_HIT_SE = 0x8,         /* the sound and spark of a hit are still pending */
    EMBASEFLG_GAMAN = 0x10,         /* withstands most hits without flinching */
    EMBASEFLG_ATTR_EFF = 0x20,      /* has the effect of an element such as fire or ice (attrEff) */
    EMBASEFLG_WALL_HIT = 0x40,      /* is walking against a wall */
    EMBASEFLG_OBA_HIT = 0x80,       /* is pushed by another body */
    EMBASEFLG_FIXED = 0x100,        /* cannot be pushed: something holds it, or it is too heavy */
    EMBASEFLG_GUARD = 0x200,        /* guards in this frame */
    EMBASEFLG_HAJIKI = 0x400,       /* has guarded a hit; until it lowers its guard */
    EMBASEFLG_GROUND = 0x800,       /* is on the ground */
    EMBASEFLG_NO_PUSH = 0x1000,     /* does not push others when it is hit */
    EMBASEFLG_NO_DEL = 0x2000,      /* its model is not deleted in this frame */
    EMBASEFLG_PL_OKKAKE = 0x4000,   /* chases the player at any distance */
    EMBASEFLG_OLD_POS = 0x8000,     /* oldPos and oldAng are set to the current values: it was placed somewhere, or its wall collision was checked */
    EMBASEFLG_STAY = 0x10000,       /* returns to its own position instead of attacking a target */
    EMBASEFLG_ROOT = 0x20000,       /* follows a route of the stage */
    EMBASEFLG_GENE = 0x40000,       /* its group comes from a spawn point */
    EMBASEFLG_RELEASED = 0x80000,
    EMBASEFLG_EVENT_ROOT = 0x100000, /* follows the route of its unit */
    EMBASEFLG_DIE_SOON = 0x200000,  /* disappears immediately when it dies */
    EMBASEFLG_ATK_UP = 0x800000,    /* charges up; then cEmBase::atkUpTime starts */
    EMBASEFLG_FEVER = 0x400000,     /* the damage rate of cEmCtrl::getFeverDamageRate() */
    EMBASEFLG_BUKA_ATK = 0x1000000, /* a general has ordered a joint attack (cEmCtrl::bukaAtkOn) */
    EMBASEFLG_2000000 = 0x2000000,  /* a cEm24 that has fallen and explodes; never read */
    EMBASEFLG_CLIP = 0x4000000,     /* not visible to the camera */
    EMBASEFLG_NO_FADE = 0x8000000,  /* does not fade in close to the camera: it is fading away (R1_DM_MEGUMI) */
    EMBASEFLG_YUKIDAMA = 0x10000000, /* sticks to a snowball */
    EMBASEFLG_SUITORI = 0x20000000, /* held by an enemy who drains its health */
    EMBASEFLG_ON_MAT = 0x40000000,  /* one of the two above */
    EMBASEFLG_NO_FALL = 0x80000000  /* its height does not change */
};

/* cEnemyHuman::emBaseFlg2: valid for one frame only */
enum EMBASE_FLG2
{
    EMBASEFLG2_MOVE = 0x4,          /* walks */
    EMBASEFLG2_UKAGAI = 0x8,        /* circles around its target, waiting for a chance */
    EMBASEFLG2_ATK_STEP = 0x10,     /* performs one of its attacks */
    EMBASEFLG2_JUMP = 0x20,         /* jumps */
    EMBASEFLG2_NO_POS_Y = 0x40,     /* its height does not change */
    EMBASEFLG2_ATTACK = 0x80,       /* attacks */
    EMBASEFLG2_DEVIL_EFF = 0x200,   /* shows the effect of the devil mode */
    EMBASEFLG2_ATK_DASH = 0x400,    /* charges at its target and follows it out of its block */
    EMBASEFLG2_NO_OBA = 0x800,      /* other bodies do not push it */
    EMBASEFLG2_NO_PUSHED = 0x1000   /* not affected by characters that fall against it */
};

/* cEnemyHuman::lifeBarType: the health bar above its head */
enum LIFE_BAR_TYPE
{
    LIFE_BAR_NONE = 0,
    LIFE_BAR_ZAKO = 1,          /* a soldier */
    LIFE_BAR_BUSYOU = 2,        /* a named enemy */
    LIFE_BAR_EMPL = 3,          /* a playable character controlled by the AI */
    LIFE_BAR_FRIEND_ZAKO = 4,   /* the same three on the player's side; a soldier has no bar */
    LIFE_BAR_FRIEND_BUSYOU = 5,
    LIFE_BAR_FRIEND_EMPL = 6
};

/* The parameters of each kind of enemy, from the enemy file. */
struct EM_EXT
{
    int hp;         /* 0x00 */
    u8 field_0x04[0x4]; /* 0x04: not used */
    f32 atkPower;   /* 0x08 */
    u8 field_0x0c[0x4]; /* 0x0C: not used */
    f32 spAtkPower; /* 0x10: power of the spinning attack in the air (cEm08) or of the charge of a horse (cEm26) */
    f32 defence;    /* 0x14 */
    f32 searchDist; /* 0x18: view distance */
    f32 battleDist; /* 0x1C: fighting distance */
    f32 fleeDist;   /* 0x20: a cEm02 or cEm17 retreats when its target is closer */
    u8 atkFreq;     /* 0x24: how often it attacks, up to 10 */
    u8 guardRate;   /* 0x25: how often it guards against an attack of the player */
    u8 atkUpRate;   /* 0x26: how often it charges up */
    u8 bukaAtkRate; /* 0x27: how often it orders its men to attack */
    u8 dmGuardRate; /* 0x28: how often it guards while still flinching from a hit */
    u8 field_0x29[0x7]; /* 0x29: not used */
    int exp;        /* 0x30: experience for defeating it */
};

/* Everything that moves on the ground: soldiers, generals, horses, the player. */
class cEnemyHuman : public cEnemy
{
public:
    enum
    {
        GROUP_MEMBER_MAX = 4
    };
    /* The movement that Search_Target() allows. */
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
    /* Returns the height of the ground below it; floorFlag receives the kind of ground. */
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
    /* Finds the next point of the route through the block blockNo; 1 = it is the last one, -1 = there is no route. */
    int getRoot(f32 *out, f32 *from, f32 *to, u8 blockNo);
    /* Finds the next point for the leader of a group: directly, or with getRoot() around walls; 1 = the route has ended. */
    int SetTarget_Captain(f32 *out, f32 *from, f32 *to);
    /* Finds the next point for the other members: their position in the group, or the target itself when it is near. */
    int SetTarget_Member(f32 *out, f32 *to);
    /* Sets movePos on the route to that position; 1 = the route has ended. */
    int SearchRoot(f32 *to);
    void plus_randam_pos(f32 *p);
    /* Follows the route of its unit. */
    void Search_EventRoot();
    /* Chooses its target and where it walks; the target search runs for one of eight enemies per frame. */
    virtual void Search_Target();
    /* Returns whether p is at most range blocks away from basePos. */
    int emSearchBlockCk(f32 *p, int range);
    /* Plays a sound, but not again within interval. */
    void EH_call_Timing_SE(u32 bankNo, u32 no, f32 *p, u32 interval);
    /* After the death of the leader: the first living member becomes the new leader. */
    void changeGroupManager();
    void setGroupManagerPtr_2(cEnemyHuman *em);
    void allClearGroupMemberPtr();
    /* Returns the first living member. */
    cEnemyHuman *getGroupMemberPtr();
    cEnemyHuman *getGroupMemberPtr(s8 no);
    void setGroupMemberPtr(cEnemyHuman *em);
    void ckCamDist();
    /* Swings a joint after a hit that it withstands (gamanAng). */
    void gamanDm();
    /* Handles the effects of the elements fire, ice, darkness and thunder: when they hit, and in every following frame. */
    void zokusei_mark_eff_call();
    void zokusei_mark_eff_move();
    /* Called before and after its movement: attaches it to its horse, or to the object that it sticks to. */
    void umaMaeProc();
    void yukidamaEndSet();
    void yukidamaStartSet();
    void suitoriEndSet();
    void suitoriStartSet();
    void umaAtoProc();
    virtual void kageDispSet(u8 on);
    void groupSetPlOkkake();
    /* Restores health of an attacker with the dark element. */
    void addDarkHitHP(int add);
    void setOnMat(cObj *obj, u32 partsNo, f32 *p, f32 *angle, u8 *flag);
    void setYukidama(cObj *obj, u32 partsNo, u8 *flag);
    int setSuitori(cObj *obj, u32 partsNo, u8 *flag);
    /* The horizontal distance. */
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
    /* Starts a panic for time frames: it runs away, and every hit does four times the damage. */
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

    VEC groupOfs;             /* 0x640: its position in the group, relative to the leader */
    VEC basePos;              /* 0x650: the position that it walks to or guards */
    VEC movePos;              /* 0x660: the point that it walks to: the next one of a route, or its goal */
    VEC targetPos;            /* 0x670 */
    cOba oba;                 /* 0x680 */
    int emBlockNo;            /* 0x6C0 */
    int emBlockNoOld;         /* 0x6C4 */
    f32 targetDist;           /* 0x6C8 */
    cEnemyHuman *target;      /* 0x6CC: the opponent that Search_Target() has found in this frame */
    int baseBlockNo;          /* 0x6D0: the block of basePos */
    u32 emBaseFlg;            /* 0x6D4: EMBASE_FLG */
    u32 emBaseFlg2;           /* 0x6D8 */
    u32 emBaseFlg2Old;        /* 0x6DC */
    u8 rootBlockNo;           /* 0x6E0: the block of its current route */
    u8 field_0x6e1;           /* 0x6E1: only set to 0 */
    u8 plFirst;               /* 0x6E2: 1 = prefers the player as target, even if another one is nearer (cEmCtrl::EmSearchNear) */
    u8 targetOn;              /* 0x6E3: 1 = has a target */
    s16 guardWait;            /* 0x6E4: frames until it can guard */
    u8 field_0x6e6[0x2];      /* 0x6E6: padding */
    EM_EXT *emExt;            /* 0x6E8 */
    f32 battleDist;           /* 0x6EC */
    f32 searchDist;           /* 0x6F0 */
    u8 itemTblNo;             /* 0x6F4 */
    u8 canBattle;             /* 0x6F5: 1 = can attack in this frame (cEmCtrl::battleNumMax) */
    u8 firstSet;              /* 0x6F6: 1 = just created: some kinds then choose a spType */
    u8 spType;                /* 0x6F7: a ninja: 1 = in the air, 2 = is going to fly up (cEm06); an archer: 1 = at a fixed position (cEm02) */
    f32 camDist;              /* 0x6F8 */
    cEm35 *uma;               /* 0x6FC: the horse that it rides */
    cEnemyHuman *next;        /* 0x700: list of cEmCtrl::emArrayMovePushBack */
    cEnemyHuman *prev;        /* 0x704 */
    cAtmPoly *hitPoly[2];     /* 0x708: the last polygons found: the ground, a wall */
    u8 field_0x710[0xC];      /* 0x710: not used */
    s16 devilTimer;           /* 0x71C */
    u8 field_0x71e[0x2];      /* 0x71E: padding */
    u32 vsyncCount;           /* 0x720: time of its last sound */
    f32 gamanAng;             /* 0x724: remaining swing of a joint after a hit that it withstands */
    u8 gamanPartsNo;          /* 0x728 */
    s8 drawTime;              /* 0x729 */
    u8 hide;                  /* 0x72A */
    u8 hideOld;               /* 0x72B */
    u8 *onMatFlag;            /* 0x72C: a flag of the object that it sticks to */
    cObj *onMatObj;           /* 0x730: the object that it sticks to */
    u8 onMatPartsNo;          /* 0x734 */
    u8 moveArea;              /* 0x735: it goes for a target up to this many blocks away from baseBlockNo */
    u8 getting;               /* 0x736: 1 = somebody is mounting it */
    u8 field_0x737[0x1];      /* 0x737: padding */
    s16 wallHitTime;          /* 0x738: frames in which it has walked against a wall */
    s16 wallTurnWait;         /* 0x73A: frames until it can turn away from a wall again */
    s16 attrEffTimer;         /* 0x73C: remaining frames of the effect of an element */
    u8 lifeBarType;           /* 0x73E: LIFE_BAR_TYPE */
    u8 kyoukou;               /* 0x73F: 1 = in panic */
    s16 kyoukouTime;          /* 0x740 */
    u16 basaraUpKeizokuTime;  /* 0x742: frames in which basaraUpTime has been running without interruption (cEmBase: DMFLG_BASARA_UP_KEIZOKU); increases the combo count */
    cEnemyHuman *groupManager; /* 0x744: the leader of its group; NULL for the leader */
    cEnemyHuman *groupMember[GROUP_MEMBER_MAX]; /* 0x748 */
    u8 criticalRate;          /* 0x758: chance of a critical hit, in percent */
    u8 guardTimer;            /* 0x759: counts down from 10 when it starts to guard or dodge */
    s16 nameId;               /* 0x75A: -1 = an unnamed soldier */
    f32 gravityDef;           /* 0x75C: the gravity on the ground */
    f32 gravity;              /* 0x760: reduction of speedY per frame */
    f32 jumpSpeed;            /* 0x764: initial speedY of a jump */
    f32 speedY;               /* 0x768 */
    f32 field_0x76c;          /* 0x76C: padding */
    VEC dmMove;               /* 0x770: the push of a hit, in its own coordinates */
    f32 groundY;              /* 0x780: height of the ground below it during a jump */
    f32 height;               /* 0x784 */
    u32 floorFlag;            /* 0x788: kind of ground, FLOOR_... */
    u32 wallFlag;             /* 0x78C: kind of wall that the player walks against, 0 = none */
    u8 field_0x790[0x2];      /* 0x790: not used */
    s16 dieTime;              /* 0x792: frames since its health reached 0 */
    s16 dmComboNum;           /* 0x794: number of hits received in quick succession */
    s16 dmComboTime;          /* 0x796: frames since the last one */
    s16 guardCnt;             /* 0x798: number of hits that it has guarded */
    s16 guardTime;            /* 0x79A: frames since the last one */
    s8 dmRepeat;              /* 0x79C: 1 = the flinch motion starts once more, with EFF_COM_DM_REPEAT */
    u8 field_0x79d[0x3];      /* 0x79D: padding */
    cEmGroupInfo::EM_GROUP_INFO *group; /* 0x7A0 */
    u8 field_0x7a4[0xC];      /* 0x7A4: padding */
};

#endif
