/* srp_polyline_draw__8cEFF_SRPP8cEFF_SRPPUiT2, 3,440 bytes, 98.95%: 16 instructions with other registers, everything else is the same.
   Stuck: the address of otPri for `+= 10` gets $a0 and the one for `&= 0x1F` $v1, the game has $v1 and $a0. The two touch each other in time, so they get different registers, and
   the one with the higher priority gets $v1. Priority = floor(log2(uses)) * uses / length in half instructions: 14/16 for `+= 10` (mul.s, swc1 and add.s of the root lie in its life), 14/10 for `&= 0x1F`.
   The game needs one of these three, and nothing of it is left in the finished code:
   a) 1 use more of the address of `+= 10` (24/16; two uses in one more instruction: 27/18);  b) 3 instructions more in the life of `&= 0x1F`;  c) the three float instructions outside of the life of `+= 10`, and at least one between
   the store of `>>= 6` and the load for `+= 10` (without it those two would not share $v1).
   That a) is enough is shown by a form with 99.65%: `u32 *pri = &otPri[Sys.bufferNo]; *pri += 10;` in place of `otPri[Sys.bufferNo] += 10;` (also with a reference) gives every register of the game, here and in the other polyline,
   but the address is then this + (n * 4 + 8), one addiu too many; the addiu makes the two uses. The game has otPri + n * 4. From a pointer to the array (`pri = otPri; pri += n;`,
   `&tbl[n]`, `*(pri + n)`) the address is right and the use is gone again: 98.95%.
   Other partial forms: an int for the index of `>>= 6` and `&= 0x1F` (`buf = Sys.bufferNo; otPri[buf] = otPri[Sys.bufferNo] & 0x1F;`): 99.42%, `+= 10` right, the last address all $v1.
   What cannot be it, from the scheduler's table (-da -fsched-verbose-5, x.i.sched, block 8): addresses that vanish have the lowest rank and fill the free places from the front, so they always
   lengthen `+= 10` first; an empty do { } while (0) in front of the root brings the life of `+= 10` from 8 to 6 instructions (`&=` has 5), but the edge stays visible in the second scheduling (97.45%).
   Excluded: every place and order of the two lines of oldDir; the sum in a variable, also one shared with `dist` of the loop, or in an inline function; difference and length as inline functions on f32 *;
   two of the steps in one line; all three steps in an inline function; SCREEN_X / SCREEN_Y in locals; getters for effect_sys, otPri, Sys (no effect), one that returns otPri[n] by reference (96.5%);
   do { } while (0) around or behind the lines of otPri; `work` (the size of the packet at the end) for the index (97.4%), for `no - 1` or the value of `+= 10`; a pointer to effect_sys, CamWork, worldScreen.
   permute.py: 14,000 versions, then about 79,500 more with the two lives from .lreg as part of the cost, most of them with extra steps for this block only (values read twice into one variable,
   shared variables, the lines of otPri and oldDir laid into each other): nothing that gives the registers without code left over.
   23 more forms by hand.
   gcse.py: the same table for every form.
   Next idea: b) by two reads of oldDir that are scheduled behind the store of `+= 10` and deleted as repeats; seen only in versions that calculate something else (8 against 7).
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
