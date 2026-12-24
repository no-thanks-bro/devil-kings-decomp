# cCamera

- Done up to `Check_PlAction` (`set_motion_frame` see `process/parked/cCamera/`); the second half begins at `Set_SCD_FirstContact`. Members with a name in `cCamera.h` come from the first half, `field_0x6f0` to `field_0x754` belong to `move_expl`.
- What matched here: of plain stores in a row the last statement of the source comes out first; `OFS_CAM_DATA *ofs = &ofs_cam_data;` at the top where the address is made before the first branch; `VEC &` helper (`setVec`) for the loops that copy four floats; a constant 0 kept in `$f21` is a variable.
- `isFixed` is set through `CamWork` inside of the class too; `ofs_cam_data` is the one static member (still without a definition, the file is not complete).
