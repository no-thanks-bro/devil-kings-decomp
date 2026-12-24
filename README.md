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
**0.00%** of the game's code is matching C: 0 of 5,540 functions, 0 of 1,788,892 bytes.
<!-- progress:end -->

## Building

This repository contains no game data. To build it you need your own copy of the game.
Build instructions follow once the first source files are in.

## How it is made

The work is done by AI coding agents (Claude) under human direction. A function only counts as
matched when the build reproduces the original code byte for byte.
