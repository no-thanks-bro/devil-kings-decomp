# The screens of results (cMissionAccomplishment, cRoomResult) and their sisters

- `SSWk.h`: the parts (`SSWk`, 0xE0 bytes), their table (`SSPolyData`), the sheets (`BGWk`), the black-out, the texts' fade. `cMemoryCard`, `cStageSelect`, `cWeaponSelect` have the same
  `work[253]`, `bg[]`, `poly4F/4G/4FT/4GT[]`, `orderNext/orderNow`, `ss_w_...()`: give their headers these members (as in `cRoomResult.h`), then copy the text of `ss_w_...()`, `move_ss_work()`, `FadeOut_Alpha()`: it matches as it is.
- cMissionAccomplishment is done up to `FadeOut_Alpha`; next is `ss_w_prog_type02`. `exit` is parked. Loops: `s16 i`, `for (i = 0, x = a; ...; i++, x += b)`; a loop over `work[]` that ends at the first free part is `if (use == 1) { } else break;`.
- `SS_OFF`, `SS_ON`, `SS_FADE_OUT`, `SS_FADE_IN`, 7 to 9 of a country: `ss_w_prog_type00/01/02`. The names of `WORK_NO` are guesses until their types are read.
