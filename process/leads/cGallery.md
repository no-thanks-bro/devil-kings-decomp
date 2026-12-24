# The gallery (cGallery) and the options (cOption)

- They have no `SSWk` and no `ss_w_...()`: `cGallery` keeps its pictures in `poly[64]` (cIdPoly4FT), filled from the file of each screen (`loadId`, `getPolyDataID(i)`); the numbers of the pictures are enums at the top of `cGallery.cpp`.
- `routine_1` is the screen (`GALLERY_R1`), `routine_2` its step; each screen counts its own steps, all in `GALLERY_R2` (`release()` too).
- Done: all but the six below, with the tables of `.data` written out (not compared yet: they count only when no `INCLUDE_ASM` is left). `poly[]` is walked with plain `for (u32 i = 0; ...)`.
- Open, in this order:
  1. `load_RealTimeTexture`, `load_RealTimeTexture_2` (one cause, `loadStep++` in $v1), `check_LockProfile`, `release`, `set_Prof_Voice`: drafts, percent and next ideas in `process/parked/cGallery/`.
  2. `Gallery_Profile` (4,864 bytes): not drafted. Its steps are named (`PROFILE_...` in `cGallery.h`), in the order of the game's code: INIT, LOAD, LOAD_WAIT, START, FADE_IN, MAIN, CHARA, EXTRA, TO_ILLUST, UNLOAD, ILLUST_INIT, ILLUST_FADE_IN, ILLUST, ILLUST_END, EXIT, RELEASE.
     Start from the text of `Gallery_Movie`; `funcasm.py Gallery_Profile__8cGallery --draft` gives a good draft.
  3. The data: `stage_bun_tbl` is followed by one more word, 0xBF800000 (-1.0f) at ID:0x42c7c, that nothing in the code reads. `chara_VoiceNum_tbl` with 22 places is a guess. `.rodata` begins with cObj.h, cScrSet.h, AtariCtrl.h.
- What matched here: `s8` locals for a quotient and a remainder (`column`, `line`) of a texture place, but none where the same variable would be used twice (`change_Draw_Stage`); `Ya_On()` in front of `isMoved = 1`; `if (channel == CHANNEL_NONE) return 1;` first;
  a bit in a list of words = `u8 word = no >> 5; u8 bit = no & 31;`.
- GUESS: the names `PROFILE_POLY_...`, `LIST_POLY_BAR_BACK`, `ILLUST_POLY_NUM_BACK` come from how the pictures are switched on and off, not from the pictures themselves.
- cOption: not begun. `newunit.py modules/cOption`, 38 functions; its header still has the names of the offsets.
