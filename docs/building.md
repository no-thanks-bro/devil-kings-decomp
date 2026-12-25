# Building

From an empty folder to a build that is compared with the game, step by step. The build needs your own copy of the game: *Devil Kings*
for the PlayStation 2, USA, `SLUS-212.97`, as a disc image (`.iso`, 2048 bytes per sector). Another version of the game does not work.

## What you need

- Linux, or Windows with Git Bash; an x86-64 processor. All commands below are for Bash.
- Git, and Python 3 without any packages. On Windows it is often called `python` instead of `python3`.
- Docker, running, with at least 3 GB of memory for a container. All other programs are in the Docker image that step 3 makes.
- An internet connection for steps 1 to 3, and a few GB of disk space.

## Steps

1. Get the source with `git clone` and go into its folder. A downloaded archive without `.git` is not enough: the scripts ask Git where
   the folder begins.

2. Fetch the compiler:

       bash tools/get_compilers.sh

   One archive from the public collection `decompme/compilers` on GitHub, checked by its SHA-256, goes to `tools/compilers/`. `--candidates`
   also fetches seven other builds, for the comparison in [compiler.md](compiler.md); you do not need them.

3. Make the Docker image with the tools: an assembler and a linker (binutils), splat, which takes the game apart, ninja, which runs the build, wibo, which runs the compiler
   (a Windows program) on Linux, and others. `docker/Dockerfile` lists them all.

       bash tools/dk.sh --build

4. Put the disc image into a new folder `iso/` (any name that ends with `.iso`) and take the code out of it:

       python3 tools/extract.py

   Or name the image: `python3 tools/extract.py path/to/image.iso`. It is only read. The main executable and the 80 modules go to `disc/`, but only when their hashes
   are those of `config/checksums.sha1`. The last line is `boot ELF + 80 modules -> disc/, all 81 hashes right`.

5. Build everything and compare it with the game:

       bash tools/verify.sh --clean

   This takes some minutes. The changed copy of the compiler ([compiler.md](compiler.md)) is made on the way.

## The result

The last line says what came out:

    VERIFY PASS - files: 78 of 81 identical, 3 with one relocation entry in another place (...)

`VERIFY PASS` means: the source keeps the rules of `tools/check_rules.py`, everything was compiled and linked, every function written in C or C++ is
the game's, the headers agree with it (`tools/check_headers.py`: sizes of the classes, places of the members, virtual tables), and the 81 files (the main executable and the modules) are the game's by their SHA-1, with one exception that is always named. In the modules `r00a`, `cPl15` and `cEPl15`
one entry of the relocation table stands in another place of the order. The entry itself is right, and the code, the data, the names and the symbols are equal;
`tools/check_files.py` checks exactly that. Everything else is an error and ends with `VERIFY FAIL` and the reason.

The line `progress:` above it says how much of the game's code is C or C++. The libraries do not count; the build takes them from your copy of the game.

The files are in `build/out/`. `build/` and `asm/` are Docker volumes, so they are seen only from inside the container. To look into them or to copy the
result to the folder `scratch/`, which Git ignores:

    bash tools/dk.sh ls build/out build/out/modules
    mkdir -p scratch && bash tools/dk.sh cp -r build/out scratch/

## Working with it

- After a change `bash tools/verify.sh` does the same check and compiles only what is new. `bash tools/dk.sh ninja` only builds; after a new or removed file run
  `bash tools/dk.sh python3 configure.py` first.
- One source file against the game, function by function: `bash tools/dk.sh python3 tools/try.py src/cString.cpp --all`.
- The other tools are in [tools.md](tools.md), the folders and tables in [layout.md](layout.md).

## Docker

The container `devilkings-main` stays up between the calls. `bash tools/dk.sh --reset` removes it, `--reset --wipe` its `build/` and `asm/` too. The volume `devilkings-cache`
holds finished results and may be removed when no container of the project exists: `docker volume rm devilkings-cache`. The image is called
`devilkings-decomp-toolchain`. A second clone on the same computer needs names of its own: set `DK_PREFIX`, for example `export DK_PREFIX=devilkings2`, before all of these commands.
