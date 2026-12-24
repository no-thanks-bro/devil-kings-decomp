# cEffEfm

- 45 of 47 match. `calc_pos` of cEFF_EFM is finished in `process/parked/cEffEfm/` and waits only for `addScalarXYZ()` of `vu0.h`; `init_spd` is parked at 99% (one load in the epilogue).
- `model->getPartsPtr(0)->x` and `model->child->x` differ: the inline loop leaves a block boundary that moves the instructions in front of it.
