/* 99.40%, 500 instructions as in the game, only three registers differ. Goes in place of its INCLUDE_ASM line as it is.
   Left, all in the block in front of the loop over j (block 6 in the dumps):
     game  li v1,0x30; lui s5; mult v0,a1,v1; ori s5; sw v0,0x34(sp)        ours  li v0,0x30; ...; mult a2,a1,v0; ...; sw a2,0x34(sp)
   that is, the 0x30 of i * sizeof(tagAME_WK) gets $v0, needs $v1.
   What decided the rest (24 forms, and permute.py from four of them):
   - 93.8 to 98.2: the address of effect_sys as a local inside of the loop over j. loop.c moves its lui / addiu in front of that loop; the address finds no saved register, both are deleted
     after the registers are given, but until then the lui holds $v1: so j is in $a0 and i in $a1.
   - to 98.6: ofs with an initializer, not four assignments (the order of its stores).
   - to 99.4: j declared at the top and i in its for: the numbers of the registers turn the two stack places i - 1 and j + 1 (gcse.py). The same comes from two instructions more
     (table of 207: worldScreen written out in the first of its two calls), but that leaves another lui in the inner loop.
   Why the 0x30 gets $v0: li and lui are both alive for two instructions and used twice (local-alloc, equal weight), and the li is scheduled first because the mult behind it costs 4.
   In the game $v0 is free again at the mult (it takes the result on its way to the stack). So a hidden address in $v0 must be finished BEFORE the mult, not behind it as ours; or there is
   no hidden address, and the 0x30 is used in a later block too (then it is dealt out late and avoids the $v0 of pieceNum): both fit all the registers of the game. Neither is proved.
   Excluded: worldScreen inside of the loop over j (with sys outside: no change at 93.8; with sys inside too: the head of the packet breaks, 85%); sys at the top of the loop over k (92.6);
   effect_sys.farClip written out (506 instructions, LEFT and RIGHT stay in the loop); get_worldScreen() (the head breaks); worldScreen written out in both calls (92.6); lastPoint as vec[2] (83.8);
   an unused fov as in fire_draw_sprite (no effect); noDraw at the top (no effect); (s16) in place of (int) (sra stays). One variable shared by several parts (the cause of eplAlgLoad) is
   excluded by the registers: z is in $a0 and $v1, the two w in $f12 and $f20, the points in $f3 and $f2.
   Next idea: what makes a second use of i * 0x30 or of its 0x30 in front of the loop over k; or an end of a loop behind the mult in that block (the mult then loses its rank, the order of
   the source counts, and the address comes first). */
int cEFF_PAR::ame_draw(u32 *buf, u32 *end)
{
    VEC pos;

    int j;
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
    f32 now = timerF;
    VEC ofs = { -64.0f, -64.0f, 10.0f, 1.0f };
    f32 fade = 1.0f;

    for (int i = layerNum - 1; i >= 0; i--) {
        f32 dropAlpha = color[3] * fade;
        fade *= 0.99f;
        pointColor[3] = dropAlpha;
        for (j = 0; j < groupNum; j++) {
            cEFF_SYSTEM *sys = &effect_sys;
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
