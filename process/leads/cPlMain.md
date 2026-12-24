The part for the computer (epl..., nowAct: EMPL_ACTION) walks a list of actions; EMPL_ACT_IF / ELSE / ENDIF are steps of that list, not code.
A local that is a copy of a parameter keeps its own register when it is declared before the first call (cPl::plSeReq3D: `u32 seNo = no;` first).
Open: `spDownCk`, `setSpComboLight`, `eplAlgLoad` (process/parked/cPlMain). `_PLAYER_SKILL` is the whole file of the skills (`attack[type]`), `plSkill` points to it.
