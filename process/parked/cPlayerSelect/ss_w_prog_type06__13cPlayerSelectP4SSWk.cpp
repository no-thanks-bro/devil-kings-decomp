/* 95.5%, 444 bytes, length right. Only three rows differ (+0x68 to +0x70), in the first of the two copies of the test: the game loads clearStage into $v0
   and then makes the 1 in $v1, ours makes the 1 first in $v0. The slot of the branch at +0x64 takes whichever comes first.
   Excluded: `clearStage & bit` (91.9%), `int bit = 1; bit <<= kind;`, clearStage in a local, `u32`, an inline function that takes both, `== 0`.
   Next: tools/permute.py and tools/lreg.py (not run on it yet); the two arms of `wk->kind != stageNo` the other way round. */
void cPlayerSelect::ss_w_prog_type06(SSWk *wk)
{
    VEC rgba;
    s16 i;
    int next;

    switch (wk->step) {
    case 0:
        next = 1;
        wk->step = next;
        wk->disp = 1;
        ss_w_DrawOn(wk->polyKind, wk->polyNo);
    case 1:
        if (wk->kind != stageNo) {
            int bit = 1 << wk->kind;
            if (!(bit & clearStage)) {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[0] * 127.0f;
                rgba[3] = 127.0f;
            }
        } else {
            int bit = 1 << wk->kind;
            if (!(bit & clearStage)) {
                for (i = 0; i < 3; i++)
                    rgba[i] = kari_type06_data[1] * 127.0f;
                rgba[3] = 0.0f;
            } else {
                for (i = 0; i < 4; i++)
                    rgba[i] = 127.0f;
            }
        }
        break;
    }
    poly4FT[wk->polyNo]->SetRgba(rgba);
}
