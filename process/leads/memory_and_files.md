# Memory, loading, movies (part F11)

- Complete: `cMovie`, `cReplay`. Partial: `cMemory` (2 parked), `cVram` (2 parked).
- Complete: `cADX`. Partial: `mc` (1 parked). `caplib`: its five C++ functions; the others are vector unit code written by hand: `small_system.md` cases 7 to 10.
- `mc` is a C file (`src/mc.c`, names without a signature). `include/mcapp.h` has what it uses of the menu in the module ID: `appWork`, `menu_cursor`; both are defined there. `MC_access_type` is `cMemoryCard`'s copy of `Game` +0x713C; the meaning of its value 5 is a guess.
- `ALIGN(x, a)` is `((x) + ((a) - 1)) & ~((a) - 1)`: `& -(a)` gives another order.
- `_heap_size` and `_stack_size` are symbols of the linker with a size in the place of an address; `_end` is the end of the program.
- A search in a fixed table (`Vinfo`) counts down: `do { ... info++; } while (--num);`, not a `for`.
