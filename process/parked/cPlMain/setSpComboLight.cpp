/* cPl::setSpComboLight(u8, int), this form 73% (97 instructions, the game 99): registers.
   Stuck: the game keeps the upper half of the address of WorldLight in $s3 through the loop, id in $s1 and time in $s2.
   Excluded: a pointer to WorldLight for all calls or for the loop (78% with a reference at the end), do/while, u32 counter.
   permute.py, 4 minutes: 84% when the counter of the loop is the variable that took get_PlId() before (`int ret = get_PlId();
   int id = ret; ... for (ret = 0; ret < 23; ret++) if (id != ret)`), an unnatural form.
   Next: the reference for a part of the calls only. */
void cPl::setSpComboLight(u8 dark, int time)
{
    VEC col;
    VEC init;
    VEC add;

    if (check_EmPl())
        return;
    int id = get_PlId();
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
        WorldLight.SetFogCol(0, 0, 0, time);
    } else {
        add[0] = 0.25f;
        add[1] = 0.25f;
        add[2] = 0.25f;
        add[3] = 0.0f;
        WorldLight.GetInitAmbScr(init);
        capVu0AddVectorXYZ(col, init, add);
    }
    WorldLight.SetAmbScr(col, time);
    for (int i = 0; i < 23; i++) {
        if (i != id)
            WorldLight.SetAmbChr(col, 15, time);
    }
}
