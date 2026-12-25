# Idioms: what made a miss match

One entry = symptom first, then the form that matched, then where. Three lines at most.
Search it (`grep`), never read it through. Merge instead of repeating.

Format: `[class] symptom in the asm -> what to write (function that proved it)`

**This list was collected in our decompilation of *Resident Evil 4* (same compiler, build 1.36).** The names in
brackets are functions and files of that game; its helpers (`PutQuad`, `HALT`, ...) do not exist here. The causes hold for the compiler.
Entries that this game proves go under "Devil Kings".

## Devil Kings

- [regs/order] one block wrong by two registers, or an `andi` one place too late in front of a call, all else right: the local allocator deals out a value that in the game had a variable of the WHOLE function -> two small variables that change
  roles between two blocks: `case A: b = arg; a = tbl[b % 4]; case B: a = arg; b = tbl[a];` (ss_w_prog_type10 of the results), or an `int no;` set in both (r1_lAttack__5cPl04). A variable that crosses a call in one block no longer holds
  its reads in front of the calls of the other. Test: list each value of the block as such a variable, times each place elsewhere it could also stand in.
- [regs] constants or addresses taken out of a loop have each other's saved registers, or one too many or too few is taken out -> the number of instructions in the loop decides: `loops.py`. One more or less that leaves
  no code: `eventPoint[i].` for a running pointer, `u32 kind` for `u8 kind`, a value in a local (`f32 size = ...`), a member for its getter (update_EffectPos__12cCockpit_Map, dispBankLoadInfo__6cSndSE)
- [regs] addresses of the elements of a local array (`corner[1..3]`) in each other's registers or stack place -> the size of the table in `gcse.py`; one instruction less by `u32 objFlag = flag & kind; hit = objFlag != 0;`
  for `if (flag & kind) hit = 1;`, both give `sltu` (HitCheckBlock_Poly__10cAtariData)
- [order] `li v1,1; lui v0; sb` where a plain assignment gives `lui; li; sb` -> a setter with a parameter (execSave of cMemoryCard)
- [order] two neighbours at the head of a block, a load comes one place later than its rank -> an empty loop in front of it (`do { } while (0);`, FAKE): its mark holds everything behind it back (pkMtnALLOffsetToPhysicalAddress)
- [order] two neighbours far behind an `if` / `else` that sets one value of several -> all in one statement: `c[0] = c[1] = c[2] = test ? a : b;` (DBG_floor_tile_disp)
- [referent] ".rodata" of a string used by a small helper stands behind that of the function -> the helper is a macro, not an inline function (`KB()` of cSndSE)
- [code] `daddu v0,v1; addiu v1,v0,230` behind a branch, ours a `movn` -> the sum in two steps, the constant first: `time = 230; time += gameFrame;` (room_TimeEffect__4r009, the same code in r007)
- [code] `this + offset of the member` made first and the index added to it, for several members of `list[no]` -> `list[no].member` written out at every place, no pointer or reference to it (SetupPlusParameterI)
- [order/regs] an empty `do { } while (0)` or a flag set by an inline helps -> a value read and not used through `getPartsPtr(0)`; a `bool x = false;` in front of the loop with `if (x)` in it (PenClothMove3)
- [flow] `switch (getAction())` that jumps back to its top while the constants stay inside -> `top:` and `goto top;`: every form of a loop takes them out (act_MissionPanel, execute__7cOption)
- [regs/order] an address of a global used in both arms of an `if` and behind it: the game copies it in front of the call in one arm (`lui v0; move s3,v0; jal`), ours behind the last call -> `gcse` puts the copy at the end of a block, so a
  condition that leaves no code stood between two calls of that arm; `do { } while (0)` does not end a block here (setSpComboLight__3cPl, FAKE). A dump of `gcse` shows it: "PRE/HOIST: end of bb N".
- [regs/order] `slt` in front of `addu`, the game the other way round, no order of the statements helps -> the result of the sum is another variable than its operand: an inline function with one `return` per case, the comparison first
  (spDownCk__3cPl). A value in `$v1` that another one avoids lives in one block only: compute it inside of the `if`, the slot of the branch is filled from there.
- [flow] two tests of the same member behind each other, `if (x == 1) f(); if (x == 1) { .. }`: ours jumps from the first to behind the second, the game tests twice -> a local with a first value stands
  between them and is set in the second block: `int isOn = 0; if (x == 1) { isOn = g(); if (isOn == 1) ..` (setEvtMot__6cEvent)
- [regs] a scratch value sits in the argument register of another call than the one it goes to (`lw a1; addiu a2,a1,n`, ours both `a2`) -> one variable for the whole function, `no`, which elsewhere is the argument
  that goes into `$a1` (evtMove__6cEventUi)
- [order/regs] one argument copy (`daddu a0,s0`) stands too early in front of a call in a function whose result nobody reads -> it returns the result of its last call, `return DmCtrl.attack_ck();`; change the
  type in the header first: `variants.py` leaves a version that does not compile out without a word (Attack_ck_no_enemy)
- [regs/code] `1 << n` tested twice, load and `li 1` exchanged -> one `u32 bit` for the whole function and `flag & bit` (ss_w_prog_type06__13cPlayerSelect)
- [regs] an unused variable makes registers or places on the stack right (table of `gcse`) -> calculate the window with `gcse.py` (size of the table, shift of the registers), then take the real getters that give it: `setMotion(getMotionPtr(), .., getSequencePtr(), ..)`
  +2 instructions, +4 registers (r1_Attack_ryuha2__5cPl08); a test of a flag through an inline that returns `(flag & x) != 0` +1 instruction each, `return flag & x;` none (setHomingData__5cPl07); `u8`/`u16`/`int` getter +1, +1 to 2; `motion.getX(half)` +0, +10.
- [code] a constant is loaded (`li $v0, 11`) and nothing reads it -> an `if` on it with the same statement in both arms, `if (kind == 11) n++; else n++;`: merged after the registers are dealt out,
  so the variables in it also count more uses (Mem2vram_addr_id: 90.6% to 99.1%). An empty arm leaves no trace.
- [any] a parked draft that missed by a place or two -> compile it again after its headers changed: memorySizeOverCheck matched unchanged once `ftoa` was declared right.
- [data] a complete file has its global variables at exchanged places in `.bss` though they are defined in the right order -> the order is that of the first `extern`: put the header into the game's order (`*_tick`, main.h).
- [flow] two arms share only their last `sq`, `b` with the `lq` in its slot, while ours stores in both arms -> the statement behind the outer `if` stands at the end of both of its arms: the inner arms then end in front
  of code, where one equal instruction is enough to join them, in front of a jump it takes two (Oba_set_pos__4cOba)
- [order] a row of `x = 0;` in the middle of a function's end, two of them exchanged -> try each statement as the last one: the store that comes first in the game was the last in the source (Oba_free__4cOba)
- [flow] the address of a local (`addiu s2, sp, n`) is set once more in a block that ours enters with the register already right -> in the game two jumps go to that block, in ours one: one body for both tests, `if (a && b) x; else y;`, not `y` written twice (r1_Attack_ryuha0__5cPl11)
- [order] a sum for a call and a store in front of the same branch, only these two exchanged -> the variable of the sum is local to its `case`, not shared with a later one (r1_Attack_ryuha3__5cPl10)
- [regs] a variable set in each `case` of a `switch` has a saved register too early or too late (`lreg.py`; before 24 December it calculated for `-O1`, its older numbers are wrong) -> cases with the same value as blocks of
  their own, in the order of the numbers: `case 0: no = A; break; case 1: no = A; break;`. The copies are joined after the registers are given, but each equal first value doubles the length once more, and another
  value between ends the doubling. Sign: the block of `case 0` stands behind that of a later case (Item_mdbPtrSet, Item_t32Load__16cComboRewardCtrl)
- [code] `loop.c` leaves a constant in the loop that the game takes out, or the other way round; only senseless `size++; size--;` pairs help -> a counter is raised by an inline with a
  reference, `static inline void AddPrimSize(int &size, int num) { size += num; }`: each call is three instructions until combine joins them (CalcUsePrimMemorySizeTest__12cOriginParts, CreateDmaPrimData: `SetDmaTag()`)
- [regs/order] several values computed too early or late in front of a loop, `i * size` stands there though only the loop uses it -> a pointer variable got its first value there, `parts = list[i][0];`, and is set
  anew in the loop: the load is dead, the multiplication stays (cPartsManager::PrepareTrans)
- [flow] `beq 5; beq 6; bne 7` to one body, ours makes a range test or, with `else if`, a `movz` -> the member through its getter in each test: `if (get_attackStep() == 5 || get_attackStep() == 6 || ...)` (r1_lAttackBack__5cPl08)
- [regs] two loops that copy a matrix, or two places on the stack, only their registers or offsets differ: `gcse` orders by register number and by size of its table (`gcse.py` prints both).
  A value read and not used in front of it moves them (`motion.getMotionNo(MOTION_HALF_0)` = 10 numbers); compute how many are missing, do not guess (r1_l2Attack__5cPl08, setHomingData); an inline getter in place of the member (`get_motStopTimer()`, 1 instruction each) turns the size of the table (r1_Attack_ryuha4__5cPl12); so do `getFrame()` into a local (10 numbers each) and `get_nowAttackType()` (r1_Attack_ryuha2__5cPl10).
- [code] `bnez; andi v0,v1,3` with the member still in its register behind an `if`, ours loads it again -> the `if` ends with an inner `if`: any statement behind that one is enough (r1_Attack_ryuha5__5cPl08)
- [order]/[regs] constants (4, 2, ..) loaded earlier or in another order than they are stored, ours by first use -> a counter that the compiler works out leaves them behind:
  `int no = 0; setAttackTbl(this, no++, ..); setAttackTbl(this, no++, ..);` instead of the numbers 0, 1, 2 (Initialize__10cPlWep0700, 0100, 0301, 1300)
- [order] `lui/addiu Game` (or another global object) stands in front of calls that do not use it -> `cGame *game = &Game;` at the top of the block and `game->` in it (init__11cRoomResult)
- [flow] a store through `$s3` in each arm with `daddu $s3,$s6` in front of it -> `bar = &work[N]; bar->w = x;` written out in every arm, not once above the `if` (score_move__11cRoomResult)
- [order] a row of `x = 0;` where our last one comes out first, right behind the stores of other values, and the game has it in the slot of `jr` -> the members with other values are the last statements, all zeros in front (evtDataLoadInit__6cEvent)
- [order] constants loaded in another order than they are stored -> the early one is set once more further up (Initialize__10cPlWep0700, 0100)
- [regs] loops behind each other have their values in the same saved registers or stack slots, ours in others -> the variables (`num`, `numInst`, `parts`, `to`, `toCloth`) stand once at the
  top of the function and all loops fill them (cPartsManager::PrepareTrans, PenClothSet; which ones: try all selections with `--variants`).
- [flow] `sltu; bnez L; b M; move v0,zero; L: lw v0` for an element of a small list with its number -> an inline getter with `if (no >= num) return NULL; return list[no];`, not `? :` (cOriginParts::GetPartsTag).
- [regs/code] a loop `li 3` .. `lwc1; swc1; bne -1` copies the four floats of a `VEC` -> a plain array assignment, `start = pos;`: this compiler allows it and copies element by element (moveY_jumpD_sub__7cEmBase)
- [order/flow] a member such as `child` is loaded before everything else in front of a call, or one label behind a jump is aligned to 8 for no reason (`nop`) ->
  `getPartsPtr(0)` instead of `child`: its loop vanishes, but the mark of the loop stays (em_kage_del, em_base_seq_move, Main of cEmBase)
- [regs] stack places of values kept by `gcse` in another order: place of `register r & number c` = `(13266 + r + c) mod size`; the size was turned by small getters (`getWep00Ptr()`, one instruction each) (em_base_seq_move)
- [code] `addiu -0x21; and` where `flag &= ~0x20` gives `lui; ori; and` -> the word is an `int`, not a `u32` (_Motion::flag)
- [regs/code] a small constant is stored from a register that an earlier `x = 1;` set (`sb s3`), the game loads it anew (`li v1,1; sb v1`), or the other way round -> anew = a setter
  with a `u8` / `s8` parameter (`em->setEmType(1)`), shared = a plain assignment (CreateEm__7cEmCtrl5eEmIdUc)
- [order] stores of an inline constructor in another order in one of its places only -> the order of its statements: compare all places, each one excludes some orders (cEnemy(), in CreateEm)
- [flow] a test of a member that was tested just before is not skipped (the jump goes to the second `lbu`) -> the second test is in an inline function with a `u8` parameter (Main__7cEmBase)
- [flow] the arms of a `switch` that all call the same function: ours joins them far up, the game sets up all arguments in each -> `getPartsPtr(0)` for `child` in the arguments (em_atk_eff_call__7cEmBase)
- [code] a member is loaded once for several uses, ours loads it anew after each store -> a local for these uses, but the last one through the member if the game loads it again there (em_base_initialize)
- `cc1plus: exit -11` without a message can also be a missing brace in the source (guard_move).
- [regs] two callee-saved registers of a loop swapped, everything else right; permute.py finds only senseless code with one instruction more -> one statement more that leaves no code:
  `default: line = 0; return;` in the `switch` in front of the loop (Tim2LoadTexture of libgs).
- [code] a constant step is copied into a second register in front of the loop (`li v0,1024` .. `daddu s5,v0`) -> the pointer has another unit than the constant: `QWORD *p; p += size / sizeof(QWORD);` (Tim2LoadClut of libgs).
- [code] `x > 47` as `li 47; slt` instead of `slti; xori`, while `-47` beside it is an immediate -> a local `int limit = 47;` used as `x > limit` and `x < -limit` (convertAnalogStickValue of pad).
- [data] an empty function with a stack frame, and texts in .rodata that nothing uses -> switched off prints: `return;` with the calls behind it; the frame is the room for their arguments (Pad_mess).
- [flow] range check of an index: ours `bnez` with the good case last, the game `beqz` with the good case first and the error last ->
  `if (no >= MAX) { return -1; } ...; return 0;` in the source: the error test first (flSpuMapGetBankSize, mlMemMapSetPhdAddr)
- [referent] one or two constants in other callee-saved registers, another one loaded anew in the loop -> a block stands twice in the source,
  `if (a) { X } else if (b) { X } else { Y }`; the compiler joins the copies late, their uses count for the registers (mlRpcQueueSend)
- [regs] `p->next` tested and then assigned, value in the wrong register -> no local, write `p->next` three times; `break` out of the
  `while (1)` with one `return` behind it gives `bnez`, a `return` inside gives `bnel` (mlTsbRequest)
- [regs] `x[i] += v` on a struct cast to `int*` has its address in one register less -> the object is an array, or has a pointer to the element (cseTsbRequest)
- [calls] a memset of a small struct is there as a call, ours clears it with `por`/`sq` -> a small inline function with a pointer: `memset(p, 0, sizeof(*p))` (PlaySe)
- [regs] a function that only hands on to another one, saved parameters in other registers -> it returns the other one's value: `return f(...)` (SendBd__4CCse)
- [code] a local vector `{0,0,0,0}` lies on the stack and is loaded again for a later copy, ours stays in a register -> the copies are in an inline method
  that takes `const VECTOR &` (Init__7CCseDmc, SetListener)
- [code] a setter copies its value first (`mov.s $f0,$f12` or `andi $v0,$a1,0xffff`, then the store from `$f0` / `$v0`) -> it returns it: `f32 set(f32 a) { return z = a; }` (DrawZOn__9cIdObjectf)
- [regs] `addu $s0, index, base` and the base in `$a1`, ours the other way round -> no pointer to the entry, `table[no].x` at each place (IDSave_ReadIDPartsData)
- [code] `andi x,v,0xff` where ours has a plain move or nothing -> `u8 x = 0; x |= test ? A : B;` (SeReq3D__7CCseDmc)
- [flow] `beq` over `b` to the end with `li v0,-1`, ours one `bne` -> an address that is used after the test is computed before it in the source (PhdMerge)
- [regs] a long function with many registers changed: one variable per role for the whole function (`in_progs`), and the counters `= 0` before
  the first store of the block; a sum in two steps with a variable for the first (PhdMerge). Combine such ideas in one `--variants` file, one alone looks worse
- [regs] after a call `$v1` where ours has `$v0` for the next address -> the function called returns a value that nobody uses: `int sendMsg()`, not
  `void` (`tools/abi.py` says so); the caller cannot use `$v0` at once (r012 Event_End)
- [regs] `lw v0,X; lw v0,n(v0); sw a,m(v0)` several times, ours has `$v1` in the middle -> one pointer variable set anew each time (r012 GateOpen)
- [code] two registers with the same `%hi` in a loop, one a copy of the other -> an inline getter with a loop in it: `getPartsPtr(0)` (SuisyaMove)
- [regs] two stores to a local struct in swapped order -> swap the two statements; the scheduler turns two equal ones round (flSifRpcInit)

## referent

## calls

- [flow] a loop with its test at the top and `b` at the end -> the test calls an inline function: `i < getArrayNum()`; `i < num`
  gives a test at the end (cMapMgr::move). Write the plain `for`, not a `while` with `i++` in the middle (construct, room).

- [calls] the same call twice in both arms of an if, ours only once -> assign to a variable in both arms and `return p;` after it; `return f();` in each arm is merged (mem_alloc)

## flow

- [flow] `bltz` where the game has `bgez` over a shared `return false` -> guard first (`if (!ready) return false;`), last test positive: `if (x >= 0) { ...; return true; } return false;` (MemCreateHeap)

[flow] dead `b` pairs at the end of a `-O0` function (2, 3 with a return value; or 0 and 1): the function before it decides. One that
returns a local variable or its parameter takes them away for all that follow, one with a `switch` brings them back (em10; em40 isEffJpn).
[flow] `beq` to a block at the end that loads 0 -> test the other way round with the early return first:
`if (type != 1) return 0.0f; return x;` (getBulletRatio)

- [flow] a switch over 0, 1, 2 tests `== 1`, `== 0`, `== 2` with no `slti` between, ours has one -> the variable is unsigned (CseSetSoundMode)
- [flow] a switch tests ranges (`slti 0x30`, `0x5A`, `0x58`) that all go to the default -> cases with the default's body, written
  out in front of `default:`; which test comes first tells how many there are on each side (systemMeta in ealMidSeq)
- [flow] a `return x;` out of a loop that does the same as the code behind the loop -> `break;`; it changes also how addresses
  in the loop are made (`sym+4` from a register instead of its own `lui`) (mlRpcQueueSend)

## code

- [code] `ldl/ldr` + `lw` + `lb` for a string copy, ours has `lwl/lwr` -> `strcpy((char*)p, "...")` with p a pointer to a structure of words, not `char*` (SystemMemInit)

[code] `nop; nop` in front of `div.s`, `sqrt.s`, `div` in the middle of a block -> the division begins a
statement: give it its own line, `x = a * PI; x /= 127.0f;` (cPenWind::set)
[code] `pG->flag |= A; pG->flag |= B;` is one load for us, the original loads `pG` again -> the flag is
set by an inline with a reference or pointer, `FlagOn(pG->flag, A)`, em40 has Flg_on, STA_ON, DBG_OFF (HoldBinocular)
[code] a loop compares with a register that holds a constant (`slt` instead of `slti`) -> the count
is a variable set before the pointer: `int n = 75; COMB *p = tbl;` (itemCombineCheck)
[code] a constant stays in a saved register across calls, `addu x, x, $s2` at the end -> the variable starts with it:
`u32 r = 0x3f800000; r += Rnd() + ...;` (fRand0_1)
[code] the parameter's register is overwritten by `movz` -> assign to the parameter itself, `if (no == 0xff) no = 0x40;` (FlrAtSetDefVal)
[code] `andi x, id, 0xff` before `srl`/`andi 0x1f` of a bit field -> an inline with a `u8` parameter (IDSystem::setCk)
[code] the register keeps a member's value across a branch where ours loads it again -> a local
variable: `u8 no = t->ptn;` (cEsp4b::SetFreeWork, MotionCheckCrossFrame)

[code] a structure on the stack is used through a saved register inside a loop (`addiu/daddu $s2, $sp`), directly before it
-> a pointer variable to it, `SET* hs = &set;`, used everywhere (CameraMotion::move)
- [code] `memset(&x, 0, 16)` on a local is a call, ours is `por; sq` -> through a pointer: an inline `clear(X* p)` (mlSeKeyOn)
- [code] `lw v0; jr ra; nop`, ours loads in the delay slot; the same variable loaded again in one statement -> `volatile` (mlRpcQueueGetNumVtransReq)
- [code] `ori a, i, 0x80; or b, a, b` in a loop, ours has moved `| 0x80` out of it -> a variable of its own: `u32 track = i | 0x80;` (stopNotes)
- [flow] `while (*REG & BIT) { }` tests once before the loop in the game, not in ours -> it depends on what stands before it: a call does it (SyncPath); behind an
  inline function count the rounds: `for (i = 0; *REG & BIT; i++) { }`, the counter disappears (GSWait)
- [code] `slti x, 15; movn` where ours has `li 14; slt; movz` -> change the parameter itself, `if (no >= 15) no = 0; type = no;` (VIF1Vu1SetMpg)

[code] `pG` is loaded again after a store to a member, ours keeps it -> the store goes through a reference: `SetDataAdr(field_0x3f0, ...)` (cObjRuger::init)
[code] `addiu s0,s1,0x320` kept for a member object, then `lhu 0x1E(s0)` -> an inline member function of that object: `atari_info.off()` (cObjRuger::init)
[code] a float constant one bit off -> it was calculated: `2.86f / 5.0f`, not 0.572f (cObjVp70::init)
- [code] the loop's counter is copied to another register behind the loop (`daddu a0, s0`) and used there -> a second variable set before the `break`: `dir = i; break;` (DVDNameToIDPlusNo)
- [code] `sh/sw` of a member through `index + (base + offset)`, others of the same structure through `(base + index) + offset` -> the first ones are casts, `*(u16*)pad[i].button`; the second plain members (PADRead)

- [code] `lbu 1(p); andi 1` for bit 0x100 of a word, ours `lw; andi 0x100` -> the bit goes through a `u8`: `u8 keep = (flag & 0x100) >> 8;` (cSofdec::DispReset)

- [code] a dead `sll x, 24` (or another test's first half) in front of a calculation, and an `andi` behind it that ours has merged -> an `if` whose two arms give the same code: `if (v < 0x80) v = 0x7F - v; else v = -(v - 0x7F);` (convertStick in ps2pad)

- [code] `mtc1 $zero, $f20` behind a call and used for comparisons, stores or arguments, ours makes a new zero at each place -> a local set to 0.0f before that
  call and set a second time later, even if nothing reads it: `f32 length = 0.0f; ... length = capVu0LengthAB(a, b);` (cCamera::Set_ViewPosition, CheckViewVolumeXZ).

## regs
- [regs]/[order] in a loop with calls ours takes an `addiu` or `lui` of a later block up into an earlier one (before the first `jal`), the game leaves it (or the other way round) -> the first scheduler
  moves over blocks only when the loop has at most 10 blocks and 100 lines of RTL, **notes counted**. Every inline function and every block with a declaration adds notes and no code:
  `roomFlgOn(no)` around `Flg_on(Sys.roomFlag, no)` (checkRescue__4r000). Test it with a few `{ int x; }` in the loop; if that matches, look for the missing small inline functions.
- [regs] in one block all scratch registers are shifted, as if one more value lived in it that leaves no code, or a `daddu` copy is missing (`p` in a loop over parts) -> the variable has a first value that is never read:
  `cParts *parts = NULL;` in front of the loop, `parts = getPartsPtr(..);` in it. Without it cse uses the result of the inline function itself; with it the variable's copy stays to the end and is its own value of that block
  (cInstanceParts::PrepareTrans; cse.c, make_regs_eqv: the first mention lies in front of the block). 2,600 orders of the statements had not found it.
- [regs] a scratch value has the register of a call's argument (`$f12`) though nothing copies it there, ours the first free one -> preferences pass over in `a = b + c` between `a` and an operand that dies there,
  only when `a` is a variable of its own: `f32 number = value + half;` and `number` from there on, not `value += half;` (ftoa of cDebug; global.c, expand_preferences).
- [data] the string of behind a loop stands in front of the one inside -> the end stands in the loop: `while (1) { x = f(); if (x <= 0) { log("end"); break; } log("found"); }` (fopenTest__6cDebug)
- [regs] `addu a1, index, base` where ours has `base, index` -> a pointer variable: `u8* from = x.offset % 2048 + x.buffer;` (DVDReadExec)
- [order] `lui` of a flag's constant before the `lw` of the flag word, ours after it -> an inline with a reference, `check(volatile u32& flag, u32 bit)` (DVDReadAsyncPrio)

- [regs] the address of a member counts from another base than ours -> the store goes through a cast, `*(u64*)&packet.clear.rgbaq = ...`, as in Sony's samples (ClearVRAM)

## order

- [order] two constants or an `ori` one place off -> swap the two independent assignments in the source (temp_mem_alloc); a structure filled with constants: its first loaded constant is the first statement (SystemMemInit)

## data, virtual tables, static objects

- [data] inline functions of a unit come out in another order (`deadstrip`: "function N is X in the game") -> the order of the class
  definitions: the unit class stands before its manager, `class cMap` then `class cMapMgr` (map_obj). A template member that comes
  before the static constructor is not `inline`, one behind it is.
- [data] a varargs function saves one register too many -> give the last parameter a name, `log(char* format, ...)` (cManager<T>::log)

- [data] variables with values stand in `.data`, and `static` ones without in `.bss`, in the order of their definitions (ps2os)

- [data] a unit's `.rodata` begins with "bad_alloc" -> `#include "new.h"` (ps2vi, ps2gif, ps2vif1, ps2ot)

- [data] constants without a name stand before the virtual table in `.rodata`, ours come behind it -> `static const` inside the function that
  uses them, not at the top of the file (cObjRuger::init, moveReload). `try.py` does not see it, only `check_files.py`.

- [data] a variable without a value lies at another place in `.bss` than its line in the source -> the order is that of the first declaration, `extern` in the header included: put the `extern` line there (ps2scheduler)
- [order] `lui s0, %hi(var)` before a call whose result goes to `var`, ours behind it -> the types differ, a conversion stands between: `static u32 size; size = getSize();` with an `int` function (CARDIconAlloc)

## vector unit

(the blocks and their functions: guide, "Vector unit and 128-bit code")
[code] 16 bytes copied by `ldl/ldr/sdl/sdr` where ours has `lq/sq`, or the other way round -> `Vec` (aligned typedef) against
`tagVec`, or the copy is that of a struct around it.
[code] `addiu v0,v0,16; daddu v1,v0,zero; sw v1,0(sp); sw v1,0xC(a1)` after a `sq` -> asm output `"=&r"` on a member with input `"0"`:
`PutQuad(otw->ptr, ...)`. A zero loaded long before its quadword = a `u64` variable that is 0 there.
[flow] clamp: `acosf(c < -1.0f ? -1.0f : (c > 1.0f ? 1.0f : c))`, or the parameter itself assigned (VecAngle, GetDistAlpha).
[flow] -O0: `b; nop; b; nop` at the end of a void inline function, or none: it depends on the order in the header, none after
the first function with a `register` variable that is returned.
- [order] a plain global or static is loaded before a store to a member, the game loads it after -> not our compiler any more (`tools/late_loads.py`):
  look for a local copy of the pointer or value in the source that should not be there
- [code] `andi v, 0x800; sltiu v, 1; beq v, 1`, ours `sra; xori; andi` -> an inline with the flag as parameter compared with `true`:
  `bool isOff(X* p, u32 flag) { return (p->be_flag & flag) == 0; }` (ESP_IsActive)
- [code] two `|=` on the same byte are not merged into one -> another member is set from a table between them (cEsp4c::SetFreeWork)
- [code] a list walked with `now = obj; obj = next` has an extra register or the test as `bnel` -> `T* obj = active; while (obj) { T* now = obj; obj = (T*)obj->next; ... }`, the members themselves and not `getActiveWork()` / `getNext()` (cObjMgr::move)
- [regs] two float registers swapped in `x * x + z * z` against a constant, in two places of a function -> one variable for both, `length = ...; if (length > 2500.0f)` (Obj1c_Slide)
- [code] a flag test `(r_no[0] == 1 && r_no[1] == 0)` returned: `movn` -> `if (...) { return 1; } return 0;`, `sltiu` -> the expression itself (cObjBell::ckBreak)
- [order] `li v0,1; sb; li v0,2; sb` where `setRno(1, 2, 0, 0)` loads both first -> the four `r_no[i] = ...` written out (cObj1c::setCrashBig)
- `lui; addiu $v1; ...; daddu $s0, $v1` in front of a loop over an array, where the plain loop has `addiu $s0` directly: the body is an inline function that takes `&tbl[i]` (PreTexRender).
- A static number read again after a store into a member: `u32& num = tbl_num;` at the top (GetTexRenderMgr). A struct around it would match too but is aligned to 8 in .bss.
- `x >= N` tests with products: no variables for the differences, the whole expression each time, `||` (areaHitSquare). `andi` behind the `sb` of the same value: `switch (data->type)`, not the parameter (AreaDataInit).
- [flow] `li v1,4` / `bnez` / `li v1,5` where ours always makes `movn`: the choice stands in an inline function with a small return type and two `return`s, `inline char f(p) { if (!x) return 5; return 4; }` (AdaBow_ready00).

[regs] `-O0` matches, at `-O1` only the saved registers are dealt out in another order -> one variable that is used in two branches is two, each declared
in its own block (`bool hit = true;` in both); they share one stack place at `-O0`, so nothing shows there (Em10_R1_3D, 3F)
- [flow] `bne` and two `li` into the same saved register where ours always makes `movn`/`movz` -> a `switch` with cases written out in front of `default:`, `case 8: end = 32; break; case 7: case 0x21: default: end = 40;` (Shotgun_fire01); `sltiu x, 5; beqz; li 3; li 2` = `u32 r = Rnd() % 10; switch (r) { case 0: .. case 4: a = 2; break; case 5: .. case 9: default: a = 3; }` (Em36ParasiteSet). No second value, no FAKE.
- [regs] A pointer sits in `$a2` though `$v1` looks free: it is read earlier than its use, before a table index that needs `$v0,$v1,$a0,$a1`. Read it into a variable in front of the comparison (Rifle_reload).
- [code] `addiu v1,zero,-0x11` before the `lw` of a `u32` flag word where `&= ~0x10` gives `lw` and `lui/ori`: the flag is cleared with `Flg_off(&word, no)` (Rocket_down00).
- [regs/flow] The constant of a compare in `$v0` where the original has `$v1` (and one `sb $v0` less, not joined): the two statements in front of the `if` stand in the other order; the first allocation still sees them (cEsp03::SetFreeWork).
- [order] `sh` of a flag word in the middle and `swc1` in the slot of `jr $ra`: early `return 0;` first, then the float member, then the flags, `return 1;` (cEsp03::SetFreeWork).
- [code] `lwc1` of a work member again behind the store of its neighbour, where ours keeps the value: the pointer is declared `WORK* wk = NULL;` and set to `&work` below; then the compiler no longer knows that it is not the stack (cEsp4e::move).
- [code] A float constant of a loop is moved in front of it (`$f20` and up, saved): it stands in a variable at the top of the body, `float ofs_x = 1792.0f;` (esp09).
- [code] `ori $v0,$zero,0x8000; or` in a GIF tag where ours has `ori ..., 0x8000`: the tag is made in an inline function with `eop` as a parameter (esp09).
- [regs] several simple loops one after the other, counter and pointer exchanged in all of them ($v1 / $a0) -> one `u32 i;` for all loops in place of
  `for (u32 i ...)`, each with its own pointer (EspRoomInit); a loop with calls keeps a counter of its own.
- [order] `and x, 7` before `srl x, 3` in `flag[no >> 3] &= ~(1 << (no & 7))` -> `u32 idx = no >> 3;` in front of the bit (EspCoreKindOff).
- [flow] one `return 0` in the middle that a later test jumps back to -> the last test the right way round, `if (ok) { ...; return 1; } return 0;`, the tests before it with an early return.
- [flow] `beqz x; sw zero, m` (slot)`; b end` where ours has one `bnez` to the end -> `m = 0;` stands in both branches, not in front of the `if` (Em39DamageCk).
- [code] In a loop, the constants of a `switch` sit in saved registers together with `x = 1;` of the bodies, in the game they are loaded again: loop.c joins a later constant with an earlier one of the same or a wider type (Em39WarpCk, parked, not solved).
- [flow] `bc1tl; li v1,1` where ours has `bc1t; li; li; movn` for `if (f(a, b) <= r) { ret = 1; }`: put the result into a variable first, `f32 dist = f(a, b); if (dist <= r) { ret = 1; }` (cameraHitCheck).
- [flow] The same block stands in several cases of a `switch` and the game has it once, in the middle of another case: the last copy in the source is the one that stays, so the case with the kept copy comes last (em_shield checkDamage).
- [regs] `getPartsPtr()` results in two different saved registers in the branches of one function -> one variable for the whole function, and an own one declared in the blocks with the other register (em_shield checkDamage).
- [flow] A jump table that starts at 0 though the first case with code is 5: the cases without code of their own are written out in front of `default:` (em_shield checkDamage).
- [regs] big function, some variables on the stack where the game has them in registers: the order of the declarations with their first values decides
  (life length); let `variants.py` try orders in which the stack places keep the game's order (create_screen_tex: 94% to 100%).
- [code] `daddu $sN, $zero, $zero` early, `dsll x, $sN, 24` much later: a `u16 psm = 0;` from the top of the function used in both blocks, not a literal 0 (create_screen_tex).
- [order] in a block of loads from one pointer the game has another member last: the last statement of the source that uses the pointer is preferred, so put it one earlier.
- [flow] A call stands once behind a `switch` whose cases only load its first argument, and the pointer is read in the slot (`beql; lw a2`): every case has the
  whole `if (em->modelInit(...) == 0) { ...; return; } break;`, the compiler joins them. With a variable for the argument one `lw` stays too many (Em2c_R0_Init).
- [flow] Both arms of `if (a) { if (x > 1) A else B } else { if (x > 0) A else B }` jump to one A and one B: `if (a ? x > 1.0f : x > 0.0f) A else B` (Em2cDamageCk).
- [code] `lui 0x10; and; sltu $zero` for a flag kept over a call, ours `sra; andi 1`: `bool f = false; if (flag & X) { f = true; }`, not `!= 0` or `? :` (Em2cDamageCk).
- [flow] a short `bool` check with `bne` over the body and `return 0` as the last block; ours begins with `beql` -> early return first: `if (kind != 1) { return false; } if (flag & bit) { return true; } return false;` (cEm31::ckAtkHit)
- [flow] two branches with the same last tests are merged in ours -> `return a < b;` as the last test in one of them (Em31CatchCk)
- A loop over a local table compares with a register (`li $s2, 6; ... slt`), not `slti`, and adds `sll i, 2` to two bases: `int num = sizeof(list) / sizeof(list[0]); for (int i = 0; i < num; i++) f(list[i].id, list[i].num);` in place. In an inline function the count becomes `slti`.
- [flow] `beql x; lbu; b end; li s, 3` for the second arm of an if-else chain and `bnez end; li s, 4` for the first, ours has `bnez` for both -> the variable is not set before the chain: `int state; if (ok) { chain } else { state = 0; }` (BulletInfo::move)
- [flow] every case of a `switch` keeps its own `sb`, ours has one at the end -> `default:` stands last, it hides in the slots of the tests (BulletInfo::move)
- **`if (a || b) X;`: the game loads a global again at X, ours keeps the register of before the `if`**: the test stood the other way
  round with something in the first branch that is gone in the finished code: `if (!(a || b)) { found = p->corner; } else { X; }`
  (`cornerMove`). A label with two jumps ends what the compiler knows; `if (a || b) X;` alone has only one.
- **Two constants in `$v0` / `$v1` the wrong way round in front of two stores, no order helps**: one of them is a variable that is set
  in two blocks (`one = 1; ... one = 1;`): it gets its register after the others (`SceAtCheckSystemItemSet`).
- [order] The constants of a loop (`li i, 9`, hoisted addresses) stand behind the last call in front of the loop, ours one or two calls earlier: something with a loop note stands between, `do { for (...) { } } while (0);` (SceElevator). Mark it FAKE.
- [flow] `b` into the middle of an endless loop, whose increments and `SceSleep(1)` stand at its top, the exit test at the end -> `for (;; speed += a, SceSleep(1)) { ...; if (end) { break; } }`, not `while (1)` (SceElevator).
- [regs] A symbol's address built anew at each use (`lui a3; addiu a3, a3`), twice for one `if (p) p->flag |= x;` -> a local pointer set once at the top, `CLOTH_INFO* cloth = &leonJacket;`, that found no register (SceElevator). It also shifts the numbers of all scratch registers behind it.
- [regs] `neg f20, f21` where ours has `neg f20, f20` after `add = speed;` -> a variable of its own in each loop, not one for the function (SceElevator).
- A constant is loaded far too early (`li a0,2` in the middle of clearing flags) and used much later: the bit went through an inline method, `offFlag(2)` with `flag &= ~bit`; the register of the argument stays for the later compare.
- An address or argument of a call is computed before a condition that is itself an argument, the game has it after: put the condition into a local first (`u32 low = y + 1000.0f < to.y; f(this, &to, low)`).
- Two `Vec` in one stack slot, and `LIMIT_ANGLE()` behind it: one is in an inner block, the other is declared after the `switch`, not at the top.
- [regs] `em` and `wk` swapped in a `switch` whose cases all end with the same store -> the store stands once behind the `switch`, `default: return;` (Em22SeMove). Two addresses and a manager swapped around `F(m, 'y', G(..))` -> `ang = G(..); F(m, 'y', ang);` (Em22_R1_ck_0D).
- [regs] a float result sits in the register of a later or earlier variable -> one variable is used again: `add = ABSF(ang);`, `ang = ABSF(Muku(..));`, one `ang` for the limit and the result of `Muku` (em22).
- [flow] `andi $t1, 0xFFFF` before one common `MotionSetCore` behind a `switch` -> `mot`, `seq` and `int flag` are set in the cases, one call after it (Em22_R1_Dm_01).
- [code] A long chain `f(a) == 1 || f(b) == 1 || ...` where `li $v1, 1` is built anew for all but the last ten tests, ours keeps it in one register -> one `if (f(x) == 1) { return 1; }` per test (getRoomEtcDoor).
- [flow] A block `return 0` in the middle that later tests jump back to, but the last `return 0` stands on its own (`bne; daddu v0, 0, 0` over the last block) -> `if (ok) { ... } else { return 0; } return ret;` (etcModelSet). For two tests: `if (!a) return 0; if (b) { ...; return 1; } return 0;` (getRoomEtc).
- [flow] `sub-range -> return 3` twice at the end and an early `return 3` that jumps there: two separate `if`s, not one with `||` (GetEtcAmbType).
- [flow] a loop entered by `b` to its bottom, where the step, the exit test and behind it the exit's own code stand: `for (;;) { step; if (end) { ...; break; } ... }`,
  the exit first; not `while (true)`, whose constant test counts as the first exit and stops the turning of the loop (pzlPlayer::selPiece).
- [regs] `addiu v1,s0,1; subu v0,v1,v0` where ours makes `addiu v0,v0,-1; subu v0,s0,v0`, or a value gets a new register instead of its operand's ->
  the variable is one of the whole function, used again further down (`max` in pzlPlayer::movePiece); the same for two loops' `i`, `j` (pzlBoard::putPiece).
- [flow] `bnel v0; b end; li v0,0` for `if (!f()) return false;` -> `if (f()) { ...; return true; } else { return false; }` (pzlPlayer::putPiece, relPiece).
- [code] `lb; negu; sll 24; sra 24` where ours loads with `lbu` -> `x * -1`, not `-x` (pzlPiece::size_x; its registers: `s8 size;` set in every case and in `default:`, one `return size;`); `lb; sll 24; ...` -> an `int` variable, then an `s8` one from it.
- [regs] `daddu $s2, $s1, $zero` at the top of a method and both used, or `daddu $s0, $a0, $zero` behind the first branch: `cEmWep* em = this;`, the method uses `em` in some places and `this` in others (`cEmWep::move`, `setYarare`).
- [order] a constant is loaded before a call or a vector operation that does not need it: it is a variable declared there (`float rad = RAD(36.0f);` between `rate` and `PSVECCrossProduct`, em_wep).
- [regs] Same operations, two saved registers (whole or float) exchanged in a function that walks a list -> `while (p) { if (...) { p = p->next; continue; } ...; p = p->next; }`
  in place of `for (...; p = p->next) { if (...) continue; }`: the same code, but more uses are counted (MotionHokan, InsertPacketSS). Try it on every parked function with such a loop.
- [code] `x = 0; if (a == 2) x = 1; if (a == 4) x = 2; ...` gives `movn x, zero` for the first test, the game has `movz` for all -> the list begins with
  the case 0: `if (a == 0) x = 0;` leaves no code of its own, but the first test becomes like the others (stageMove of title)
- [regs] a parameter and an address have swapped `$s` registers, the parameter is tested once -> the same `if (param)` stands in both arms of the
  if in front of it; the compiler joins them, but it counted two uses (levelInit of title)
- [code] after a call of a function that is `void` for us, `lbu $v1` instead of `$v0` for the next value, not joined with equal code elsewhere -> the
  function returns a value that nobody reads (cSofdec::Initialize, titleMain)
- [flow] `bnez x, L; b end; li v0, 0; L:` where the game has `beqz x, L` and `return 0` at the very end -> the other way round, early return: `if (x == NULL) { return 0; } ...; return 1;`; more than one test: each with its own early return (DatTbl::init, end, EventMgr::GetRead).
- [regs] The address of a list element is `sll a1, i, 6; addu a1, a1, base` with the base in `$v0` -> `u32 list = ...; T* p = (T*)(i * sizeof(T) + list);` (EventMgr::SetEvd).
- [code] `lb; negu; sll 24; sra 24` where ours loads with `lbu` -> `x * -1`, not `-x` (pzlPiece::size_x); `lb; sll 24; ...` -> an `int` variable, then an `s8` one from it.
- [flow] `bc1f +2; addiu s,1; daddu s,0` where ours has `s = 1` before and `bc1tl` -> both ways written: `if (ABSF(ang) < X) side = 0; else side = 1;` (Em3c_R1_06).
- [code] `lbu v0; beqz v0; addiu v0,-1; sltiu v0,2` where ours loads the byte twice or has `slti 3` -> a local `u8 no = em->motion.se_no;`, `if (no == 0) return; if (no == 1 || no == 2)` (Em3cFootSe).
- [data] a module file is 16 bytes short although `try.py --data` finds everything equal -> `#include "new.h"` is missing: its "bad_alloc" is the first text in .rodata (em3c).
- [data order] A `static const` position is 16 further than in the game, or lands at the end of the file -> `static const tagVec` (aligned 8, `Vec` is 16); a file-wide constant used in two functions is `&(Vec){ 0.0f, 0.0f, 0.0f }` in both (pl_luis).
- [code] A byte is read again right after its test, `if (flag & 8) { flag &= ~8; }`, ours reads it once -> an inline member for the test (`cFlag8` in `pl_class.h`); for `em->r_no[1]` before `case 0:` an empty `case 1: break;` in the `switch` (cRoutine::moveFootwork).
- An inline member written in a class whose table of virtual functions is in the unit is always in the object, even unused: one that the game does not have must stand elsewhere (cSubLuis).
- [code] `li x, 2; sltiu c, r, 8; movz x, 3`, ours has `li 3; li 7; sltu; movz` -> no `?:` and no `else`: `n = 2; if (r >= 8) n = 3;` (GetDropBullet).
- [regs] A constant that is only stored sits in a saved register over a call -> one variable for the whole function that is set at many places (`item`, `n` in GetDropBullet), not one in each block.
- [flow] A block that stands twice is joined only from its last store on, the game joins all of it -> the short arm first: `if (a < 2) { x = 10; } else { long }` (GetDropBullet).
- [code] `a + b % 6 + c % 6` with the constant added to the second rest -> the constant is written first: `20 + Rnd() % 6 + Rnd() % 6` (RandomItemCk).
- [regs] `li $a0, 30; sb $a0` where ours has `$v0`, although both are free behind it -> the same member gets the same constant a second time further down on the
  straight way; the compiler drops the second store after the registers are given (Em21DamageCk).
- [regs] `abs.s $f13, $f0` and a distance in `$f2` where ours has `$f1` -> the values go into variables that are used elsewhere in the function too, set inside the
  condition: `} else if ((ang = ABSF(Muku(..))) < x) {`; as statements of their own the equal ends of two cases are not joined any more (Em21_R1_08).
- [order] the `lui` of constants and addresses in front of a loop in another order, and one of them in another register: they stand in the order of the loop's statements -> swap two statements of the body, even over a call: `gif = tbl[kind](ot, gif); next &= MASK;` (DrawOt).
- [order] the address of a variable is made in front of the call whose result goes into it (`lui s0` before `jal f`, then `sw v0, lo(s0)`):
  the type of the variable is not the return type of `f` (`static int num = f();` with `u32 f()`; r40d). With equal types it comes behind the call.
- [regs]/[code] only registers exchanged, or constants moved out of a loop that the game keeps inside, and a small accessor (bit field, `+ 1`) is used in that stretch -> its return type is
  narrower (`s8`, `s16`) than `int`: the shifts disappear in combine but count for lengths and loops (`cItem::chargeLevel`). `u8` changes nothing.
- [regs] a variable set to a constant twice (`int i = 0; ... for (i = 0; ...)`) has a priority that is too low: every such set doubles its length in `.lreg` -> `for (; i < n; i++)` (LvUpItemSelect::move)
- [code] A `switch` with only `case 0:` (`bnez state, end`), and the first call in it sets `a0` anew although it still holds it, ours drops
  the move: there is a second, empty case, `case 0: ...; case 1: break;` (`Em2c_R1_Die_00`). Its label is gone in the finished code.
- [order] `lui 0x8000` in front of the `lw` of `pG->room_flag[0]`, ours behind it: `RMF_ON(0)` of `roomdata.h`, not `|=` (`Em2cTexBlendSet`).
- [flow] `if (p && p->x > 0) A(p) else B` where the game loads `p` a second time at A: three arms written out, B twice,
  `if (p) { if (p->x <= 0) B else A } else B` (`Em21NeckMove`).
- [flow] `li v1, 2; beqz v1, end` at the top of an outer loop, in front of an inner one whose own test is `slti j, 2`: the count is a variable declared in front of the
  outer loop (`int num = sizeof(a) / sizeof(a[0]);`), not a constant and not declared inside (moveGate, r402).
- [regs] the variable of a `switch` has too low a priority -> each case has its own copy of the same call; the copies are joined after the registers are given (`adaModelInit`, ss_model). `case a: case b:` with one call counts once.
- [regs] the loop's counter and another variable have swapped `$s` registers, and the function returns the counter -> `return i;` in the loop in place of `break;`: the same
  code, but one use more is counted (EmFarDelete). `tools/lreg.py SRC "u32 Func("` prints uses, lengths and priorities of all variables: it shows what is missing.
- [regs] a variable that is set to a constant counts its length twice (lreg.py) and gets a later register than in the game -> its address was taken by an inline, `keep(far_dis, far, dis, j)` with
  `u32& far` (EmFarDeleteNoWrap): then the constant is not noted and the length is single.
- [code] `return p->isX();` of a `bool` inline gives `dsll32; dsra32`, the game has the plain test -> `return p->isX() != false;` (cEmWrap::isDamage). Two separate `return 0;` -> each test with its own early return (isAlive).
- [flow] A search loop entered by `b`, the steps at its top and the block for "found" inside it -> `for (;; i++) { if (end) { break; } if (*p != x) { p++; } else { ...; break; } }`; a variable declared inside that block stops
  the turning of the loop: declare it in front (SndBgmTblSet).
- [regs] `li 2` (or another small constant) kept in a saved register for a whole loop, the game loads it at each use: one of the stores goes through a variable set in each branch, `a = 2; param.attr = a;` (SndSeMove, FAKE). The same
  form stops `movn` for `if (x) { y = 1; }`.
- [regs] `lui a0; sw zero, sym+0x1C(a0)` where ours uses `v0`: the pointer variable of the other blocks of the function is used here too, `map = SpuMap; map += 7; map[0] = 0;` (nextRoomBgmCheck).
- [code] `lhu` and `lh` of the same global, and it is loaded again though nothing was stored: one side reads it by `*(s16*)&x`, a cast of the value keeps it in a register (Snd_rnd, FAKE).
- [regs] a float result one register off (`f2`, the game `f1`) in one `case` -> the variable of the product is used in another `case` too: there it holds the angle, `ang = Muku(..); x = ang * K;` (Em2b_R1_05).
- [code] The addresses for a vector block (`addiu v1,sp,0x40; addiu v0,sp,0xE0; lqc2`) stay inside a loop, ours takes them out: the parameters of the inline function live over two
  block notes, life 4 in place of 2. Copy them first in the function: `register const Vec* from = pos;` and use `from` in the `asm` (`NetPoint`, vu0id_sys.h).
- [code] The base of a table is taken out of a loop in the game, ours computes it inside -> a local pointer to the table, then the index: `float (*to)[2] = tbl; to[n][0] = x;` (IdShimmerTrans).
- [order] `VIF_DIRECT(n)` is loaded before the address of the packet, `VIF_FLUSH` after it -> the size is in a variable, `u32 num = ...; AppendQuad(p, DMA_CNT(num), VIF_FLUSH, VIF_DIRECT(num))` (IdShimmerTrans).
- **[regs] `only stack offsets differ` at `-O2`, two places exchanged that hold an address or a sum kept over a loop**: the order comes from the hash table of `gcse`.
  `tools/gcse.py` shows it and says how to calculate it. What turned it: all locals of the loops declared at the top of the function (7 register numbers more: EspTransDivided),
  or 8 instructions more in front of the pass, `WriteQuad` for two of the quadwords in place of `AppendQuad` (Esp16_Trans). A variable nobody uses counts too. First calculate which size or number is needed, then try only that.
- [regs] A byte that is only tested sits in `$v1`, the game has `$v0`, and an accessor `(flag ^ 1) & 1` is near: write it `!(flag & 1)`. The instructions are the same, but the byte is loaded
  as a word at once, and the address it came from no longer wants the same register (`pzlPiece::isFree`, pieceNum). `.greg` shows it: `preferences: 2`.
- [code] a `u16` without its `andi` and a branch where ours makes `movn` (`beql v1, a0; addiu v1, v0, 0x101`) -> the number is a `union { u16 all; struct { u8 lo, hi; } part; }`, returned by its byte (Rnd).
- [code] constructor: `daddu $v0, $a0, $zero` first and all stores through `$v0` -> the file is `-O1`; try `--flags "-O1"` on a unit with one such miss, it may be two files (cdataswap / cmotbase).
- [code] in a loop over `glob.arr[i]` the base register is `glob + i * size` with large offsets, ours a member of the first element -> the element type is `aligned(16)`; the one member with its own
  `lui %hi(glob + x)` goes through a reference, `set(glob.arr[i].on, 0)` (GXSetChanCtrl).
- [flow] compare tree (`beq 4; slti 5; slti 9; slti 6`) where ours makes a jump table -> all values of the enum are written out, with one far away (`case 0xFF:`) (GXSetChanCtrl).
- [flow] a search loop that is not turned round (test at the top, `b` at the bottom) -> `do { if (found) { break; } if (end) { return; } i++; } while (1);` (GXLoadLightObjImm).
- [regs] a constant sits in the register of a result of the function (`0.5f` in the register of `k1`), so the scratch registers are exchanged -> `k1 = 0.5f;` is written into that variable (GXInitLightDistAttn, FAKE).
- [regs] `addiu a1, obj, off; lw s7, 0xC(a1); addiu v0, s7, n; sw v0, 0xC(a1)` where ours loads by the full address or copies the value once more -> an inline that gives the
  place back by reference, `Reserve(&otw, clip, 8)`, not as its result (InsertPacketSCR).
- [regs] two variables with the same priority (`lreg.py`: refs and length equal, also floats at `-O2`) have each other's register -> the one declared first gets the lower one: declare
  all at the top without values (`f32 x3, z3, ..., x0, z0;`) and assign below, so that the order of the declarations is free of the order of the loads (HitCheckPoint4).
- [order] `lui` of a string argument (or another expensive one) stands far before its `addiu` in the first call of a loop, in the game right in front of it: near the start of a loop
  the compiler puts such arguments into a register of their own (about 190 insns, inline functions and notes counted). The game has more in front: a small inline in an earlier `case` (SubScreenExit).
- [regs] `lui; addiu; lw n(v0)` for a global structure anew at each use, where ours folds to `%lo(sym+n)`: a pointer set at the top, `SUB_SCREEN* wk = &SubScreenWk;`, that found no register (ItemExamine::idSet).
- [regs] `$v1` in ours for every value kept on the stack, `$v0` in the game: ours needs a second register for them somewhere; look for the one place where `$v0` is taken, e.g. two statements exchanged behind a call (idSet).
- [code] `tbl[a][b].x` of a class member: the game has `b * size + (a * row + this)`, ours adds `this` a second time or last -> the element has accessors, `tbl[a][b].getX()` / `.setX(v)`; the return type counts
  (`s8`, not `int`), `.pos` of the same element is read directly (cPuzzle20e, r20e). Try accessors of the element before pointer forms.
- [flow] A search loop is a real loop (its top is aligned) but keeps its constants inside, ours moves them out into saved registers; `goto` keeps them but is not aligned -> `do { p = next(p); if (p == NULL) { break; } if (ok) { return p; } } while (1); return NULL;` (getKeyAt, r206).

- [code] a number goes from its float register into a packet by `mfc1`, and near its assignment a pointer is loaded a second time, or a sum of
  constants is not joined -> `*(u32*)&x` on the local itself as the argument: until the first pass is over `x` counts as memory. The
  variables spilled last lie on the stack in the order of their first `&` (Esp08_Trans).
- [order] `-O2`: a constant stays inside one loop, ours moves it out -> the loop must be a few instructions longer when loop.c looks: a copy
  such as `ta = t0;` in both arms of an `if` counts and costs nothing in the end; count with `cc1plus -dL` ("real insns") (Esp08_Trans).
- [regs] the same float in `$f0` in one block and in `$f1` in the next, ours in one register in both -> a variable of its own in each block, not one for the function (EspSeqSet).
- [code] ours loads the object's pointer again behind a store to another object, the game keeps it -> both stores in one statement: `esp->x = (s16)(tbl->y = LIMIT(...));` (EspSeqSet).
- [flow] a `return 0;` that keeps a block of its own (`bnez; b end; v0 = 0`) while another condition goes straight to the end -> only that other one sets a result variable
  (`else { ret = 0; }`), the block is a plain `return` (EspEstSetSelect).
- [code] `mtc1 $zero, $f21` where ours copies an equal constant from another register (`mov.s $f21, $f22`; the same with `li` / `daddu`): a label stood between the two and is gone in the finished code -> an `if` in front that sets the same variable to a value that is overwritten at once, `if (p->target) { ang = 1.0f; } ang = 0.0f;` (throwLantern, r20d, FAKE).
- [flow] a short inner loop ends with `slt ptr, ptr_end` where ours counts down (`addiu -1; bgez`) -> one element address is a variable at the top of the body, `f32* from = &back[j];`, used in the
  branches below; the array pointer itself is a variable in front of the loop. `i + 1` made at the head of the outer loop and copied at its end: `for (int i ...)` of its own per loop (PathGetMatEm).
- [regs] `only stack offsets differ` at `-O2`: calculate which table size of `gcse.py` gives the game's order, then list the size of many harmless forms at once (`gcse.py SRC FUNC --variants v.cpp`) and compile only those.
  Two or three single steps that leave the code as it is, but each change the size by one, add up (Esp18_Trans: a local pointer for `esp->mat` in two branches, `float (*mat)[4] = esp->mat;`, -1 each);
  then the numbers of the registers: all numbers declared at the top without values.
- [regs] one block near the top of a branch has two scratch registers exchanged (`$v1` / `$a0`), nothing in it helps -> variables with a constant value (`int y = 56;`) are declared in that branch, not at the top
  of the function: their `li` is made again at the use, but it stood in this block when the registers were given (tvModeProgressive).
- [flow]/[regs] a waiting loop: `select = f(); while (select == 0) { ...; TaskSleep(1); select = f(); }` keeps the address in `f` apart from the one in front of the loop; `while ((select = f()) == 0)` does not (tvModeProgressive).
- [code] at `-O2` a float (or any value) is copied behind the block that makes it (`mov.s f0,f21`) and a later block uses the copy, ours has no copy -> the value goes through one register more, the result
  of an inline function: `f32 now = getKeyTime(wk, p); from_time = now;`; `gcse` replaces a plain `b = a`, not this one (HermiteInterpolation).
- [code] a constant (`li t0,-1`) or an address is made in front of a loop, ours makes it at its use: `loop.c` weighs uses x life x about 70 against the instructions of the loop. Two uses do it: `if (a || b) { X }` written as
  `if (a) { X } else if (b) { X }`, joined again later (HermiteInterpolation). `sll v0; addu a0, base, v0` for `sll a0; addu a0, a0, base` in two places -> one pointer variable, set at both.
- [order] a border for the scheduler in the middle of straight code, behind an `if` (loads of saved registers earlier than ours, a `lui` held back) -> the statements in front of the border stand at the
  end of both arms: the arms are scheduled first and joined after that. Try each number of statements in the arms, the rest once behind them (PlSetLockPitch).
- [regs] a variable needs more uses in `lreg.py` than the code shows -> compute the numbers with the piece one loop deeper (each use counts its depth + 1); `do { } while (0)` around it, FAKE (searchEm of pl_wep).
- [order] constants in front of a loop in another order, or one too many / too few moved out of it: `-dL` prints it (`.loop`: "N real insns", "life", "not desirable"). At `-O2` in a loop with a call a
  constant used at once (life 1) is moved while N <= 64 - 3 * (those moved before it in the same pass); there are two passes. So the count of instructions decides: `a -= x; a *= y; a += x;`
  in steps and `v[i].x` instead of a pointer make N larger and vanish later; a constant in a local (`float ofs_x = 1792.0f;`) is moved in the first pass (EspCalcVertexScr).
- [code] a struct of registers is written with `sd` but copied with `ldl/ldr/sdl/sdr` -> its members are two words (as Sony's bit field structs, alignment 4), written through `*(u64*)&member` (set_disp_env).
- [code] `beql x, zero; break 7` without a `div`, x a known constant: the division was worked out by the compiler, `n = 2560 / (fbw * 64)` with `fbw` just set. One check = one division, kept in a variable (set_disp_env).
- [regs] the same small constant is loaded twice into two registers for two stores: one of them is calculated, `fbw = (disp_w + 63) / 64;` (set_disp_env).
- [flow] `b` back to the top of a loop with the exit in the middle, ours turns the loop round -> `select = 0; while (select == 0) { ...; if (end) { select = 1; break; } TaskSleep(1); }` (tvModeWide).
- [code] `v0 = this + n; s1 = v0; cmp v0` in front of a loop where ours computes the address into `s1` at once, and the first round of the loop reads `n(this)` directly -> the address must not be made before: the loop
  has no pointer that starts at `&tbl[n]`; `if (tbl[n] != END) { p = (T*)tbl[n]; for (;;) { ...; if (p->next == END) { break; } p = p->next; } }` (cActionButton::move).
- [regs] all operations right, only the saved registers dealt out differently; `lreg.py` says a variable lives in one block (`local`) or has too few uses -> the source has the same code in both arms of an `if`:
  `if (em->hp <= 0) { X } else { X }`. At `-O1` the arms are joined after the registers are given and the test goes too, but only when X does not end with a call. Try several conditions with
  `try.py --variants`: a loaded member can leave its load behind (Em31DamageCk2, FAKE).
- [regs/code] `-O2`: a variable (`w`) sits in a saved register and `bottom << 16` on the stack, the game keeps `bottom` in the register and `w` on the stack; `y` is `s16`, stepped at the end of
  the loop and in front of a `continue` -> `y += h;`, not `y = bottom;`: two equal shifts of one variable are moved up in front of the inner loop (Esp04_Trans).
- [regs] `(float)w` in both arms of an `if`, in a saved float register (`$f20`) though no call lies between it and its `div.s` -> the division stands behind the next call in the source, the compiler moved it up (Esp04_Trans).
- [flow] An endless loop with its exits (`break`) in the game not turned round, ours is, and only `goto end` seems to match -> try, before any `goto`: `for (;;)`, `while (1)` and `do { } while (1)` with `break`
  (they differ: `while (1)` in targetTask of r20c, `do` in rope0 of r204), then the test the other way round, `if (go on) { ...; SceSleep(1); } else { break; }` (cEmPatrol::TaskMove, ambushTask of r200).
- [flow] `a == 9 && f >= 0 || a == 10 && f >= 0` becomes one test of a range in ours, two in the game -> the value is read by an inline getter, `evt->getFrame() >= 0` (Evt_R317S13_Func).
- [regs] `beqz x, else` and `li s0, 1` in its slot, long before the `= 1` that stores it -> `switch (x) { case 1: default: ...; break; case 0: ...; break; }`: the 1 is the one of the dropped test for `case 1` (Em24_R0_Init).
- [frame] all instructions right, but the stack is 16 bytes larger in the game with an unused place in front: a temporary or local class object that is alive in the same statement and only has a constructor and a destructor
  (`cAllocator<T> allocator; new vector(allocator)`): an inline destructor uses the address, then the instruction goes away. Objects without a destructor leave no place (FilterInit).

- [regs] An address or constant used at several places of a loop sits in a saved register, the game makes it anew at each place: the loop pass joins equal
  values only when each variable is set once. A pointer set twice in a row in an inline function (`Message* m = NULL; m = c->mes;`) stays apart (itemTask of r502, FAKE).
- [regs] The last saved register goes to the wrong one of two constants with equal uses: their priorities are rounded equal. One instruction more in the
  loop turns it, e.g. an argument taken into a variable first: `u32 room_no = pG->room_no; RSF_OFF(room_no, ...)` (itemTask of r502).
- [regs]/[code] `li v0,10; sw v0,0(sp)` near the top and `lw a0,0(sp)` at a comparison far below: a variable without a register, but ours makes its constant anew at the use -> the constant has lost its
  note: `combine` made it from a conditional move with two equal arms, `if (x) { margin = 10; } else { margin = 10; }` (the test vanishes). Its place among other constants in front of a call is its place in
  the source: `i = 0;` in front of it, not in the `for`. Leave the variable without any value first: if all else falls into place, this is it (PadRead, FAKE).
- [flow] one `nop` too many in the slot of a branch, whose next instruction (`lhu v0`) the game has in the slot, near the end of a function that returns `$v0`: an unconditional jump to the end stands behind the
  branch, so `$v0` counts as used there. Look for the block that makes the jump necessary: in the game it is joined with an earlier one (EspEstSetSelect).
- [regs] a variable set once and used once per branch has too low a priority, and nothing about its value helps -> the statement stands in both arms of an `if` on a register that is there
  anyway, `if (reload) { x = f(); } else { x = f(); }`: test and copy are gone in the finished code, but the uses count twice. FAKE when nothing explains it (cItemMgr::combine).
- [regs] only the registers of float constants are dealt out differently in straight code -> their order is refs x log2(refs) / life right after the first scheduling (`.lreg`); work out which life must be shorter. A calculation that
  the game shows at the top may stand far below in the source, step by step: `half = fovy * 0.5f; (four statements) half *= PI; half /= 180.0f;` (CamPos2ScrnVec).
- [regs] the last block loads its value by `sll v0; addu v0; lw v0` where ours has `v1` for the address, and `beql` before it -> the result goes into a variable, `u32 ret; if (a || !b) { ret = x; } else { ret = y; } return ret;`,
  while the first guard returns directly (ConsGetRoomValue).
- [regs] a value that dies in an asm takes a register that the packet pointer should have, or the other way round -> the order of the asm's input operands: the compiler hands register wishes on through the
  operands that die there, last operand first, and the scheduler sorts those notes by the operands (nothing done before it matters). A value behind `"0"(p)` in the list gets no wish from it: `: "=&r"(p) : "0"(p), "r"(lo), ..`
  (StoreQuad, InsertPacketThermo). With 128-bit instructions the order is ours to choose; the helpers of ordinary instructions have a fixed text.
  Also over several packets: numbers skip `$f5` and one takes `$f12`, though no call is near: the wish came from a call at the top (`rep_y`), by a division, through three packet pointers (Esp08_Trans; now
  the order of the four-word `PutQuad`). To find it: from `N preferences: 44` in `.greg` go back over the `REG_DEAD` notes of `.lreg`, from a value that dies to the result of its instruction.
- [code] `mov.s x, lim; sub.s x, x, y` where ours has one `sub.s x, lim, y`, `lim` being a negated variable -> the negation is written as a product, `-1.0f * max - y` (ItemExamine::move; cam_app has one too).

- [regs] A constant that only matches through a variable of its own (`u8 dir = 1; ... wk->dir = dir;`) -> an inline function with that value as a parameter,
  used at all places of the unit: `setOpenDir(wk, 0)` / `setOpenDir(wk, 1)` (SetDoor).
- [flow] A second `return 1;` that needs a `goto found` because the compiler joins it with the first -> turn the tests round: each failure returns 0, one
  `return 1;` at the end (isSndFile). `goto end` over an assertion -> flat `if (result >= 0)` steps, the assertion in the last `else` (ealMidSeqPlay).
- [regs/order] the packet pointer lies on two stack places and ours exchanges them: the first asm helper that is called inside another inline function gets a place of its own, all later ones the common one. So the
  group with the odd place comes first among the nested ones; what stands before it calls its helper straight from the body (`u128* next = otw->vif1_ptr; PutMatrix(next, m); otw->vif1_ptr = next;`, specular_trans).
- [code] `lui; addiu` of a global's address made new in front of a use where ours keeps the address over the loop (saved registers shifted, constants moved up) -> the use reads `obj.member` itself, not an inline
  function with a pointer parameter, and only the first use may count: try each use both ways (specular_trans: 79% to a match).
- [flow] `beqz v0, +2; x = y` where ours makes `movn` -> the arm calculates its value itself, `if (k1 > data->num - 1) { k1 = data->num - 1; }`, not from a variable; with `bnel` in place of `beqz` and the next statement in the slot:
  that statement (`k0 = k - 1;`) stands in front of the `if` (HermiteExport).
- [code] `sw zero, 0x10(sp); lw; or; sw` for a value that is then copied byte by byte -> `union { f32 f; u8 b[4]; } value = { now };`. A local that begins at 0x10 although only 2 bytes lie in front of it: the one in front is
  a union or an array larger than what is used of it, `union { u16 s; u8 b[4]; }` (HermiteExport).
- [regs/code] only a local pointer to a global, set before a call and used once behind it, gives the right registers and constants -> an inline function that gets the pointer, makes the call and returns the value:
  `if (OpenPacket(&model->otw, &ps2gl))` in place of `gl = &ps2gl; otw.Open(); if (gl->flag)` (InsertPacketSCR, two FAKE places less).
- [code] `pG` is loaded again behind an `if` through a copy of its address (`daddu a1, a0`), ours keeps the value: the other arm had a statement that is gone, any store of a global to itself does it,
  `if (ck) { ZNEAR = ZNEAR; } else { ZNEAR = 100.0f; }` (UpdateNearClipDist, FAKE).
- [regs] at `-O2` a constant that is kept over blocks counts its life double (`REG_EQUIV`), so it loses against a short variable; the uses are counted anew right before the registers are given: what cse or combine
  removes does not count, an operand that stands twice in an asm does (DrawTexture, FAKE: only the 0 needs 7 uses for 4).
- [flow] An endless loop that ours turns round at `if (!p->isActive()) break;` and only `goto` seems to help -> the result goes into a variable first, `bool active = p->isActive(); if (!active) { break; }`,
  or the exit stands in the last `else`; a loop with a short body wants `do { } while (1)` in place of `for (;;)`. Try every pair when two loops follow each other (ashleyTask of r206; `while (1)` in bridge2End of r209).
- [order] The addresses of a loop are set up in one order and stepped in another (or two steps at the end of a loop are the wrong way round, `-O2`): the loop pass uses one order for both, but one group for each
  counter. So the two addresses belong to two counters that run side by side: `for (i = 0; i < num; i++, cut++)`, the second one vanishes (EspCalcVertexScissor, after 23,000 forms with one counter).
- [regs] only one parameter or variable has the next higher register (`$t2`, ours `$t1`), as if one register were taken by something invisible -> a small value is put together byte by byte in a local
  `union { s16 number; u8 part[2]; } half;` (`half.part[0] = p[0]; half.part[1] = p[1];`), not with `p[0] | p[1] << 8`: the code is the same, but the union without a first value counts as alive from the
  top of the function until the registers are given. One union for the function = one register further, one per read = four (getKeySS; 20,000 permutations had not found it).
- [regs/code] Same blocks, joined at the very end. An address is computed into `$v0` and copied to `$sN` where ours has it in `$sN` at once, and a float seems to have one more use than the code shows: the source
  holds a block twice, `if (a) { X; if (b) { Y; } } else { if (b) { Y; } }`; the last pass joins the two Y, but until then they count as uses and their labels end the reach of cse. The final code
  looks exactly like `if (a) { X; } if (b) { Y; }` (EspCommonTrans; tried 15,000 forms before). Test for the cause first: a condition that adds a second jump to the label in question.
- [flow]/[code] a test whose result is known (`li v0,1; bnez v0`), or a plain `if (x) y = 1;` with a branch where ours gives `movz` -> a variable that only ever gets 1 (`int ok = 1;` at the
  top, tested later; set again beside `y = 1`): it gets no register, its stores vanish, the 1 is made at the test. It is there though the code shows only the test (SndCall, 700 forms had missed it).
- [order] The same cause (blocks that stand twice and are joined at the very end) also ends a block for the first scheduling: `li v0, 1` of the last `return 1;` lies behind loads it should be in front of, or a load gets
  `$v0` where ours has `$v1`: the tail with its `return 1;` stood in two branches (cEsp1a::SetFreeWork, FAKE: the test between them left no trace). Probe: `if (POINTER_IN_A_REGISTER) { TAIL } TAIL`.
- [code] In a loop the same address stands in two saved registers (`addiu $s3, cMes+4; daddu $s1, $s3, $zero`), ours has one: the pointer is set twice in
  a row in an inline function, `T* p = NULL; if (no >= 0 && no < 16) { p = &tbl[no]; } return p;`. The test disappears for a constant number, but loop.c does
  not join a register that is set twice. Seen in `cc1plus -dL` as `consec 1` (`MessageControl::getMes`; solved `keyTask` of r306).
- [regs/order] One loaded pointer lies in two registers (`lw a1; a0 = a1`) though it is one variable, `-O2`: two loads of the same member whose addresses are built differently (`a->info.sub`, and through a pointer into the
  middle of `info`); the first passes see two addresses, combine makes them equal, the pass after the register allocation turns the second `lw` into a copy (At_em_sphere_sphere_ck, 130 forms with copies had failed).
- [regs/order] `-O2`, a `lw` from the stack is missing in the game, but registers and order look as if it had been there until the registers were given -> an `if (a && b) { X } else { Y }` whose flags are known (0), but
  only after the first cse: they were set through a reference by an inline function (`setFlag(a, 0)`). Plain `u32 a = 0` folds too early and does nothing; one flag alone does nothing either. The arm that is left is the game's
  packet (`draw` of fade, FAKE; `switch` on such a flag and `(a & 1) && a < 4` match as well, so the real condition is open; some 900 forms without a test had failed).
- [flow/code] `-O1`, a member is loaded again right after a test though nothing was stored: a variable of 32 bits was filled through a reference or pointer by an inline function, `get(now, value)`. Until the first cse is over that
  is a store that may hit everything; then it vanishes (movePath, 200 forms had failed). A `u8` variable would stay on the stack. A `do { } while (0)` does the same but aligns the next label behind a jump to 8.
- [order] In front of a loop `srl v0, w, 1; daddu a3, v0; andi v0, v0, 0xFFFF`, in the loop `andi a0, a3, 0xFFFF`, and no variable gives it -> there is none: the expression
  (`w / 2`, `w` a `u16`) is written out at each use, also in the loop's condition. The copy right behind the first calculation comes from cse (`cse_set_around_loop`): a value of the
  loop's test that was calculated in front of the loop already. A variable `half` hides this (`drawFrame` of ps2sofdec: 430 forms with a variable and 43,000 permutations, none matched).
- [regs] saved registers go round in a ring of three, the instructions are the same, and a variable that lives long has `$s0` though its priority is lower: it is copied from one that lives in a single block over
  a call (that one gets `$s0` first, the other wants the same, the rest avoid it: regs_someone_prefers). In the source: `T* p = &a->b;` in front of the `if` with the calls, used behind it, while earlier uses write `a->b`
  (PenClothMove3). Try every place of the declaration with every choice of uses: `process/notes/mass_forms.py` compiles 700 forms of 1,500 instructions in about a minute.
- [regs] `-O2`, two saved registers exchanged, priorities almost equal: the length in `.lreg` is counted after combine and the first scheduling, so accessors, casts and extra copies that combine removes do NOT change it.
  What does and leaves no code: a block without a call that stands in both arms of an `if` on a register that is there anyway (joined after the registers are given), a call right in front of a label (+1). Test it with a
  probe `if (i == 0) { X } else { X }` on each short block, then look for the real condition (PlWepHitCheck2: `dmg->flag |= 0x20;`, FAKE; 250 forms by hand had failed).
- [code]/[frame] a local vector with a value that is only known at run time is built at one stack place, copied by `lq; sq` to the place in front of it, and only the copy is used -> it is `const`:
  `const Vec move = { 0.0f, height, 0.0f };` (initShutter of r221; before, a second unused vector and `*&height` had to do it).
- [regs] `$v0` / `$v1` exchanged in one block though the priorities (floor(log2(refs)) * refs / length, length in half instructions) look right -> with exactly 3 local values the compiler sorts by comparing
  1 with 2, 2 with 3, 1 with 2 by number, not by place: the order is wrong when 2 beats 1 but 3 does not beat 2. 2 or 4 values, or a third one with more weight, turn it. Each use counts its loop depth, so
  `do { } while (0)` around the statement of the third value does it, FAKE; at depth 2 it took two of them (`main`, after 50 forms and a random search; the block in front of it in both arms of an `if` on a register matches as well, but each real condition tried left its load).
- [regs/code] A loop needs about 10 instructions more for the loop pass (constants moved out, two `$s` swapped) and only a senseless `if` around a call gives them -> members read through a getter of the element inside a getter of
  the manager, `int M::getX(int no) { return getE(no)->getX(); }` with `s8 E::getX()`: the shifts of the narrow type vanish later. Try all pairs of `s8` `s16` `int` in one `--variants` run (tvModeWide: 256 forms, 101 matched).
- [regs/order] in a loop `li s5, 2` stands in front of it for the first use, but for a second use (`beqz x; li s0, 2` in its slot, used behind the call in the branch) it is made in every round -> each use has a variable of its own that is set
  in front of its `if`: `int closed1 = 2; if (flag) { if (b->ckStatus() == closed1) ...`. The loop pass leaves a named variable where it is when a jump stands before it and its use lies in another block; set inside the branch, or as a
  plain number, it moves out (barredTask of r206).
- [regs/code] ours keeps an address (or a constant) over a loop, the game loads it at each use, and the loop needs 10 to 20 instructions more that leave no code -> a result that nobody reads: `u8 cnt = 0; if (a) { cnt++; } if (b) { cnt++; }`.
  It counts in the loop pass (6 to 12 for each `if`) and vanishes with the loads of its conditions. Not the same: a plain dead variable (`int x = a;`, `ok = false;`) goes too early, a dead loop leaves a `bnez`. An `int` gave
  `$v1` for `$v0`, `u8` `s8` `s16` match. Sign for it: a call fills a structure that the function never reads (MercSysMoveStart, FAKE: what was counted is not known).
  the manager, `int M::getX(int no) { return getE(no)->getX(); }` with `s8 E::getX()`: the shifts of the narrow type vanish later. Try all pairs of `s8` `s16` `int` in one `--variants` run (tvModeWide: 625 forms, 114 matched).
- [regs] saved registers dealt out differently in a long function, and a small variable (`u8 next`) is set in two branches -> one variable for the whole function, declared as the FIRST one, in front of `int ret = 0;`:
  behind the others it gives 92% (cItemMgr::combine). `permute.py` found it in 2 seconds: let it run before anything FAKE.
- [code] a member is loaded a second time though nothing was stored -> the first load goes through the address of its neighbour or of an object around both, `inline int stop(u8* p) { return p[1] & 0x80; }` with `&flag` (cDmgInfo::move).
- [flow] `goto` into an `else` block or to a common end: write the block twice, the compiler joins the two (areaHitCheck, OpeSetOpenTerm, OtSort).
- [flow] A branch with an empty slot that keeps its first target, though the first instructions there stand already in the slots of the branches in front of it (ours jumps behind them) -> in front of
  the label at its target stands the note of a loop that vanished (reorg.c, `mostly_true_jump`: such a branch counts as the end of a loop). An empty `do { } while (0)` as the last statement of the `if` gives it, FAKE (roomInit).
  Found by 17,000 random structures (none) and 200 with statements without effect (four): cut the function down, put 200 to 300 functions in one file, and look for the picture in the output, not for the score.
- [regs] two saved registers change places, their priorities nearly equal (`lreg.py`), and one life must be one or two instructions longer -> a local of a narrower or other signed type than its value: `s16 room_no = pG->room_no;`.
  The widening counts for the life and is gone in the finished code; `int`, `u16` or a cast do nothing (bridgeTask of r209, found by `permute.py`; before, a macro with a block of its own had to do it).
- [regs/code] ours keeps an address (or a constant) over a loop, the game loads it at each use, and the loop needs 5 to 20 instructions more that leave no code -> first the getters of two levels (the entry above): MercSysMoveStart matches
  with `s16 MessageControl::getLineSpace(int no)` and `s16 getFontHeight(int no)` over the `s8` getters of `Message`. A result that nobody reads (`u8 cnt = 0; if (a) { cnt++; }`) has the same effect and only hides such a helper.
- [regs/flow] `x = p ? &p[n] : 0;` where the game works out the whole value before it loads the address of `x` (`beqz` + `b`, no `beql`) -> the value comes from an inline function: `x = get_UnitWork(p, n);`. A local with `? :` or `if` gives `beql`. If the class
  has no such member in the game, it is a `static inline` beside the class (set_Root_Move of RoomBase).
- [code] in a loop over `p[i]` two registers hold the same `i * size`, one for the first half of the body and one for the second -> a local declared in the middle of the body: `INFO *info = p[i].info;` (set_Dead_or_Alive of RoomBase).
- [order] several bits set in one array of flags: the order of the `or`s is the order of the source, though the constants of one word are joined. Try the places of the bit of the OTHER word first (move_StartEvt of RoomBase).
- [regs/code] registers of the hardware or the scratchpad: `*(volatile u32*)0x10009020` loads the address into a register; a struct pointer cast to the block, with members, gives `$at` (wrong).
- [order] one register is loaded anew with each scratchpad address and the stores keep their order -> one `register QWORD *gif`, set again for each block; without `register` the constant spreads (MoveImage).
- [code] `and; sltu` for one bit, ours `sra; andi` -> `bool b = false; if (x & BIT) b = true;` (StoreImage).
- [code] `addiu -0x10; subu; srl 4` -> a variable for the last address and an unsigned size; in one expression the terms are joined anew (DmaSendPacket).
- [code] a constant such as 8 stands in a saved register, though each use could have it as a number, and the division by it checks a second 8 -> two locals of the same value, `int height = 8; int width = 8;` (eprintf).
- [flow] `a < N && (a != 0 && t[a])`: the parentheses keep the two tests of `a` from becoming one range test (multitask).
- [regs] the same small constant stands in two registers: one is the result of `w->step++`, not `w->step = 2` (fire_mekura of r007).
- [regs] `begin`/`end` of one list in other registers than the game -> the order in the source: first `list = p->begin;`, then `size = p->end - p->begin;` (down_ArmyGauge of r00b: 98% by the order alone).
- [calls] a small getter of a header is called everywhere, ours is inlined -> the compiler never inlines a function that holds a static variable: `static const u32 LAST = 1;` in it, no trace in the data (getWMat2)
- [regs] an extra `daddu` copy of a pointer -> the pointer is declared up front with `= NULL` and set later (cObj)
- [flow] a search loop whose block for "found" stands in front of the loop, ours has it inside and does not turn the loop round -> `if (p[i].isUsed()) { continue; } found; break;` (ReqIdPoly3F).
- [order] a row of stores of constants with one from the end moved to the front: the last statement of the source is the one moved; turn the row round by that one (cIdObject::Init).
- `cc1plus: exit -11` in every file that includes one header, without a message -> a class is defined twice in it (after a merge); the compiler dies on it (cScrSetMdl.h).
- [order] `x++` on a parameter stands after the load next to it, the game has it before -> a local that starts with the parameter, `u32 index = no;`, and all counting in the local (drawInt of sub_id).
- [code] a value is copied (`daddu s4,a1`) and the loop goes on with the old register -> two locals, the first one used again later for something else: `int rest = number; while (number >= ...)`, then `number = rest / unit % 10` (drawInt).
- [flow] `xori; andi; bnez` over the whole body -> `bool off = !(flag & BIT); if (!off)`, no early return (classFADE::trans).
- [flow] `if (a >= MAX) return 0; if (!b) return 0; ...` jumps to the end, the game into the last `return 0` -> `if (a < MAX) { if (!b) return 0; ... } else { return 0; }` (RegistCharacter of cIdStrManager).
- [code] `slt; movn a0` on a copy of `abs(value)` where ours makes `movz` from the kept one -> no variable for the kept one: `limit = abs(value); if (limit > MAX) limit = MAX; ... abs(value) / top` (getValueW_int).
- [code] `addiu a1, a0, 2; lh -2(a1)` where the game walks `0(a1)` over a list of structs -> a reference at the top of the loop body: `TAG &t = tag[i];` (cMsgTagStack::update, push).
- [flow] a `switch` over few commands is a tree of tests in the game, ours a jump table -> an empty `case` far away (`case CMD_END: break;` = 100): its test vanishes, the range is too large for a table (cEvent::evtDataLoadSub)
- [order]/[regs] `addiu a0,a0,1` before the `addu` of the second part in `tbl[id] + (n - 1) * 2 + 1` -> brackets: `tbl[id] + ((n - 1) * 2 + 1)` (cEvent::loadPkmSet)
- [code] `daddu v0,zero; mult a0,v0,size; addu s1,a0,base` in front of a loop over an array -> the counter is set to 0 at its declaration at the top of the function, the `for` has no first part (cEvent::evtExit)
- [referent] the address of a global is moved out of an inner loop in ours (`lui` in front, `addiu` inside), the game makes it in place: the loop was a few instructions longer before the pass `loop`.
  Look for code that stood twice and was merged later: `if (a) { if (b) x = 1; else x = 0; } else { x = 0; }` in place of `if (a && b) ... else ...` (scrMdlTagSet).
- [code] the constant 1 in two registers for an `int` and a `u8` member, the original has one -> the `int` is set first: `attackStep = 1; rno2 = 1;` (cPl06::r1_hAttackJump).
- [code] the same constant (0xFF) in two registers for two stores of a byte -> one store takes it through an `int` variable that is set between them; two constants or two variables give one register (MainGsSetDefDBuffDc).
- [order] a store to a hardware register stands in the delay slot of a call, ours in front of it with a `nop` -> not `volatile`: bit fields through a struct, `((tT_MODE *)T0_MODE)->CUE = 0` (MainGsSwapDBuffDc).
- [code] first `lq` twice, then `ld` for a struct whose type needs only 8 bytes -> `memcpy(to, &from, sizeof(X))` with pointers to structs aligned to 16; the assignment gives `ld` (MainGsSetDefDBuffDc).
- [code] an outer loop without the `.p2align 3` nop at its label, ours has one -> it was a `goto` loop (`next: ... p = next; if (p) goto next;`), marked FAKE (cEmGroupInfo::move_act_wait).
- [flow] a loop over `g->info[k]` counts down (`bgez`), ours compares addresses -> take the owner by reference in the block, `GROUP &g = *hozon[j].group;` (cEmGroupInfo::move_act).
- [order] the stores behind an `if/else` stand too early or too late -> they are written at the end of both branches and the compiler joined them (cEmGroupInfo::move_act_wait).
- [regs]/[order] a value is loaded once in front of a `switch`, used for the first store of each case and loaded again for the second -> something in front of the `switch` read it: `if (unitWork) { }`, marked FAKE (cEmGroupInfo::setNaviMapEffect).
- [flow] `bnez ok; b next` with `move p,next` in the slot of the `b`, and `next` tested at the end -> `while (p) { ... p = next; continue; }` with `p = next` written at each exit, no `for` (cEmGroupInfo::move_wait).
- [order] a constant is spilled into another scratch register after a call -> it was not taken out of the loop, which had one instruction more: `no > -1` for `no >= 0` (cEmGroupInfo::move_wait).
- [regs] a static or `this` has too low a priority for its saved register, and `a || b` stands in front of the same short body -> two `if`s, each with the body
  written out; the compiler joins them after the registers are given (loadSoundData__6cSndSE).
- [order] `daddu a0, a1, zero` for the second of two zeros in front of a loop -> `u32 i = 0; u32 sum = 0; for (i = 0; ...)` (checkSPUMemory__6cSndSE).
- [regs/code] a copy of a pointer (`daddu t2,v1`) that ours does not have, or the store goes through the new value and not the pointer -> one variable `p` for the whole function, first set early
  (also in the branch that returns) and used last: `p = AddPrim(1); return p;`, not `return AddPrim(1);` (CreateDmaPrimDataW2, CreateDmaDataScrollBlock).
- [code] stores at `0x10(old)` where the original uses the new pointer -> in the inline function `QWORD *next = prim; next += size;`, not `next = prim + size` (cOriginParts::AddPrimObj).
- [code] `andi v0, v1, 0xFFFF; andi v0, v0, 0xF` for an `s16` counter -> `(u16)timer % 16 == 0`; `& 0xF` loses the first `andi` (cEmBase::em_r1_move_nige).
- [code] one `addiu` too many in front of a block that two conditions reach -> not `A || B` but `if (A) f(); else if (B) f();`, joined by the compiler (cEmBase::em_r1_move_move).
- [regs] `only stack offsets differ` at `-O2`, and an address (`parts->modelMat`) has the last place though it is set first in the loop -> it is no variable but an expression that `gcse` keeps, written out at each use. That it is
  calculated early, at the end of a block, says that a branch which vanished stood behind it and used it: `setFlag(flag, false); if (flag) X(parts->getGMat2());`, FAKE. The branch also makes the hash table larger (PenClothMove3).
- [regs] `effect_sys` and a local matrix pointer have changed `$s0` and `$s1`; the same block stands twice -> one pointer for both, declared in front of them, not one in each block (cEmBase::em_r1_dm_noke_big).
- [regs] two constants of a small vector in `$f0` and `$f1` the other way round, whatever the order of the assignments -> the vector has an initialiser, `VEC jump = {0.0f, 0.0f, 30.0f, 1.0f};` (cEmBase::em_r1_dm_hajikare).
- [calls] ours has one `jalr` fewer: two `case`s with the same call were joined, the game keeps both -> another `case` further down falls through into the common statement: `if (!f()) break; /* fall through */ case END: next();` (cPl::eplSubMove).
- [regs] the operands of the last `addu` are swapped in `return a + b` -> a local that takes one side and adds the other: `u16 base = f(); base += i; return base;` (cPl::getMyIfEnd, change_plEmSeCode).
- [regs]/[code] `addiu type,3` before the `mult` by the size of a struct -> the index in a variable, the element through a pointer: `T *p = &tbl[type]; p->x` (cPl::plRyuhaGaugeDown).
- [code] a float constant without a name is loaded with its own `lui; lwc1 %lo` and again after a call, ours writes `lui; ori; mtc1` -> look at the section of its address: in `.data` it is a plain `static f32 x = 0.6f;` of the file, not a `const` (cEmWep013).
- [flow] a test jumps straight into a block that two conditions reach (`bnel` past the second test), ours goes through a `bool` -> no variable: the block stood twice, once in each branch, as an inline function; the compiler joins the two (cPl::Main, `vanish`).
- [code] `li a1,-1; ... addiu a0,-1; bne a0,a1` around `lwc1`/`swc1`: four floats copied one after the other -> plain assignment of the arrays, `VEC a; a = pos;` (cPl::commonInitialize).
- [regs] `x == 1` in a loop: value and address of the load in swapped scratch registers, the `li 1` right -> the constant is a `u16` variable set in front of the loop, which found no register (cEFF_SYSTEM::efmTexFree).
- [.rodata] the name of a base class (`8cEFF_ANM`) stands behind the template classes, in the game before them -> the header with the lists comes after the headers of the classes (cEffSys).
- [flow] the pointer of a list counts on in the slots of all branches to the end of the loop, and the loop's test reads through it (`bnel; lw`) -> `p++;` stands in both arms of the
  `if`, not once behind it (setEffMove__7cSetEff).
- [order] the counters at the end of a loop stand behind the last store, ours pull them up between the stores; the block in front is an `if/else` -> the stores were
  written out in both arms and the compiler joined them later (cEFF_SRP::srp_texture_up).
- [order] a sum of squares in the middle of a division that is stored: the statement of the sum stands in front of the one with the division, and the sum goes into the variable
  that gets the result, `rate = x * x + ..; m[3][i] = p / (r * r); rate = 1.0f - rate / (r * r);` (LightMatSet__11cWorldLight).
- [code] `lui %hi(var)` copied into a second saved register for one use behind a join, the game has one register and a lone `b` to that place -> the call stands written out at the end of each branch (`else if` for each case), the compiler joined them (setUnitEffect of cCockpit_Map).
- [flow] `x = b; if (!x) x = a;` becomes `movz`, the game has `bnez; move; move` -> a third case, `if (b) x = b; else if (a) x = a; else x = 0;` (cCockpit_Stop::updateStop).
- [code] `addiu s1, this, offset of a member object` stands in front of the test of an inline setter, although the object is used only after a jump -> the setter takes the object by pointer and an index
  as a parameter: `setHalfSpeed(cMotion2 *motion, MOTION_HALF half, f32 speed)`, not `em->motion.motion[0].speed` (cEm20::em_r1_move_ukagai_l_em19).
- [order] the result of a call is copied late (`daddu s2,v0` in the slot of the next branch), ours at once -> the pointer is one variable for two branches, declared at the top of the function (cEm17::em22_Search_Target).
- [order] `lw s0,ptr` before a call whose result goes into `ptr->x`, ours loads after it -> an inline getter on the left side, `getWep00Ptr()->ang[1] = atan2f(x, z);` (cEm17::em22_r1_move_atk).
- [referent] a float one bit below or above the plain number (0.79999995 for 0.8, 0.089999996, 0.099999994) -> a product of constants that the compiler folds: `80.0f * 0.01f`, `9.0f * 0.01f`; 0.020000001 = `0.2f * 0.1f` (cPl::r1_fly_Die, r1_Kakku).
- [regs] a small constant stands in a saved register over a call and is stored after it -> an `int` local: `int no = MOT_BOUND;` as the argument, or `int step = 1; rno2 = step; f(); attackStep = step;` (cPl::r1_bound_Damage, r1_umalAttack).
- [code] `ld` of an `int` member for a test of two far bits -> two tests, `!(flag & A) && !(flag & B)`, not one of `A | B` (cPl::plUmaCheck).
- [flow] an inline function ends with the block for "found" first in its callers, but with the other one first in its own copy -> two `return`s: `if (hit) { ...; return y; } return NONE;` (cEnemyHuman::getPosY).
- [order] `daddu s1,zero` in the delay slot of a call, ours in front of the arguments -> the assignment stands behind the call in the source: `f(); wing = 0;` (cEm06::Fly_move).
- [code] a member object with a constructor (`data.atk`) is filled through a saved pointer register, the game goes through `$sp` when the outer object is not the first on the
  stack -> its constructor calls an inline function in its middle, behind which the compiler no longer knows where the member lies: write that one's body out
  (ATK_CK_WORK::init; bomb_atk_set__5cEm24, em06_r1_move_fly_atk, r1_Attack_ryuha3__5cPl07). A single object, not a member, shows no difference.
- [order] in a loop over an array the pointer counts on (`addiu a1,4`) right behind its load, ours at the end of the body; and `daddu t5,a1` in front -> a pointer that walks: `end = data[1].rgba; for (...) { value = *end++; ... }` (FlashColorProcessing).
- [regs] `w = a * *p++; h = b * *p++;`: the game loads every factor into $f0, ours takes $f0 and $f1 by turns -> the factor goes through one local: `rate = *p++; w = a * rate;` (ss_w_prog_type08).
- [code] two pointers walk over a local `f32 pos[4][4]` (`sp`, `sp + 4`), the game has one -> `VEC pos[4]` (ss_w_prog_type49).
- [flow] `bnel v0,zero; li v0,X; jr ra; nop` at the end where ours makes `movz` -> the `return 0` at the end is missing in the source (PickupPadData).
- [code] `ldl/ldr/sdl/sdr` for two floats of a struct aligned to 16 -> a struct of two floats is copied, not `memcpy` (it gives `ld/sd`).
- [code] the address of a global (`CamWork.worldScreen`) is made anew at every use, ours keeps it in a saved register -> a local pointer for the whole function: it finds no
  register and is made again each time. Constants of the scratchpad on the stack (`lui; sw; lw; ori; sw`) are such locals too; their order decides (srp_3d_draw of cEffSrp).
- [code] a member pointer is loaded again at the top of a loop though the bottom has just loaded it, ours keeps it in a register -> the loop reads it through its getter, `get_Group()->info[i]`, not `group->info[i]` (cEm35::setUmaKirihanasi).
- [code] `andi v0,flag,0xFF` in front of each call for an argument of 8 bits that is 0 or 1 -> the variable is an `int` (`int group = half == 1;`), not `bool` or `u8` (cEm35::em_base_seq_move).
- [regs] `daddu s4,s0,zero` for the 0 of a loop's counter, ours `daddu s4,zero,zero` -> both counters of the function are set to 0 at the top, `u32 i = 0; u32 j = 0;`, and again in their loops (attack__10cPlWep0000).
- [flow] `beql v0,zero` and then `bnel v0,4` to the same place, ours only the second -> `if ((x = f()) && x == 4)`: the assignment inside keeps the two tests apart (r1_lAttackJump__5cPl00).
- [referent] a float one unit below the usual one (0x3F999999 for 1.2) -> a product or quotient of constants that the compiler works out: `120.0f * 0.01f` (Initialize__5cPl00).
- [flow] `xori v0,v0,1; andi; beqz` for bit 0 of a flag, or the other way round a plain `bnez` -> `!(flag & 1)` gives the `xori`, `(flag & 1) == 0` the plain branch (cEFF_ESP::sprite_draw).
- [regs] `mul.s f4,f0,f4` with the constant's register as the result -> the variable starts as the constant: `f32 x = SCREEN_X; x *= a * b;` (cEFF_ESP::sprite_draw).
- [referent] `lui s6,%hi(X)` kept over calls and `addiu v0,s6,%lo(X)` at each use, ours `lui; lwc1 %lo` -> one of the uses reads the member into a local first, `f32 farClip = effect_sys.farClip;` (cEFF_ESP::polyline_draw).
- [code] `lui s0, %hi(glob)` in front of the branch and `addiu` in both arms, ours a `lui` in each arm -> the address was taken in front of the `if`, in a pointer that the calls do not go through: `cCamera *cam = &CamWork;` and `CamWork.f()` (cPl::plCameraReq).
- [flow] `if (a || b) return 0;` whose first test jumps over the second `return 0` to the common end -> two statements, `if (a) return 0; if (b) return 0;` (cPl::ck_DarkWepHpDown).
- [data order] tables of one function stand behind the name of the class in `.rodata`, not between its literals -> `static const` of the file, not of the function (cPl::commonInitialize).
- [regs] the variable of a list loop is one saved register too far back in the order, and a member read twice is copied (`lw v0; daddu v1,v0`) -> `while (p)` with
  `p = p->next; continue;` written out at every exit; the compiler joins them again, but counted the uses (SearchTobiTarget__7cEmCtrl).
- [regs] a new entry stands in the same register in all branches that insert it -> one local at the top of the function, `work = &list[num++];`, no inline that returns it (emCamSort__7cEmCtrl).
- [regs] two addresses kept on the stack have each other's place -> tools/gcse.py: one more instruction in front changes the order; a `u8` getter in place of the member did it (em_param_load__7cEmCtrl).
- [code] `li v0,4; slt v0,v0,x` for `x > 4` -> the 4 is in a local of the type of x (call_DmCheck_SE__7cEmCtrl).
- [code] `mult` of 0 with a size in front of a loop -> the counter is set to 0 above an earlier loop, not at this one (moveFirstCreate__7cEmCtrl).
- [.text] an object with a constructor calls `__7cX` instead of writing it out -> the class needs its own `cX() {}` (cEmCtrl).
- [flow] A state machine that starts over (`goto top`) -> `do { isNext = 0; switch (...) { ... isNext = 1; } } while (isNext);` (cCockpit_Pause::move). Not where the game keeps constants in the body: six loop forms take them out, 35 to 73% (act_EvName, act_CinemaScopeEv, act_MissionPanel, act_DoorEvent).
- [code] a zero in a float register that is stored with `swc1` at two places of a vector (`mtc1 $zero, $f20` when a loop is around it), ours `sw $zero` twice -> one statement, `v[0] = v[2] = 0.0f;`; not inside of an inline function, there it becomes `sw $zero` again (cTobiBase::Tobi_UpDown_AtkCk, Homing_move).
- [data] a table of `f32[4]` stands on an address that ends in 8, ours moves it to the next 16 -> it is a plain `f32 tbl[][4]`, not `VEC tbl[]` (mc_letter_color_data).
- [calls] the same call in each arm of an `if` chain is kept apart in the game, ours joins them -> the assignment behind it stands once, after the chain: `if (a) f(1, x); else if (b) f(2, y); text = T; break;` (checkSave).
- [code] `lui sN,%hi(global)` in front of a call whose result goes into the global, ours loads it behind the call -> a cast on the call: `icon0 = (u8 *)Memory.allocHeap(..)`; without one the address comes last (init__11cMemoryCard).
- [regs] the counters of several short loops all in one register, also where ours counts down in another -> one `s16 i` (or `j`) for all of them, no `int` of its own (Setup1stPLData, SetupDefaultData of cMemoryCard).
- [code] `sll v0,step,2; ori v0,v0,2; addu v0,tbl,v0` for the second value of a pair, ours `addiu ..,2` -> the table has one dimension: `u16 tbl[8 * 2]`, `tbl[step * 2 + 1]` (r1_lAttack__5cPl01, ck_Wep1EffDisp).
- [order] a group of local arrays is copied with the same registers each time and a later local lies behind them -> the arrays and that later part stand in one common block (r1_l2Attack__5cPl01).
- [code] `movz` between two values, ours `movn` -> the variable that is clamped is an `int`, the value cast: `int need = (s16)(x / 5 + 1); if (need >= 2) need = 2;` (r1_Attack_ryuha3__5cPl01).
- [order] the address of the object (`addiu a0,TobiCtrl`) is made behind `x < num ? p : NULL`, ours in front -> the choice goes into a local first, not into the argument (r1_Attack_ryuha3__5cPl07).
- [regs] a stack place for a spilled address has the number of the one behind it -> places go by the age of the variable: the older variable is reused (`wk = ssWk;` early and again in front of each loop), no second one (init__13cPlayerSelect).
- [flow] a loop whose test for the end stands once at its top, ours has it doubled at the bottom -> `if (p->use == 1) { ... } else { break; }`, not `if (p->use != 1) break;` (init__13cPlayerSelect).
- [code] ours has the constant 1 once, the game loads it again for the next store -> the first store is `step++` where the switch has just proved `step == 0` (exit__11cRoomResult).
- [code] addresses and constants of an inner loop come out in front of the outer one, or a block of the loop stands behind it in the game -> that block is `if (x) { ...; return; }` and comes first, the rest follows without `else`;
  what stands behind the last pass of an inner loop belongs into it: `while (1) { ...; j++; if (j >= 3) { ...; return; } }` (SetupTresureDetail__11cRoomResultUcUcUc).
- [code] an address in the scratchpad (`0x70000010`) stands in a saved register for the calls of one block and is made anew in others, ours makes it anew at each call ->
  one pointer for the whole scratchpad, `VEC *vec = (VEC *)SCRATCHPAD;`, and `vec[1]` in place of a pointer for each place (fire_draw of cEffPar: 56 to 79%).
- **`lhu v1; addiu v1; sh v1` right behind a call, ours in `$v0`** (`timer++;`, `timer += 2;`): the call returns a value that nobody reads; the function's return type in the header is wrong (`pl_AttackCk` is `int`).
- [regs] in a row of stores of constants the registers of some are exchanged and one constant (`li`) is made earlier than its store asks for -> that constant stood in an earlier store which the next one overwrites:
  the store is gone, its `li` keeps the place (`Initialize__10cPlWep0301`; found after 7,000 orders by hand and `permute.py` had failed). A guess about the source: mark it `FAKE`.
- **`disp->a[i].b.c = x` in a loop: the game has one base (`i * size + disp`) and all offsets in the store; ours adds the offset first, copies addresses, spills:** the store went through a pointer
  made from the member, `*(u32 *)&disp->a[i].b.c = x` (`u64` for a register). `(&disp->a[i])->b` gives a third picture (`addiu` of the element, then small offsets). Bit fields never show it. Better: a static inline
  `setPoint(&disp->a[i].pos[0], xy, z)` and macros on the address of the packet, `SET_PACKET(&disp->a[i], kind)`; only the colour still needs the cast. (sub_vram)
- **`addiu 0x50; addiu 0xFE` stay two additions:** the first comes from a product, `(n * 2 + 10) * 8`; `n * 16 + 80` is folded into one. (sub_vram)
- **`addiu s3, this, N` at the very start of a function, though the member's address is used only once at the end or in one arm** (ours computes it in place): a local pointer
  at the top, `cActionCtrl *ctrl = &action;`; other places of the same function still write `action.` directly (cOption: move_Confirm, move_Option, execute).
- [code/flow] a row of `if (x) break;` where ours fills the slot of one branch from its target (a doubled `andi`) and the game does not, though both align the label behind it to 8, and two values swap
  `$a0`/`$a1` -> see the last entry on loops that run once (`*pl->getEmflg()`); all `continue`s of a list written `p = p->next; continue;` when one jump has its own `lw s0, next(fp)` (cDamage::attack_ck).
- [code/order] the address of a global (`lui s0`) is made before a call whose result goes into it, `x = Rnd();` -> the two types differ (`int x`, the function returns `u32`): the conversion changes the order (autoLoopStageProc).
- [order] the last store of a function stands before all loads of the epilogue, ours mixes them -> the statement stands at the end of both arms of the `if`, not behind it (autoLoopStageExitProc).
- [flow] two branches end in the same calls, the game keeps the calls apart or joins them differently from ours -> move the `return 1;` (or the last common call) out of the branches, behind the `if / else`, or back in (Bomb_Drop_move, Taiho_move, Iwa_move of cTobiBase).
- [flow] a `return -1` block lies in the middle of a later block -> guard clauses: `if (top != 0) return -1; ...; if (far == -1) return -1;`, not nested `if`s with one `return -1` at the end (Tobi_Standby__9cTobiCtrl5eEmIdP6cEnemyUc).
- [code] `(A && x) || (B && y)` with one body: ours reads the flag word once, the game each time -> `else if (A && x) f(); else if (B && y) f();`, the bodies written out; the compiler joins them (tbMove__9cTobiCtrl).
- [regs] all constants of the head of a packet one scratch register off -> look at the test in front of it: `(u64 *)buf + n` and `buf + n * 2` give the same instructions, but other registers behind them (fire_draw_sprite__8cEFF_PARPUiT1: 67 to 90%).
- [code] `ld v1; or v0,v1,a0; movn v1,v0,s4; sd v1` for a bit that is set if a flag is, ours has a branch -> both values in variables: `u64 z = *p; u64 hidden = z | BIT; if (flag) z = hidden; *p = z;` (fire_draw_sprite__8cEFF_PARPUiT1).
- [regs] the counter of two loops and the pointer of the second one have each other's register, ours sets the pointer from a constant address -> no pointer of its own: the second loop reads through that of the first, `((u64 *)out)[i]` (make_clut__7cFILTERUiPUi). `lreg.py` needs `--flags "-O2"` for a file of `-O2`.
- [code] a loop puts constants together from registers (`or a2, s6, v0`), ours loads each whole -> they are made from an `int` that is set once in front of the loop: `int texel = 2; for ..: SET_UV(4096 + texel * 16, texel)`; set inside of it, or as `u32`, it does not match (glare__7cFILTERUiUlUc).
- [referent] `lui; sw %lo(array+0x248)` and the array's own `lui; addiu` beside it, ours `0x248(reg)` -> a pointer to the element, `u32 *mid = &array[146]; *mid = x;` (init_game__7cFILTERUi).
- [order] only the epilogue: `sq v0, n(s0); lq s0; lq s1`, ours has `lq s1` in front of the last store -> that last statement stood in both arms of the `if` above it (init_spd__8cEFF_EFM).
- [regs/order] `addu` of `idx * 4 + type * 52` first and the pointer to the table last, ours adds the pointer to `type * 52` -> the pointer points to a structure that holds the array, `plSkill->attack[type].power[idx]`, not to the
  first element, `plSkill[type]` (calcAttackPowerSub, set_plAtkWork of cPl).
- [code] `sll a, 1; addiu b, a, 1; sll a, 2; sll b, 2` for `tbl[no * 2]`, `tbl[no * 2 + 1]`, ours `sll 3; ori 4` -> the whole index is a `u8` (or `u16`, `s8`): `u8 idx = GameRnd() % 3 * 2;`; the `andi` goes, what it stopped stays (seqCallPlAtkVoiceChk__3cPlUi).
- [code] a copy of a pointer in front of each inner loop (`daddu t1, t3`), used only in it, that no local gives -> an inline function takes the variable by reference, `add(u32 &adr, u32 *&file)`: the address is resolved only after the first cse (eplAlgLoad__3cPl).
- [regs] `$v0` and `$v1` exchanged between a value read at the head of a loop and an address beside it, both of equal weight in one block -> the value is one variable for all the loops of the function
  (`num = *p++; for (..; j < num * 8; ..)`), not a new one for each: then it is not local to a block and the address gets its register first (eplAlgLoad__3cPl).
- [regs] a vector is filled in the wrong order and then copied -> `VEC v = {0.0f, ang, 0.0f, 1.0f};`: with a value that is no constant it is built aside and copied (setDamageEff__3cPl).
- [code] `lw v1; daddu v0,v1; addiu v1,v0,N` in an `if` where ours adds directly or makes `movn` -> `time = N; time += frame;` in two statements (room_TimeEffect of r007 and r009; FAKE).
- [flow/code] behind an `if` the game holds an address a second time (`move a2,s1`), uses the copy in the first `case` and the old register in the next one; ours has one register for all -> a loop ends in front of the `if`: the block before it stands in
  `do { ... } while (0)` (cStageSelect::move; where the loop begins matters: a call's arguments must be inside. Mark it FAKE).
- [flow] the game tests the cases 0 to 7 one by one, ours makes a jump table -> an empty `case 99: break;` far away makes the range too wide for a table (cStageSelect::ss_w_prog_type02).
- [regs] in some cases of a `switch` the constant 1 sits in the register of another variable of the function -> that variable is set to 1 there (`bit = 1;`), the constants take its register (cStageSelect::init). A variable that is set first and then a `u8` member: the same.
- [flow] a base (`this + 0x8000`) made again behind the place where two branches meet though ours keeps it, or kept there though ours makes it again -> kept: the first statements behind the place stand in both branches (select_MENU3 of cWeaponSelect);
  made again: they stand once, behind a label or the end of an `if` (select_TECH).
- [code] `ld` of 8 bytes and a mask made with `dsll` for a test of a few bits of a `u16` -> the bits are asked one by one: `(x & A) || (x & B) || ...` (ss_auto_repeat of cWeaponSelect).
- [code] an index is shifted once and copied (`sll v1; daddu v0,v1`), base and index added in both orders -> the index is written out in one line and an `s8` local in the other (ss_w_prog_type09 of cWeaponSelect).
- [order] `i = 0` and addresses stand behind a call, ours moves them in front of it -> the end of a loop stood between, `do { } while (0);`, a macro (init of cWeaponSelect, FAKE).
- **[order] an argument of a call (`ori a1`) stands in front of the stores before the call, ours has it behind them, in the delay slot** -> the called function returns a value that nobody reads (`int`, not `void`): a call that sets `$v0`
  gives the stores of `$v0` one follower less in the scheduler (sceHiMemInit in cMemory::initMemory, after 45,000 other forms). Look at the end of the callee: `daddu v0,zero,zero` = it returns 0.
- **[regs] `-O2`: the counter of a loop needs half the priority it has in `lreg.py`** (it lies on the stack or two registers further back; the twin loop is right) -> another variable is set to 0 in front of it in the same stretch: `int no = 0;` before the loop,
  `no = 0;` before the inner one. The test in front of the loop then uses that zero, `i = 0` stays whole and its life counts double (cPartsManager::PrepareTrans, SetOT; 700 forms had failed). It must be a variable that is also read somewhere, else it is deleted too early.
- [regs/order] a copy of another function's loop with a call whose result is not used: take over the whole head of that loop, also what is no longer needed (`numBone = ..; numInst = numInstTbl[numBone - 1];`): it is gone in the code, but counts in the table of `gcse` and for `loop.c` (SetOT, FAKE).
- [code] a sum or product is copied (`sll a1,a0,3; daddu a0,a1,zero`) and the copy goes into the next calculation, ours uses the first one -> the same product stands twice, once in a local of 16 bits:
  `s16 row = colorY * 8; y = colorY * 8 + 258; no = colorX + row;` (Color_edit_cursol_disp; `int`, `u16`, `s8` do not do it).
- [regs] `a & CONST & ~b` at the end: the game makes the `andi` first in a register of its own, ours folds it with the rest or keeps it in the variable -> `int r = a & CONST; mask = ~b; return r & mask;`, with `mask` a variable
  that is set elsewhere in the function too (here the shifted bit of the loop): what is set twice is not folded, and the added uses give the bit its register (research_next_country).
- [flow] a loop that jumps to its test at the bottom and loads all its constants anew, with setups between the jump and the loop -> a plain `for`; the assignments that stand in front of it in the game (`top = work;`) stand BEHIND
  it in the source: they are moved up, and the loop is not turned round (init__13cWeaponSelect; it had been a `goto` into the loop).
- **[regs] every scratch register of a block is one too low, in the right order (`$a0` is free where the game has `$a1`), and behind it `lui a1; addiu a1,a1` stands at a call where ours has `lui v0; addiu a1,v0`** -> an address
  in a local in front of the loops, `f32 (*worldScreen)[4] = CamWork.worldScreen;`. It finds no saved register and is made anew at each use; its first `lui` is deleted only after the registers of the block are dealt out,
  so nothing of it is seen there. Its two instructions also turn the order of `gcse`'s places on the stack (fire_draw__8cEFF_PARPUiT1: 80% to MATCH; a `volatile` on another variable had given the same registers by chance).
- **[regs] in front of an inner loop `li v0,48; mult a2,a1,v0; sw a2`, the game has `li v1; mult v0,a1,v1; sw v0`** -> the hidden address (entry above) is there, but its `lui` must come behind another constant of that block: not a local at the top of the loop, but
  read at its place through an inline getter, `effSys()->farClip`. `loop.c` then moves it out behind the constants used earlier in the body; of two instructions of equal rank the scheduler takes the first (ame_draw__8cEFF_PARPUiT1: 99.4% to MATCH).
  How it was found: `cc1plus -da -fsched-verbose-5`, the ready list of the block in `x.i.sched`, and then which order of `lui`, `li`, `mult` gives the registers of the game.
- [order] `lui; addiu` of one address stand together at the top of a block, ours has another instruction between them, everything else is there -> the game has ONE instruction there (`la`, not split): the address was made
  64 bits wide directly from the pointer, `(u64)&end << 32`, `(u64)(p + 1) << 32`, not `(u64)(u32)&end << 32`. Seen only at 0x8000 and more behind the symbol; the smaller offsets look the same in both forms
  (classOTW_TAG::initialize, initializeID, initializeGame: no helper for the loops is needed then). The `.s` of the compiler shows `la`; the assembler splits it, so a disassembly does not.
- **[regs] a value of a block has the register that the value right in front of it just gave up (`sw v0,0(a0); lw a0,..`), ours takes another and no order helps** -> it is dealt out after the block: a variable with a second life far
  away. Look for a place where the same register holds a plain `int` (here the size of the packet at the end), use one variable for both, and take the step on the variable itself: `work = p->linkNo; work--;` (srp_3d_draw_tnd of cEffSrp, FAKE).
- [code] After a test against a constant the game copies the value (`move v0, a0`), ours loads the constant: the test looked at another value, one that becomes the same only in `combine`: `int x = u8 member;
  if ((u8)x == NONE) return x;`. The cast leaves no instruction (get_ryuhaNo of cGame; a jump to the block from two tests does it as well, but its test stays).
- **[regs/order] constants stored at the top of a function in other registers, the one stored last is made too early (`$v0`, game `$a1`)**, and an `if` with more of these stores follows -> the same store stands in the `if` once more, `n = 2; if (x) { ..; n = 2; }`:
  the second one is deleted after the registers are given (the value is already there), but until then the constant lives longer (fire_init__8cEFF_PAR; 40 forms and `permute.py` had failed).
  Without an `if` too: `playing = 1; work = list->work; playing = 1;`. A load through another pointer must stand between the two, else the first store is dead at once (evtSet__6cEventP18EVENT_COMMAND_LIST, FAKE).
- **[flow] a loop whose tests are copied in front of it: the game jumps from the copy into the middle of the loop, ours copies more or less** -> the copy is always whole; the tail is joined again if the registers agree. A pointer that is set
  before the loop too (`VRAM_INFO *info = NULL;`) is one variable in both places, one that lives only in the loop becomes two (GetUsefulVramInfoNo__9classVRAMi, after 170 other forms).
- [code] a copy behind a loop is kept (`daddu v1,a0; lwc1 0x104(v1)`), ours reads through the old register -> the assignment stood in both arms of an `if`, `if (top) { do { last = top; .. } while (top); top = last; } else { top = obj; }`,
  joined only after the registers were given (esp_move05__8cEFF_ESP; the same block is in `Damage.cpp`).
- [regs] two variables of the whole function have each other's register, one use is missing -> a branch with equal arms whose test compares a register with 0 (`else if (type == 0)`) goes without a trace; one against another constant
  leaves its `li` (Mem2vram_addr_id, FAKE). `-fsched-verbose-5` with `-da` prints the scheduler's table into `x.i.sched`.
- [regs/code] The game copies a variable (`org = tex0;`) and uses the copy from there on; ours has the first one everywhere and too few instructions: `gcse` replaces a copy as long as its source is not set again before the use.
  So the source is set in between, by a value that leaves no code: `tex0 = 0; ... tex0 |= a | b;`, or the variable takes a partial result first (`tex0 = f(x); tex0 = (old & m) | tex0 << 37;`). `tex0 = org;` does not do it (MappingT32 of libgs: 57% to MATCH).
- [stack] Two kept expressions on each other's place on the stack: `gcse` sorts by hash, so the number of the variable counts, and that is its place in the declarations (`u32 i;` above the pointers; `tools/gcse.py`; MappingT32).
- [order] All loads of a block come one place later than in ours, all operations are the same: in the first scheduling the first load waits for a copy that is gone at the end (`file = data;`, both in one register). The copy only lives when `data` is set again behind it.
  `-fsched-verbose=5` with `-da` prints the cycles (set_motion_frame of cCamera: 55% to MATCH together with one cursor `p` for all lists).
- **[order] the first `lui` of a block stands in front of the copies of the parameters, ours has the copies first; a copy of a parameter lives on beside it** -> the source has no copy: the parameter itself is the cursor
  (`req->data = (MC_DATA *)buf; buf += size;`), and the start is read back from the member it was stored in, `data = req->data;`: the load becomes the first register of the parameter (mcSetFileWorkArea; 700 other forms and
  `permute.py` had failed, an empty `do { } while (0)` had forced it). In general: a second variable for a start value that is also stored somewhere.
- [.sbss] "the source has no .sbss" for a complete C file -> a small global without a value is a common variable (`int MC_access_type;`): its place belongs to `lib` in `config/sections.csv`, as those in `.bss` do (mc).
- **[order/regs] `/ n` and `% n` of one member: the test for 0 (`beql; break 7`) stands in front of the load, ours has it behind; a constant is loaded that nobody uses; other registers** -> one variable takes the member twice and is changed in between:
  `pos = cursor[0]; pos %= 6; x = pos * 46 + 21; pos = cursor[0]; pos /= 6; y = pos * 42 + 124;`, the stores to memory only behind both. The second load and `div` live until the registers are given, then they are deleted as repeated
  (move of cRoomResult: 97.88% to MATCH after more than 300 mixes; found by reading `x.i.sched` for what must depend on the test). Holds for any calculation that is there once in the game but is scheduled as if it stood twice.
- **[regs/code] a value is summed up in the register it was first read into, ours copies it (`daddu`) or takes another one** -> the member is read twice in the source: `no -= info[kind].clutNo; int size = info[kind].clutNo;` (Get_clut_addr of libgs; it had been forced into the parameter).
- [code] a macro with a member of an address, `SET_POINT(&disp->bar[i].pos[0], xy, z)`, works out the address first, an inline function its arguments first: a call or a float in `xy` keeps the address in a saved register -> `u32 start = ...;` in front (MIPMAP_disp).
- **[flow] a failed or cancelled test jumps into the `else` of a later `if` (it had needed a `goto`)** -> the first test is kept in a local and asked twice: `bool cancel = ck(A); if (cancel || ck(B)) { if (!cancel && ..) { } else { } .. }`. The compiler leads the
  first jump past the second question and drops the question on the other way (move_Confirm__7cOption). It does so only if one single way is left: behind a loop with two exits the question stays (cQue::push).
- **[regs] in one block of copies the scratch registers are turned round (`$a2`, `$a3`, `$t0`), every operation is right, and an unused variable cures it** -> an inline getter more or less anywhere in the function: `getMotionPtr()` for `motionPtr`. Try one, then two;
  the twin function shows which are used (r1_l2Attack__5cPl08). All inline functions are listed by name in `config/functions.csv`, main from 0x2a4000 on.
- **[code/regs] a loop that runs once (`do { if (..) break; .. } while (0)`): one more or one fewer instruction at a jump to the next test, a `nop` in front of its label, other scratch registers** -> count the instructions of `x.i.rtl` (`-da`) from the top of the loop:
  the tests move to its end up to the last exit within 30, and the mark of the loop stays behind them. Existing inline getters (`*pl->getEmflg()`) or a local shift that place without a trace (cDamage::attack_ck; an empty inner loop had forced it).
- [regs] a block written twice gives other saved registers than the game -> not yet a proof that it was there once: a variable changed in place (`item %= 4`) that lives past the branch takes its register before the others; put the new value into a new
  variable first (ss_w_prog_type10 of cWeaponSelect: 60.6 to 89.4%). Of two equal blocks the compiler keeps the LATER one; when the game has the block in front, it was written once.
- **[regs] a value at the end of a block avoids a register that is free there (`$a0`, `$v1` over long ago), operations and order are right** -> something short-lived held it and is gone: a member set to itself at the end of the block, `SELECT_PLAYER.n++; SELECT_PLAYER.n = SELECT_PLAYER.n;`
  (exit of cMissionAccomplishment, FAKE). The store of a value to where it came from is deleted after the registers are given, and all that led to it, the address too. It works only if the address is worked out twice (`a[i].n`); a plain `x = x;` is dropped at once. `a[i] += 0;` and `a[i] |= 0;` do the same (srp_polyline_draw of cEffSrp).
  Before the mark: a limit that cannot bite is such a statement and an ordinary one, `n = n < 0 ? 0 : (n > 255 ? 255 : n);` of a `u8` is folded to `n = n;` at once. Only as `? :`; `if (n > 255) n = 255;` leaves nothing at all (exit of cMissionAccomplishment, solved).
  How to reckon it: values that pass a register on (`a = b + c`, b dies) count as ONE, with all their refs over the whole life; and a value also avoids registers used one instruction before its birth or after its death.
- **[regs] in one block a value and the chain worked out from it have each other's scratch register (`$v0` / `$v1`), in the twin block they are right** -> count the values that live only in that block, constants too: with exactly 3 the compiler can sort them wrongly, with 2 it does not.
  A constant argument in a local that another block uses too takes itself out of the count: `f32 blend = 0.0f;` for both `setMotionHalf()` in place of `0.0f` twice (r1_lAttack__5cPl04, after some 80 other forms; the sister r1_Attack_ryuha4 has the same local).
- [regs/order] an address or the block behind an `if` begins anew though the `if` has no `else` in the code -> an `else` that is gone right after the first `cse`: a local that nobody reads is set there (a second one set to what it already is does it too).
  A dead value in a variable that is read elsewhere goes too late (move__12cStageSelect).
