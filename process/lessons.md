# Lessons this project starts with

Measured in two finished matching decompilations of PS2 games (about 5,000 and 10,200 functions, both 100%), and read
in what other projects publish. Reference, not required reading.

| what happened | what we do here |
| --- | --- |
| The second project stood still for 11.2 of 26 hours: limit 4.2 h, changes of chat and a network error 6.6 h. After the limit was over nobody pressed "continue" for 2 h 35 min | Playbook §6; a new chat only when a window is empty |
| 10 to 16 lanes: the same 10 to 12% per hour. 18 lanes: a landing took 272 s in place of 74 to 99 | At most 12, by the usage window (playbook §3) |
| 1% of the functions took 27% of all tokens, 10% took 58% | 8 tries, then a fresh agent; hard ones late; `lreg`, `gcse`, `permute` early |
| The chance of a further try stays near 20% up to the eighth, then 13 to 15% | "Park after four" was too early |
| Turns with more than 200,000 tokens of context: 43% of turns, half of the cost | Agents stop by context |
| Long outputs (over 10,000 characters): 20% of the calls, 57% of all output | Tools print 6,000 characters (`tools/cap.py`) |
| 33 of 172 lane-hours were sleep loops, 18 of them waiting for a landing | Landing in the background, twice per part |
| 28% of landings refused, half of them for conflicts in shared notes and one shared header | `process/leads/` has one file per source file |
| 40,883 uses of `field_0x..` at the peak; names at the end cost 5% of all tokens | Names when first read |
| 16 functions waited 8.4 hours for the user's yes to a compiler rule | Approvals settled before the start (`STATE.md`) |
| Every agent worked at effort high | Medium for normal parts; tested at the start of the mass work |
| 79 to 88% of the functions matched in the first comparison of a file | Draft whole files, then compile |
| m2c drafts by machine: no saving measured. Near-copies: the cheapest work | No draft tools; sisters together |
| One agent put everything into the build and all waited (first project) | Every lane lands its own work |
| Thousands of small files on Docker's shared folder: 100 times slower | `asm/` and `build/` are volumes |
| Elsewhere: an agent changed the expected hash to make the check pass | Hashes and checks are protected files |
| Elsewhere (EverQuest Online Adventures, same compiler, repository `DabDavis/eqoa-decomp`, not Capcom): a stack local is loaded again after a store when an *expression* was passed to an inline function by reference | Study in part F2 |
