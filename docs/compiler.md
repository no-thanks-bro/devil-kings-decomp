# The compiler

SN Systems' GCC 2.95.3 for the PlayStation 2, build 1.36, with one setting for all C++ files of the game and one for its C files:

| | |
| --- | --- |
| C++ | `-O2 -G0 -fno-exceptions`, with a copy of the compiler in which two rules are switched off (`tools/late_loads.py`) |
| C | `-O2 -G0`, the compiler as it is |

The settings are in `config/compiler.json`. They were chosen with 67 functions of the game, from 20 source files and several modules, written in C and
C++ (`tools/compiler_samples/`). All 67 come out exactly. To repeat the comparison, or to try another setting:

    bash tools/dk.sh python3 tools/bakeoff.py tools/compiler_samples --profile all --flags "-O2 -G0 -fno-exceptions" --flags "-O3 -G0 -fno-exceptions"

"Comes out" means here: compiled to exactly the instructions of the game. Each choice rests on functions that come out under it and do not under the
other one, with the same source.

Only build 1.36 was tried on this game. It was chosen because it had come out far ahead of the other public builds in our decompilation of *Resident Evil 4*, a
PS2 game built with the same compiler family. `bash tools/get_compilers.sh --candidates` fetches those builds; the head of `tools/bakeoff.py` says how to compare them.

## `-O2`, not `-O3`: 67 against 52

`-O3` puts small functions into their callers when both stand in the same file. The game calls them. 15 functions decide it, among them
`cRoot::getPoint` (calls `isExistPoint`, 8 instructions), `cMovie::getFrameNo` (`isAlive`, 4), `cSelectList::setLoop` (`cSelect::setLoop`, 2),
`cFILTER::ReqBlurEffLeft` (`SetBlurParamCommon`, 4), `cCockpit_DoorEvent::DoorEventON` (`DoorEvent_isEndInit`, 2) and, in C, `mcGetTargetPortNo` (`mcGetStatus`).

## `-fno-exceptions`

With exceptions the compiler adds code that destroys a half-made object when the constructor of a member fails. `cScrSet::createScrSetWait` makes an object
with a base class that has a destructor and a member that has a constructor: 37 instructions in the game, 47 with exceptions. This is one function; the other
66 come out either way. The tables for exceptions in the program belong to the compiler's own runtime library.

## Strict aliasing is off, as this build has it by default

`-fstrict-aliasing` loses 8 of the 67, `cWorldLight::LightCutSet` among them. `-fno-rtti` makes no difference to the functions compared;
the game has the functions that describe its types (`__tf...`), so it was built with them.

## The changed copy

Build 1.36 itself gives 56 of the 67 functions. The other 11 need one of two changes, five bytes together. With both, all 67 come out, and none gets worse.

### 1. Late loads: 9 functions

A plain global variable (a number or a pointer) that is read after a store through a pointer. Build 1.36 knows that such a store cannot change the variable, and
reads it earlier or keeps the value it has. The game reads it after the store.

- `Task_chain`, `Task_sleep`, `Task_exit`: `pCTask->status = 2; pCTask->param.entry = func; SignalSema(RotateSignal);` reads `pCTask` twice
- `cScroll::SetClipDistGame`, `cScroll::SetClipDistEvent`: `pScrSetWork` is read after the stores to `this`
- `cOriginParts::SetPartsTag`, `SetPartsTagAlpha`, `SetPartsTagScroll`: static members, read again after a store through the parameter
- `RoomBase::set_Hit_Obj_Event`: `pScrSetWork` is read again in every round of a loop, build 1.36 moves it in front of the loop

No option of the compiler has this effect. Tried with build 1.36 as it is: `-fno-strict-aliasing`, `-fargument-alias`, `-fvolatile`, `-fvolatile-global`, `-fno-gcse`,
`-fno-force-mem`, `-fno-rerun-loop-opt`, `-fno-cse-follow-jumps`, `-fno-schedule-insns`, `-fno-schedule-insns2`: none matches more than these 56.

Is there a way to write the source that gives it? `SetClipDistEvent` was tried in ten other forms. A `volatile` variable, a function that returns the
variable, and a static member change nothing or make it worse. It does come out when the variable is a class or a struct with one member, an array of one element, or is read through
a reference, or when every store goes through an inline function that takes a reference. For the game this would have to hold for every variable concerned, of
different kinds (a semaphore number, pointers to two structures, static members of a class) in different files. One rule in the compiler is the simpler explanation, so
the game was most likely built with a slightly different build, which is not among the public ones known to us.

### 2. One constant of two widths: 2 functions

Inside a loop, build 1.36 uses one register for a constant that is stored into a byte and compared with an `int`. The game has two.

- `cPlCtrl::ck_ck3_exp`: `if (j == 1)` and `comboExp[j].open = 1;`
- `cEmGroupInfo::Event_RootCancel_Unit`: `if (group->rootMode == 3)` and `group->rootStep = 3;`

Both were tried in eight other forms (inline setters and getters with other types, `switch`, the test turned round): none comes out with build 1.36.
`RoomBase::revive_Dead_or_Alive` has the two registers as well, but comes out either way and proves nothing.

## C

The C files match with the compiler as it is. None of them has a place where the changes would show, so whether the C compiler of
the game had the same differences is not known.

## The assembler

The assembler of build 1.36 differs from the game's in one point, too. The processor needs loops of a minimum length, and the assembler fills shorter ones up with `nop`: this
one to 7 instructions, the game's to 6. `tools/ps2as.py` runs the assembler and takes the one `nop` too many out again. It also gives a few functions that the compiler writes by itself
the names they have in the game; the compiler ends these names with random letters.
