#ifndef PLAYERFIXDATA_H
#define PLAYERFIXDATA_H

#include "types.h"

/* The files of a playable character. */
struct PLAYER_FIX_DATA
{
    u32 mdbNo; /* 0x00 */
    u32 t32No; /* 0x04 */
    u32 pkmNo; /* 0x08 */
    u32 pksNo; /* 0x0C */
    u32 field_0x10; /* 0x10: not used */
};

extern PLAYER_FIX_DATA PlayerFixData[22];   /* the player */
extern PLAYER_FIX_DATA EmPlayerFixData[22]; /* the same characters as enemies and allies */
extern u32 PlayerDLLFilecodeTbl[];   /* the module of each character */
extern u32 EmPlayerDLLFilecodeTbl[]; /* the module of each character as an enemy */
extern int PlayerArmyTbl[];    /* eArmyId of each character */

#endif
