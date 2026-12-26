# Devil Kings (PS2) decompilation

<p align="center">
  <img src="docs/images/title.jpg" alt="Devil Kings title screen" width="100%">
</p>

A complete matching decompilation of *Devil Kings* for the PlayStation 2 (USA, `SLUS-212.97`), the
western version of *Sengoku Basara*. The C and C++ code in this repository compiles to the game's main
executable and its 80 code modules, which hold the characters, battles and menus. 78 of these 81 files
are byte-identical to the original; the other three differ only in the order of one list
([more](#what-the-100-covers)).

<p align="center">
  <img src="docs/images/numbers.webp" alt="100% matching C and C++ code, 5,507 functions, 1,786,288 bytes of machine code, 78 of 81 game files identical" width="100%">
</p>

## What you can do with it

With the game in C++, you can make it do things nobody planned. Here the soldiers stop fighting and become
other things: a dragon that a general rides across the sunset, a wave to surf on, a roller coaster, fireworks.
The giant is made of an army too, and copies every move of the general in front of him, live.

It took about 1,000 lines of new C++ on top of this code, and only three functions of the game were changed: `Move`, which
runs the game for one frame, and two that draw the characters, `cPartsManager::PrepareTrans` and
`cPartsManager::SetOT`. They remember how each soldier moves and draw him again, hundreds of times, wherever
the new code wants him.

<p align="center">
  <img src="docs/images/mod-clip.webp" alt="Modified game: a battle turns into a dragon made of soldiers, then a giant made of soldiers copies the general's attack, a general surfs on a wave of soldiers, and soldiers burst in the night sky as fireworks" width="100%">
</p>

<p align="center">
  <img src="docs/images/mod-1.jpg" alt="Modified game: Azure Dragon rides a dragon made of soldiers" width="32%">
  <img src="docs/images/mod-2.jpg" alt="Modified game: a giant made of soldiers, with the cape, sword and gun of Devil King, who stands in front of him" width="32%">
  <img src="docs/images/mod-3.jpg" alt="Modified game: Puff surfs on a wave of soldiers, on a board of soldiers" width="32%">
  <img src="docs/images/mod-4.jpg" alt="Modified game: soldiers as fireworks over a castle at night" width="32%">
  <img src="docs/images/mod-5.jpg" alt="Modified game: 420 soldiers as dominoes in the snow" width="32%">
  <img src="docs/images/mod-6.jpg" alt="Modified game: horsemen in the loop of a roller coaster made of soldiers" width="32%">
  <img src="docs/images/mod-7.jpg" alt="Modified game: a tornado of soldiers" width="32%">
  <img src="docs/images/mod-8.jpg" alt="Modified game: a merry-go-round made of soldiers, with the game's horses" width="32%">
  <img src="docs/images/mod-9.jpg" alt="Modified game: Azure Dragon rolls a giant ball of soldiers" width="32%">
  <img src="docs/images/generals.jpg" alt="Choosing a general, unmodified game" width="32%">
  <img src="docs/images/map.jpg" alt="The map with the battles, unmodified game" width="32%">
  <img src="docs/images/battle.jpg" alt="A battle, unmodified game" width="32%">
</p>

The last row shows the unmodified game. The modified version is not part of the repository. Everything was
captured in the PCSX2 emulator, at a higher resolution than on the console; the modified game also uses more
memory than a real PlayStation 2 has.

## The code

When a general falls, his soldiers can panic and run away. But three armies in the game are made of
demons, and demons are never afraid. This function tells whether an army is one of them:

```cpp
/* 1 = the army of this side (cEmGroupInfo::UNIT_SIDE) consists of demons: its ninjas have wings (cEm06), and it never
   panics (cEmGroupInfo::kyoukouEnemyCk). */
int cEmCtrl::ck_DemonArmy(s16 side)
{
    int army;

    if (side == cEmGroupInfo::SIDE_ENEMY)
        army = Game.get_pRoom()->armyTeki;
    else if (side == cEmGroupInfo::SIDE_FRIEND)
        army = Game.get_pRoom()->armyMikata;
    else
        return 0;
    if (army == ARMY_ODA || army == ARMY_HOUJO || army == ARMY_AKECHI)
        return 1;
    return 0;
}
```

*Teki* is Japanese for the enemy, *mikata* for one's own side. Oda, Houjo and Akechi are the lords
whom the western version calls Devil King, Orwik and Reaper.

The function is in [src/cEmCtrl.cpp](src/cEmCtrl.cpp). Nearly all names of functions and classes, and most of files,
are the programmers' own, because the game still carries its symbol tables. The names of members,
constants and local variables were chosen here, and all comments were written here.
[docs/names.md](docs/names.md) explains the Japanese words, and [docs/game.md](docs/game.md) how the
parts of the game work together.

### What the 100% covers

It covers the game's own code. The Sony, CRI and C runtime libraries linked into it and the programs for
the vector unit that draws the models are not decompiled; the build takes them from your copy of the
game. 32 more functions and six small helpers are assembly inside the C++ code, as they were in the
original. [docs/assembly.md](docs/assembly.md) names them all; the 32 functions are not counted in the
100%.

In three modules (`r00a`, `cPl15` and `cEPl15`) one entry of the relocation table, the list of addresses
to fill in when a module is loaded, stands in another place of the list. The entry itself is right, and
everything else in these files is equal. Why the original order is different is not known.

Two marks show what is not certain. `FAKE` (11 places): the code matches, but the programmers probably
wrote it differently. `GUESS` (82 places): something the game does not prove, for example what a
member is for that nothing uses. The largest guess is the class in
[include/TxtReader2.h](include/TxtReader2.h): the game holds only its texts, and its functions are made
up around them. They are not counted.

## Building

This repository contains no game data. You need your own disc image of the USA version, an x86-64 PC
with Docker, Git, Python 3 and a bash shell (Git Bash on Windows, where Python may be `python`).

```sh
tools/dk.sh --build                                # once: the build tools, as a Docker image
tools/get_compilers.sh                             # once: the compiler
python3 tools/extract.py "Devil Kings (USA).iso"        # once: the 81 code files, to disc/
tools/verify.sh
```

`tools/verify.sh` builds everything, compares it with the original and ends with this line:

```
VERIFY PASS - files: 78 of 81 identical, 3 with one relocation entry in another place (...)
```

The first run takes a few minutes, later ones only build what changed. The built files are inside the
container: `tools/dk.sh ls build/out`. [docs/building.md](docs/building.md) explains each step.

The compiler is SN Systems' GCC 2.95.3, build 1.36, the only public build that was tried on this game.
The game was probably built with a slightly different version, so the build uses a copy with two
optimisation rules switched off (five bytes) for the C++ code, and takes out one instruction that the
assembler puts into some short loops. [docs/compiler.md](docs/compiler.md) explains why, and
[docs/tools.md](docs/tools.md) lists all tools.

## Layout

| Path | Contents |
| --- | --- |
| `src/` | the decompiled code of the main executable, one file per source file of the original |
| `src/modules/` | the code of the 80 modules |
| `include/` | classes, structs and declarations |
| `config/` | the map of the game: files, functions, symbols and expected hashes |
| `tools/` | build, compare and lookup scripts |
| `docker/` | the image with the build tools |
| `docs/` | notes on the game, the names, the build, the compiler and the tools, screenshots |

[docs/layout.md](docs/layout.md) describes the folders and tables in more detail, and
[CONTRIBUTING.md](CONTRIBUTING.md) says what is left to do.

## How it was made

The whole process is in the [commit history](../../commits/main), from the first commit to the last
matching function.

## Credits

Decompiled by Claude (Anthropic), an AI, under human direction. Built with
[splat](https://github.com/ethteck/splat), [m2c](https://github.com/matt-kempster/m2c),
[rabbitizer](https://github.com/Decompollaborate/rabbitizer), [wibo](https://github.com/decompals/wibo),
the [PS2 binutils](https://github.com/decompals/binutils-mips-ps2-decompals) of decompals and the
compiler collection of [decomp.me](https://decomp.me).

## License

[CC0 1.0](LICENSE): anyone may use, change and share this work for any purpose, without asking
and without giving credit. It covers the work in this repository only, not the original game
or the screenshots of it, whose rights belong to their owners.

This is an unofficial project, not affiliated with or endorsed by Capcom or Sony.
