# Rooms

- A room is one file `src/modules/rNNN.cpp` + `include/rNNN.h`: one class per event (`cEvNNN_Name : public cREvt`, only `Event_Init` / `Event_End` of its own),
  then the class `rNNN : public RoomBase`. `r012` is complete: copy its form.
- `r_Initialize`: `set_StMsg`, `set_All_Event_Num`, `set_Event(number, &event, data, camera, NULL)`, then local arrays with their initialiser
  (`CHRCHCKSETONLY`, `HOESETONLY`, `GENESETONLY`, `ROOTMOVEONLY`), each one right in front of its `set_...`.
- Models of the scenery go through one variable for the whole function: `mdl = pScrSetWork->mdl[N]; mdl->Forced_Hide_On();`. Without it the registers differ (`r011`, `r012`; `r006` and `r00c` have none).
- Events and states are flags: `Flg_on(Sys.roomFlag, n)`; 1 to 223 are the event numbers, from 224 on the state of the battle (`ROOM_FLAG`).
- Every compiled inline member of the header must exist in the game: `classes.py CLASS` lists them ("inline").
- `RoomBase` is complete, all members in `include/RoomBase.h` have names. The base runs everything: a condition (`set_Chara_range`, `set_Hit_Obj_Event`, `set_Dead_or_Alive`, `Set_TimeEvent`) sets the room flag with the number of
  an event, `check_Event` starts it and `move_Event` calls `Event_Init` (screen black, data loaded) and `Event_End` (back in the battle). For a room only the tables and these two functions are new.
- Conditions: `check_Generater`, `get_Root_Move_flag`, `isInternalSquare` (min x, max x, min z, max z), `checkSquareSE`. Switching on again: `revive_...`. Texts: `call_Msg`, `call_GateOpMsg`; panel: `setMissionPanel`, `set_PanelAfterMsg`; music: `change_StageBGM`, `fadeout_StageBGM`.
- The classes of the events stand in the header in the reverse order of the inline functions that `newunit.py` lists. A constructor with an `INCLUDE_ASM` line of its own is defined in the `.cpp` (`r006`), one in the inline list in the class (`r011`).
- `CamWork` as base and `0x640` in the `lq`: the inline `CamWork.get_pos()`.
- Local tables of `VEC` are copied with `lq`/`sq`, those of the `..ONLY` structures with `ldl`/`ld`. File tables end with 0xff and are walked with a `u8` index.
- "The message is shown now or was already shown" (`isMsgPlay(no) || !isMsgStacked(no)`) is a macro in `r003`; as an inline function it does not match.
- `EmCtrl.emDrawMax`: how many enemies are drawn; events lower it before a big scene. `cCockpit::setMultiGauge`: the gauge of a room's own count (r005). Its flags for "said once" and "message, then action" are the pattern for a room with a story.
- Every room is complete with its data. Strings in front: `cScrSet.h` before the room's own header in `r00f` and `r012`; type names stand in the order of the classes. `r00f` is the same battle as `r012`: compare first when a room looks like another one.
- `r00c` hides its gates without the variable `mdl`: `pScrSetWork->mdl[N]->Forced_Hide_On();`. When only the registers of a gate function differ, try the other form.
- Steps of a room as member functions: `void (r00c::*panicMove)();`, set with `= &r00c::name`, called with `(this->*panicMove)()`; in the asm an unaligned 8-byte copy from `.rodata`.
- `Set_TimeEvent(n, frames)` also sets flags that belong to no event: name them in an `enum FLAG` of the room.
- Sounds of the stage: `SndSE.seReq2D / seReq3D(Game.get_pRoom()->get_stageBankNo(), ...)`. Four floats for `isInternalSquare` are a `VEC`, not an `f32[4]`.
- `MSG_BEGUN(no)` and the messages 499 / 510 are in `RoomBase.h`; the wheels of a stage hit with `ATK_CK_WORK` (`Damage.h`), `r00e` does the same as `r004` (`HagurumaInit`).
- A room that repeats a sound (`Sys.vsyncCount % n`): the test for `ROOM_FLAG_END` first with a `return` of its own, then `if (old >= count)`. In one `&&` the registers differ.
- Tables of model numbers in `r_Initialize`: `i`, `j`, `no`, `mdl`, `parts` declared once for all loops, `no = table[i]; mdl = pScrSetWork->mdl[no];` (r004). `getPartsPtr(j + 1)`: the loop then starts with `j` itself.
- `r002` draws only the areas in sight: a table per passage, flags "hidden", and a scene switches everything on and back (`dispAllArea`, `resetDispAllArea`).
- `r00a` and `r009` have every function. Constructors of the events: `cEvNNN_X() {}` in the class (`r00a`), or written in the `.cpp` when `newunit.py` lists `__NNcEv...` (`r009`).
- A list of models: `for (i = MDL_A; i < MDL_A_END; i++) pScrSetWork->mdl[i]->...`; when only `$v0`/`$v1` are exchanged in the loop, take `mdl = pScrSetWork->mdl[i];` first (`disp_ctrl` of `r00a`).
- One value read once in the asm but in two registers (`lw a0; daddu a2, a0`): two variables that both read the same global (`SEMove` of `r00a`).
- An inline getter in the class `rNNN` itself is always compiled: do not add one that the game does not have.
- `r008` has every function: the same castle as `r00a` (models, sounds, `SEMove`). Two loops over models in one function: when their registers differ, give each loop its own `int i` (`cEv008_WIN::Event_End`).
- `memset` and single `sh`/`sb` for each element of a `..ONLY` list, then a copy of the whole: its initialiser takes values from another local table (`hitMdl` in `r008`).
- A last frame that is stored on every path (`seFrame = frame;`): an early `return` with its own copy of the stores changes the registers (`r_NotStopPause_Move` of `r001`).
- An inline `if (p == NULL) return 0; if (flag) return 1; return 0;` has two `jr $ra` when it stands alone, and `li 1; movz` where it is used (`die_check` of `r001`).
- `SEMove` of `r007`: the first test is `ROOM_FLAG_END`. A gauge of a unit's losses: `down_ArmyGauge` / `check_ArmyGauge` of `r00b`; a model with a motion of its own: `cScrSetMdlWait` (`move_Battery` of `r007`).
- A pointer behind members (`rootMove[i].unit->begin` / `->end`): written out each time matches (`down_ArmyGauge`), a local `unit` gives other registers.
- `CamWork.get_dir()` for the direction of the camera, not `CamWork.dir`.
- `r00d` has every function. A table of pairs read as `(i * 4) | 2` in the asm: a flat array with `tbl[i * 2]` and `tbl[i * 2 + 1]`, not a struct or `[][2]` (`disp_control`). A walk over `list[i]` that copies the pointer (`daddu`): a local for the list, then an index (`dispAllArea`).
- `cScrSet::mdlNum` (0x7B8): how many models the room has. Asking for another room from an event: `dynamic_cast<r00d *>(Scenario)->BgmReq(...)`.
- `r00e` has every function: the cogwheels of `r004` (`getPartsPtr(j + 1)`, never `j`), the sounds of `r00a`. `i * 6` and `(i * 2 + i + 1) * 2` side by side = a flat table `tbl[i * 3 + 1]`, not `tbl[i][1]`.
- A loop over a list of models that is one `nop` too short: `mdl` declared at the top of the function and set in the loop (`disp_control` of `r00e`).
- `r010` has every function. A `switch` over 0 to 3 whose asm tests 1, 0, 2, 3 without a `slti`: its variable is unsigned. Something that can be hit without being an enemy: `EmCtrl.crateSetYarare` (`SET_YARARE`); the clock: `cCockpit_EventTimer`.
- `RoomBase.cpp` is complete with its data. The strings at the start of `.rodata`: "pkrt" comes from `cRoot.h` (through `cEmCtrl.h`); "cObj.h" with a capital O = include `cObj.h` before any header that brings `cEnemy.h`.
- The three template functions at the end of a room (`vector<T>::reserve`) come from inline members in headers that nobody calls there. Found: `cIdDrawManager::InitVector()`
  (`vector<cIdObject *>`; include `cIdDrawManager.h`). Seen in `InitContainer()` (main.cpp), not written yet: the same in `cScroll.h` (`g_rScr`, 0x3874: clear, then `reserve(0x1324)` of `cObjScroll *`).
- The modules in `config/not_rebuilt.txt` are built and linked by every check, so a missing inline function (`r00a` lacked `cCockpit.h`) fails it.
- `room_TimeEffect` of `r007` is the code of `r009` (`gameFrame` at 0x294): `time = 230; time += gameFrame;` matches there; copy it, its parked draft is stuck on just this.
- What an event is about: `python process/notes/roommsg.py 5` prints the messages of `r005` (`call_Msg`, `set_StMsg`) in English. The leaders in `CharacterNameTbl` have their Japanese names, the texts the western ones (Orwik = Ujimasa, Frost = Kenshin, Zaan = Shimadsu, Irdene = Tokugawa, Arslan = Chosogabe, Kahz = Mouri).
- Who a unit is (friend or enemy, there from the start or later, emId of its members, which one is the lord): `python process/notes/roomunit.py 17` prints the file of the units of `r011`.
  Without it "friends come" is a guess: the four units of the trap in `r00e` are enemies. nameId 0 = the lord, 1 to 9 = officers, 10 = at a place where enemies come from, from 24 on friends.
- `Game.lordEscapes`: 1 = the beaten lord flees (his message says so), not that he dies. `setKyoukouAll` is a panic: those soldiers run away (`setKyoukouRtn`) and take four times the damage.
- `sendMsg(no, nextNo, unitNo)`: a unit in the second place is a slip of the programmers (`r00f`, `r012`). `setAtkTblNo`, `set_NotCallMsg`, `Event_RootStart_uniq` want an emId, `unitDispSet`, `Event_RootStart_Unit` a unit.
