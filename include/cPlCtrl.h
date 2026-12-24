#ifndef CPLCTRL_H
#define CPLCTRL_H

#include "cPl.h"

/* What the player wears (cPlCtrl::ckPlEquipBit). */
enum PL_EQUIP
{
    /* more damage to one kind of enemy (cEmBase::Pl_Item_Kouka) */
    PL_EQUIP_ANTI_SOLDIER = 1,
    PL_EQUIP_ANTI_2 = 2,
    PL_EQUIP_ANTI_22 = 3,
    PL_EQUIP_ANTI_6 = 4,
    PL_EQUIP_ANTI_19 = 5,
    PL_EQUIP_ANTI_20 = 6,
    PL_EQUIP_ANTI_24 = 7,
    PL_EQUIP_ANTI_NAME = 8,     /* those with a name */
    PL_EQUIP_COMBO_FRIEND = 21, /* GUESS: blows at friends count for the combo too */
    PL_EQUIP_BLOW_AWAY = 23,    /* GUESS: enemies fly three times as far */
    PL_EQUIP_OWN_BGM = 32,    /* GUESS: a music of its own, the room does not change it */
    PL_EQUIP_TIME_LIMIT = 44, /* GUESS: a battle against the clock */
    PL_EQUIP_START_MSG = 47,  /* GUESS: a message at the start tells of it */
    PL_EQUIP_GUARD_BREAK = 49 /* GUESS: the third blow at a guard breaks it */
};

/* The player of this battle, with weapon, items and experience. */
class cPlCtrl
{
public:
    void addExpEvent(int exp);
    int ckPlEquipBit(u32 no);
    /* How much the equipment adds to life, attack or defence. */
    int get_PlEquipUpData(s8 kind, u8 no);

    u8 field_0x00[0xB8];
    int specialMission; /* 0xB8 */
    u8 field_0xbc[0x40];
    cPl *pPl;           /* 0xFC */
};

extern cPlCtrl PlCtrl;

#endif
