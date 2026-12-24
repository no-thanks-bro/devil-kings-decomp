/* 96.8%, 1 instruction short: the index of voice[]. The game calculates a = no * 2; b = a + 1; and shifts both by 2 on their own,
   ours joins them (no << 3, | 4). The first cse sees through a, in the game it does not.
   Excluded: struct { kind, no } and [3][2] (one sum less), locals for a and b, u8 / u16 / 64 bit index (the two arms are no longer
   merged), index through a reference, inline getters, permute.py. Next: how the index is made (a rnd function that is not written here). */
int cPl::seqCallPlAtkVoiceChk(u32 seq)
{
    if (seq & PL_SEQ_VOICE) {
        if (plStatus & PL_STATUS_RYUHA) {
            if ((u32)get_PlId() < 16) {
                u32 voice[] = { 0, 0x42, 0, 0x43, 1, 0xB }; /* kind, number */
                u32 no = GameRnd() % 3;

                plSeReq3D(voice[no * 2], voice[no * 2 + 1], pos);
            }
        } else if (nowAttackType == 17) {
            u32 voice[] = { 0, 0x42, 0, 0x43, 0, 0x5B };
            u32 no = GameRnd() % 3;

            plSeReq3D(voice[no * 2], voice[no * 2 + 1], pos);
        } else if (nowAttackType == 0 && (attackStep & 7) == 0) {
            plSeReq3D(0, GameRnd() % 3 + 0x29, pos);
        } else if (GameRnd() & 1) {
            u32 no = GameRnd() % 5 + 0x24;

            if (plFlag & PLFLG_UMA)
                plSeReq3D(0, no, getWMat2()[3]);
            else
                plSeReq3D(0, no, pos);
        }
        return 1;
    }
    return 0;
}
