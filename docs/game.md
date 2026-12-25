# How the game works

A guide to the parts of the source that belong together. The details stand at the classes and functions themselves; words such as `ryuha` are in [names.md](names.md).

## Characters, enemies, weapons

- `cParts` <- `cObj` <- `cObjMove` <- `cEnemy`: everything that moves in a battle. `cPl` is a character with its 21 kinds `cPl00` to `cPl20`, `cEmBase` a soldier,
  `cPlWep` and `cEmWep` are weapons, `cTobiBase` is what is thrown or shot. `cEmCtrl` holds all of them; `cEmCtrl::CreateEm` makes one from its number (`eEmId`).
- The number of a character (`LORD_...` in `cGame.h`) is the number in the name of its class. The names there are the Japanese ones; the texts of this version have
  others, for example Orwik for Houjo, Frost for Kenshin, Zaan for Shimadsu, Irdene for Tokugawa, Arslan for Chosogabe, Kahz for Mouri.
- `cEPlNN` is the same character as an enemy or a friend. It has the same `cPlNN` and the same weapons in its module; the computer plays it
  with a list of actions (`epl...` in `cPlMain.cpp`), in which `EMPL_ACT_IF`, `_ELSE` and `_ENDIF` are steps of the list.
- The soldiers inherit from each other: `cEmBase` <- `cEm08` <- `cEm06` <- `cEm16` <- `cEm02` <- `cEm20` <- `cEm17`; `cEm18`, `cEm24`, `cEm26` and `cEm35` come straight from
  `cEmBase`. A class can stand for several types: `emType` (`EM_TYPE`) decides.

### A state in four numbers

`rno0` to `rno3` say what a character does. `rno0` is the large state (begin, move, being hit), `rno1` the step (`PL_RNO1_...`, `R1_...`), each with a function of its own,
`rno2` the place in the step: an even one starts a motion and falls into the next one, which runs every frame until the motion is over. Whoever wants something
new sets `rno1` and puts `rno2` to 0. The flags of a frame (`plStatus`, `emBaseFlgDm`, `emBaseFlg2`) are empty again at its start: a step sets them every time.

What happens at a frame of a motion comes from its sequence (`PL_SEQ_...`: steps, blows, voices) or is asked for with `motFramePassCheck(frame)`.

### Weapons with the same source

These were copied from each other; what holds for one mostly holds for the other: `cPl15` and `cPl09`, `cPlWep1505` and a part of `cPlWep0905`,
`cPlWep1507` and `cPlWep0907`, `cPlWep1500` and `cPlWep0900`, `cPlWep1400` and `cPlWep0600`. `cPlWep1600` serves `cPl16` to `cPl20`.
What the model of each weapon shows is noted at the tables `PlNN_wep_data_tbl` in `cEmCtrl.cpp`.

## A battle

- A room is one module, `r000` to `r012` (hexadecimal): one class for each scene (`cREvt`) and the class of the room, `RoomBase` behind it.
  A condition (somebody comes near, dies, is late) sets the flag with the number of a scene, `check_Event` starts it, `Event_Init` and `Event_End` stand around it.
  Flags 1 to 223 of `Sys.roomFlag` are these numbers, from 224 on they are states of the battle (`ROOM_FLAG`).
- The soldiers of a battle come from a file with units, groups and members (`EM_SET_DATA` in `cEmGroupInfo.h`). Each member has a number of its own in the room, the `emId`;
  the functions of `cEmGroupInfo` want sometimes this one, sometimes the number of the unit. A `nameId` of 0 is the lord, 1 to 9 are officers, from 24 on friends.
- Horsemen ride only in the battles against Takeda, Uesugi and Shimadsu, and only these armies have a model for them on the disc.
- `r00f` and `r012` are the same battle, `r008` and `r00a` the same castle, and `r00e` has the cogwheels of `r004`.
- The display is `cCockpit` with its parts `CockpitParts_...`. A part has a table of pictures (`poly[]`) and work data behind it; `loadCockpit()` fills both.

## The menus

A screen is a class of the module `ID` with a list of parts. A table (`SS_W_DATA`) says for each part its picture, its type and its data, and
`ss_w_prog_typeNN()` moves the parts of that type. The numbers of the types are not the same in all screens. `cGallery` and `cOption` are built like the parts of the display instead.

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

`LINKDATA/LINKDATA.AFS` is an archive; the numbers of files in the source are places in it (`hdd.h`, `cObjLoad.h`): "AFS" and the number of files, then place and size of each one.

| number | what |
| --- | --- |
| 0x11D on | the pictures of the menus, see above: a file with places and colours, then one with the textures |
| 0x9CD, 0xA1E, 0xA49, 0xE39 on | motions, their sequences, models, textures. The files of the characters are empty: their models are only in the packs |
| 0x1531 on | the units of each battle |
| 0x1593 on | three packs for each character and each room: models, motions, textures |

- A text file starts with `#MSG`: the number of texts at 8, place and length of each from the table at 0x14 on, then codes of 16 bits (`MSG_CODE`, `MSG_TAG` in `cMsgManager.h`).
- A model (`cMdb.h`) is a list of joints and strips of triangles. It looks along +z, up is +y and its right side is at -x. An angle of 0 looks along +z, a larger one turns to the left.
