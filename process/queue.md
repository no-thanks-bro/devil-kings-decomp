# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source. What is open: the last functions (`grep -rn INCLUDE_ASM src`), the data that waits for them, names and marks.
All lanes are free and clean. The agent is `decomp-wall` for functions, `decomp-worker` for names and style. One part per lane; parts of section 1 and 2 run side by side.

## 1. The last functions (drafts in `process/parked/`, notes in their heads and in `process/leads/<unit>.md`)

At most fifteen forms per agent beyond the noted ones. All drafts were compiled against the headers of 24 December, late evening: none matches by itself. Register findings in older notes were measured with
`-O1` in `tools/lreg.py` (mended): measure again. Read the newest third of `process/idioms.md` first; what solved the last ones: a callee with a wrong return type, a missing getter or a missing local
(`f32 (*worldScreen)[4] = CamWork.worldScreen;`), another variable set to 0 in front of a loop, a value worked out twice in two widths, one variable for two roles.

| part | functions (bytes, best) | first thing to try |
| --- | --- | --- |
| W1 | cEffSrp `srp_3d_draw_tnd` (3,044, 99.6%), `srp_polyline_draw` (3,440, 98.95%), `srp_polyline_draw_tnd` (3,460, 98.96%), then the data | the missing local that solved `fire_draw` of cEffPar; then `leads/cEffSrp.md` |
| W2 | cEffPar `ame_draw` (2,000, 92.2%, order and registers), `fire_init` (456, 94.7%), then the data | two more instructions in front of `gcse`, such as one more address in a local |
| W3 | cRoomResult `move` (97.1%), cMissionAccomplishment `exit` (97.85%), then the data of both | `move`: a dead division by 6 of a value that is in a register; `exit`: variables of the whole function for the values of case 0 |
| W4 | cEvent `evtSet` (26 instructions, 61.5%, registers), then its data; cPlMain `eplAlgLoad` (500, 90.4%; check whether its data really waits) | `evtSet`: something that ends the first block early and leaves no code; look in the `.lreg` dump whether the 1 of `playing` lives in block 0 only |
| W5 | cVram `Mem2vram_addr_id` (99.1%), `GetUsefulVramInfoNo`; cEffEsp `esp_move05` (272, 97.1%), its data (`ofsofsofs` belongs to it, `config/sections.csv`); mc `mcSetFileWorkArea` (94.1%) | the first three were not tried again with the new causes; mc: a local for `no`, or the body as a static inline function |
| W6 | libgs `MappingT32` (1,716, 57%, one cause: two copies of TEX0), cGame `get_ryuhaNo` (98.7%), cCamera `set_motion_frame` (552) | write `MappingT32` anew from the assembly; the others: the untested idea in each draft |
| W7 | otw `initialize` (86.3%), `initializeID` (85.7%), `initializeGame`: the instructions are complete, only the order of the last blocks is wrong | the loop over the filters starts from a static inline function in `otw.cpp` that takes the object (a member is refused: the game has none); why 0x8000 is loaded before 0x20000000 (`.sched` dump) |

## 2. Names, marks, style

- **N1, enemies and rooms:** apply the verdicts of `process/leads/enemies_review.md` (guessed names of `Damage.h`, `cEmBase.h`, `cEnemyHuman.h`, `cEnemy.h`, `cEmGroupInfo.h`, `cEmCtrl.h`: some are wrong, `ROOT_TARGET`
  means the opposite); then the marks of `cEm06` to `cEm35`, `cEmWep013`, `cTobiBase`, `cYarare`, `RoomBase` and the rooms; plain numbers where an enum exists; read 30 functions as a stranger would.
- **N2, players** (end of `process/leads/cPl.md`): `EFF_KIND_99` to `EFF_KIND_PL_ATTACK` (GUESS; about 770 places) and `EFF_KIND_180` to `EFF_KIND_ROOM`, by script, a landing of its own while no other lane edits player files;
  the mark of `EFF_KIND_5` can go; the bits of `floorFlag`; `ATK_KIND_n`; then marks and numbers in `cPl00` to `cPl20`, `cPlWep*`; read 20 functions.
- **N3, menus:** a `LORD` enum and `EXTRA_STAGE` in `cGame.h` (cStageSelect tests `extraStage`, a stage number, against `LORD_ITSUKI`, `LORD_MITSUHIDE`, `LORD_NONE`: right values, misleading names); states, steps and character numbers of
  cMemoryCard; `global.h`; then cOption, cGallery, cTitle, cWeaponSelect, cStageSelect, cRoomResult, cMissionAccomplishment; cEffPar. (`.lanes/2/scratch/e2.py` is an old file of another part: do not run it.)
- **N4, style:** the players' files, cPl, cCamera, RoomBase and some enemies have not had the script for one style (mostly blank lines); `include_asm.h` where nothing needs it any more; `extern` lines for tables in cStageSelect, cRoomResult,
  cMissionAccomplishment, cGame; `mcapp.h` declares what cMemoryCard owns; 49 lines over 170 characters; the comments read through once.
- **N5, `check_headers.py`** says 23 times the same (cObjMove). Cause: it compares the game's copy of the type_info function with 23 other units that write it in another order. Decided: it may compare only with the unit the game's copy
  comes from (cComboRewardItemBox).
- **Forced places** (`FAKE`): `process/leads/forced_places.md` says what was tried and what comes next; `tools/loops.py`, `gcse.py`, `lreg.py`, `permute.py` have not been used on them yet.
- `tools/members.py --rename` skips some uses (`LOOK` lines) and must not run while `land.sh` runs: it writes back old copies.
- **F8**: `r00a`, `cPl15`, `cEPl15` differ in the place of one relocation entry each. The check proves at every run that all else is equal. Left as it is (`STATE.md`); the final README says it openly.
