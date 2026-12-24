/* 87.34%, 316 instructions as in the game; only registers and the order in the head of the packet, and what follows from them.
   The head, a conclusion from the dumps of the compiler and the game's registers, not proven: the game seems to have $a0 for `1 << 32` of ZBUF_1 when the registers of the block are dealt out;
   layerNum then gets $a1, and all constants stand one register higher, as in the game. Later $a0 is needed for something else, and the
   constant moves to $s0. It gets $a0 only (1) if its register is joined with the one of the finished ZBUF value, which needs the other
   operand of that `|` to live in more than this block (here through `z`, the variable of the loop: a GUESS), and (2) if its priority is above the one of
   layerNum: 8 / length against 2 / length, today 8/33 against 2/7 (fire_draw), 8/36 against 2/8 (ame_draw). Two instructions more
   between the load of layerNum and its second mult should be enough (calculated, not seen).
   Proven: `vec` in front of the test of buf (the DMA tag takes its 0x70000000 from there), one pointer with vec[1], vec[3]; the loop.
   Excluded: 12 ways to write the test of buf, all places of vif, p, vec and pointColor, ZBUF in one, two or three statements, 15 minutes of permute.py.
   Next idea: what stands between the pointers and the loop and leaves no code (one more pointer, an inline function). */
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
    int i;
    u64 z;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    f32 *pointColor = vec[3];
    if (buf + (groupNum * pieceNum * layerNum * 6 + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    u64 *head = (u64 *)buf;
    head[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 2 + 5);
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
    head[10] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_POINT, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    head[11] = 0x41;
    u32 *vif = buf + 2;
    u64 *p = head + 12;
    copyVec(pointColor, color);

    for (i = layerNum - 1; i >= 0; i--) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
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
