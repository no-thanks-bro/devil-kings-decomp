/* 83.2%, 506 instructions against 500.
   The head, a conclusion from the dumps of the compiler and the game's registers, not proven: the game seems to have $a0 for `1 << 32` of ZBUF_1 when the registers of the block are dealt out;
   layerNum then gets $a1, and all constants stand one register higher, as in the game. Later $a0 is needed for something else, and the
   constant moves to $s0. It gets $a0 only (1) if its register is joined with the one of the finished ZBUF value, which needs the other
   operand of that `|` to live in more than this block (here through `z`, the variable of the loop: a GUESS), and (2) if its priority is above the one of
   layerNum: 8 / length against 2 / length, today 8/33 against 2/7 (fire_draw), 8/36 against 2/8 (ame_draw). Two instructions more
   between the load of layerNum and its second mult should be enough (calculated, not seen).
   In the loops the game keeps 1592.0f and 2504.0f (LEFT, RIGHT) in $f26 and $f25, ours loads them each time.
   Proven: vec[0], vec[1], vec[3] through one pointer to the scratchpad, lastPoint and pointColor through pointers of their own; p in front of vif.
   Next idea: first fire_draw; then the tests of lastPoint[0] and vec[3][0], where the game copies the value first (mov.s $f3, $f2). */

/* The picture lies around 2048 in the coordinates of the GS. */
#define LEFT (2048.0f - 456.0f)
#define RIGHT (2048.0f + 456.0f)
#define TOP (2048.0f - 312.0f)
#define BOTTOM (2048.0f + 312.0f)
#define NEAR_CLIP 2.0f
/* The picture of the GS against the 640 by 480 dots of the television. */
#define SCREEN_X (512.0f / 640.0f)
#define SCREEN_Y (224.0f / 480.0f)

int cEFF_PAR::ame_draw(u32 *buf, u32 *end)
{
    VEC pos;
    VEC ofs;

    int i;
    u64 z;
    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    f32 *lastPoint = (f32 *)(SCRATCHPAD + 0x20);
    f32 *pointColor = (f32 *)(SCRATCHPAD + 0x40);
    if (buf + (groupNum * pieceNum * layerNum + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    u64 *head = (u64 *)buf;
    head[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 4 + 5);
    head[1] = 0;
    head[2] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    head[3] = 0xEEE;
    z = VinfoSub[VRAM_ZBUFF].addr >> 5 | (SCE_GS_PSMZ16S & 0xF) << 24;
    head[4] = z | (u64)1 << 32;
    head[5] = SCE_GS_ZBUF_1;
    head[6] = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    head[7] = SCE_GS_TEST_1;
    head[8] = alpha;
    head[9] = SCE_GS_ALPHA_1;
    head[10] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_LINE, 1, 0, 0, 1, 0, 1, 0, 0), 0, 4);
    head[11] = 0x4141;
    u64 *p = head + 12;
    u32 *vif = buf + 2;
    copyVec(pointColor, color);
    f32 now = timerF;
    ofs[0] = -64.0f;
    ofs[1] = -64.0f;
    ofs[2] = 10.0f;
    ofs[3] = 1.0f;
    f32 fade = 1.0f;

    for (i = layerNum - 1; i >= 0; i--) {
        f32 dropAlpha = color[3] * fade;
        fade *= 0.99f;
        pointColor[3] = dropAlpha;
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                int noDraw = 0;

                pos[0] = ((int)(wk.ame[j][k][i].spd[0] * (now - 1.0f)) + wk.ame[j][k][i].startPos[0]) & 0x7FF;
                pos[1] = ((int)(wk.ame[j][k][i].spd[1] * (now - 1.0f)) + wk.ame[j][k][i].startPos[1]) & 0x7FF;
                pos[2] = ((int)(wk.ame[j][k][i].spd[2] * (now - 1.0f)) + wk.ame[j][k][i].startPos[2]) & 0xFFF;
                capVu0ScaleVector(pos, pos, 1.0f / 16.0f);
                capVu0AddVectorXYZ(vec[0], pos, ofs);
                sceVu0ApplyMatrix(vec[0], camMat[0], vec[0]);
                sceVu0ApplyMatrix(lastPoint, CamWork.worldScreen[0], vec[0]);
                sceVu0DivVector(lastPoint, lastPoint, lastPoint[3]);
                lastPoint[3] = 1.0f;
                pointColor[3] = dropAlpha;
                sceVu0FTOI0Vector((int *)p, pointColor);
                p += 2;
                sceVu0FTOI4Vector((int *)p, lastPoint);

                pos[0] = ((int)(wk.ame[j][k][i].spd[0] * now) + wk.ame[j][k][i].startPos[0]) & 0x7FF;
                pos[1] = ((int)(wk.ame[j][k][i].spd[1] * now) + wk.ame[j][k][i].startPos[1]) & 0x7FF;
                pos[2] = ((int)(wk.ame[j][k][i].spd[2] * now) + wk.ame[j][k][i].startPos[2]) & 0xFFF;
                capVu0ScaleVector(pos, pos, 1.0f / 16.0f);
                capVu0AddVectorXYZ(vec[1], pos, ofs);
                sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                /* It is at the top again. */
                if (vec[1][1] > wk.ame[j][k][i].pos[1])
                    noDraw = 1;
                copyVec(wk.ame[j][k][i].pos, vec[1]);
                sceVu0ApplyMatrix(vec[3], CamWork.worldScreen[0], vec[1]);
                f32 w = vec[3][3];
                sceVu0DivVector(vec[3], vec[3], w);
                vec[3][3] = 1.0f;
                if (w <= NEAR_CLIP || w > effect_sys.farClip)
                    noDraw = 1;
                if (lastPoint[0] <= LEFT || lastPoint[0] >= RIGHT)
                    noDraw = 1;
                if (lastPoint[1] <= TOP || lastPoint[1] >= BOTTOM)
                    noDraw = 1;
                if (vec[3][0] <= LEFT || vec[3][0] >= RIGHT)
                    noDraw = 1;
                if (vec[3][1] <= TOP || vec[3][1] >= BOTTOM)
                    noDraw = 1;
                if (fabsf(vec[3][0] - lastPoint[0]) > 100.0f)
                    vec[3][0] = lastPoint[0];
                if (noDraw) {
                    if (parFlag & PAR_ONCE)
                        wk.ame[j][k][i].flag &= ~PIECE_SHOW;
                    else
                        wk.ame[j][k][i].flag |= PIECE_SHOW;
                }
                if ((wk.ame[j][k][i].flag & PIECE_SHOW) == 0)
                    noDraw = 1;
                p++;
                z = *p;
                if (noDraw)
                    z |= EFF_NO_DRAW;
                *p++ = z;
                pointColor[3] = dropAlpha * 0.8f;
                pointColor[3] = pointColor[3] < dropAlpha * 0.25f ? dropAlpha * 0.25f : (pointColor[3] > 255.0f ? 255.0f : pointColor[3]);
                sceVu0FTOI0Vector((int *)p, pointColor);
                p += 2;
                sceVu0FTOI4Vector((int *)p, vec[3]);
                p++;
                z = *p;
                if (noDraw)
                    z |= EFF_NO_DRAW;
                *p++ = z;
            }
        }
    }
    int size = (u8 *)p - (u8 *)buf;
    packetSize[Sys.bufferNo] = size;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((size - 16) / 16);
    return size;
}
