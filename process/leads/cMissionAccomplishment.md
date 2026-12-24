# The screens of results (cMissionAccomplishment, cRoomResult) and their sisters

- `SSWk.h`: the parts (`SSWk`, 0xE0 bytes), their table (`SSPolyData`), the sheets (`BGWk`), the black-out, the texts' fade. `cMemoryCard`, `cStageSelect`, `cWeaponSelect` have the same
  `work[253]`, `bg[]`, `poly4F/4G/4FT/4GT[]`, `orderNext/orderNow`, `ss_w_...()`: give their headers these members (as in `cRoomResult.h`), then copy the text of `ss_w_...()`, `move_ss_work()`, `FadeOut_Alpha()`: it matches as it is.
- cMissionAccomplishment is done but for `exit` and `ss_w_prog_type10` (both parked), so its data still comes from the game's file. Loops: `s16 i`, `for (i = 0, x = a; ...; i++, x += b)`; a loop over `work[]` that ends at the first free part is `if (use == 1) { } else break;`.
- The rest of a screen, all matching here: `ss_w_prog_type02/03/08/49/50/51/52`, `move_XY`, `move_widthXY`, `ss_auto_repeat`, `PickupPadData`, `BG_Control`, `BGmove_XY`, `SetupMoveBG`, `BlackOut`. Their tables: `SSMoveData`, `SSLetterData`, `SSNumberData`, `SSBarData` in `SSWk.h`.
  Texts, numbers and bars use `bg[].oldXY[0]`, pictures `bg[].x`.
- Stores of constants: the last statement of the source comes first, the others follow in order. Two empty cases keep a small `switch` a tree of tests (`case 1: break; ... case 99: break;`).
- `SS_OFF`, `SS_ON`, `SS_FADE_OUT`, `SS_FADE_IN`, 7 to 9 of a country: `ss_w_prog_type00/01/02`. The names of `WORK_NO` are guesses until their types are read.
- cRoomResult, open: `execute`, `init`, `CheckTAKEDA`, `move`, `score_move`, `Correct_TotalScorePos`, `exit`, `CheckMissionAccomplishment`, `CheckExtraStage`, `release`, `ss_w_prog_type02`, `ss_w_prog_type04`, `ss_w_prog_type08`, `ss_w_prog_type10`, `ss_w_prog_type51`, `Setup_ScoreContents`, `CheckSPIetmCombination`, `SetupTresure`, `SetupTresureDetail`, `CheckITEMUnlock`, `DecideTresureType00`, `SetupItemStatus`, `move_item_cursor`, `UpdateClearData`. `ss_w_prog_type08`, `ss_w_prog_type51` and `ss_w_prog_type10` are nearly those of cMissionAccomplishment (`ma_` -> `rr_`, `MA_` -> `RR_`); start from their text.
  `++wk->animeNo >= 4` in `ss_w_prog_type05/08` is the game's own: the swelling stops after the first row of the table.
- `cPlayerSelect.h` has `PS_LETTER_DATA` and `PS_NUMERICAL_DATA`: the same structs as `SSLetterData` and `SSNumberData`.
