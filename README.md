# Devil Kings (PS2) decompilation

A matching decompilation of *Devil Kings* (PlayStation 2, USA, `SLUS-212.97`), the western version of
*Sengoku Basara*: the main executable and the 80 loadable code modules for players, rooms and menus. The goal is
C and C++ source that compiles to a byte-identical copy of the original code. Work in progress.

## Progress

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/progress-dark.svg">
  <img src="docs/progress-light.svg" alt="Progress bar" width="100%">
</picture>

<!-- progress:begin -->
**65.84%** of the game's code is matching C: 4,406 of 5,540 functions, 1,177,772 of 1,788,892 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game.
Build instructions follow once the first source files are in.

## The compiler

The compiler is SN Systems' GCC 2.95.3, build 1.36, the closest one publicly available, with a change: for the C++
code the build makes a copy of it in which two optimisation rules are switched off (five bytes together, see
`tools/late_loads.py`). With the first rule the compiler reads a global variable before a store through a pointer, where the
original code reads it after the store; with the second it keeps one constant of two widths in one register, where the original has
two. The game was probably built with a slightly different version. Of 67 functions compared, 56 match without the change and all 67 with it;
[docs/compiler.md](docs/compiler.md) names them.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
