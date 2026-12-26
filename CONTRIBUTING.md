# Contributing

The game's code is fully decompiled, so the work left is making it easier to read and closer to what
the programmers wrote.

Good ways to help:

- add or correct a comment that says what the code does, or explain a long function that has none
- replace a bare number, such as that of a sound or an effect, with a named constant, or give a constant
  that is still called after its value (`FLOOR_20`, `LEG_EFF_40`) a real name
- find a natural form for one of the 11 places marked `FAKE`: the code matches, but the programmers
  probably wrote it differently
- find out more about one of the 82 places marked `GUESS`: something the game does not prove
- find out what a class member is for that is still called after its offset (`field_0x522`). Not many are
  left, and the game hardly uses them
- add a Japanese word that is missing in [docs/names.md](docs/names.md)
- fix a mistake in the build or the guides

You don't need to send code. If you only know what something does,
[open an issue](../../issues/new/choose).

## The two rules

**The build must still match.** After every change, `tools/verify.sh` has to end with this line:

```
VERIFY PASS - files: 78 of 81 identical, 3 with one relocation entry in another place (...)
```

The brackets hold the names of three modules, `r00a`, `cPl15` and `cEPl15`;
[docs/building.md](docs/building.md#the-result) says what is different in them.

Fixes for bugs of the original game and new features change the game's files, so they belong in a fork.

**No game data.** Never commit or attach the disc image, files extracted from it (`disc/`), generated
assembly (`asm/`), the compiler or a BIOS. Work only from the game itself: no leaked source code or
confidential documents, and no code or names copied from another decompilation.

## Setup

Follow [Building](README.md#building) in the README and build once before changing anything. The first
build takes a few minutes, later ones only compile what changed.

## Finding something to do

```sh
tools/dk.sh python3 tools/check_rules.py --list              # every FAKE and GUESS with its place
tools/dk.sh python3 tools/members.py --top                   # the classes with the most uses of unnamed members
tools/dk.sh python3 tools/members.py cCamera                 # the unnamed members of one class
tools/dk.sh python3 tools/card.py cEmCtrl::ck_DemonArmy      # everything known about one function
```

`tools/dk.sh python3 tools/members.py cCamera.field_0x522` shows every use of one member and what it
is compared with.

## Renaming something

Choose a name that says what the code does, and only when the code shows it. A plain offset is better
than a wrong name. If you are not sure, write your guess in a comment instead.

Most names are the game's own, because it carries symbol tables. They stay as they are, even when
they are misspelled; the check fails when one of them is changed. [docs/names.md](docs/names.md) explains
the Japanese words in them.

| What | How |
| --- | --- |
| Class member | `tools/dk.sh python3 tools/members.py --rename cCamera.field_0x522=new_name` changes the declaration and every use, of this class only |
| Constant, macro, local variable, parameter | everywhere in `src/` and `include/` |
| Function or global variable | only if its name is in `config/symbols.csv`: there, and everywhere in `src/` and `include/`. The others have the game's name |
| File in `src/` | only if `config/units.csv` says `guess`: the file, its name in `config/units.csv` and `config/sections.csv`, then `tools/dk.sh python3 tools/inventory.py` |
| File in `src/modules/` | only if `config/module_units.csv` says `guess`: the file, its name in `config/module_units.csv` and in the second column of `config/module_sections.csv`, then `tools/dk.sh python3 tools/inventory.py` |

`config/symbols.csv` holds the names of C++ functions with their parameter types in the compiler's form
(`getMapArea__FUi`): change only the part in front of the two underscores.

To rename several members at once, write one `CLASS OLD NEW   # what it is` to a line of a file and use
`--rename -f FILE`; the text goes into the comment of the declaration. Search for the old name when you
are done: comments and `docs/` may mention it too.

## Changing code

Small changes that look harmless, such as another order of the declarations, can change the machine
code. To check one function and see where it differs:

```sh
tools/dk.sh python3 tools/try.py src/cEmCtrl.cpp -f cEmCtrl::ck_DemonArmy
```

[docs/compiler.md](docs/compiler.md) describes the compiler, and [docs/tools.md](docs/tools.md) lists the
other tools. Remove a `FAKE` comment only when the new form is one a programmer would have written.

## Sending a pull request

Keep each pull request to one topic, and say how you know what a name or comment claims. By
sending it you agree that your work is released under [CC0 1.0](LICENSE), like the rest of the
repository.
