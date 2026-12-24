/* CalcUsePrimMemorySizeTest__12cOriginParts: 43.28% as it stands here.
   Stuck: the constant 4 of getPacketSize() is taken out of the loop, in the original it stays in and 40 (step) goes out.
   Cause known: loop.c compares with the number of instructions in the loop, the original has about 26 to 28 more at that moment, which
   disappear later. Proof: with 13 or 14 pairs `size++; size--;` at the end of the loop everything matches (12 are too few, 15 too many).
   That is no source anybody wrote: not taken over. step has to stand inside of the loop, in front of data.
   Excluded: unused getters, size++ twelve times, a second counter that nobody reads, an inline function around it, for / while.
   Next idea: which unused code of the original was still there (something like the loop of CreateDmaPrimDataScrObjTest()).
*/
void cOriginParts::CalcUsePrimMemorySizeTest()
{
    int size = sizeof(PARTS_PRIM_HEAD) / 16;
    cMdb file((u32)mdb);
    for (u32 i = 0; i < file.getStripNum(); i++) {
        int step = VERTEX_STEP_SCR;
        cMdbStrip data(strip[i]);
        size += 12;
        size += data.getPacketSize() * (data.getVertexNum() / step + 1);
        size++;
    }
    primSize = size;
}
