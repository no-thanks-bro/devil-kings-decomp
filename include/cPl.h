#ifndef CPL_H
#define CPL_H

#include "cEnemyHuman.h"
#include "cEffSys.h"
#include "cEmGroupInfo.h"
#include "main.h"
#include "vec.h"

class ATK_CK_WORK;
struct EMPL_ACTION;
struct _PLAYER_PARAM;
class cEnemy;
class cObj;

/* The numbers of the players that the rooms ask for. */
enum PL_ID
{
    PL_ID_SNOW = 2, /* GUESS: has places of its own in the snow */
    PL_ID_MAX = 16
};

/* cPl::plStatus */
enum PL_STATUS
{
    PL_STATUS_RYUHA = 0x8000,
    PL_STATUS_SP_COMBO = 0x10000 /* GUESS */
};

/* cPl::plFlag */
enum PL_FLAG
{
    PLFLG_SP_COMBO = 0x1, /* GUESS */
    PLFLG_UMA = 0x80, /* GUESS: sits on a horse */
    PLFLG_EXP_ADD = 0x4000 /* GUESS: gets more experience */
};

/* What a player starts with. */
struct _PLAYER_PARAM
{
    enum
    {
        LEVEL_MAX = 20
    };
    struct LEVEL
    {
        int hp;             /* 0x00 */
        int comboStockMax;  /* 0x04: cPl::maxSuperComboGaugeStock */
        u8 field_0x08[0x8];
    };

    LEVEL level[LEVEL_MAX]; /* 0x000 */
    int superComboGaugeMax; /* 0x140 */
    int atkPower;           /* 0x144 */
    int defPower;           /* 0x148 */
    int attr;               /* 0x14C */
    int powerType;          /* 0x150 */
    f32 jumpSpeed;          /* 0x154: GUESS; this and the next two in tenths */
    f32 jumpAddSpeed;       /* 0x158: GUESS */
    f32 height;             /* 0x15C */
    /* size 0x160 or more */
};

struct _PLAYER_SKILL
{
    int field_0x00; /* 0x000 ? */
    u8 field_0x04[0x1];   /* 0x004 */
    u8 field_0x05;        /* 0x005 */
    u8 field_0x06;        /* 0x006 ? */
    u8 field_0x07[0x1];   /* 0x007 */
    f32 field_0x08;       /* 0x008 */
    u8 field_0x0c[0x4];   /* 0x00C */
    int field_0x10;       /* 0x010 ? */
    u8 field_0x14[0x4];   /* 0x014 */
    int field_0x18;       /* 0x018 ? */
    u8 field_0x1c[0x4];   /* 0x01C */
    int field_0x20;       /* 0x020 ? */
    u8 field_0x24[0x4];   /* 0x024 */
    u8 field_0x28[832];   /* 0x028 ?: 26 of 0x20 bytes, u16 first in each */
    u8 field_0x368[0x10]; /* 0x368 */
    f32 field_0x378;      /* 0x378 ? */
    /* size 0x37C or more */
};

/* The player. */
class cPl : public cEnemyHuman
{
public:
    enum ATTACK_POS_SCALE_TYPE
    {
        ATTACK_POS_SCALE_TYPE_0
    };

    enum CPL_ATK_TYPE
    {
        CPL_ATK_TYPE_0,
        CPL_ATK_TYPE_NONE = 19,
        CPL_ATK_TYPE_MAX
    };

    enum
    {
        RYUHA_MAX = 2,
        RYUHA_NONE = 0xFF
    };

    enum CPL_JNT_TBL
    {
        CPL_JNT_TBL_0
    };

    struct _SPSTAT_DATA
    {
        int field_0x00; /* 0x000 ? */
        f32 field_0x04; /* 0x004 ? */
        /* size 0x8 or more */
    };

    cPl();
    virtual ~cPl();
    void setPlParam(u32, _PLAYER_PARAM &);
    void setPlSkill(_PLAYER_SKILL *);
    void set_Pl_init();
    void set_EmPl_init();
    void commonInitialize();
    virtual void r0_init() = 0;
    virtual void EmPl_Only_Initialize();
    void set_Pl_SE();
    virtual void Main();
    void plDataProc();
    void commonRelease();
    virtual void r0_move();
    virtual void sub_move();
    void guard_loop_main();
    void r1_Kakku();
    void r1_KakkuLand();
    void r1_umaRide();
    void r1_umaGetdown();
    void r1_umaWait();
    void r1_umaRun();
    void r1_umaStop();
    void r1_umalAttack();
    void r1_umahAttack();
    void r1_umaDamage();
    void r1_umaButtobi();
    void r1_umaRunStart();
    void set_umaNextAct();
    void plUmaChgAct();
    void plUmaCheck();
    void r1_event();
    void r0_scenario();
    void WepRelease();
    void SetWepParent();
    void Settokusyu_trans(f32 *, f32 *);
    void Settokusyu_flag(u8);
    void setWepParam();
    void get_CreateWepData(u16 &, u16 &, u8 &);
    void plCameraLoad();
    void plCameraReq(u32 no, u8 kind);
    void plGuardTimerCalc();
    void plRyuhaTimeCalc();
    void plComboCalc();
    void plModeCheck();
    void plVitalCalc();
    int ck_DarkWepHpDown();
    void hpAddDarkWepHit(int add);
    void plGaugeCalc();
    void plFeverCalc();
    void plFeverStart();
    void SpStat_data_clear();
    void plEquipDataSet();
    int get_PlId();
    void umaQuickStart();
    void umaQuickReStart();
    void umaQuickEnd();
    void setPlPadData();
    void set_eventMotionData(void *, void *, u8 *, u8 *, u8, u32);
    void get_plNullMove(f32 *, f32 *);
    void dmLandEffSet();
    void plEquip_Proc();
    void plEventFlagOn();
    int getPlPadStatUma(u32 *);
    virtual void Dm_ck();
    void fly_dm_moveY_set();
    int ckInvincible();
    void invincibleMove();
    f32 calcDefencePower();
    void resetWepMove();
    int motFramePassCheck(f32);
    void superComboStartCheck();
    int spCheck();
    int spDown(u32);
    int spDownCk(u32);
    int ck_ryuhaStart(u8);
    int ck_ryuhaStartSub(u8);
    int spAdd(int);
    int spSub(int, u8);
    void hpAdd(int);
    void hpSub(int);
    void setSuperComboEnv();
    void resetSuperComboEnv();
    void setAttackHitEm(cEnemy *);
    void setDamageEff();
    void setWepZanzouEff(u8);
    void setWepAtkSe(u32);
    f32 Ang_mult_late(f32, f32, f32);
    void resetEvtCam();
    void setCamParam(f32, f32, f32, f32, f32);
    void getItem(u8);
    void setWarpPos(f32, f32, f32, MTX, MTX);
    int ck_PlFlag(u32);
    void set_plAtkWork(ATK_CK_WORK *, f32, CPL_ATK_TYPE, int, u8);
    int plAtkCk(ATK_CK_WORK *, f32 *, f32 *);
    void pl_AttackCk(ATK_CK_WORK *, f32, f32 *, f32 *, CPL_ATK_TYPE, int, u8);
    int getAtkKind();
    int getAtkKindSub(CPL_ATK_TYPE, int);
    int getAtkAttr();
    int getAtkAttrSub(CPL_ATK_TYPE);
    int getAtkFlag();
    int getAtkFlagSub(CPL_ATK_TYPE, int);
    void calcAttackAttr(u8 *);
    void calcAttackAttrSub(u8 *, CPL_ATK_TYPE);
    f32 calcAttackPower(u8 *);
    f32 calcAttackPowerSub(u8 *, CPL_ATK_TYPE, int);
    void plSeReq3D(u8, u32, f32 *);
    void plSeReq2D(u8, u32, int, f32 *);
    int get_plSeBankNo(u8);
    int change_plEmSeCode(u8, u32);
    void seqSEChk();
    void getlAttackHitCode(s8, u32, u8, u32 *, u32 *);
    int getlAttackHitCodeOffset(s8, u32);
    void getl2AttackHitCode(s8, u32 *, u32 *);
    void getRyuhaHitCode(u8, s8, u32 *, u32 *);
    void getSpHitCode(s8, u32 *, u32 *);
    void setHitSe();
    void blur_set_KARI();
    void blur_move_KARI();
    void setSpComboLight(u8, int);
    void retSpComboLight(int);
    void padVibReq(u8, u32, u32, u32, u32, u32, u8 *);
    int ck_Moribund();
    void setlAtkStep();
    void pl_to_normal();
    void dm_to_normal();
    void addExp(int);
    void plResurrect();
    void plPiyoCk();
    void plDmCancelActionCk();
    void addComboCounter(u32 num, u32 kind, u32 basaraUp);
    void set_wepAtkAdj(ATTACK_POS_SCALE_TYPE);
    void set_SpStatData(_SPSTAT_DATA *);
    void set_SpStatData_1(u32, f32);
    void setNowAct(u32 no, EMPL_ACTION **tbl);
    void resetEmplActTblNo();
    void addEmplActTblNo();
    int getMyIfEnd(u16);
    int getMyIfElse(u16);
    int getEmplActTblNo();
    void eplAlgLoad();
    virtual void moveBasaraUpTimer();
    void plRevival();
    virtual void kageDispSet(u8);
    void plGamanClear();
    void plSpComboEndProc();
    void plRyuhaGaugeDown(u8);
    int get_ryuhaIdx(u8);
    int get_RyuhaBatton(u8);
    int ck_ComboTimerStop();
    u32 get_addComboCounter();
    void seqFootEffect(u32);
    void seqLandEffect(u32);
    void seqDownEffect(u32);
    void seqRotControl(u32);
    void seqCallCamVibe(u32);
    void seqAtkRBitChk(u32);
    void seqAtkLBitChk(u32);
    int seqCallAtkREffChk(u32);
    int seqCallAtkLEffChk(u32);
    int seqCallWepAtkSeChk(u32);
    int seqCallPlAtkVoiceChk(u32);
    int seqIsMotCancelableByAtk(u32);
    int seqIsMotCancelableByNorm(u32);
    int seqIsMotHighLankCancel(u32);
    int seqNoButtonChk(u32);
    void plFootEffSet(CPL_JNT_TBL, cEFF_SYSTEM::EFF_KIND, u8);
    void plFootSEReq(u32);
    void plSEGroundReq(u32);
    void moveXZ(VEC &, VEC &);
    void moveY();
    void moveY_jumpU();
    int moveY_jumpU_sub();
    void moveY_Ceil_proc(u32 *);
    void moveY_jumpD();
    int moveY_jumpD_sub();
    void moveY_ground();
    void moveY_ground_to_jumpD(f32);
    void moveY_noride_proc(u32 *);
    void setJump();
    virtual void plCk() {}
    int get_jntNo(CPL_JNT_TBL no) { return jntNo[no]; }
    int get_defaultWepNum() { return defaultWepNum; }
    cObj **get_pPlWep() { return &field_0xc84; }
    void resetAttackStep()
    {
        attackStep = 0;
        nowAttackType = CPL_ATK_TYPE_NONE;
        preAttackType = CPL_ATK_TYPE_NONE;
    }
    void setAttackType(CPL_ATK_TYPE attackType)
    {
        preAttackType = nowAttackType;
        nowAttackType = attackType;
    }
    int get_nowAttackType() { return nowAttackType; }
    int get_preAttackType() { return preAttackType; }
    int getAttackKind(CPL_ATK_TYPE type, u32 step) { return attackKind[type][step]; }
    int get_attackStep() { return attackStep; }
    void plPadInputClear()
    {
        field_0xcf8 = 0;
        field_0xcfc = 0;
        field_0xd00 = 0;
    }
    int get_comboTimer() { return comboTimer; }
    u32 get_nowComboCounter() { return comboCounter; }
    int get_preComboCounter() { return preComboCounter; }
    u32 get_nowEmDieCounter() { return emDieCounter; }
    u32 get_preEmDieCounter() { return preEmDieCounter; }
    void add_EmDieCounter() { addEmDieCounter++; }
    int get_AddEmDieCounter() { return addEmDieCounter; }
    int get_nowGetItemNum() { return nowGetItemNum; }
    int get_preGetItemNum() { return field_0x1548; }
    void add_GetItemNum() { field_0x154c++; }
    int get_nowGetItemRareNum() { return nowGetItemRareNum; }
    int get_preGetItemRareNum() { return field_0x1554; }
    void add_GetItemRareNum() { field_0x1558++; }
    int get_Exp() { return exp; }
    void addSPComboCounter(u32 a) { field_0x1534 += a; }
    int get_addSPComboCounter() { return field_0x1534; }
    void addSuperComboGauge(u32 a) { field_0x155c += a; }
    int get_superComboGauge() { return superComboGauge; }
    int get_oldSuperComboGauge() { return oldSuperComboGauge; }
    int get_maxSuperComboGauge() { return maxSuperComboGauge; }
    int get_superComboGaugeStock() { return superComboGaugeStock; }
    int get_preSuperComboGaugeStock() { return field_0x1578; }
    int get_maxSuperComboGaugeStock() { return maxSuperComboGaugeStock; }
    f32 get_atkBasePower() { return atkBasePower; }
    f32 get_atkBasePowerRate() { return atkBasePowerRate; }
    f32 get_atkWepPower() { return atkWepPower; }
    u16 get_motStopTimer() { return motStopTimer; }
    void set_motStopTimer(u32 a) { motStopTimer = a; }
    f32 getHpRate() { return (f32)hp / (f32)initHp; }
    f32 *get_attackHitEmData() { return attackHitEmData; }
    int get_paramSkillFlg() { return field_0x15c0; }
    /* The chosen one of the two styles, or the other one. */
    u8 get_ryuhaNo(int now)
    {
        if (now == 1)
            return ryuhaNo[ryuhaSel];
        return ryuhaNo[(s8)(ryuhaSel ^ 1)];
    }
    u8 get_preRyuhaNo() { return ryuhaNo[preRyuhaIdx]; }
    u8 get_ryuhaNoIdx(u8 no) { return ryuhaNo[no]; }
    u8 get_ryuhaNum() { return ryuhaNum; }
    int isRyuhaNow() { return plStatus & 0x8000; }
    int isRyuhaPre() { return field_0x7b4 & 0x8000; }
    int isSpCombo()
    {
        if ((plFlag & PLFLG_SP_COMBO) || (plStatus & PL_STATUS_SP_COMBO))
            return 1;
        return 0;
    }
    u8 get_useryuhaIdx() { return useryuhaIdx; }
    u8 get_lastRyuhaNo() { return ryuhaNo[useryuhaIdx]; }
    void set_plBankNo(u32 a) { plBankNo = a; }
    void set_ryuha0BankNo(u32 a) { ryuhaBankNo[0] = a; }
    void set_ryuha1BankNo(u32 a) { ryuhaBankNo[1] = a; }
    void set_wepBankNo(u32 a) { wepBankNo = a; }
    void set_plEmBankNo(u32 a) { plEmBankNo = a; }
    void set_plCoreBankNo(u32 a) { plCoreBankNo = a; }
    void set_plplComBankNo(u32 a) { plplComBankNo = a; }
    void set_plemComBankNo(u32 a) { plemComBankNo = a; }
    u32 get_plBankNo() { return plBankNo; }
    u32 get_ryuha0BankNo() { return ryuhaBankNo[0]; }
    u32 get_ryuha1BankNo() { return ryuhaBankNo[1]; }
    u32 get_wepBankNo() { return wepBankNo; }
    u32 get_plEmBankNo() { return plEmBankNo; }
    u32 get_useryuhaBankNo() { return ryuhaBankNo[useryuhaIdx]; }
    u32 get_plCoreBankNo() { return plCoreBankNo; }
    u32 get_plplComBankNo() { return plplComBankNo; }
    u32 get_plemComBankNo() { return plemComBankNo; }
    u32 get_ryuhaBankNo2(u8 no)
    {
        for (u16 i = 0; i < RYUHA_MAX; i++) {
            if (no == ryuhaNo[i])
                return ryuhaBankNo[i];
        }
        return 0xFFFFFFFF;
    }
    bool ck_StatExpAdd()
    {
        if (plFlag & PLFLG_EXP_ADD)
            return true;
        return false;
    }
    int get_plEventFileCode() { return field_0x1650; }
    f32 get_kabe_r() { return kabe_r; }
    f32 get_atari_r() { return atari_r; }
    void set_WepKind(u8 a) { wepKind = a; }
    void set_WepLevel(u8 a) { wepLevel = a; }
    u8 get_WepKind() { return wepKind; }
    u8 get_WepLevel() { return wepLevel; }
    void set_PlKind(u16 a) { plKind = a; }
    u16 get_PlKind() { return plKind; }
    u8 getPlPowerType() { return field_0xcb7; }
    virtual void evtReturn()
    {
        rno0 = 1;
        rno1 = 0;
        rno2 = 0;
    }
    virtual void evtStart()
    {
        rno2 = 0;
        rno1 = 64;
    }
    virtual void seqEffCallAll(u32 seq)
    {
        seqFootEffect(seq);
        seqLandEffect(seq);
        seqDownEffect(seq);
    }
    virtual int Pl_Keyck_run();
    virtual int Pl_Keyck_jumpU();
    virtual int Pl_Keyck_jumpD();
    virtual int getPl_Keyck_kaihi();
    virtual void pl_kaihi_move();
    virtual int Pl_Keyck_down_kaihi();
    virtual void checkPadChangeAction(u32 *);
    virtual void setDefaultWepAttack(u8);
    virtual int getPlPadStat(u32 *);
    virtual void parts_rot_proc();
    virtual void r1_wait(); /* return type ? */
    virtual void r1_run();
    virtual void r1_guardLoop(); /* return type ? */
    virtual void r1_guarding(); /* return type ? */
    virtual void r1_guarding_end_ck();
    virtual void r1_guard_hajiki(); /* return type ? */
    virtual void r1_atk_hajikare(); /* return type ? */
    virtual void r1_jumpReady(); /* return type ? */
    virtual void r1_jumpU();
    virtual void r1_jumpD(); /* return type ? */
    virtual void r1_jumpLand(); /* return type ? */
    virtual void r1_kaihi(); /* return type ? */
    virtual void r1_down_kaihi(); /* return type ? */
    virtual void r1_lAttack();
    virtual void r1_lAttackBack();
    virtual void r1_Attack_ryuha_jyunbi();
    virtual void r1_Attack_ryuha0(); /* return type ? */
    virtual void r1_Attack_ryuha1(); /* return type ? */
    virtual void r1_Attack_ryuha2(); /* return type ? */
    virtual void r1_Attack_ryuha3(); /* return type ? */
    virtual void r1_Attack_ryuha4(); /* return type ? */
    virtual void r1_Attack_ryuha5(); /* return type ? */
    virtual void r1_Attack_ryuha6(); /* return type ? */
    virtual void r1_Attack_ryuha7(); /* return type ? */
    virtual void r1_Attack_ryuha8(); /* return type ? */
    virtual void r1_Attack_ryuha9(); /* return type ? */
    virtual void r1_lAttackJump();
    virtual void r1_hAttackJump(); /* return type ? */
    virtual int r1_hAttackJump_sub();
    virtual void r1_lAttackKakku();
    virtual void r1_hAttackKakku();
    virtual void r1_spPrepare(); /* return type ? */
    virtual void r1_spCombo();
    virtual void r1_Hikiyose();
    virtual void r1_lDamage(); /* return type ? */
    virtual void r1_huttobiDamage();
    virtual void r1_DownDamage();
    virtual void r1_UtuDownDamage();
    virtual void r1_AoDownDamage();
    virtual void r1_utu_okiDamage(); /* return type ? */
    virtual void r1_ao_okiDamage(); /* return type ? */
    virtual void r1_piyo_Damage(); /* return type ? */
    virtual void r1_uki_ao_start_Damage();
    virtual void r1_uki_ao_loop_Damage();
    virtual void r1_uki_ao_kaiten_Damage();
    virtual void r1_kabe_dwon_Damage();
    virtual void r1_bound_Damage(); /* return type ? */
    virtual void r1_flyDamage(); /* return type ? */
    virtual void r1_flyBoundDamage();
    virtual void r1_sibireDamage(); /* return type ? */
    virtual void r1_Tame(); /* return type ? */
    virtual void r1_Die(); /* return type ? */
    virtual void r1_fly_Die(); /* return type ? */
    virtual void r1_l2Attack();
    virtual void r1_l2AttackBack();
    virtual void seqFreeChk(u32);
    u8 getPlAttr() { return field_0xcb6; }
    bool check_nowDamage() { return field_0x1625 != 0; }
    int get_eqAddExp() { return eqAddExp; }
    void setEmPlAtkTblNo(s8 no)
    {
        atkTblNo = no;
        setNowAct(0, atkTbl[no]);
    }
    virtual int get_wait_motNo() { return 0; }
    virtual int get_run_motNo() { return 1; }
    virtual int get_jumpU_motNo() { return 2; }
    virtual int get_jumpD_motNo() { return 3; }
    virtual int get_jumpLand_motNo() { return 4; }
    virtual int get_jumpU0_motNo() { return 5; }
    virtual int plJumpMotCk()
    {
        int ret = 1;
        if (motion.motion[MOTION_HALF_0].motionNo == 2 || motion.motion[MOTION_HALF_0].motionNo == 3)
            ret = 0;
        return ret;
    }
    virtual void jumpRateSet()
    {
        field_0x760[2] = field_0x760[1];
        field_0x760[0] = field_0x75c;
    }
    virtual void CreateWeapon() = 0;
    virtual int plPiyoGachaCk();
    virtual void plMoveJoyCk(); /* return type ? */
    virtual void plEquip_Shingen(); /* return type ? */
    virtual int plRyuhaOkCk(u8);
    virtual int set_lAttack(EMPL_ACTION *, int);
    virtual int set_RyuhaAttack(EMPL_ACTION *, u32);
    virtual int set_lJumpAttack(EMPL_ACTION *);
    virtual int set_hJumpAttack(EMPL_ACTION *);
    virtual int set_Move(EMPL_ACTION *);
    virtual int set_Guard(EMPL_ACTION *);
    virtual int set_Wait(EMPL_ACTION *);
    virtual int set_Ukagai(EMPL_ACTION *);
    virtual int set_Kaihi_L(EMPL_ACTION *);
    virtual int set_Kaihi_R(EMPL_ACTION *);
    virtual int set_Kaihi_M(EMPL_ACTION *);
    virtual int set_Kaihi_B(EMPL_ACTION *);
    virtual int set_Rnd_Ck(EMPL_ACTION *);
    virtual int set_Ang_Ck(EMPL_ACTION *);
    virtual int set_Dist_Ck(EMPL_ACTION *);
    virtual int set_Next_tbl(EMPL_ACTION *);
    virtual int set_Hp_Ck(EMPL_ACTION *);
    virtual int set_AtkHit_Ck(EMPL_ACTION *);
    virtual int set_IF(EMPL_ACTION *);
    virtual int set_Tame(EMPL_ACTION *);
    virtual void eplSubMove();

    u32 plStatus;                  /* 0x7B0: PL_STATUS */
    int field_0x7b4;               /* 0x7B4 */
    u32 plFlag;                    /* 0x7B8 */
    int field_0x7bc;               /* 0x7BC */
    int field_0x7c0;               /* 0x7C0 */
    int field_0x7c4;               /* 0x7C4 */
    int field_0x7c8;               /* 0x7C8 */
    void *field_0x7cc;             /* 0x7CC */
    u32 plBankNo;                /* 0x7D0 */
    u32 ryuhaBankNo[RYUHA_MAX];    /* 0x7D4: the sounds of the two styles */
    u32 wepBankNo;                 /* 0x7DC */
    u16 field_0x7e0;               /* 0x7E0 */
    u8 field_0x7e2[0x2];           /* 0x7E2 */
    u32 plCoreBankNo;              /* 0x7E4 */
    u32 plplComBankNo;             /* 0x7E8 */
    u32 plemComBankNo;             /* 0x7EC */
    u32 plEmBankNo;                /* 0x7F0 */
    _PLAYER_PARAM *field_0x7f4;    /* 0x7F4 */
    u16 field_0x7f8;               /* 0x7F8 ? */
    u16 field_0x7fa;               /* 0x7FA ? */
    u16 field_0x7fc;               /* 0x7FC ? */
    u16 field_0x7fe;               /* 0x7FE ? */
    _PLAYER_SKILL field_0x800;     /* 0x800 */
    u8 field_0xb7c[0xCC];          /* 0xB7C */
    _PLAYER_SKILL *plSkill;        /* 0xC48 ? */
    int field_0xc4c;               /* 0xC4C */
    int field_0xc50;               /* 0xC50 */
    u8 tokusyu_flag;               /* 0xC54 */
    s8 field_0xc55;                /* 0xC55 */
    s8 field_0xc56;                /* 0xC56 ? */
    u8 wepKind;                    /* 0xC57 */
    u8 wepLevel;                   /* 0xC58 */
    u8 field_0xc59[0x7];           /* 0xC59 */
    VEC field_0xc60;               /* 0xC60 ? */
    f32 field_0xc70;               /* 0xC70 */
    int field_0xc74;               /* 0xC74 ? */
    f32 field_0xc78;               /* 0xC78 */
    f32 field_0xc7c;               /* 0xC7C */
    int field_0xc80;               /* 0xC80 ? */
    cObj *field_0xc84;             /* 0xC84 */
    cObj *field_0xc88;             /* 0xC88 */
    cObj *field_0xc8c;             /* 0xC8C */
    cObj *field_0xc90;             /* 0xC90 */
    cObj *field_0xc94;             /* 0xC94 */
    cObj *field_0xc98;             /* 0xC98 */
    cObj *field_0xc9c;             /* 0xC9C */
    cObj *field_0xca0;             /* 0xCA0 */
    cObj *field_0xca4;             /* 0xCA4 */
    void *field_0xca8;             /* 0xCA8 ? */
    u8 ryuhaNo[RYUHA_MAX];         /* 0xCAC: the two styles it can use, RYUHA_NONE = none */
    s8 ryuhaSel;                   /* 0xCAE: which of them is chosen */
    u8 ryuhaNum;                   /* 0xCAF */
    s8 useryuhaIdx;                /* 0xCB0 ? */
    u8 field_0xcb1[0x1];           /* 0xCB1 */
    u16 field_0xcb2;               /* 0xCB2 */
    s8 preRyuhaIdx;                /* 0xCB4 */
    u8 field_0xcb5;                /* 0xCB5 ? */
    u8 field_0xcb6;                /* 0xCB6 */
    u8 field_0xcb7;                /* 0xCB7 */
    int exp;                       /* 0xCB8 */
    int defaultWepNum;             /* 0xCBC */
    int jntNo[13];                 /* 0xCC0: CPL_JNT_TBL: which part is the hand, the foot... */
    int nowAttackType;             /* 0xCF4 */
    int field_0xcf8;               /* 0xCF8 */
    int field_0xcfc;               /* 0xCFC */
    int field_0xd00;               /* 0xD00 */
    u16 field_0xd04;               /* 0xD04 */
    u16 field_0xd06;               /* 0xD06 */
    u16 field_0xd08;               /* 0xD08 ? */
    u16 field_0xd0a;               /* 0xD0A ? */
    int attackStep;                /* 0xD0C */
    int field_0xd10;               /* 0xD10 ? */
    int preAttackType;               /* 0xD14 */
    int attackKind[CPL_ATK_TYPE_MAX][8]; /* 0xD18: ATK_CK_WORK::ATK_KIND of each step */
    int field_0xf98;               /* 0xF98 */
    int field_0xf9c;               /* 0xF9C ? */
    int field_0xfa0;               /* 0xFA0 ? */
    int field_0xfa4;               /* 0xFA4 ? */
    int field_0xfa8;               /* 0xFA8 ? */
    int field_0xfac;               /* 0xFAC ? */
    int field_0xfb0;               /* 0xFB0 ? */
    int field_0xfb4;               /* 0xFB4 */
    u8 field_0xfb8[0x40];          /* 0xFB8 */
    int field_0xff8[8];            /* 0xFF8 */
    int field_0x1018;              /* 0x1018 */
    int field_0x101c;              /* 0x101C ? */
    u8 field_0x1020[0x18];         /* 0x1020 */
    int field_0x1038;              /* 0x1038 */
    int field_0x103c[7];           /* 0x103C */
    int field_0x1058;              /* 0x1058 */
    int field_0x105c;              /* 0x105C ? */
    u8 field_0x1060[0x18];         /* 0x1060 */
    int field_0x1078;              /* 0x1078 */
    int field_0x107c;              /* 0x107C ? */
    int field_0x1080;              /* 0x1080 ? */
    int field_0x1084;              /* 0x1084 ? */
    int field_0x1088;              /* 0x1088 ? */
    int field_0x108c;              /* 0x108C ? */
    int field_0x1090;              /* 0x1090 ? */
    int field_0x1094;              /* 0x1094 ? */
    int field_0x1098[40];          /* 0x1098 */
    int field_0x1138;              /* 0x1138 */
    int field_0x113c;              /* 0x113C */
    int field_0x1140;              /* 0x1140 */
    int field_0x1144;              /* 0x1144 */
    u8 field_0x1148[0x10];         /* 0x1148 */
    int field_0x1158[16];          /* 0x1158 ? */
    int field_0x1198[8];           /* 0x1198 ? */
    int field_0x11b8[24];          /* 0x11B8 */
    int field_0x1218;              /* 0x1218 ? */
    int field_0x121c;              /* 0x121C */
    int field_0x1220;              /* 0x1220 ? */
    u8 field_0x1224[48];           /* 0x1224 ?: 6 of 0x8 bytes, int first in each */
    u8 field_0x1254[0x4];          /* 0x1254 */
    int field_0x1258;              /* 0x1258 ? */
    int field_0x125c;              /* 0x125C ? */
    u8 field_0x1260[0x4];          /* 0x1260 */
    u8 field_0x1264[56];           /* 0x1264 ?: 7 of 0x8 bytes, int first in each */
    int field_0x129c;              /* 0x129C ? */
    u8 field_0x12a0[0x4];          /* 0x12A0 */
    u8 field_0x12a4[48];           /* 0x12A4 ?: 6 of 0x8 bytes, int first in each */
    u8 field_0x12d4[0x4];          /* 0x12D4 */
    int field_0x12d8;              /* 0x12D8 ? */
    int field_0x12dc;              /* 0x12DC ? */
    int field_0x12e0;              /* 0x12E0 ? */
    int field_0x12e4;              /* 0x12E4 ? */
    u8 field_0x12e8[0x4];          /* 0x12E8 */
    int field_0x12ec;              /* 0x12EC ? */
    u8 field_0x12f0[0x4];          /* 0x12F0 */
    int field_0x12f4;              /* 0x12F4 ? */
    u8 field_0x12f8[0x20];         /* 0x12F8 */
    int field_0x1318;              /* 0x1318 ? */
    int field_0x131c;              /* 0x131C ? */
    int field_0x1320;              /* 0x1320 ? */
    int field_0x1324;              /* 0x1324 ? */
    int field_0x1328;              /* 0x1328 ? */
    int field_0x132c;              /* 0x132C ? */
    u8 field_0x1330[0x168];        /* 0x1330 */
    int field_0x1498;              /* 0x1498 */
    int field_0x149c;              /* 0x149C ? */
    int field_0x14a0;              /* 0x14A0 ? */
    int field_0x14a4;              /* 0x14A4 ? */
    u8 field_0x14a8[0x18];         /* 0x14A8 */
    VEC field_0x14c0;              /* 0x14C0 ? */
    f32 field_0x14d0;              /* 0x14D0 */
    int field_0x14d4;              /* 0x14D4 ? */
    u8 field_0x14d8[0x2];          /* 0x14D8 */
    u16 field_0x14da;              /* 0x14DA ? */
    int field_0x14dc;              /* 0x14DC ? */
    u8 field_0x14e0;               /* 0x14E0 ? */
    u8 field_0x14e1;               /* 0x14E1 ? */
    u8 field_0x14e2;               /* 0x14E2 ? */
    u8 field_0x14e3[0x41];         /* 0x14E3 */
    u32 comboCounter;              /* 0x1524 */
    int preComboCounter;              /* 0x1528 */
    int comboTimer;                /* 0x152C */
    int field_0x1530;              /* 0x1530 */
    int field_0x1534;              /* 0x1534 */
    u32 emDieCounter;              /* 0x1538: how many enemies the player has beaten */
    u32 preEmDieCounter;           /* 0x153C: the same in the last frame */
    int addEmDieCounter;           /* 0x1540 */
    int nowGetItemNum;             /* 0x1544 */
    int field_0x1548;              /* 0x1548 */
    int field_0x154c;              /* 0x154C */
    int nowGetItemRareNum;         /* 0x1550 */
    int field_0x1554;              /* 0x1554 */
    int field_0x1558;              /* 0x1558 */
    int field_0x155c;              /* 0x155C */
    int field_0x1560;              /* 0x1560 */
    int superComboGauge;           /* 0x1564 */
    int oldSuperComboGauge;        /* 0x1568 */
    int maxSuperComboGauge;        /* 0x156C */
    int maxSuperComboGaugeStock;   /* 0x1570 */
    int superComboGaugeStock;      /* 0x1574 */
    int field_0x1578;              /* 0x1578 */
    f32 field_0x157c;              /* 0x157C */
    int field_0x1580;              /* 0x1580 */
    int field_0x1584;              /* 0x1584 */
    u8 field_0x1588[0x8];          /* 0x1588 */
    VEC attackHitEmData;           /* 0x1590 ? */
    f32 field_0x15a0;              /* 0x15A0 */
    f32 atari_r;                   /* 0x15A4 */
    f32 kabe_r;                    /* 0x15A8 */
    f32 atkBasePower;              /* 0x15AC */
    f32 atkWepPower;               /* 0x15B0 */
    f32 field_0x15b4;              /* 0x15B4 */
    f32 field_0x15b8;              /* 0x15B8 */
    f32 field_0x15bc;              /* 0x15BC ? */
    int field_0x15c0;              /* 0x15C0 */
    int field_0x15c4;              /* 0x15C4 */
    f32 field_0x15c8;              /* 0x15C8 */
    f32 atkBasePowerRate;          /* 0x15CC */
    f32 field_0x15d0;              /* 0x15D0 */
    f32 field_0x15d4;              /* 0x15D4 ? */
    f32 field_0x15d8;              /* 0x15D8 ? */
    f32 field_0x15dc;              /* 0x15DC ? */
    f32 field_0x15e0;              /* 0x15E0 ? */
    f32 field_0x15e4;              /* 0x15E4 ? */
    int field_0x15e8;              /* 0x15E8 */
    int field_0x15ec;              /* 0x15EC */
    u8 field_0x15f0;               /* 0x15F0 */
    u8 field_0x15f1;               /* 0x15F1 */
    u16 plKind;                    /* 0x15F2 ? */
    u8 field_0x15f4[0xC];          /* 0x15F4 */
    f32 field_0x1600;              /* 0x1600 */
    u8 field_0x1604[0xC];          /* 0x1604 */
    VEC field_0x1610;              /* 0x1610 ? */
    int field_0x1620;              /* 0x1620 */
    s8 field_0x1624;               /* 0x1624 ? */
    s8 field_0x1625;               /* 0x1625 */
    u16 field_0x1626;              /* 0x1626 ? */
    u16 field_0x1628;              /* 0x1628 ? */
    u16 field_0x162a;              /* 0x162A ? */
    f32 field_0x162c;              /* 0x162C */
    f32 field_0x1630;              /* 0x1630 */
    f32 field_0x1634;              /* 0x1634 */
    f32 field_0x1638;              /* 0x1638 */
    f32 field_0x163c;              /* 0x163C */
    int field_0x1640;              /* 0x1640 */
    int field_0x1644;              /* 0x1644 */
    int field_0x1648;              /* 0x1648 */
    int field_0x164c;              /* 0x164C */
    int field_0x1650;              /* 0x1650 */
    u8 field_0x1654[8];            /* 0x1654 */
    u8 field_0x165c[8];            /* 0x165C */
    u8 field_0x1664;               /* 0x1664 */
    u8 field_0x1665[0x3];          /* 0x1665 */
    u8 field_0x1668;               /* 0x1668 */
    s8 field_0x1669;               /* 0x1669 ? */
    u16 field_0x166a;              /* 0x166A ? */
    u16 field_0x166c;              /* 0x166C */
    u16 field_0x166e;              /* 0x166E */
    u8 field_0x1670;               /* 0x1670 */
    u8 field_0x1671;               /* 0x1671 ? */
    u8 field_0x1672[0x2];          /* 0x1672 */
    int field_0x1674;              /* 0x1674 */
    u16 emplActTblNo;              /* 0x1678 */
    u8 field_0x167a;               /* 0x167A */
    u8 field_0x167b;               /* 0x167B */
    u16 field_0x167c;              /* 0x167C */
    u16 field_0x167e;              /* 0x167E ? */
    s16 field_0x1680;              /* 0x1680 ? */
    u16 field_0x1682;              /* 0x1682 */
    s16 field_0x1684;              /* 0x1684 ? */
    s8 atkTblNo;                   /* 0x1686: which list of attacks it uses */
    s8 field_0x1687;               /* 0x1687 ? */
    u16 field_0x1688;              /* 0x1688 */
    u16 field_0x168a;              /* 0x168A */
    EMPL_ACTION **atkTbl[4];       /* 0x168C GUESS: how many there are */
    EMPL_ACTION **field_0x169c[2]; /* 0x169C ? */
    EMPL_ACTION **field_0x16a4[2]; /* 0x16A4 ? */
    EMPL_ACTION *field_0x16ac;     /* 0x16AC */
    int eqAddExp;                  /* 0x16B0 */
    f32 field_0x16b4;              /* 0x16B4 */
    f32 field_0x16b8;              /* 0x16B8 */
    int field_0x16bc;              /* 0x16BC */
    int field_0x16c0;              /* 0x16C0 */
    int field_0x16c4;              /* 0x16C4 */
    f32 field_0x16c8;              /* 0x16C8 */
    f32 field_0x16cc;              /* 0x16CC */
    f32 field_0x16d0;              /* 0x16D0 */
    int field_0x16d4;              /* 0x16D4 ? */
    int field_0x16d8;              /* 0x16D8 */
    f32 field_0x16dc;              /* 0x16DC */
    f32 field_0x16e0;              /* 0x16E0 */
    u8 field_0x16e4;               /* 0x16E4 */
    u8 field_0x16e5;               /* 0x16E5 ? */
    s8 field_0x16e6;               /* 0x16E6 ? */
    /* size 0x16F0 */
};

#endif
