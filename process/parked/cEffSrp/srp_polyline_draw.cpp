/* srp_polyline_draw__8cEFF_SRPP8cEFF_SRPPUiT2, 3,440 bytes, 99%: 16 instructions with other registers, everything else is the same.
   Stuck: the address of otPri for `+= 10` gets $a0 and the one for `&= 0x1F` $v1, the game has $v1 and $a0. Calculated from .lreg, priority = floor(log2(uses)) * uses / length
   in half instructions: 14/16 for the first (the sum for the root is mixed into it), 14/10 for the second. One use more in the first is enough: 24/16.
   So something that is gone in the finished code uses that address once more, or the sum for the root stands in the life of the second.
   Excluded: every place and order of the two lines of oldDir, the sum in a variable or an inline function, two of the steps in one line,
   do { } while (0) around or behind the lines of otPri (it stays visible as another order), permute.py (14,000 versions). gcse.py: the same table for every form.
   srp_3d_draw_tnd was solved by an `int` with two lives (see the source). Here `work = Sys.bufferNo; otPri[work] &= 0x1F;` with `work` as the size of the packet at the end does give the
   address of `+= 10` its $v1, but then the last address has $v1 too and the index $v0: 97.4%. All three steps of the last address are $a0 in the game.
   Without effect: `work` for `no - 1`, for the index or the value of `+= 10`; the squares in one or two float variables with two lives; a local pointer to effect_sys, CamWork or worldScreen
   at five places (it is pulled to the start of the function, or changes other code); 1 to 5 addresses that vanish. 6 of them change the order of the floats.
   Next idea: a value of this block with 4 uses in 2 instructions, in $v1 between the last two steps of otPri, that is gone in the finished code.
   Needs in the head of the file: SCREEN_X (512.0f / 640.0f), SCREEN_Y (224.0f / 480.0f). */
int cEFF_SRP::srp_polyline_draw(cEFF_SRP *p, u32 *, u32 *)
{
    VEC cur;
    VEC next;
    VEC uv;
    VEC color;
    VEC side;
    VEC dir;
    VEC oldDir;
    u32 link;
    u32 i;
    int corner;
    VEC *pos;
    u8 *clip;
    f32 *w;
    f32 (*worldScreen)[4];
    f32 fov;
    f32 length;
    u8 out = 0;

    pos = (VEC *)SCRATCHPAD;
    w = (f32 *)(SCRATCHPAD + 0x440);
    clip = (u8 *)(SCRATCHPAD + 0x550);
    worldScreen = CamWork.worldScreen;
    fov = CamWork.fov;
    sceVu0ApplyMatrix(cur, worldScreen[0], trace.line[linkNo]);
    w[0] = cur[3];
    sceVu0DivVector(cur, cur, w[0]);
    int no = (p->linkNo - 1) & linkMask;
    sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
    w[1] = next[3];
    sceVu0DivVector(next, next, w[1]);
    if (w[0] <= NEAR_CLIP || w[0] > effect_sys.farClip)
        out = 1;
    if (w[1] <= NEAR_CLIP || w[1] > effect_sys.farClip)
        out = 1;
    otPri[Sys.bufferNo] = (u32)w[0];
    if (otPri[Sys.bufferNo] > 0xFFFE)
        otPri[Sys.bufferNo] = 0xFFFF;
    otPri[Sys.bufferNo] >>= 6;
    otPri[Sys.bufferNo] += 10;
    otPri[Sys.bufferNo] &= 0x1F;
    oldDir[0] = next[0] - cur[0];
    oldDir[1] = next[1] - cur[1];
    length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
    if (length <= 1.0f)
        out = 1;
    side[0] = oldDir[1] * shakeSize / length * fov / w[0] * -SCREEN_X;
    side[1] = oldDir[0] * shakeSize / length * fov / w[0] * SCREEN_Y;
    if (cur[0] <= LEFT || cur[0] >= RIGHT)
        out = 1;
    if (cur[1] <= TOP || cur[1] >= BOTTOM)
        out = 1;
    cur[2] += depthOfs;
    clip[1] = clip[0] = out;
    copyVec(pos[0], cur);
    copyVec(pos[1], cur);
    pos[0][0] -= side[0];
    pos[0][1] -= side[1];
    pos[0][3] = 1.0f;
    pos[1][0] += side[0];
    pos[1][1] += side[1];
    pos[1][3] = 1.0f;

    no = (no - 1) & linkMask;
    for (link = 1; link <= linkNum; link++) {
        f32 dist = w[link];
        out = 0;
        copyVec(cur, next);
        if (dist <= NEAR_CLIP || dist > effect_sys.farClip)
            out = 1;
        if (link < linkNum) {
            sceVu0ApplyMatrix(next, worldScreen[0], trace.line[no]);
            w[link + 1] = next[3];
            sceVu0DivVector(next, next, w[link + 1]);
            capVu0SubVectorXYZ(dir, next, cur);
            capVu0AddVectorXYZ(dir, dir, oldDir);
            sceVu0ScaleVectorXYZ(dir, dir, 0.5f);
            length = capVu0Sqrt(dir[0] * dir[0] + dir[1] * dir[1]);
            if (length <= 1.0f)
                out = 1;
            side[0] = dir[1] * -SCREEN_X;
            side[1] = dir[0] * SCREEN_Y;
            copyVec(oldDir, dir);
            sceVu0ScaleVector(side, side, shakeSize * fov);
            sceVu0DivVector(side, side, length * dist);
            no = (no - 1) & linkMask;
        } else {
            length = capVu0Sqrt(oldDir[0] * oldDir[0] + oldDir[1] * oldDir[1]);
            side[0] = oldDir[1] * shakeSize / length * fov / dist * -SCREEN_X;
            side[1] = oldDir[0] * shakeSize / length * fov / dist * SCREEN_Y;
        }
        if (cur[0] <= LEFT || cur[0] >= RIGHT)
            out = 1;
        if (cur[1] <= TOP || cur[1] >= BOTTOM)
            out = 1;
        cur[2] += depthOfs;
        clip[link * 2 + 1] = clip[link * 2] = out;
        copyVec(pos[link * 2], cur);
        copyVec(pos[link * 2 + 1], cur);
        pos[link * 2][0] -= side[0];
        pos[link * 2][1] -= side[1];
        pos[link * 2][3] = 1.0f;
        pos[link * 2 + 1][0] += side[0];
        pos[link * 2 + 1][1] += side[1];
        pos[link * 2 + 1][3] = 1.0f;
    }

    copyVec(color, this->color);
    int n = 0;
    corner = 0;
    for (i = 0; i < linkNum; i++) {
        u8 bits;
        if (drawType == EFF_DRAW_LINE_BAND_SCREEN) {
            uv[0] = (pos[n][0] - (2048.0f - 256.0f)) / 512.0f;
            uv[1] = (pos[n][1] - (2048.0f - 112.0f)) / 256.0f;
        } else {
            uv[0] = this->uv[corner].u;
            uv[1] = this->uv[corner].v;
        }
        corner++;
        uv[2] = 1.0f;
        uv[3] = 1.0f;
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4].posHalf[1] |= EFF_NO_DRAW;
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
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].uv, uv, w[i]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].pos, pos[n]);
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 1].posHalf[1] |= EFF_NO_DRAW;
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
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].pos, pos[n]);
        bits <<= 1;
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = clip[n] ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] = bits ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 2].posHalf[1];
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
        sceVu0DivVector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].uv, uv, w[i + 1]);
        sceVu0FTOI0Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].rgba, p->color);
        sceVu0FTOI4Vector(srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].pos, pos[n]);
        bits = (bits << 1) & 6;
        bits |= clip[n];
        srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] = bits ? srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1] | EFF_NO_DRAW : srpTag->packet[Sys.bufferNo].vertex[i * 4 + 3].posHalf[1];
        n--;
    }
    packetSize[Sys.bufferNo] = sizeof(EFF_PACKET_HEAD) + linkNum * 4 * sizeof(EFF_VERTEX_TEX);
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[2] = 0;
    srpTag->packet[Sys.bufferNo].head.dmaTag.w[3] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}
