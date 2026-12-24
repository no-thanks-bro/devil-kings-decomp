/* 45.65%, flow: ours 46 instructions, 42 in the game. The loop is right now (&Vinfo[i] anew in each round, two additions for &VinfoSub[kind]).
   Stuck: how much of the body the compiler copies in front of the loop: the game up to the test of callImage, ours up to that of image. It
   goes by the number of instructions of its first form: `info = Vinfo; info += i;` ends the copy even before the first test, Vinfo[i] in all tests at `i < end`.
   Also the game loads texMax before texStart. Excluded: && / continue / nested / inline tests, Vinfo[i] and info mixed, u32, casts, info outside.
   Also excluded: getters for the tests and for &Vinfo[i], a local for each test, all loop forms, VinfoSub read in the condition (170 forms): 38, 46 or 34
   instructions, never 42. Next: something small between the tests of callImage and image that disappears later. */
int classVRAM::GetUsefulVramInfoNo(int kind)
{
    int end = VinfoSub[kind].texMax + VinfoSub[kind].texStart;
    int no = -1;

    for (int i = VinfoSub[kind].texStart; i < end; i++) {
        VRAM_INFO *info = &Vinfo[i];
        if (info->callImage[0].w[0] == 0 && info->image == 0 && info->clut == 0) {
            no = i;
            break;
        }
    }
    return no;
}
