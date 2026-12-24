/* srp_3d_draw_tnd__8cEFF_SRPP8cEFF_SRPPUiT2, 3,044 bytes, 99.6%: 3 instructions with other registers, everything else is the same.
   Stuck: in front of the first loop linkNo gets $v1 and linkMask $a0, the game has $a0 and $v1 (and linkNo - 1 as the first operand of the `and`).
   Calculated from the dumps (.sched, .lreg): as a value of this block alone linkNo (4 uses) is dealt out before linkMask (2 uses) and right behind the last
   address of otPri ($a0), so in no order of the block that was calculated does it get $a0. The numbers fit only if it is dealt out after the block: a variable that another block uses too, or one with two lives.
   Excluded: both orders of the operands, `no` in two or three steps, u32 or u8, at the top or in the head of the `for`; linkNo or linkNo - 1 in i, link, n, corner
   or bits (n and corner vanish from the loop, so they count as local again); do { } while (0) around or behind the lines of otPri;
   permute.py --odd (12,000 versions). gcse.py shows the same table for every form: that pass does not decide here.
   Next idea: which variable of the function takes p->linkNo here and is still alive in a second block. */
int cEFF_SRP::srp_3d_draw_tnd(cEFF_SRP *p, u32 *, u32 *)
{
    EFF_TND_TAG *tag;
    VEC color;
    VEC uv;
    u32 i;
    int link;
    VEC *pos;
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    u8 out;

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    out = 0;
    sceVu0ApplyMatrix(pos[0], worldScreen[0], p->trace.link[p->linkNo][0]);
    w[0] = pos[0][3];
    sceVu0DivVector(pos[0], pos[0], w[0]);
    sceVu0ApplyMatrix(pos[1], worldScreen[0], p->trace.link[p->linkNo][1]);
    w[1] = pos[1][3];
    sceVu0DivVector(pos[1], pos[1], w[1]);
    if (w[0] <= NEAR_CLIP || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= NEAR_CLIP || w[1] > effect_sys.farClip)
        out = 1;
    if (pos[0][0] <= LEFT || pos[0][0] >= RIGHT)
        out = 1;
    if (pos[0][1] <= TOP || pos[0][1] >= BOTTOM)
        out = 1;
    if (pos[1][0] <= LEFT || pos[1][0] >= RIGHT)
        out = 1;
    if (pos[1][1] <= TOP || pos[1][1] >= BOTTOM)
        out = 1;
    pos[0][2] += p->depthOfs;
    pos[1][2] += p->depthOfs;
    clip[1] = clip[0] = out;
    otPri[Sys.bufferNo] = (u32)w[0];
    if (otPri[Sys.bufferNo] > 0xFFFE)
        otPri[Sys.bufferNo] = 0xFFFF;
    otPri[Sys.bufferNo] >>= 6;
    otPri[Sys.bufferNo] += 10;
    otPri[Sys.bufferNo] &= 0x1F;

    int no = linkMask & (p->linkNo - 1);
    for (link = 1; link < linkNum; link++) {
        out = 0;
        sceVu0ApplyMatrix(pos[link * 2], worldScreen[0], p->trace.link[no][0]);
        w[link * 2] = pos[link * 2][3];
        sceVu0DivVector(pos[link * 2], pos[link * 2], w[link * 2]);
        sceVu0ApplyMatrix(pos[link * 2 + 1], worldScreen[0], p->trace.link[no][1]);
        w[link * 2 + 1] = pos[link * 2 + 1][3];
        sceVu0DivVector(pos[link * 2 + 1], pos[link * 2 + 1], w[link * 2 + 1]);
        if (w[link * 2] <= NEAR_CLIP || w[link * 2] > effect_sys.farClip)
            out = 1;
        if (w[link * 2 + 1] <= NEAR_CLIP || w[link * 2 + 1] > effect_sys.farClip)
            out = 1;
        if (pos[link * 2][0] <= LEFT || pos[link * 2][0] >= RIGHT)
            out = 1;
        if (pos[link * 2][1] <= TOP || pos[link * 2][1] >= BOTTOM)
            out = 1;
        if (pos[link * 2 + 1][0] <= LEFT || pos[link * 2 + 1][0] >= RIGHT)
            out = 1;
        if (pos[link * 2 + 1][1] <= TOP || pos[link * 2 + 1][1] >= BOTTOM)
            out = 1;
        pos[link * 2][2] += p->depthOfs;
        pos[link * 2 + 1][2] += p->depthOfs;
        clip[link * 2 + 1] = clip[link * 2] = out;
        no = (no - 1) & linkMask;
        copyVec(pos[link * 2 + 2], pos[link * 2]);
        copyVec(pos[link * 2 + 3], pos[link * 2 + 1]);
        w[link * 2 + 2] = w[link * 2];
        w[link * 2 + 3] = w[link * 2 + 1];
        clip[link * 2 + 2] = clip[link * 2];
        clip[link * 2 + 3] = clip[link * 2 + 1];
    }

    tag = tndTag;
    copyVec(color, p->color);
    int n = 0;
    int corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - (2048.0f - 256.0f)) / 512.0f;
            uv[1] = (pos[n][1] - (2048.0f - 112.0f)) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
        bits = clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - (2048.0f - 256.0f)) / 512.0f;
            uv[1] = (pos[n][1] - (2048.0f - 112.0f)) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        tag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
        bits <<= 1;
        bits |= clip[n];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - (2048.0f - 256.0f)) / 512.0f;
            uv[1] = (pos[n][1] - (2048.0f - 112.0f)) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n] ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits ? tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        n++;
        if (p->drawType == EFF_DRAW_BAND_SCREEN) {
            uv[0] = (pos[n][0] - (2048.0f - 256.0f)) / 512.0f;
            uv[1] = (pos[n][1] - (2048.0f - 112.0f)) / 256.0f;
        } else {
            uv[0] = p->uv[corner].u;
            uv[1] = p->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(tag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits ? tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW : tag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    tag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    tag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}
