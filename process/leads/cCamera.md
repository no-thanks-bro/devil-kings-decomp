# cCamera

- Every function matches but `set_motion_frame` (`process/parked/cCamera/`); with it the file is complete: `try.py --data` finds no difference in the data.
- What matched here: of plain stores in a row the last statement of the source comes out first; `OFS_CAM_DATA *ofs = &ofs_cam_data;` at the top where the address is made before the first branch; `VEC &` helper (`setVec`) for the loops that copy four floats.
- A zero kept in `$f20` / `$f21` is a variable set to 0.0f before a call and set again later (`f32 length = 0.0f;`), the compiler then takes it for other zeros too.
- `isFixed` is set through `CamWork` inside of the class too.
