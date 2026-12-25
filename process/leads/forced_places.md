# Forced places (`FAKE`): what was tried on 24 December, on top of the older notes

Match values of `tools/try.py`; "without" = the forced line simply left out.
- cMemory `getHeapRest` (`allocHeap` has the same picture, not tried): `if / else if` for the pitch in one common case 65%, the loop written three times 48%. An inline function for the loop did not compile
  (its types need `cMemory::`): not measured.
- cMotion2 `pkMtnALLOffsetToPhysicalAddress`: without 97.7% (`lbu` and `addiu a2` change places); `package->motion[i]` in the second loop the same; in both 64%; one `i` for both loops 73%; `num` in a local 75%.
- cPl `plCameraReq`: without, or a getter `getCamera()` 87.5%; calls through the pointer (one, both, a reference, set later) 66%; an inline function of the camera that finds the data 71%.
- Damage `attack_ck`: without 96.6%; the same with two tests joined by `||`, `while (1)`, or a getter for `isHit` or the flag; `*getEmflg()` 86%; inline functions with two `return`s 90 to 93%.
- main `MainGsSetDefDBuffDc`: both orders, `a = b = 0xFF`, copied from the other one, `~0`, five inline setters: 97.7 to 98.1%, always one `li` for both.
- sub_mori `cQue::push`: the search inside of `if (priority != TOP)` 87.5%; the block for the top written twice 72 and 86%; `||` 76%; the search as an inline function 46 to 50%; the test in the `for` 44%.
- cOption `move_Confirm`: the end written out for cancel, also as an inline function or with `else if`: 97.4%, the compiler joins only from `playSE` on and leaves `b; li a1,2`, the game has one `bnez`. `else { return 0; }` with one end 83%.
- cPl08 `r1_Attack_ryuha5`: without 97.5% (one `bnel` for `bnez`); `>= 3`, `%= 3`, the sound first, an inline `isFrame()`: worse. `r1_l2Attack`: without 96.8%; the state in a local or `seq` at the top the same; `mat` at the top 85%.
- r007 (and r009, same code, no mark) `room_TimeEffect`: `time = gameFrame; time += 230;`, `time += 230`, a local for `gameFrame`: 69%. Next: a getter for `gameFrame` (the test did not compile, the reason was not read).
- Not looked at: cEmGroupInfo `move_act_wait` (next: `do { } while (p)` or `while (p)` with `p = next; continue;`), cPl02 `r1_Attack_ryuha2`, `include/cParts.h`.
- cDebug `ftoa`, the `goto end` that all length checks share: `return text;` at each place 81%, also through a local; the first check in the `for` 97.2%.
- cWeaponSelect type09 (`cell`), once more: the index through a cast, `& 3`, set inside of the brackets, in `i`, `no % 4`, a pointer to the row: 49 to 94.4%. The table's address needs its own register there ($a1).
- cMemoryCard, cGallery: a variable that another file uses too must not be declared `extern` in a header that its owner includes: the order of `.bss` follows the first declaration. So `MPoly` is declared in cTitle, and `mcapp.h` has a guard.
