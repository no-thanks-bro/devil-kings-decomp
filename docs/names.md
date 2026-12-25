# Japanese words in the names

The names of the functions and of many classes are the game's own, and many of them are Japanese. The names of members and constants follow them.
Some words are cut short or have two spellings.

| word | meaning | example |
| --- | --- | --- |
| `ame` | rain | `MOVE_AME` |
| `ao` (aomuke), `utu` (utsubuse) | lying on the back, on the face | `R1_DM_DOWN_AO` |
| `ashi` | foot, leg | `SEQ_ASHI_1` |
| `atari` | a hit; also the walls and the ground that bodies and lines hit | `atari_r` |
| `bakuhatu` | explosion | `EFF_BAKUHATU` |
| `basara` | here the super combo and what fills its gauge | `basaraUpTime` |
| `buka` | the men of a general | `setBukaAtk` |
| `bunshin` | a double of a character | `EFF_BUNSHIN` |
| `busyou` | general | `EM_TYPE_BUSYOU` |
| `denjin` | the ball of lightning | `Denjin_move` |
| `denrei` | messenger | `EM_TYPE_DENREI` |
| `doku` | poison | `BOMB_DOKU` |
| `engun`, `zouen` | reinforcements | `FLAG_ENGUN` |
| `gaman` | withstanding a hit without flinching | `gamanMax` |
| `hadou`, `hadouken` | a beam, a wave of force that is shot | `Hadouken_move` |
| `hajiki`, `hajikare` | parrying, deflecting an attack; the own attack is deflected | `r1_guard_hajiki` |
| `hikiyose` | pulling somebody in | `r1_Hikiyose` |
| `hinotama` | ball of fire | `EFF_COM_HINOTAMA` |
| `hiza_tuki` | falling to one's knees | `R1_DM_HIZA_TUKI_START` |
| `honjin` | headquarters | `FLAG_HONJIN` |
| `hozon` | keeping, storing | `geneHozon` |
| `huttobi`, `buttobi` | being knocked away | `r1_huttobiDamage` |
| `iwa` | rock | `Iwa_move` |
| `kabe` | wall | `kabe_r` |
| `kage` | shadow | `kageDispSet` |
| `kaihi` | dodging | `r1_kaihi` |
| `kaiten` | turning around, spinning | `R1_DM_KAITEN_HUTTOBI` |
| `kakku` | gliding | `r1_Kakku` |
| `kama` | sickle, scythe | `R1_KAMA_DASHI` |
| `kawarimi` | the ninja's trick: a wooden log takes the hit in his place | `check_Kawarimi` |
| `kiba` | cavalry | `EM_TYPE_KIBA` |
| `kyoukou` | panic | `setKyoukou` |
| `megumi` | blessing; here a touch that kills a common soldier at once | `ATK_KIND_MEGUMI` |
| `mikata`, `teki` | the own side, the enemy | `ckMikataBusyou` |
| `moji` | letter, text | `Moji_init` |
| `muki` | direction | `Muki_ck_y` |
| `nige` | running away | `R1_NIGE` |
| `noke` | staggering from a hit | `R1_DM_NOKE` |
| `noriori`, `nori`, `ori` | mounting and dismounting a horse | `PLFLG_UMA_NORIORI` |
| `nukarumi` | mud | `nukarumi_tbl` |
| `oba` | the cylinders by which bodies push each other | `cOba` |
| `oki` | getting up | `r1_ao_okiDamage` |
| `omikuji` | a lot that is drawn: it decides the real difficulty when the extra one is chosen | `omikujiType` |
| `oti` | falling down | `FLAG_UMA_OTI` |
| `oya` | parent | `oyaPtr` |
| `piyo` | stunned | `r1_piyo_Damage` |
| `renda` | hitting a button again and again | `rendaCount` |
| `roku` | six: the six swords of `cPl01` | `MOT_ROKU_RENDA` |
| `ryuha` | school of fighting: the special attacks of a character, from 0 to 9 | `r1_Attack_ryuha0` |
| `saya` | sheath | `WEP_SAYA` |
| `senko` | flash of light | `Senko_move` |
| `shinobi` | ninja | `EM_TYPE_SHINOBI` |
| `singun` | setting out, marching | `MSG_SINGUN_KAISI` |
| `siri_moti` | falling on one's bottom | `R1_DM_SIRI_MOTI_START` |
| `suisya` | water wheel | `SuisyaMove` |
| `suitori` | draining the health | `R1_DM_SUITORI` |
| `syosoku` | speed at the start | `set_Syosoku` |
| `taiho` | cannon; here its ball | `Taiho_move` |
| `taiki` | waiting, staying in one place | `MOVE_TAIKI` |
| `tama` | bullet, ball: a projectile | `EM_ID_TAMA_IWA` |
| `tame` | holding a button to charge up | `r1_Tame` |
| `teppou`, `yumi` | gun, bow | `EM_TYPE_TEPPOU` |
| `tobi` | projectile | `cTobiBase` |
| `tokusyu` | special: a movement that replaces the normal one | `tokusyuMove` |
| `tosshin` | charging at somebody | `EM_TYPE_TOSSHIN` |
| `toujou` | somebody appears | `cEv009_MASA_TOUJOU_00` |
| `ukagai` | circling around somebody, waiting for a chance | `R1_UKAGAI_L` |
| `uki` | floating: launched into the air by a hit | `R1_DM_UKI_AO_START` |
| `uma` | horse | `r1_umaRide` |
| `waku` | frame around something | `set_Prof_Waku` |
| `ya` | here the arrows of a list | `Ya_On` |
| `yarare` | being hit; the places of a body where it can be hit | `cYarare` |
| `yoroke` | reeling | `MOT_DM_YOROKE_LOOP` |
| `yukidama` | snowball | `setYukidama` |
| `zako` | common soldier | `CopyEm_Zako` |
| `zanzou` | afterimage: the trail of a weapon | `setWepZanzouEff` |

## Abbreviations

| short | meaning | example |
| --- | --- | --- |
| `appr`, `disa` | somebody appears, disappears | `FLAG_APPR_SHINGEN` |
| `atk`, `dm` | attack; damage, being hit | `atkPower`, `Dm_ck` |
| `ck` | check | `Dm_ck` |
| `eff`, `se` | effect; sound effect | `setDamageEff`, `plSeReq3D` |
| `em`, `pl`, `wep` | enemy (often every character except the player); player; weapon | `cEmBase`, `cPl`, `cPlWep` |
| `empl`, `epl` | a playable character controlled by the AI | `check_EmPl` |
| `evt` | scripted event | `cREvt` |
| `gene` | generator: a place where enemies appear | `cSetGene` |
| `jnt` | joint | `get_jntNo` |
| `mot`, `seq` | motion; its sequence | `PL_MOT_WAIT`, `PL_SEQ_VOICE` |
| `rno` | the numbers of a state, see [game.md](game.md) | `rno0` |
| `sp` | super combo | `r1_spCombo` |
