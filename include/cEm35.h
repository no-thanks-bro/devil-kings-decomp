#ifndef CEM35_H
#define CEM35_H

#include "cEnemyHuman.h"
#include "cEmBase.h"
#include "main.h"

class cPl;

/* The horse. */
class cEm35 : public cEmBase
{
public:
    /* umaState: what the rider asks for */
    enum UMA_STATE
    {
        UMA_STATE_WAIT = 0x200,
        UMA_STATE_RUN = 0x400,
        UMA_STATE_ORI = 0x1000,      /* its rider gets off */
        UMA_STATE_STOP = 0x2000,
        UMA_STATE_RUN_START = 0x8000
    };

    virtual void em_hit_ck();
    virtual void Initialize();
    virtual void Release();
    virtual void r0_init();
    virtual void PartsWorldCalcCore();
    void setUmaKirihanasi();
    void setUmaNori(cPl *);
    void setUmaNoriquick(cPl *);
    void setUmaMove();
    void setUmaOriquick();
    void setUmaOri();
    /* Whether its rider is getting off or was thrown off. */
    int ckUmaOri();
    void setUmaSpAttack();
    void setUmaRyuhaAttackStart();
    void setUmaRyuhaAttack();
    u32 *getUmaState();
    void ang_mult_late(f32, f32, f32); /* return type ? */
    virtual void Main();
    virtual void r0_move();
    virtual void Dm_ck();
    void em35_r1_move_wait();
    void em35_r1_move_nori();
    void em35_r1_move_ori();
    void em35_r1_move_move();
    void em35_r1_move_stop();
    void em35_r1_move_dm();
    void em35_r1_move_huttobi();
    void em35_r1_move_long_taiki();
    void em35_r1_move_run_start();
    virtual void em_base_seq_move(u32);
    void setHitSe();
    cEm35() : field_0x874(NULL) {}
    virtual ~cEm35() {}

    int dispOff;         /* 0x870: GUESS: its rider was taken out of the picture; nothing reads it */
    cPl *field_0x874;    /* 0x874 */
    int umaState;        /* 0x878: UMA_STATE */
    int field_0x87c;     /* 0x87C */
    f32 field_0x880;     /* 0x880 */
    f32 field_0x884;     /* 0x884 */
    u8 field_0x888;      /* 0x888 */
    u8 field_0x889;      /* 0x889 */
    s8 field_0x88a;      /* 0x88A ? */
    u8 field_0x88b;      /* 0x88B */
    f32 field_0x88c;     /* 0x88C */
    u8 field_0x890;      /* 0x890 */
    u8 field_0x891[0xF]; /* 0x891 */
    /* size 0x8A0 */
};

#endif
