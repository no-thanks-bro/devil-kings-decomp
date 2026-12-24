/* 97.80%, 91 of 91 instructions; only `lui` of CreatPacketTbl: the game has it one place earlier and in $v1, ours in $v0.
   Excluded: a local pointer to the table at 5 places (gives $v1, but the lui before the movn), if / ternary / index forms
   of start, u16 no, a local for the function pointer, permute.py 4 minutes (66,703 versions).
   Next idea: what else is alive in $v0 at that point: another use of the address 0x70002000 before the loop. */
/* Turns the chain into packets for the GS. They are made in one half of the scratchpad while the other is sent. */
void DrawOt(u32 *ot)
{
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
    u32 no = Sys.scratchNo;
    if ((*ot & OT_ADDRESS) == 0)
        return;

    QWORD *start = no ? (QWORD *)(SCRATCHPAD + 0x2000) : (QWORD *)SCRATCHPAD;
    no ^= 1;
    QWORD *gif = start + 1;
    u32 next;
    do {
        next = *ot;
        if (next & OT_IS_PACKET) {
            u32 code = ot[1];
            if (gif + PACKET_SIZE(code) > start + 0x20) {
                DmaSendPacket(gif, start);
                start = no ? (QWORD *)(SCRATCHPAD + 0x2000) : (QWORD *)SCRATCHPAD;
                no ^= 1;
                gif = start + 1;
            }
            next &= OT_ADDRESS;
            gif = CreatPacketTbl[PACKET_KIND(code)](ot, gif);
        }
        ot = (u32 *)next;
    } while (next != 0);
    if (gif != start + 1)
        DmaSendPacket(gif, start);
    Sys.scratchNo = no;
    sceDmaSync((sceDmaChan *)D2_CHCR, 0, 0);
}
