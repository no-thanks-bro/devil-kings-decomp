/* 72.6% with `*p++` for the head of the packet, 67.6% as here. Same head and same open point as fire_draw: the registers of the packet's constants.
   Behind it the function is 10 instructions longer than the game's: the end (Sys.bufferNo is loaded again for packetSize) and the two
   corners (the game: movn on z | EFF_NO_DRAW) have not been looked at. The test of the room in buf counts in u64: (n * 6 + 20) << 3; ours still counts in 16 bytes.
   Next idea: first fire_draw, then take its head over. */
/* The picture lies around 2048 in the coordinates of the GS. */
#define LEFT (2048.0f - 456.0f)
#define RIGHT (2048.0f + 456.0f)
#define TOP (2048.0f - 312.0f)
#define BOTTOM (2048.0f + 312.0f)
#define NEAR_CLIP 2.0f
/* The picture of the GS against the 640 by 480 dots of the television. */
#define SCREEN_X (512.0f / 640.0f)
#define SCREEN_Y (224.0f / 480.0f)


int cEFF_PAR::fire_draw_sprite(u32 *buf, u32 *end)
{
    VEC pieceColor; /* not used */

    int i, j, k;
    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    VEC *corner = (VEC *)(SCRATCHPAD + 0x20);
    VEC *uv = (VEC *)(SCRATCHPAD + 0x40);
    f32 *center = (f32 *)(SCRATCHPAD + 0x60);
    if ((u64 *)buf + (groupNum * pieceNum * layerNum * 6 + 20) >= (u64 *)end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    u64 *p = (u64 *)buf;
    p[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 6 + 9);
    p[1] = 0;
    p[2] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 7);
    p[3] = 0xEEEEEEE;
    p[4] = SCE_GS_SET_TEXCLUT(4, 0, 0);
    p[5] = SCE_GS_TEXCLUT;
    p[6] = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    p[7] = SCE_GS_ZBUF_1;
    p[8] = SCE_GS_SET_CLAMP(1, 1, 0, 0, 0, 0);
    p[9] = SCE_GS_CLAMP_1;
    p[10] = SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200);
    p[11] = SCE_GS_TEX1_1;
    p[12] = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    p[13] = SCE_GS_TEST_1;
    p[14] = tex0;
    p[15] = SCE_GS_TEX0_1;
    p[16] = alpha;
    p[17] = SCE_GS_ALPHA_1;
    p[18] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_SPRITE, 0, 1, 0, 1, 0, 0, 0, 0), 0, 6);
    p[19] = 0x412412;
    p += 20;
    u32 *vif = buf + 2;
    copyVec(pieceColor, color);
    f32 (*worldScreen)[4] = CamWork.worldScreen;
    f32 fov = CamWork.fov;

    for (i = layerNum - 1; i >= 0; i--) {
        for (j = 0; j < groupNum; j++) {
            for (k = 0; k < pieceNum; k++) {
                ANM_PAT *pat = &anm->pat[wk.fire[j][k][i].patNo];

                vec[1][0] = wk.fire[j][k][i].pos[0];
                vec[1][1] = wk.fire[j][k][i].pos[1];
                vec[1][2] = wk.fire[j][k][i].pos[2];
                vec[1][3] = 1.0f;
                if (withCamera == 1) {
                    sceVu0ApplyMatrix(vec[1], camMat[0], vec[1]);
                    sceVu0ApplyMatrix(center, worldScreen[0], vec[1]);
                } else {
                    sceVu0ApplyMatrix(center, worldScreen[0], vec[1]);
                }
                int noDraw = 0;
                f32 w = center[3];
                center[3] = scale * fov;
                sceVu0DivVector(center, center, w);
                if (w <= NEAR_CLIP || w > effect_sys.farClip)
                    noDraw = 1;
                if (center[0] <= LEFT || center[0] >= RIGHT)
                    noDraw = 1;
                if (center[1] <= TOP || center[1] >= BOTTOM)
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
                uv[0][2] = 1.0f;
                uv[1][2] = 1.0f;
                uv[0][3] = 1.0f;
                uv[1][3] = 1.0f;
                f32 x = SCREEN_X;
                f32 y = SCREEN_Y;
                x *= center[3] * width;
                y *= center[3] * height;
                copyVec(corner[0], center);
                copyVec(corner[1], center);
                corner[0][0] -= x * anm->head->centerX;
                corner[0][1] -= y * anm->head->centerY;
                corner[0][3] = 1.0f;
                corner[1][0] += x * (2.0f - anm->head->centerX);
                corner[1][1] += y * (2.0f - anm->head->centerY);
                corner[1][3] = 1.0f;
                if (turnAxis == 0) {
                    uv[0][0] = pat->uv[0];
                    uv[0][1] = pat->uv[1];
                    uv[1][0] = pat->uv[2];
                    uv[1][1] = pat->uv[3];
                } else if (turnAxis == 1) {
                    uv[0][0] = pat->uv[2];
                    uv[0][1] = pat->uv[3];
                    uv[1][0] = pat->uv[0];
                    uv[1][1] = pat->uv[1];
                } else if (turnAxis == 2) {
                    uv[0][0] = pat->uv[2];
                    uv[0][1] = pat->uv[1];
                    uv[1][0] = pat->uv[0];
                    uv[1][1] = pat->uv[3];
                } else {
                    uv[0][0] = pat->uv[0];
                    uv[0][1] = pat->uv[3];
                    uv[1][0] = pat->uv[2];
                    uv[1][1] = pat->uv[1];
                }
                sceVu0DivVector((f32 *)p, uv[0], w);
                p += 2;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, corner[0]);
                p++;
                u64 z = *p;
                *p++ = noDraw ? z | EFF_NO_DRAW : z;
                sceVu0DivVector((f32 *)p, uv[1], w);
                p += 2;
                sceVu0FTOI0Vector((int *)p, wk.fire[j][k][i].color);
                p += 2;
                sceVu0FTOI4Vector((int *)p, corner[1]);
                p++;
                z = *p;
                *p++ = noDraw ? z | EFF_NO_DRAW : z;
            }
        }
    }
    packetSize[Sys.bufferNo] = (u8 *)p - (u8 *)buf;
    vif[0] = 0;
    vif[1] = VIF_DIRECT | ((packetSize[Sys.bufferNo] - 16) / 16);
    return packetSize[Sys.bufferNo];
}
