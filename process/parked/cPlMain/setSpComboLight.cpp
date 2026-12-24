/* cPl::setSpComboLight(u8, int), 87.9% (97 instructions, the game 99): all registers are right, with a pointer `light` for the calls of the two arms and the object itself behind them.
   Stuck: the pointer is set in front of the `if`; the game has `lui %hi(WorldLight)` in each arm ($s0 and $v0) and a copy of it into $s3, which SetAmbScr and the loop use.
   Without the pointer (72.7%) the upper half gets $s0: it is copied from a value that lives in $s0, and the counter of the loop avoids that register (find_reg, regs_someone_prefers).
   Excluded: the pointer set in one or both arms, at their top or at the call; for the loop or SetAmbScr only; one variable for all calls (83.8%);
   the counter at the top, u8, u32; continue; the tail in both arms; other orders in the arms; permute.py for 4 minutes.
   Next: what makes the value of the second arm short ($v0, copied to $s3 in front of GetInitAmbScr). */
void cPl::setSpComboLight(u8 dark, int time)
{
    VEC col;
    VEC init;
    VEC add;

    if (check_EmPl())
        return;
    int id = get_PlId();
    cWorldLight *light = &WorldLight;
    if (dark) {
        add[0] = 0.2f;
        add[1] = 0.2f;
        add[2] = 0.2f;
        add[3] = 0.0f;
        switch (id) {
        case 0:
        case 10:
            add[0] = add[1] = add[2] = 0.25f;
            break;
        case 7:
            add[0] = add[1] = add[2] = add[3];
            break;
        }
        copyVec(col, add);
        light->SetFogCol(0, 0, 0, time);
    } else {
        add[0] = 0.25f;
        add[1] = 0.25f;
        add[2] = 0.25f;
        add[3] = 0.0f;
        light->GetInitAmbScr(init);
        capVu0AddVectorXYZ(col, init, add);
    }
    WorldLight.SetAmbScr(col, time);
    for (int i = 0; i < 23; i++) {
        if (i != id)
            WorldLight.SetAmbChr(col, 15, time);
    }
}
