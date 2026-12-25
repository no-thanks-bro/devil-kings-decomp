# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source. What is open: the last functions (`grep -rn INCLUDE_ASM src`), the data that waits for them, names and marks.
The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; the parts of both sections run side by side.

## 1. The last functions (drafts in `process/parked/`, notes in their heads and in `process/leads/<unit>.md`)

At most 30 forms per agent beyond the noted ones; a fresh agent sees more than a tired one. First the end of `process/idioms.md`: a number that is one variable of the whole function, shared by several parts
(eplAlgLoad); the same member read twice into one variable (cRoomResult `move`): these two needed no mark. Then a store repeated in an `if`, equal arms, one variable with two lives, an empty `do { } while (0);`.

| part | functions | state |
| --- | --- | --- |
| W9 | cEffSrp `srp_polyline_draw`, `srp_polyline_draw_tnd` (one cause: 16 instructions, the registers of two addresses of otPri), then the data | lane 1 |
| W14 | cEffPar `ame_draw` (99.4%: three registers in block 6), then the data | lane 2 |
| W13 | cMissionAccomplishment `exit` (97.85%, case 0), then the data (what is missing: `leads/cMissionAccomplishment.md`) | lane 4 |

## 2. Reading: every file once in full, by an agent that did not write it

One agent reads 4,000 to 6,000 lines well. What is found: plain numbers, wrong or swapped names, wrong comments. Marks (`FAKE`) stay with N22, `field_0x...` with N20.

| part | files | state |
| --- | --- | --- |
| read | CockpitParts_*, cCockpit*, cComboReward*, cOriginParts, cScrSet, cEffSys, cEffEmi, cEffLine, cEffCom, cSetEff, the small shared files (cMemory to filename), cEm08, cEm16, cEm18, cEm25, cEmWep*, em_sub, cYarare, cEvent, r000, r001, cPlCtrl, cPlSub, cPlSeq, cPlWep, cMemoryCard | done |
| N22 | the forced places (`FAKE`), with the rulings of the main session; notes in `leads/forced_places.md` | lane 5 |
| N20 | the members without a name (`field_0x...`): name, or a comment on what is known; `not used` / `padding` where nothing touches them | lane 12 |
| N23 | scroll, cFilter, sub_draw, cMotion2, cTobiCtrl, the C sound files | lane 11 |
| N24 | cPartsMangager, cEffEfm, cIdObject, sub_vram, cLogo, cBootPadCheck, MovePolygon, the db modules | lane 3 |
| N25 | AtariCtrl, cMsgManager, cRoom, cObj, cObjLoad, cWorldLight, cADX, cSndSE, cVoice, cSequence, cSoundManager, cMovie, pad, cCloth, main, sub, cDebug, cScenario | lane 7 |
| N26 | `GIF_REGS_*` and the cache constants everywhere; caplib, cVram, libgs, mc, otw, cLight, cGame, cEffEsp, cTobiBase, small headers | lane 6 |
| N27 | cPl, cPlMain, then cPl00 to cPl06 | lane 9 |
| N28 | r002 to r008 (then r009, r00a) | lane 8 |
| N29 | cEmBase, cEnemy, cEnemyHuman, Damage | lane 10 |
| N30 | cEmCtrl, cEmGroupInfo, RoomBase (block size `200.0f`; `attachParent(em->uma, 18)` is `UMA_PARTS_SEAT`) | open |
| N31 | r009 to r012 (the events of r00d, r00e, r010, r011 have no names) | open |
| N32 | cEm02, cEm06, cEm17, cEm20, cEm24, cEm26, cEm35 (voice numbers: `cEmBase.h`) | open |
| N33 | cPl07 to cPl13 | open |
| N34 | cPl14 to cPl20, cPlWep* (read: 0100, 0905, 1100, 1300, 1505) | open |
| N35 | cStageSelect, cPlayerSelect (`process/notes/idview.py`, `msgview.py` show pictures and texts) | open |
| N36 | cWeaponSelect, cOption, cTitle | open |
| N37 | cGallery (`set_Illust`, `Draw_RealTimeTexture`: picture numbers), cRoomResult, cMissionAccomplishment | open |
| N38 | cCamera (seven `HitCheck` calls: `0x10000` is `ATARI_CAMERA`), cEffSrp, cEffPar | open, after N20 and the functions |
| N39 | last look: 60 functions over the whole game and one style in all files | open, at the very end |

## 3. Notes

- The draft of the final README: `scratch/README_final.md`, made by `scratch/readme_final.py` (run it again at the end). **Not published before the user has seen and approved it.** The user was asked about a licence.
- At the finish follow the head of `process/finish.patch` (drop the lanes first; on Windows with `core.autocrlf=false`).
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs.
- **F8**: `r00a`, `cPl15`, `cEPl15` differ in the place of one relocation entry each. The check proves at every run that all else is equal. Left as it is (`STATE.md`).
