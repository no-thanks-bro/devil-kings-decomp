#ifndef CEMBASE_H
#define CEMBASE_H

#include "types.h"
#include "Damage.h"
#include "cEnemyHuman.h"
#include "main.h"

class cEmWep;
class cEnemy;

class cEmBase : public cEnemyHuman
{
public:
    virtual void Main();
    virtual void Release();
    void em_base_initialize();
    void em_base_init();
    void em_base_wep_init();
    int em_check_WepType_SE();
    virtual void r0_move();
    int busyouCk(u32);
    void piyo_stop();
    int guard_move();
    virtual void Dm_ck();
    void Pl_Item_Kouka(int &);
    int set_moveXZ_jumping(f32 *, f32 *);
    void set_moveXZ_jumping_Direct(f32 *, f32 *);
    void moveXZ_jumping();
    void moveY_jumpU();
    int moveY_jumpU_sub();
    int moveY_jumpD_sub();
    void em_moveY_noride_proc(u32 *);
    void em_pos_setY();
    f32 getPosY_2(u32, f32 *);
    virtual void kageDispSet(u8);
    void hit_se_call();
    void em_atk_eff_call();
    int atari_Check(f32 *, f32 *, f32 &);
    void em_r1_dm_hinotama_eff_ctrl();
    void deleteWepWork();
    int mot_no_ret_wait00();
    int mot_no_ret_wait01();
    int mot_no_ret_move();
    int mot_no_ret_ukagai_l();
    int mot_no_ret_ukagai_r();
    int mot_no_ret_g_wait();
    int mot_no_ret_g_hajiki_r();
    int mot_no_ret_g_hajiki_l();
    int mot_no_ret_g_hajikare();
    int mot_no_ret_atk_wait();
    int mot_no_ret_suwari_atk_wait();
    int mot_no_ret_atk_end();
    int mot_no_ret_dash_atk();
    int mot_no_ret_b_atk_1();
    int mot_no_ret_b_atk_2();
    int mot_no_ret_b_atk_3();
    int mot_no_ret_b_atk_4();
    int mot_no_ret_s_atk_1();
    int mot_no_ret_s_atk_2();
    int mot_no_ret_s_atk_3();
    int mot_no_ret_s_atk_4();
    f32 capVu0LengthABnotY(f32 *, f32 *);
    void call_GuardSE();
    void call_GuardVoice();
    void setKakare();
    virtual void motStopTimerMove();
    virtual void moveBasaraUpTimer();
    inline cEmBase(); /* inline, not written yet */
    virtual ~cEmBase() {}
    virtual void Initialize() = 0;
    virtual void r0_init() = 0;
    virtual void R0_die() {}
    virtual void R0_scenario() {}
    virtual void Guard_ck(); /* return type ? */
    virtual void sub_main();
    virtual void em_base_seq_move(u32); /* return type ? */
    virtual void evtReturn() { setRno01(1, 0); }
    virtual void check_Seq_Original(u32, u32) {}
    virtual void em_original() {}
    virtual void em_kage_set();
    virtual void em_kage_del();
    void setWep00Ptr(cEmWep *a) { wep00Ptr = a; }
    void setWep01Ptr(cEmWep *a) { wep01Ptr = (cEnemy *)a; }
    cEmWep *getWep00Ptr() { return wep00Ptr; }
    cEnemy *getWep01Ptr() { return wep01Ptr; }
    int *getEmBaseFlgDm() { return &emBaseFlgDm; }
    int *getEmBaseFlgDmOld() { return &emBaseFlgDmOld; }
    u8 get_act_flag() { return act_flag; }
    virtual void em_Tobi_Shot() {}
    virtual void moveY_jumpD();
    virtual void em_oba_hit_ck();
    virtual void em_hit_ck();
    virtual void em_r1_sub_battle_bk();
    inline void setKyoukouRtn(); /* inline, not written yet */
    virtual void setScrSetTimeMax(s16 a) { scrSetTimeMax = a; }
    s16 getScrSetTime() { return scrSetTime; }
    u8 get_shinobi_type() { return shinobi_type; }
    void set_em2_flag_On(u8 em2_flag_On) { em2_flag |= em2_flag_On; }
    inline void set_em2_flag_Off(u8); /* inline, not written yet */
    u8 get_em2_flag() { return em2_flag; }
    u8 get_DemonType() { return demonType; }
    void set_DemonType(u8 a) { demonType = a; }
    inline virtual void em_Yarare_set(); /* inline, not written yet, return type ? */
    virtual void em_r1_move_wait00();
    virtual void em_r1_move_wait01();
    virtual void em_r1_move_move();
    virtual void em_r1_move_move2();
    virtual void em_r1_move_ukagai_l();
    virtual void em_r1_move_ukagai_r();
    virtual void em_r1_move_guard(); /* return type ? */
    virtual void em_r1_move_nige();
    virtual void em_r1_move_side_step_l() { setRno01(1, 1); }
    virtual void em_atk_set(u16, u8, u8, u16, u16, u16);
    virtual void R0_damage_base(); /* return type ? */
    virtual void em_r1_dm_back(); /* return type ? */
    virtual void em_r1_dm_hikiyose(); /* return type ? */
    virtual void em_r1_dm_megumi(); /* return type ? */
    virtual void em_r1_dm_kusi(); /* return type ? */
    virtual void em_r1_dm_suitori(); /* return type ? */
    virtual void em_r1_dm_hikiyose2(); /* return type ? */
    virtual void em_r1_dm_yukidama();
    virtual void em_r1_dm_noke(); /* return type ? */
    virtual void em_r1_dm_noke_big(); /* return type ? */
    virtual void em_r1_dm_noke_big_yoroke(); /* return type ? */
    virtual void em_r1_dm_down(); /* return type ? */
    virtual void em_r1_dm_down_utu(); /* return type ? */
    virtual void em_r1_dm_down_utu_oki(); /* return type ? */
    virtual void em_r1_dm_down_ao(); /* return type ? */
    virtual void em_r1_dm_down_ao_oki(); /* return type ? */
    virtual void em_r1_dm_huttobi();
    virtual void em_r1_dm_huttobi_s();
    virtual void em_r1_dm_kaiten_huttobi();
    virtual void em_r1_dm_piyo(); /* return type ? */
    virtual void em_r1_dm_tatakituke(); /* return type ? */
    virtual void em_r1_dm_kabe_down(); /* return type ? */
    virtual void em_r1_dm_hajiki_l();
    virtual void em_r1_dm_hajiki_r();
    virtual void em_r1_dm_hajikare(); /* return type ? */
    virtual void em_r1_dm_uki_utu_start(); /* return type ? */
    virtual void em_r1_dm_uki_ao_start(); /* return type ? */
    virtual void em_r1_dm_uki_ao_loop(); /* return type ? */
    virtual void em_r1_dm_uki_utu_loop(); /* return type ? */
    virtual void em_r1_dm_uki_ao_loop_kaiten(); /* return type ? */
    virtual void em_r1_dm_hiza_tuki_start(); /* return type ? */
    virtual void em_r1_dm_hiza_tuki_end(); /* return type ? */
    virtual void em_r1_dm_siri_moti_start(); /* return type ? */
    virtual void em_r1_dm_siri_moti_end(); /* return type ? */
    virtual void em_r1_move_b_atk01() { setRno01(1, 1); }
    virtual void em_r1_move_b_atk02() { setRno01(1, 1); }
    virtual void em_r1_move_b_atk03() { setRno01(1, 1); }
    virtual void em_r1_move_b_atk04() { setRno01(1, 1); }
    virtual void em_r1_move_s_atk01() { setRno01(1, 1); }
    virtual void em_r1_move_s_atk02() { setRno01(1, 1); }
    virtual void em_r1_move_s_atk03() { setRno01(1, 1); }
    virtual void em_r1_move_s_atk04() { setRno01(1, 1); }
    virtual void em_r1_move_atk_dash() { setRno01(1, 1); }
    virtual void em_r1_move_jump_up();
    virtual void em_r1_move_jump_top();
    virtual void em_r1_move_jump_down(); /* return type ? */
    virtual void em_r1_move_jump_ground(); /* return type ? */
    virtual void em_r1_move_jump_atk_up() { setRno01(1, 1); }
    virtual void em_r1_move_jump_atk_down() { setRno01(1, 1); }
    virtual void em_r1_move_jump_atk_ground() { setRno01(1, 1); }

    u16 field_0x7b0;         /* 0x7B0 ? */
    u16 field_0x7b2;         /* 0x7B2 ? */
    u16 field_0x7b4;         /* 0x7B4 ? */
    s16 field_0x7b6;         /* 0x7B6 ? */
    f32 field_0x7b8;         /* 0x7B8 */
    int field_0x7bc;         /* 0x7BC */
    int field_0x7c0;         /* 0x7C0 ? */
    u8 shinobi_type;         /* 0x7C4 */
    u8 em2_flag;             /* 0x7C5 */
    u8 field_0x7c6[0x2];     /* 0x7C6 */
    u8 act_flag;             /* 0x7C8 */
    u8 demonType;            /* 0x7C9 */
    u8 field_0x7ca[0x2];     /* 0x7CA */
    cEmWep *wep00Ptr;        /* 0x7CC */
    cEnemy *wep01Ptr;        /* 0x7D0 */
    u16 field_0x7d4;         /* 0x7D4 ? */
    u16 field_0x7d6;         /* 0x7D6 */
    u16 field_0x7d8;         /* 0x7D8 */
    s16 field_0x7da;         /* 0x7DA ? */
    int emBaseFlgDm;         /* 0x7DC */
    int emBaseFlgDmOld;      /* 0x7E0 */
    f32 field_0x7e4;         /* 0x7E4 */
    f32 field_0x7e8;         /* 0x7E8 */
    f32 field_0x7ec;         /* 0x7EC */
    u16 field_0x7f0;         /* 0x7F0 ? */
    u8 field_0x7f2[0x2];     /* 0x7F2 */
    int field_0x7f4;         /* 0x7F4 */
    s16 scrSetTime;          /* 0x7F8 ? */
    s16 scrSetTimeMax;       /* 0x7FA ? */
    f32 field_0x7fc;         /* 0x7FC */
    ATK_CK_WORK field_0x800; /* 0x800 */
    int field_0x838;         /* 0x838 ? */
    f32 field_0x83c;         /* 0x83C */
    f32 field_0x840;         /* 0x840 */
    u8 field_0x844;          /* 0x844 */
    u8 field_0x845;          /* 0x845 */
    u8 field_0x846;          /* 0x846 */
    u8 field_0x847;          /* 0x847 */
    u8 field_0x848[0x8];     /* 0x848 */
    f32 field_0x850;         /* 0x850 */
    u8 field_0x854[0xC];     /* 0x854 */
    int field_0x860;         /* 0x860 */
    u8 field_0x864[0xC];     /* 0x864 */
    /* size 0x870 or more */
};

extern u8 em_scale_tbl[0x90]; /* 0x2A8FA0 ? */

#endif
