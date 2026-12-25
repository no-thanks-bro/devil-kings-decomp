# The steps of the players (`rno2`): the same words in all files

- A comment behind the `case`: `case 2: /* the attack */`. At the head of the function only what the attack does as a whole and what starts it, without numbers of steps.
- Steps come in pairs: the first starts a motion and falls into the second, which runs each frame until the motion ends. The comment stands at the first;
  the second gets one only if it does more than wait: what ends it, or which step follows. A function with only 0 and 1 of this kind needs none.
- The words of `style.md` hold here too: `attack` (who strikes), `hit` (who is struck), `combo`, `stunned`, `charging up`, `dodges`, `knocked away`; not blow, strikes, row, dizzy, gathering strength.
- Check each sentence against the code (which button: `..._Keyck_...`; how many times: is the counter tested before or after `++`?).

| step | words |
| --- | --- |
| motion in front of the attack | `preparing` |
| the button is held | `charging up`, then `until the button is let go or ...` |
| the attack, the shot, the throw | `the attack`, `the shot`, `the throw` |
| one of a combo | `the next attack`; its frames: `the attack; button pressed = back to 1` |
| a step that chooses | `at its end: button held = 2, let go = 4` |
| the end | `the way back` |
| `r1_hAttackJump` 0, 2, 3, 4 | `preparing: a little up once more`, `the attack: down to the ground`, `until the ground is reached`, `landing` |
| only waits, but not for the motion | `until ...` |
| cannot be reached | `never reached` |

- Every real fall through is marked `/* fall through */`, in a line of its own in front of the next `case`, one level deeper than it.
- The head of `r1_hAttackJump` is only `/* The heavy attack in the air. */` where nothing is special. A number in a comment is the value that `rno2` gets (said at `class cPl`).
- Done: cPl00 to cPl10. Sounds of `PL_SE_BANK_PL` that only one player has: an `enum` `SE_...` behind its effects.

**The enemies** (`cEmBase`, `cEm*`, `cEmWep*`): whole sentences without a subject, `begins to fall`, `hits the ground`, `bounces`.
- Waiting around the target: `begins, for three to six rounds of the motion`, then `looks at its target; then it goes the other way round, or after the target when that is too far away`.
- The jump: `leaves the ground`, `on the way up`, `at the top`; its attack: `the attack`, `falls on until it is on the ground`.
- Vanishing: `vanishes`, `unseen; after N frames ...`; the end: `is taken away`.
