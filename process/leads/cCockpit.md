# The display during a battle (cCockpit, cCockpitParts, CockpitParts_...)

- Done with their data: cCockpit, cCockpitParts, CockpitParts_Message (the pattern for a part: `poly[]` = the looks, work data behind it, both read by `loadCockpit()`; `getWorkSize()` bytes).
- A part's states: `switch (getAction())` with the codes of `cActionCtrl`, own ones from 7 on; an empty `case ACTION_END:` belongs to it (without it the compiler builds another tree). `Action3` + `SetAction_Reverse()` move a picture.
- `TEX` is 0x20 bytes (`VEC uv`). `getEmBar/Name/Key` of `cCockpit_EnemyGauge` are `inline` in CockpitParts_Map.cpp only. 0x180 bytes behind `cCockpit_Pause` in cCockpit (0xCF90) may belong to it: its owner looks.
