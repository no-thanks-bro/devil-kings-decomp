# How the game works

A guide to the parts of the source that belong together. The details are at the classes and functions themselves; Japanese words such as `ryuha` are in [names.md](names.md).

## Characters, enemies, weapons

- `cParts` <- `cObj` <- `cObjMove` <- `cEnemy` (`A <- B`: B is derived from A): everything that moves in a battle. From `cEnemy` come the weapons `cPlWep` and `cEmWep`,
  the projectiles `cTobiBase`, and `cEnemyHuman`; from `cEnemyHuman` come `cPl`, a playable character with its 21 classes `cPl00` to `cPl20`, and `cEmBase`, a soldier.
  `cEmCtrl` holds all of them; `cEmCtrl::CreateEm` makes one from its number (`eEmId`).
- The number of a character (`LORD_...` in `cGame.h`) is the number in the name of its class. The names there are the Japanese ones; the texts of this version have
  others, for example Frost for Kenshin and Zaan for Shimadsu. `cPl16` to `cPl20` are Orwik (Houjo), Kahz (Mouri), Irdene (Tokugawa), Arslan (Chosogabe) and Muri (Imagawa).
- `cEPlNN` is the same character as an enemy or an ally, controlled by the AI. Its module contains the same `cPlNN` and the same weapons. The AI follows lists of actions
  (`EMPL_ACTION` in `cPlMain.h`) from a file of the character (`cPl::eplAlgLoad`); `EMPL_ACT_IF`, `EMPL_ACT_ELSE` and `EMPL_ACT_ENDIF` are entries of such a list.
- The soldiers inherit from each other: `cEmBase` <- `cEm08` <- `cEm06` <- `cEm16` <- `cEm02` <- `cEm20` <- `cEm17`; `cEm18`, `cEm24`, `cEm25`, `cEm26` and `cEm35` come straight from
  `cEmBase`. A class can stand for several types: `emType` (`EM_TYPE`) decides.

### A state in four numbers

`rno0` to `rno3` say what a character does:

- `rno0`: the main state: starting or moving (`PL_RNO0_...`, `R0_...`). A soldier that is hit has a main state of its own (`R0_DAMAGE`); for a player this is a value of `rno1`.
- `rno1`: the action, for example waiting, a jump, an attack (`PL_RNO1_...`, `R1_...`). Each has a function of its own (`r1_...`, `em_r1_...`).
- `rno2`: the part of the action. Most parts come in pairs: the first starts a motion and falls through to the second, which runs every frame until the motion ends.
- `rno3`: a further number, which hardly any class uses.

A new action begins with `setRno12(action, 0)` or `setRno01()`. The flags `plStatus`, `dmStatus` and `emBaseFlg2` are cleared in every frame before the action runs,
`emBaseFlgDm` in every frame of `R0_DAMAGE`: the action sets them again each time.

### Attacks of a player

`nowAttackType` (`CPL_ATK_TYPE_...`) is the running attack, `attackStep` its step. Power, reaction of the enemy and sounds are looked up by these two.

- **Light attack** (`r1_lAttack`): a combo of up to eight attacks with the attack button. Each has two motions, the attack and the recovery (`r1_lAttackBack`), in which the next one can follow.
- **Second attack** (`r1_l2Attack`): the second attack button on the ground. Twelve characters have one of their own; for the others nothing happens.
- **In the air** the attack button starts another light attack (`r1_lAttackJump`), the second button the **heavy attack** (`r1_hAttackJump`), which goes down to the ground.
- **Special attacks** (`ryuha`, `r1_Attack_ryuha0` to `9`): `cPl00` to `cPl15` have 0 to 3, most also 4 and some 5; `cPl16` to `cPl20` have only 0. In `cPl01` and `cPl13` number 9 ends a mode.
  Two of them are equipped (`ryuhaNo[2]`) and start with R1 and one of the two attack buttons. `RYUHA0` in `PL_PAD_...` and `PL_PAD_STAT_...` is therefore the first equipped
  one, but in `PL_RNO1_...` and `CPL_ATK_TYPE_...` the special attack 0. Each uses a part of the gauge (`useGauge`, in percent).
- **Super combo** (`sp`, `r1_spCombo`): uses one whole gauge (`superComboGauge`); full gauges are kept in `superComboGaugeStock`.

### What an attack hits with

- A **sequence** belongs to a motion and has flags for certain frames: `PL_SEQ_...` for players, `SEQ_...` in `cEmBase.cpp` for soldiers. They trigger footsteps, voices, sounds and trails,
  say when a weapon can hit (`PL_SEQ_ATK_R`, `PL_SEQ_ATK_L`) and from when on another action may follow (`PL_SEQ_CANCEL_...`). The code asks for other frames itself, with `motFramePassCheck(frame)`.
- The **attack points** of a weapon are spheres: a joint (`attackPartsNo`), a position on it (`attackPos`) and a radius (`attackRange`). In a frame in which the weapon can hit,
  `cPlWep::attack()` tests the way of each point since the last frame. `attackPosScale()` changes the points for each kind of attack (`ATTACK_POS_SCALE_TYPE_...`); some weapons put them on
  a hand or a foot of the player. A soldier's weapon has the same in `atkPos` and `atkRange` (`cEmWep`).
- The other side are the places where a body can be hit: spheres around its joints (`cYarare`).

### Weapons with the same source

These are near-copies; what is true for one is mostly true for the other: `cPl15` and `cPl09`, `cPlWep1505` and a part of `cPlWep0905`,
`cPlWep1507` and `cPlWep0907`, `cPlWep1500` and `cPlWep0900`, `cPlWep1400` and `cPlWep0600`. `cPlWep1600` serves `cPl16` to `cPl20`.
The models of the weapons are listed in the tables `PlNN_wep_data_tbl` in `cEmCtrl.cpp`.

## A battle

- A room is one module, `r000` to `r012` (hexadecimal): one class for each scripted event (derived from `cREvt`) and the class of the room, derived from `RoomBase`.
  A condition (somebody comes near, is defeated, a time is over) sets the flag with the number of an event, `check_Event` starts it; `Event_Init` runs before it, `Event_End` after it.
  The flags of `Sys.roomFlag` below 224 are these numbers, from 224 on they are states of the battle (`ROOM_FLAG`).
- The soldiers of a battle come from a file with units, groups and members (`EM_SET_DATA` in `cEmGroupInfo.h`). Each member has a number of its own in the room, the `emId`;
  some functions of `cEmGroupInfo` take this number, others the number of the unit. A `nameId` of 0 is the ruler of the enemies, 1 to 12 are other named enemies, 24 to 36 allies.
- Horsemen (`cEm26`) appear only in `r000` and `r00b` (Takeda), `r005` (Shimadsu) and `r011` (Uesugi); only the packs of these rooms contain a model for them.
- `r012` is a simpler version of the battle of `r00f`, `r008` and `r00a` are the same castle, and `r00e` has the cogwheels of `r004`.
- The display is `cCockpit` with its parts `CockpitParts_...`. A part has a table of images (`poly[]`), followed by its work data; `loadCockpit()` fills both.

## The menus

A screen is a class of the module `ID` with a list of parts. A table (`SS_W_DATA`) gives the image, the type and the data of each part, and
`ss_w_prog_typeNN()` updates the parts of that type. The numbers of the types are not the same in all screens. `cGallery` and `cOption` are built like the parts of the display instead.
The first column is the number of the screen's images in the archive on the disc, see [below](#the-files-on-the-disc).

| file | screen |
| --- | --- |
| 0x11D | `cTitle` |
| 0x123 | `cStageSelect` |
| 0x125, 0x127 | `cPlayerSelect` |
| 0x129 | `cWeaponSelect` |
| 0x12B | `cRoomResult` |
| 0x12D | `cMemoryCard` |
| 0x12F | `cMissionAccomplishment` |
| 0x131 | `cOption` |
| 0x133 to 0x13D | `cGallery` |

## The files on the disc

`LINKDATA/LINKDATA.AFS` is an archive; the numbers of files in the source are indexes in it (`hdd.h`, `cObjLoad.h`). It begins with "AFS" and the number of files, then position and size of each one.

| number | what |
| --- | --- |
| 0x11D on | the images of the menus, see above: a file with positions and colours, then one with the textures |
| 0x9CD, 0xA1E, 0xA49, 0xE39 on | motions, their sequences, models, textures. Many of these files are empty, among them the models of all characters: those are only in the packs |
| 0x1531 on | the units of each battle |
| 0x1593 on | three packs for each of the characters 0 to 15 and each room: models, motions, textures |

- A text file starts with `#MSG`: the number of texts at 0x8, position and length of each in the table from 0x14 on, then codes of 16 bits (`MSG_CODE`, `MSG_TAG` in `cMsgManager.h`).
- A model (`cMdb.h`) is a list of joints and triangle strips. It looks along +z, up is +y and its right side is at -x. An angle of 0 looks along +z, a larger one is turned to the left.
