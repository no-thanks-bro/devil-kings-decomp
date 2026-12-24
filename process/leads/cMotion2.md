# cMotion2, cSequence, quaternion

- An inline `SetNoTurn(ang)` around `capVu0UnitVector` and an inline bool with two returns (`isPlayedBackwards`) are needed: they decide which address gets a register of its own.
- `ret |= x` for a condition kept as `movn`: `x = Inline(new, old)`. The same block (`*nextNo = no; ...; return 0;`) stands after every single test: the number of copies decides the registers.
- `liner_reverse` needs `i > -1` in place of `i >= 0`; `setMotion2_normal` a local copy of the parameter `frame`.
