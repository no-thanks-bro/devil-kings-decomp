# The screens of results (cMissionAccomplishment, cRoomResult) and their sisters

- `SSWk.h`: the parts (`SSWk`, 0xE0 bytes), their table (`SSPolyData`), the sheets (`BGWk`), the black-out, the texts' fade. `cMemoryCard`, `cStageSelect`, `cWeaponSelect` have the same
  `work[253]`, `bg[]`, `poly4F/4G/4FT/4GT[]`, `orderNext/orderNow`, `ss_w_...()`: give their headers these members (as in `cRoomResult.h`), then copy the text of `ss_w_...()`, `move_ss_work()`, `FadeOut_Alpha()`: it matches as it is.
- cMissionAccomplishment is done but for `exit` (parked), so its data still comes from the game's file. Loops: `s16 i`, `for (i = 0, x = a; ...; i++, x += b)`; a loop over `work[]` that ends at the first free part is `if (use == 1) { } else break;`.
- The rest of a screen, all matching here: `ss_w_prog_type02/03/08/49/50/51/52`, `move_XY`, `move_widthXY`, `ss_auto_repeat`, `PickupPadData`, `BG_Control`, `BGmove_XY`, `SetupMoveBG`, `BlackOut`. Their tables: `SSMoveData`, `SSLetterData`, `SSNumberData`, `SSBarData` in `SSWk.h`.
  Texts, numbers and bars use `bg[].oldXY[0]`, pictures `bg[].x`.
- Stores of constants: the last statement of the source comes first, the others follow in order. Two empty cases keep a small `switch` a tree of tests (`case 1: break; ... case 99: break;`).
- `SS_OFF`, `SS_ON`, `SS_FADE_OUT`, `SS_FADE_IN`, 7 to 9 of a country: `ss_w_prog_type00/01/02`.
- cRoomResult: all functions match but `move` (97.9%, only the place of the cursor; its draft says what is proved). cMissionAccomplishment: all but `exit` (97.85%, case 0).
  The tables of both files are written; they are linked when the two functions stand. `ss_w_prog_type10` matches in both: two variables that change roles between the item and the weapon.
- `SS_OFF`, `SS_ON`, `SS_FADE_OUT`, `SS_FADE_IN`, 7 to 9 of a country: `ss_w_prog_type00/01/02`. The names of `WORK_NO` are guesses until their types are read.
- cRoomResult is complete, with its data (`move`: one variable takes `cursor[0]` twice, see the end of `process/idioms.md`). cMissionAccomplishment: all but `exit` (97.85%, case 0).
  The tables of cMissionAccomplishment are written; they are linked when `exit` stands. Its own `.data` (`asm/modules/ID/cMissionAccomplishment.data.s`) and the globals nothing uses are part of that: see the tables at the top of `cRoomResult.cpp` and its last three lines. `ss_w_prog_type10` matches in both: two variables that change roles between the item and the weapon.
- `cGame *game = &Game;` in front of a block puts the address of Game before the first call of the block (init). A pointer such as `bar = &work[N];` is set again in front of each use, in every arm (score_move).
- What solved the others: `if (x > MAX) x = MAX;` in place of `? :`; early `return 0` first; `if (a) { if (b) }` against `&&` (one `ld` for both); `if (trg & A || trg & B)` gives the `ld`; an empty `case` for a value that does
  nothing; a case that falls through (`else { break; }`) ; `default: return;` when a value is used behind the `switch`.
- cRoomResult's `ss_w_prog_type08` (a picture that moves in its texture) and `ss_w_prog_type51` are not copies of those of cMissionAccomplishment.
  `++wk->animeNo >= 4` in `ss_w_prog_type05/08` is the game's own: the swelling stops after the first row of the table.
- `members.py --rename` does not see every use in a file (cMemoryCard, cPlayerSelect): compile the files that use the class afterwards.
- `cPlayerSelect.h` has `PS_LETTER_DATA` and `PS_NUMERICAL_DATA`: the same structs as `SSLetterData` and `SSNumberData`.
