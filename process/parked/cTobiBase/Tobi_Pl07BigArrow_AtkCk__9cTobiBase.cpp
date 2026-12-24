/* Stuck: the 0.0f of offset[] must live in $f20 through the loop and be stored with swc1; ours stores $zero with sw.
   The rest is equal. The same point in Tobi_UpDown_AtkCk, Tobi_Pl07BigArrow_AtkCk and Tobi_Pl07Lightning_AtkCk.
   Excluded (on Tobi_UpDown_AtkCk): the order of the four stores, an inline helper with four f32, an initialiser in the loop,
   locals for 0.0f and 1.0f at the top.
   Next: a helper that takes the values by reference or a small vector class; the entry with `mtc1 $zero, $f20` in process/idioms.md. */
int cTobiBase::Tobi_Pl07BigArrow_AtkCk()
{
    f32 depth[2] = {0.0f, 10.0f};
    VEC offset;
    VEC to;
    VEC old;

    for (u16 i = 0; i < 2; i++) {
        offset[0] = 0.0f;
        offset[1] = 0.0f;
        offset[2] = depth[i];
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(old, get_oldWMat()[0], offset);
        sceVu0ApplyMatrix(to, worldMat[0][0], offset);
        if (Tobi_AtkCk_Sub(to, old) == 1)
            return 1;
    }
    return 0;
}
