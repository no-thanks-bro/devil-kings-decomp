# cScrSet

- `include/vu1_prog.h`: the programs of the vector unit; the end of one is the start of the next, the game's symbols have only one of the two names.
- The constructor of a class whose member has a constructor: `cObjScroll::cObjScroll() : initialized(0), substance(1)`; the same assignments in the body give another order.
- `SYSTEM_WORK *sys = &Sys;` at the top when the game keeps the whole address of `Sys` in a saved register (the four `scrMdlTagSetMdl...`).
- `scrSetModel_DataOld` matches with one FAKE (`setArray` in both arms): the hash table of `gcse` must have 343 places, 12 instructions more than its twin `DataTest`.
