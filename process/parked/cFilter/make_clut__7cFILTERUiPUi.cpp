/* cFILTER::make_clut(u32, u32 *), 96 instructions, the same operations, 88.5%: two registers.
   The counter i (one variable for both loops) gets $a3 and `from` $t0; the game has i in $t0 and `from` in $a3, although $a3 is
   free in the first loop: `from` must be given its register before i.
   Excluded: from[i], *from++, from++ in the head of the loop, all locals at the top, *out++, clut++, permute.py for 1 minute.
   Next: tools/lreg.py for the priorities of i and from. */
/* Loads a palette of 256 colours; the GS wants its rows of 8 in another order. */
void cFILTER::make_clut(u32 addr, u32 *clut)
{
    u32 i;

    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_BITBLTBUF, SCE_GS_SET_BITBLTBUF(0, 0, 0, addr, 1, SCE_GS_PSMCT32));
    pack(SCE_GS_TRXREG, SCE_GS_SET_TRXREG(16, 16));
    pack(SCE_GS_TRXPOS, SCE_GS_SET_TRXPOS(0, 0, 0, 0, 0));
    pack(SCE_GS_TRXDIR, 0);
    gif_tag_end();
    packetPos[0] = SCE_GIF_SET_TAG(256 * sizeof(u32) / 16, 0, 0, 0, 2, 0);
    packetPos[1] = 0;
    packetPos += 2;

    u32 *out = (u32 *)SCRATCHPAD;
    for (i = 0; i < 256; i++) {
        u32 no = i & 0x1F;
        if (no < 8)
            out[i] = clut[i];
        else if (no < 16)
            out[i] = clut[i + 8];
        else if (no < 24)
            out[i] = clut[i - 8];
        else
            out[i] = clut[i];
    }
    u64 *from = (u64 *)SCRATCHPAD;
    for (i = 0; i < 128; i++) {
        *packetPos = *from++;
        packetPos++;
    }
    gif_tag_start(0, SCE_GIF_REG_AD);
    pack(SCE_GS_TEXFLUSH, 0);
    gif_tag_end();
}
