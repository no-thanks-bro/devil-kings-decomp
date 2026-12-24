/* CalcUsePrimMemorySizeTest__12cOriginParts: 35.82%.
   Stuck: the constant 4 is taken out of the loop ($s5), in the original it is loaded inside. The permuter reaches 69% with the operands
   of the product turned round. Next idea: getPacketSize() written out here, or with another first step.
*/
void cOriginParts::CalcUsePrimMemorySizeTest()
{
    int step = VERTEX_STEP_SCR;
    int size = sizeof(PARTS_PRIM_HEAD) / 16;
    cMdb file((u32)mdb);

    for (u32 i = 0; i < file.getStripNum(); i++) {
        cMdbStrip data(strip[i]);
        size += 12;
        size += data.getPacketSize() * (data.getVertexNum() / step + 1);
        size++;
    }
    primSize = size;
}
