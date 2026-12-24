# Memory, loading, movies (part F11)

- Complete: `cMovie`, `cReplay`, `cMemory`. Partial: `cVram` (2 parked).
- Complete: `cADX`, `caplib`. Partial: `mc` (1 parked).
- `mc` is a C file (`src/mc.c`, names without a signature). `include/mcapp.h` has what it uses of the menu in the module ID: `appWork`, `menu_cursor`; both are defined there. `MC_access_type` is `cMemoryCard`'s copy of `Game` +0x713C; the meaning of its value 5 is a guess.
- `ALIGN(x, a)` is `((x) + ((a) - 1)) & ~((a) - 1)`: `& -(a)` gives another order.
- `_heap_size` and `_stack_size` are symbols of the linker with a size in the place of an address; `_end` is the end of the program.
- A search in a fixed table (`Vinfo`) counts down: `do { ... info++; } while (--num);`, not a `for`.
- The string `cObj.h` has two spellings (`D:/muhon/prog/cObj.h` and `cobj.h`): a file that includes `cObj.h` in front of `cEnemy.h` / `cEmCtrl.h` gets the first one. `try.py --data` does not see it, the whole build does.
