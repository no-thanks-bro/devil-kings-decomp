# cEffEfm

- 46 of 47 match. Left: `init_spd` of cEFF_EFM, parked at 99% (one load in the epilogue). Then the data.
- `model->getPartsPtr(0)->x` and `model->child->x` differ: the inline loop leaves a block boundary that moves the instructions in front of it.
