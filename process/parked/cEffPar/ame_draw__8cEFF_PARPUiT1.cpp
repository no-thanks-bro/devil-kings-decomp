/* 93.80%, 500 instructions as in the game; the head of the packet, all constants and all saved registers are right. Goes in place of its INCLUDE_ASM line as it is.
   What decided it: worldScreen and the address of effect_sys as locals (LEFT and RIGHT move out of the inner loop into $f26 and $f25, as in the game), and lastPoint[3] in a local
   in front of its division (lastW). That is one instruction more in the inner loop: 273 in front of loop.c, not 272. With 273 to 279 the address vec[1] stays for the loop around it
   and vec[3] moves out here, so $s4 and $s5 are right (loops.py: 34 * 8 >= 272 had moved vec[1] first). An upper end: LEFT and RIGHT only move while the second pass counts at most 244.
   Left, only order and scratch registers: (1) i - 1 and j + 1 have each other's place on the stack (game: j + 1 at 0x2C, i - 1 at 0x30). gcse.py: 409 instructions, table of 205;
   207 (one or two instructions more that live until that pass) or 203 (406, 407) give the game's order. (2) j in $a0, ours $v1, and with it i in $a1, ours $a0: in the head of the
   loop over j the game has the 0x30 in $v1, ours in $v0, so something that leaves no code holds $v0 there. The stores of ofs and the end of the function follow from it, probably.
   Tried (63 forms, sizes by gcse.py): no change of the size: camMat, ofs, pos, lastPoint, vec[0] as locals outside or inside, noDraw as u8 / bool / s16, one z or two, the inline for z,
   locals for the difference, for 0.8 and for the corners. Fewer: locals for vec[1] or vec[3] (code differs). 207 and 276: an inline that works out pos from a pointer to the piece and
   the time, but its code is other (69.9%); 419: the test against the picture as an inline (too many). A pointer to the piece: 69.6%.
   Next idea: worldScreen or sys inside of the loop over i or j (the older notes tried four places without saying which): its first lui would be the hidden one in $v0; an inline for pos that takes the array and j, k, i. */
int cEFF_PAR::ame_draw(u32 *buf, u32 *end)
{
    VEC pos;
    VEC ofs;

    int i;
    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    f32 *lastPoint = (f32 *)(SCRATCHPAD + 0x20);
    f32 *pointColor = (f32 *)(SCRATCHPAD + 0x40);
    if (buf + (groupNum * pieceNum * layerNum + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    PAR_POINT_HEAD *head = (PAR_POINT_HEAD *)buf;
    head->dmaTag.d[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 4 + 5);
    head->dmaTag.d[1] = 0;
    head->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    head->regTag[1] = 0xEEE;
    head->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    head->zbuf.ADDR = SCE_GS_ZBUF_1;
    head->test.DATA = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    head->test.ADDR = SCE_GS_TEST_1;
    head->alpha.DATA = alpha;
    head->alpha.ADDR = SCE_GS_ALPHA_1;
    head->polyTag[0] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_LINE, 1, 0, 0, 1, 0, 1, 0, 0), 0, 4);
    head->polyTag[1] = 0x4141;
    u32 *vif = buf + 2;
    u64 *p = (u64 *)(head + 1);
    copyVec(pointColor, color);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    cEFF_SYSTEM *sys = &effect_sys;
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
                sceVu0ApplyMatrix(lastPoint, worldScreen[0], vec[0]);
                f32 lastW = lastPoint[3];
                sceVu0DivVector(lastPoint, lastPoint, lastW);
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
                sceVu0ApplyMatrix(vec[3], worldScreen[0], vec[1]);
                f32 w = vec[3][3];
                sceVu0DivVector(vec[3], vec[3], w);
                vec[3][3] = 1.0f;
                if (w <= NEAR_CLIP || w > sys->farClip)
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
                u64 z = *p;
                if (noDraw)
                    z |= EFF_NO_DRAW;
                *p++ = z;
                pointColor[3] = dropAlpha * 0.8f;
                pointColor[3] = pointColor[3] < dropAlpha * 0.25f ? dropAlpha * 0.25f : (pointColor[3] > 255.0f ? 255.0f : pointColor[3]);
                sceVu0FTOI0Vector((int *)p, pointColor);
                p += 2;
                sceVu0FTOI4Vector((int *)p, vec[3]);
                p++;
                u64 z2 = *p;
                if (noDraw)
                    z2 |= EFF_NO_DRAW;
                *p++ = z2;
            }
        }
    }
    int size = (u8 *)p - (u8 *)buf;
    packetSize[Sys.bufferNo] = size;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((size - 16) / 16);
    return size;
}
