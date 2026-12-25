# Left at the usage limit, 25 December 2026; handed out again the same day, 9 am

## Common rules for every part here

- Every function matches. Names and comments only, unless the part says otherwise; every function stays MATCH, all data equal.
- A comment is rewritten only after you have read the code it speaks of. Plain English by the word list at the top of `style.md` (it holds for the steps too: "attack", "stunned", "charges up", not "blow", "dizzy", "gathering strength"). Short, factual,
  present tense, about the game only, never about our work. Leave good ones alone; shorten, do not lengthen; take out one that only repeats the name. No blind replacement: a script shows places, you decide each one.
- `GUESS` stays unless proven, `FAKE` keeps its mark and its facts. What stays unclear goes to `open.md`. A name or comment says only what the code or the disc shows.
- Steps of a state machine: a short comment behind the `case`, the same words for the same step (`steps.md`). Every real fall through is marked `/* fall through */`. No new enum for the steps of one function; those that exist stay.
- Head comment for every file of `src/`: one to three lines at the very top, what the file is for (a player: who he is and what he fights with; a room: which battle and what is special in it). Good ones stay.
- Some files have CRLF line ends: scripts must keep them.
- Who has which files is in `process/queue.md`. In files of others change only single wrong lines. Sync just before landing, land in small groups. `tools/members.py --rename` must not run while `land.sh` runs.
- Slow commands: split independent parts and run them at the same time in one call, at most 3 at once, compile jobs included (12 lanes share the PC). Own scripts end within about a minute. Skip no check.
- No personal details in any file. No other decompilation or source of this game or another Capcom game except our own `../archive/resident-evil-4`, read only; no web search for names of the game.
- If it is too much for good work, stop at a clean border, land, and say where. When done, delete your part's points from this file.
- Report in a few lines: what is done, wrong statements corrected, what is left, the RESULT line, MAIN: yes/no.


Read with `process/queue.md`. Delete a point when it is done.

**Rulings of the main session.** The step enums the menus already have stay; no new ones.


**N45, lane 7** (point 1 landed). `process/notes/samenames.py` is new and not landed; its lists are in the lane's `scratch/s_*.txt`. To do: cEffPar own `LEFT` ... and plain register numbers (N48 may have done it); cTobiBase `EFF_COM_...`;
0x21D, 0xC0, 0x138, 0xC5 under several names; `...EffTime` to `...EffTimer` in cPl03, cPl04, cEnemyHuman; one `BLOCK_SIZE` and one 60 for the grid, in a small header without inline functions; plain numbers: `.bank` 0 to 7 and `hp` 5000
in cPlMain, `eff_disp` 4095, `plCameraReq` 14 and 15, `get_RyuhaBatton(3)`; near-copies r00f / r012, r008 / r00a, r004 / r00e; `repeatTimer` of cGallery is `padRepeatTimer`.


**F9, lane 9** (rehearsal done, 25 December 2026; the last corrections are still in the lane). The steps of the finish stand at the head of `process/finish.patch`; `process/finish.py` makes that patch and a rehearsal copy anew: once more
when the tools have changed, at the latest on the day of the finish. The README draft and its script lie only in `scratch/` of lane 9: copy them before the lane is dropped.
Not tested: the download of the compiler, `dk.sh --build` (since then `docker/Dockerfile` has two lines less, for `dk-exec`), the push itself.


**From N43c (done), for lanes 3 and 10.** The English name of each player: pictures 16 to 31 of the menu file 0x125, in the order of the class numbers (0 to 15), and the texts 0 to 0x14 of 0x517 (`msgview.py 0x517 0x51A`):
11 Q-Ball, 12 Zaan, 13 Iron OX, 14 Bramble, 15 Venus, 16 Orwik, 17 Kahz, 18 Irdene, 19 Arslan, 20 Muri. The headers of the rooms still say "friends", "beaten", "scene";
`r000.h`: the three units that come out of the gate (`FLAG_ENEMY_DIE_0`, `FLAG_ENEMY_PANEL`) are messengers on the way to Shingen.
