# The screens of results (cMissionAccomplishment, cRoomResult) and their sisters

- `SSWk.h`: the parts (`SSWk`, 0xE0 bytes), their table (`SSPolyData`), the sheets (`BGWk`), the black-out, the texts' fade. `cMemoryCard`, `cStageSelect`, `cWeaponSelect` have the same
  `work[253]`, `bg[]`, `poly4F/4G/4FT/4GT[]`, `orderNext/orderNow`, `ss_w_...()`: give their headers these members (as in `cRoomResult.h`), then copy the text of `ss_w_...()`, `move_ss_work()`, `FadeOut_Alpha()`: it matches as it is.
- cMissionAccomplishment is done but for `exit` and `ss_w_prog_type10` (both parked), so its data still comes from the game's file. Loops: `s16 i`, `for (i = 0, x = a; ...; i++, x += b)`; a loop over `work[]` that ends at the first free part is `if (use == 1) { } else break;`.
- The rest of a screen, all matching here: `ss_w_prog_type02/03/08/49/50/51/52`, `move_XY`, `move_widthXY`, `ss_auto_repeat`, `PickupPadData`, `BG_Control`, `BGmove_XY`, `SetupMoveBG`, `BlackOut`. Their tables: `SSMoveData`, `SSLetterData`, `SSNumberData`, `SSBarData` in `SSWk.h`.
  Texts, numbers and bars use `bg[].oldXY[0]`, pictures `bg[].x`.
- Stores of constants: the last statement of the source comes first, the others follow in order. Two empty cases keep a small `switch` a tree of tests (`case 1: break; ... case 99: break;`).
- `SS_OFF`, `SS_ON`, `SS_FADE_OUT`, `SS_FADE_IN`, 7 to 9 of a country: `ss_w_prog_type00/01/02`. The names of `WORK_NO` are guesses until their types are read.
- cRoomResult: 56 of 75 functions match. The other 19 have a complete first draft in `process/parked/cRoomResult/` (each head: percent, what differs, next step); all of them compiled against the headers of today.
  The header is complete (members, `TRESURE`, `WORK_NO`), the enums, structs and tables of the drafts stand already at the top of `cRoomResult.cpp`.
  Go on in this order: put all 19 drafts back over their INCLUDE_ASM lines and compile once with `try.py --all`; first the ones with a known remedy (`CheckMissionAccomplishment` 94%, `ss_w_prog_type02` 94%,
  `Setup_ScoreContents` 94%, `CheckTAKEDA`, `Correct_TotalScorePos`, `UpdateClearData`, `move_item_cursor`, `CheckExtraStage`), then `score_move`, `exit`, `init` (all over 84%), `ss_w_prog_type04/08/51`, `CheckITEMUnlock`,
  `SetupTresure`, `SetupItemStatus`, `SetupTresureDetail`, `move`. `ss_w_prog_type10` has no draft here: it is the parked one of cMissionAccomplishment (`MA_`/`ma_` -> `RR_`/`rr_`); not tried yet.
- After that: the data of both files, then one look at `exit` and `ss_w_prog_type10` of cMissionAccomplishment. Not begun: the data, cOba, cMdb.
- cRoomResult's `ss_w_prog_type08` (a picture that moves in its texture) and `ss_w_prog_type51` are not copies of those of cMissionAccomplishment.
  `++wk->animeNo >= 4` in `ss_w_prog_type05/08` is the game's own: the swelling stops after the first row of the table.
- `members.py --rename` does not see every use in a file (cMemoryCard, cPlayerSelect): compile the files that use the class afterwards.
- `cPlayerSelect.h` has `PS_LETTER_DATA` and `PS_NUMERICAL_DATA`: the same structs as `SSLetterData` and `SSNumberData`.
