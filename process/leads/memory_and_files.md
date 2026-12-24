# Memory, loading, movies (part F11)

- Complete: `cMovie`, `cReplay` (their `.rodata` waits for the headers of the scenery: `INCLUDE_DATA`). Partial: `cMemory` (2 parked), `cVram` (2 parked).
- Not begun: `mc`, `caplib`, `cADX`. `cADX`: CRI's calls are the ones of *Resident Evil 4*'s `include/cri_adx.h`; `include/cri_mw.h` was taken over from there.
- `ALIGN(x, a)` is `((x) + ((a) - 1)) & ~((a) - 1)`: `& -(a)` gives another order.
- `_heap_size` and `_stack_size` are symbols of the linker with a size in the place of an address; `_end` is the end of the program.
- A search in a fixed table (`Vinfo`) counts down: `do { ... info++; } while (--num);`, not a `for`.
