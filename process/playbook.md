# Playbook of the main session

How the loop is run. `CLAUDE.md` has the user's rules, `STATE.md` where we are,
`process/queue.md` the work, `process/agent_brief.md` what every agent follows. The numbers
behind this file: `process/lessons.md`. Change it by replacing text, not by adding history.

## 1. Start or resume

1. Read `CLAUDE.md`, `STATE.md`, this file, `process/queue.md`. Nothing else in full.
2. `docker info` answers? If not, start Docker Desktop and wait. No image
   `devilkings-decomp-toolchain`: `tools/dk.sh --build`. No `disc/`: `python tools/extract.py`.
   No `tools/compilers/`: `tools/get_compilers.sh` (a download; allowed? `STATE.md`).
3. Ask the app to keep the PC awake while work runs, if it has a tool for that.
4. `tools/lane.sh status`. A lane with changed files or commits ahead was cut off: its files are
   usually good. Launch its part again with "Your lane holds unfinished work: look at it first."
5. New PC or fresh clone: `git config --local user.name / user.email` (public identity, noreply
   address), `.git/personal_patterns` (one personal string per line),
   `tools/check_personal.sh --install-hooks`.
6. Launch. No question first.

## 2. Launching and receiving

`subagent_type: "decomp-worker"` (effort medium) for normal parts, `"decomp-wall"` (effort high) for the
foundation, studies and functions that stalled; always `model: "opus"`, in the background, a few lines:

> Lane 4 (its folder: <full path of `.lanes/4`>). Part C12 of `process/queue.md`. Follow `process/agent_brief.md`.
> Other lanes work on: <units in one line>.

- Before the launch: `tools/lane.sh new 4` (the first time) or `tools/lane.sh sync 4`.
- Every launch is a **fresh agent**; a finished one is not continued (its context is what costs).
  Exception: one cut off by a limit or an error is woken with `SendMessage`.
- On a report: read its `RESULT:` and `MAIN:` lines, tick the part, launch the next in the same turn.
  **A lane never waits for the main session.** Keep two parts per lane written in advance.
- No plan display per agent, no message to the user per agent: that was a third of the main session's cost.
- Queue and state edits go in one commit about every hour: `tools/land.sh --main "<what>" process STATE.md`.

## 3. How many lanes: by the stage

More than 12 lanes gave **no** more progress per hour, and landing took three times as long. Usage is not a
reason for fewer lanes and is not looked at; the user says when it runs short.

| stage | lanes |
| --- | --- |
| foundation (phase 0) | 3 to 4 |
| shared base (phase 1) | 3 to 4 |
| mass work | 10 to 12 |
| the hard functions (begun while mass work runs) | 3 to 5 |

## 4. Choosing work

1. **Whole files**, owners of shared types first (`cParts`, `cObj`, `cEnemy`, `cPl`, `cEmBase`, ...). A part is one
   file, or 15 to 30 KB of a large one. Large functions are in the mix from the start.
2. **Near-copies**: 516 groups hold 2,322 of the 5,540 functions (`tools/similar.py --clusters`). One agent solves
   the first member, `tools/similar.py` finds its sisters, also in other files; sister files go to one lane, one after the other.
   `cPlNN` and `cEPlNN` are one source for two modules.
3. A hard function gets its own agent (`decomp-wall`) as soon as its file is done. At most 8 tries per agent, at most three
   agents before everything else is done. 1% of the functions took 27% of all tokens last time: do not feed them early.
4. `cEmCtrl::CreateEm` (38 KB, one `switch`) is a part of its own, begun early.
5. A header used by many units is changed by one lane at a time.
6. Forced places (`FAKE`): one pass at the very end, 10 forms each.

**Which agent** (tested 24 December 2026 with eight rooms, 10 KB each): `decomp-worker` 9 and 25 minutes, 0.066 and 0.117 units per KB, 2 forced forms;
`decomp-wall` 16 and 18 minutes, 0.105 and 0.127 units, none. All functions matched with both. So: `decomp-worker` for normal parts, `decomp-wall` for hard
ones. Not tested yet: effort low for stamped copies.

## 5. Checkpoint (about every 2 hours)

1. `tools/verify.sh` in the main folder (every fourth time with `--clean`).
2. Read the notes only of parts that said `MAIN: yes`.
3. Read three landed functions at random, as a reviewer: is it code a person would write? Are names there?
   `tools/check_rules.py --list` for the `FAKE` places. Send back what is not honest.
4. Measure: `python tools/agent_cost.py <folder with this chat's agent transcripts>`. Units per KB (last time 0.11 to 0.19
   in the main program, 0.04 to 0.08 in modules). Change one thing if it got worse. Ask the last lanes which tool they missed.
5. Prune: `process/idioms.md` (merge duplicates), `STATE.md` under 150 lines. Refill the queue, land, report to the user.
6. A new chat when this one's context nears 200,000 tokens, at a moment when little is running, not before.

## 6. Nothing stands still

- **Usage limit:** agents stop with an error that names the reset time. Note it in `STATE.md`. If a tool for a wake-up exists
  (a scheduled prompt in this session), set one for 3 minutes after the reset: "continue". Then wake the cut-off agents with
  `SendMessage`, lane by lane; do not start new ones over them.
- **Docker answers 500 or 502, calls hang:** the Docker machine (15.5 GB, shared with other programs of the user) is full. `docker stats --no-stream`; stop leftover
  calls in our own `devilkings-` containers only, start no new lane until it is under 10 GB.
- **Lost connection, HTTP 403 or 5xx:** the same with 5, 10, 20 minutes. More than an hour: tell the user in one line that it may be the
  network or a VPN.
- If nothing of that works, say so plainly at the end of the turn: "the work stands still until you write continue".

## 7. Stop = handoff

1. Launch nothing new; let running parts land, or have them save and stop.
2. `tools/lane.sh status`: nothing valuable unlanded, or it is named in `STATE.md`.
3. `STATE.md`: where we are, what is half-done and in which lane, the next steps in order, the user's decisions.
4. This file, the brief and the queue say how we work now.
5. `tools/verify.sh` passes; `git status` is clean. Final report.

At 100%: `tools/verify.sh --clean`, tell the user, and propose the finish: a copy with all working files into `../archive/devil-kings`
(the archive holds one folder per decomp, nothing else), removal of `process/`, `CLAUDE.md`, `STATE.md` and `.claude/`, a README that the
user sees before it is published. The project folder keeps the disc image, `disc/`, `asm/` and the built game in `build/`
(copy both out of the Docker volumes).
