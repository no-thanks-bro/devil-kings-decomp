# The display during a battle (cCockpit, cCockpitParts, CockpitParts_...)

- Done with their data: cCockpit, cCockpitParts, CockpitParts_Event, CockpitParts_Message (the pattern for a part: `poly[]` = the looks, work data behind it, both read by `loadCockpit()`; `getWorkSize()` bytes).
- A part's states: `switch (getAction())` with the codes of `cActionCtrl`, own ones from 7 on; an empty `case ACTION_END:` belongs to it (without it the compiler builds another tree). `Action3` + `SetAction_Reverse()` move a picture.
- `TEX` is 0x20 bytes (`VEC uv`). `getEmBar/Name/Key` of `cCockpit_EnemyGauge` are `inline` in CockpitParts_Map.cpp only. 0x180 bytes behind `cCockpit_Pause` in cCockpit (0xCF90) may belong to it: its owner looks.
- State machines that go on in the same frame are `top: switch (getAction()) { ... goto top; }` (CockpitParts_Event, marked FAKE). `cCockpit_ItemTimer` and `cCockpit_EventTimer` stand in CockpitParts_Event.h, their functions are in CockpitParts_Counter.cpp: part C7 moves them into its header.
- Done with their data: cCockpit, cCockpitParts, CockpitParts_Info, CockpitParts_Message (the pattern for a part: `poly[]` = the looks, work data behind it, both read by `loadCockpit()`; `getWorkSize()` bytes).
- A part's states: `switch (getAction())` with the codes of `cActionCtrl`, own ones from 7 on; an empty `case ACTION_END:` belongs to it (without it the compiler builds another tree). `Action3` + `SetAction_Reverse()` move a picture.
- `TEX` is 0x20 bytes (`VEC uv`). `getEmBar/Name/Key` of `cCockpit_EnemyGauge` are `inline` in CockpitParts_Map.cpp only. `cCockpit_Pause` is 0x10E0 bytes: three `cBlockBar` of 0x1E0 at its end (its constructor builds them).
- Work data in a constructor: when its address is computed long before the `memset`, it is one `struct WORK` with a member that has a constructor of its own (cCockpit_PlayerInfo).
- Action and values of a small state (`lifeFlash`): the action through a local `cActionCtrl *ctrl`, the values directly through the member. `SetBar`, `SetBar_3parts`, `SetFrame` place bars and frames in the other parts too.
