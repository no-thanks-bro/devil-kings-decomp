/* 79.1%, 312 instructions against 316: the game loads buf four times more in the head. With `*p++` for the head (vif set behind the first one) 80.4%
   and all 316 operations, but i, vif and the others lie on other places of the stack; here the places are right. The loop is right; the head of the packet is not: the constants of the packet lie one register
   lower than in the game ($a2, $a3, $t0 ... against $a3, $t0, $t1 ... $s0), pointColor gets $s0, needs $s1.
   Proven: `vec` as one pointer to the scratchpad with vec[1], vec[3] (own pointers for them give other calls); two tests with a `return 0` each,
   the pointers between them; `i`, `j`, `k` at the top; no packetSize = 0.
   ame_draw has the same head and takes vif from $v1, as the game does, with p[0] to p[11] and `p += 12; vif = buf + 2;` behind them.
   Next idea: what makes the 0x70000000 of the DMA tag ready so early (ame_draw: $a0, in front of the other constants). */
/* The picture lies around 2048 in the coordinates of the GS. */
#define LEFT (2048.0f - 456.0f)
#define RIGHT (2048.0f + 456.0f)
#define TOP (2048.0f - 312.0f)
#define BOTTOM (2048.0f + 312.0f)
#define NEAR_CLIP 2.0f
/* The picture of the GS against the 640 by 480 dots of the television. */
#define SCREEN_X (512.0f / 640.0f)
#define SCREEN_Y (224.0f / 480.0f)


int cEFF_PAR::fire_draw(u32 *buf, u32 *end)
{
    int i, j, k;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    f32 *pointColor = vec[3];
    if (buf + (groupNum * pieceNum * layerNum * 6 + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    u64 *p = (u64 *)buf;
    p[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 2 + 5);
    p[1] = 0;
    p[2] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    p[3] = 0xEEE;
    p[4] = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p[5] = SCE_GS_ZBUF_1;
    p[6] = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    p[7] = SCE_GS_TEST_1;
    p[8] = alpha;
    p[9] = SCE_GS_ALPHA_1;
    p[10] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_POINT, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    p[11] = 0x41;
    p += 12;
    u32 *vif = buf + 2;
    copyVec(pointColor, color);

    for (i = layerNum - 1; i >= 0; i--) {
        for (j = 0; j < groupNum; j++) {
            for (k = 0; k < pieceNum; k++) {
                vec[1][0] = wk.fire[j][k][i].pos[0];
                vec[1][1] = wk.fire[j][k][i].pos[1];
                vec[1][2] = wk.fire[j][k][i].pos[2];
                vec[1][3] = 1.0f;
                if (withCamera == 1) {
                    sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                    sceVu0ApplyMatrix(vec[3], CamWork.worldScreen[0], vec[1]);
                } else {
                    sceVu0ApplyMatrix(vec[3], CamWork.worldScreen[0], vec[1]);
                }
                int noDraw = 0;
                f32 w = vec[3][3];
                sceVu0DivVector(vec[3], vec[3], w);
                vec[3][3] = 1.0f;
                if (w <= NEAR_CLIP || w > effect_sys.farClip)
                    noDraw = 1;
                if (vec[3][0] <= LEFT || vec[3][0] >= RIGHT)
                    noDraw = 1;
                if (vec[3][1] <= TOP || vec[3][1] >= BOTTOM)
                    noDraw = 1;
                if (noDraw) {
                    if (parFlag & PAR_ONCE)
                        wk.fire[j][k][i].flag &= ~PIECE_SHOW;
                    else
                        wk.fire[j][k][i].flag |= PIECE_SHOW;
                }
                if ((wk.fire[j][k][i].flag & PIECE_SHOW) == 0)
                    noDraw = 1;
                if (noDraw)
                    wk.fire[j][k][i].flag &= ~PIECE_USE;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, vec[3]);
                p++;
                u64 z = *p;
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
