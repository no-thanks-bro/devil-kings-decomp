#ifndef CENEMY_H
#define CENEMY_H

#ifndef COBJ_H_NAME
#define COBJ_H_NAME "D:/muhon/prog/cobj.h"
#endif
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cMotion2.h"
#include "vec.h"

struct CLOTH_INFO;
class cEnemyHuman;
class cYarare;

enum eEmId
{
    EM_ID_EVENT_ARROW = 0x3BA, /* the arrow over the place where the event is */
    EM_ID_MAX = 0x7fffffff
};

/* cEnemy::emflg */
enum EM_FLAG
{
    EMFLG_EVENT = 0x80,            /* GUESS: an event has it, it takes no damage */
    EMFLG_DIE_EVENT = 0x100,       /* GUESS: its last scene runs */
    EMFLG_DIE = 0x2000,
    EMFLG_EVENT_WAIT = 0x1000000   /* GUESS: its event is still to come */
};

class cObjMove : public cObj
{
public:
    virtual ~cObjMove() {}
    inline virtual void PartsWorldCalc(); /* inline, not written yet */
    inline virtual void CalcWorldLight(); /* inline, not written yet */

    cMotion2 field_0x340; /* 0x340 */
    f32 field_0x520;      /* 0x520 */
    f32 field_0x524;      /* 0x524 */
    f32 field_0x528;      /* 0x528 */
    u8 field_0x52c[0x4];  /* 0x52C */
    VEC field_0x530;      /* 0x530 ? */
    /* size 0x540 or more */
};

/* Everything that lives: enemies, friends, players. */
class cEnemy : public cObjMove
{
public:
    virtual void CalcWorldLight();
    void lifeDownSet(int);
    int isDamaged();
    void setDmCnt(s16 cnt);
    void moveDmCnt();
    cEnemyHuman *getAtkHitEmPtr(int);
    void setAtkHitEmPtr(int, cEnemy *);
    void createYarareAtWork(u16, u16, f32, f32, f32, f32);
    void freeYarareAtWork();
    void ckBlockNoTblMake();
    int seqCallfreeChk(u32, u32);
    void setDamageParamDmCnt();
    void setDamageParamFlyParam();
    void setDamageParamBlockTime();
    void setDamageParamZmove();
    void setDamageParamAngY();
    void motStopMotMove();
    void conboGaugeSet(int, u32);
    void conboCountSet(int, u32);
    int dmCalc(u32);
    void loadClothData(u32);
    void releaseClothData();
    void stopCloth(u32);
    int get_HitYarare(f32 *, u16 &);
    virtual void setId(eEmId id) { id = id; }
    virtual int getId() const { return id; }
    u32 *getEmflg() { return &emflg; }
    int *getEmflgOld() { return &emflgOld; }
    void setHajiki() { emflg |= 0x40; }
    void setScale(f32 a) { scale = a; }
    f32 getScale() { return scale; }
    inline int check_EmPl(); /* inline, not written yet */
    inline cEnemy(); /* inline, not written yet */
    virtual ~cEnemy() {}
    virtual void evtReturn() {}
    virtual void evtStart() {}
    virtual void moveBasaraUpTimer();
    void setWorkType(s8 a) { workType = a; }
    s8 getWorkType() { return workType; }
    void setAtkHitEmNum(int a) { atkHitEmNum = a; }
    int getHp() const { return hp; }
    int getOldHp() const { return oldHp; }
    int getInitHp() const { return initHp; }
    void setHp(int a)
    {
        initHp = a;
        oldHp = a;
        hp = a;
    }
    void setHpNoInit(int hpNoInit) { hp = hpNoInit; }
    void setEmType(u8 a) { emType = a; }
    u8 getEmType() { return emType; }
    void SetEmCameraAlphaFadeOutFlg() { emflg |= 0x4000000; }
    void ResetEmCameraAlphaFadeOutFlg() { emflg &= ~0x4000000; }
    int IsCameraAlphaFadeOut() { return emflg & 0x4000000; }
    void setEmDie() { emflg |= 0x100; }
    int isEmDie() { return emflg & 0x100; }
    inline int getBlockNo() const; /* inline, not written yet */
    s16 getBlockNoOld() const { return blockNoOld; }
    void setBlockNo(int a)
    {
        blockNo = a;
        blockNoOld = blockNo;
    }
    void ckBlockNoTblInit() {}
    u16 getWorkId() const { return workId; }
    void setWorkId(u32 a) { workId = a; }
    f32 getKageY() const { return kageY; }
    void setKageY(f32 a) { kageY = a; }
    s16 getDmCnt() { return dmCnt; }
    virtual void r0_init() {}
    virtual void r0_move() {}
    virtual void Dm_ck() {}
    virtual void motStopTimerMove();
    u16 *getDefMotFlg() { return &defMotFlg; }
    u16 get_motStopTimer() { return motStopTimer; }
    void set_motStopTimer(u16 a) { motStopTimer = a; }
    inline int getWorldPos(); /* inline, not written yet */
    inline int getOldWorldPos(); /* inline, not written yet */
    inline int getWorldAng(); /* inline, not written yet */
    inline int getBasaraUpTime(); /* inline, not written yet */
    void settBasaraUpTime(s16 tBasaraUpTime) { basaraUpTime = tBasaraUpTime; }
    u8 getClothNum() { return clothNum; }
    void setClothNum(u8 a) { clothNum = a; }
    CLOTH_INFO *getClothInfoTbl() { return clothInfoTbl; }
    void setClothInfoTbl(CLOTH_INFO *a) { clothInfoTbl = a; }
    int getClothDataPtr() { return clothDataPtr; }
    void setClothDataPtr(u32 *a) { clothDataPtr = (int)a; }
    s8 getYarareNum() { return yarareNum; }
    u16 getCkId() { return ckId; }
    s8 getAtkHitEmNum() { return atkHitEmNum; }
    void setRno01(u8 a, u8 b)
    {
        field_0x554 = a;
        field_0x555 = b;
        field_0x557 = 0;
        field_0x556 = 0;
    }
    void setRno0123(u8 a, u8 b, u8 c, u8 d)
    {
        field_0x557 = d;
        field_0x554 = a;
        field_0x555 = b;
        field_0x556 = c;
    }
    void setRno12(u8 a, u8)
    {
        field_0x555 = a;
        field_0x556 = 0;
    }

    cYarare *field_0x540;     /* 0x540 */
    int field_0x544;          /* 0x544 */
    int field_0x548;          /* 0x548 */
    int field_0x54c;          /* 0x54C */
    int field_0x550;          /* 0x550 */
    u8 field_0x554;           /* 0x554 */
    u8 field_0x555;           /* 0x555 */
    u8 field_0x556;           /* 0x556 */
    u8 field_0x557;           /* 0x557 */
    u8 field_0x558[0x8];      /* 0x558 */
    f32 field_0x560;          /* 0x560 */
    u8 field_0x564[0xC];      /* 0x564 */
    f32 field_0x570;          /* 0x570 */
    f32 field_0x574;          /* 0x574 */
    u8 field_0x578;           /* 0x578 ? */
    u8 field_0x579;           /* 0x579 */
    s16 field_0x57a;          /* 0x57A ? */
    int field_0x57c;          /* 0x57C */
    u8 field_0x580;           /* 0x580 */
    u8 field_0x581;           /* 0x581 */
    u8 field_0x582;           /* 0x582 */
    u8 field_0x583[0x1];      /* 0x583 */
    int field_0x584;          /* 0x584 */
    f32 field_0x588;          /* 0x588 */
    f32 field_0x58c;          /* 0x58C ? */
    VEC field_0x590;          /* 0x590 */
    u16 field_0x5a0;          /* 0x5A0 */
    s16 field_0x5a2;          /* 0x5A2 ? */
    u8 field_0x5a4;           /* 0x5A4 */
    u8 field_0x5a5;           /* 0x5A5 */
    u8 field_0x5a6[0x2];      /* 0x5A6 */
    f32 field_0x5a8;          /* 0x5A8 */
    f32 field_0x5ac;          /* 0x5AC */
    int field_0x5b0;          /* 0x5B0 */
    int field_0x5b4;          /* 0x5B4 */
    u16 field_0x5b8;          /* 0x5B8 ? */
    u16 field_0x5ba;          /* 0x5BA */
    u16 field_0x5bc;          /* 0x5BC */
    u8 field_0x5be[0x2];      /* 0x5BE */
    u16 defMotFlg;            /* 0x5C0 ? */
    u8 field_0x5c2[0x2];      /* 0x5C2 */
    u32 emflg;                /* 0x5C4: EM_FLAG */
    int emflgOld;             /* 0x5C8 */
    int hp;                   /* 0x5CC */
    int oldHp;                /* 0x5D0 */
    int initHp;               /* 0x5D4 */
    f32 field_0x5d8;          /* 0x5D8 */
    u16 blockNo;              /* 0x5DC ? */
    s16 blockNoOld;           /* 0x5DE */
    f32 scale;                /* 0x5E0 */
    u8 field_0x5e4[0x1];      /* 0x5E4 */
    s8 field_0x5e5;           /* 0x5E5 */
    s16 basaraUpTime;         /* 0x5E6 ? */
    f32 kageY;                /* 0x5E8 */
    s16 field_0x5ec;          /* 0x5EC ? */
    u8 emType;                /* 0x5EE */
    u8 field_0x5ef;           /* 0x5EF */
    s16 dmCnt;                /* 0x5F0 ? */
    u16 motStopTimer;         /* 0x5F2 */
    f32 field_0x5f4;          /* 0x5F4 */
    f32 field_0x5f8;          /* 0x5F8 */
    f32 field_0x5fc;          /* 0x5FC */
    f32 field_0x600;          /* 0x600 */
    f32 field_0x604;          /* 0x604 */
    f32 field_0x608;          /* 0x608 */
    u8 clothNum;              /* 0x60C */
    s8 yarareNum;             /* 0x60D ? */
    u16 ckId;                 /* 0x60E */
    CLOTH_INFO *clothInfoTbl; /* 0x610 */
    int clothDataPtr;         /* 0x614 */
    cEnemy *field_0x618[8];   /* 0x618 ? */
    s8 atkHitEmNum;           /* 0x638 */
    s8 workType;              /* 0x639 */
    u16 workId;               /* 0x63A */
    int id;                   /* 0x63C */
    /* size 0x640 or more */
};

#endif
