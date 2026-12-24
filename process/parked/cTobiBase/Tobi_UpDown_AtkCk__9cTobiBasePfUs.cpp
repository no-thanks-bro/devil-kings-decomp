/* Stuck: the 0.0f of offset[] must live in $f20 through the loop and be stored with swc1; ours stores $zero with sw.
   The rest is equal. The same point in Tobi_UpDown_AtkCk, Tobi_Pl07BigArrow_AtkCk and Tobi_Pl07Lightning_AtkCk.
   Excluded (on Tobi_UpDown_AtkCk): the order of the four stores, an inline helper with four f32, an initialiser in the loop,
   locals for 0.0f and 1.0f at the top.
   Next: a helper that takes the values by reference or a small vector class; the entry with `mtc1 $zero, $f20` in process/idioms.md. */
int cTobiBase::Tobi_UpDown_AtkCk(f32 *height, u16 num)
{
    VEC offset;
    VEC to;

    for (u16 i = 0; i < num; i++) {
        offset[0] = 0.0f;
        offset[1] = height[i];
        offset[2] = 0.0f;
        offset[3] = 1.0f;
        sceVu0ApplyMatrix(to, worldMat[0][0], offset);
        if (Tobi_AtkCk_Sub(to, to) == 1)
            return 1;
    }
    return 0;
}
