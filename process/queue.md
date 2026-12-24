# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint.
Every file of the game has a source. What is open: 32 functions (`grep -rn INCLUDE_ASM src`), the data that waits for them, names and marks.
12 lanes (`process/playbook.md` §3). The agent is `decomp-wall` for functions, `decomp-worker` for names and style.

## 1. The last functions (drafts in `process/parked/`, notes in `process/leads/<unit>.md`)

At most ten forms per agent; first the forms found late: `v[0] = v[2] = 0.0f;` as one statement; a `memset` written directly; `do { isNext = 0; switch ... } while (isNext);`;
a callee with a wrong return type; a getter that is missing; the rest of `process/idioms.md`. The match values in old notes were measured with `-O1` in `tools/lreg.py`: measure again.

| lane | functions (bytes, best) |
| --- | --- |
| 1 | r000 `checkRescue` (816, 99.0%); r007 `set_BatteryAtk` (97.4%, 370 variants) |
| 4 | scroll `Initialize` (1,804, 99.1%; its twin `InitializeTest` matches); otw `initialize` in three forms (86.3%, order only); cEvent `evtSet` (61.5%, registers) |
| 6 | cStageSelect `research_next_country` (50.6%, registers); the forced places of cStageSelect and cWeaponSelect |
| 7 | cPl04 `r1_lAttack` (1,916, 99.6%, two registers); cRoomResult `move` (97.1%); cMissionAccomplishment `exit` (97.9%); `ss_w_prog_type10` of both (99.4%); their data |
| 8 | libgs `MappingT32` (1,716, 57%); sub_vram `Color_edit_cursol_disp` (376, 95.7%); cPartsMangager `PrepareTrans` (4,496, 99.1%), `SetOT` (1,372, 76.7%) |
| open | cCamera `set_motion_frame` (552; cause found, no natural form); cGame `get_ryuhaNo` (98.7%): four agents, a last try at the end |
| 11 | cEffPar `fire_init` (456, 95%), `fire_draw` (1,264, 79%), `ame_draw` (2,000, 79%); cEffSrp `srp_3d_draw_tnd` (3,044, 99.6%), `srp_polyline_draw`, `srp_polyline_draw_tnd` (3,4xx, 99%) |
| 9 | cPlMain `eplAlgLoad` (500, 90.4%, three agents); cVram `Mem2vram_addr_id` (99.1%), `GetUsefulVramInfoNo`; cMemory `initMemory`; mc `mcSetFileWorkArea`; cEffEsp `esp_move05` (272, 97.1%) |

## 2. Names, marks, style

- **Names**: members still called `field_0x...` get a name from their use, or one line why nothing tells it. Lane 5: cGame, enemies; lane 2: cockpit, scenery, light, effects, sound, pad; lane 10: the players. Done: camera, scroll, world light, libgs, cMemory, cEvent.
  Open, when lanes 6, 7 and 11 are done: cMissionAccomplishment, cRoomResult, cWeaponSelect, cStageSelect, SSWk, cEffPar.
- **Style**, lane 3: `INCLUDE_DATA` out everywhere (every file without `INCLUDE_ASM`); headers for units that have none; one brace style; `include/SSWk.h`: the unions with second names for cMemoryCard
  (probably a type of its own); the order that `check_headers.py` reports 23 times (cObjMove: its type_info function stands behind `PartsWorldCalc()`, in the game before it).
- **Forced places** (`FAKE`, 39 lines): each had ten forms; lane 12 goes through those outside the menus and sub_vram again with the new tools (`loops.py`, `gcse.py`, the mended `lreg.py`). The `GUESS` marks (over 400) are reviewed with the code that uses the names.
- **F8**: `r00a`, `cPl15`, `cEPl15` differ in the place of one relocation entry each (4 bytes; all code, data and symbols equal). Left as it is (`STATE.md`); the final README says it openly.
