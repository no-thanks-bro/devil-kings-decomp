/* 16.67%, flow: the game computes &Vinfo[i] anew in each round and has the first test of the loop in front of it. With a pointer
   `info = &Vinfo[i]` in the body the score is 41.30% (46 instructions, 42 in the game). Excluded: 24 forms of `for` with `continue`,
   nested tests and `return`, permute.py. Next: a small inline "is this entry free", or `while` with the test inside. */
int classVRAM::GetUsefulVramInfoNo(int kind)
{
    int start = VinfoSub[kind].texStart;
    int end = start + VinfoSub[kind].texMax;
    int no = -1;

    for (int i = start; i < end; i++) {
        if (Vinfo[i].callImage[0].w[0] == 0 && Vinfo[i].image == 0 && Vinfo[i].clut == 0) {
            no = i;
            break;
        }
    }
    return no;
}
