# Damage and cDebug

- Damage: complete. `attack_ck` has one empty loop, marked FAKE.
- cDebug: all but `ftoa` (1,000 bytes, 98.4%, one register, parked). `INCLUDE_DATA` can only go when `ftoa` is in C: a literal of `fopenTest` lies in another order until then.
