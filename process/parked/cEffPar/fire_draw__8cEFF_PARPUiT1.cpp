/* 80.4%, 316 instructions as in the game. An older form (head as `u64 *`, ZBUF in two steps through `z`) had 87.3%, probably by chance: here every
   constant of the head is exactly one scratch register too low, in the right order, and all the rest follows from that.
   Why: in the game `buf + 2` is a value of its own in $a0 (`addiu a0, v0, 8`, later `sw a0, 8(sp)`), alive across the head, so layerNum gets $a1 and so on. Ours calculates it
   straight into vif, which has no register. Proof: with `u32 *volatile vif` the whole head has the game's registers; only the places on the stack differ (vif at 0, the game 8).
   Excluded for this copy: *p++ = .. with vif taken on the way, p[0] / p[1] / p += 2, &head->dmaTag[1], a tag pointer that is written through, vif += 2, vif set
   late, `buf + 2` written out again at the end, an array of one; eight ways to write the test of buf, vif in front of or behind p.
   Next idea: what keeps the compiler from joining the two (a second use of the value behind the copy, an inline function that returns the tag). ame_draw has the same head. */
#define LEFT (2048.0f - 456.0f)
#define RIGHT (2048.0f + 456.0f)
struct PAR_REG {
    u64 DATA;
    u64 ADDR;
};

struct PAR_POINT_HEAD {
    u64 dmaTag[2];
    u64 regTag[2];
    PAR_REG zbuf;
    PAR_REG test;
    PAR_REG alpha;
    u64 polyTag[2];
};

#define TOP (2048.0f - 312.0f)
#define BOTTOM (2048.0f + 312.0f)
#define NEAR_CLIP 2.0f
/* The picture of the GS against the 640 by 480 dots of the television. */
#define SCREEN_X (512.0f / 640.0f)
#define SCREEN_Y (224.0f / 480.0f)

int cEFF_PAR::fire_draw(u32 *buf, u32 *end)
{
    int i;

    if ((parFlag & PAR_READY) == 0)
        return 0;

    VEC *vec = (VEC *)SCRATCHPAD;
    f32 *pointColor = vec[3];
    if (buf + (groupNum * pieceNum * layerNum * 6 + 5) * 8 >= end)
        return 0;

    otPri[Sys.bufferNo] = 0;
    PAR_POINT_HEAD *head = (PAR_POINT_HEAD *)buf;
    head->dmaTag[0] = DMATAG_END | (groupNum * pieceNum * layerNum * 2 + 5);
    head->dmaTag[1] = 0;
    head->regTag[0] = SCE_GIF_SET_TAG(1, 0, 0, 0, 0, 3);
    head->regTag[1] = 0xEEE;
    head->zbuf.DATA = SCE_GS_SET_ZBUF(VinfoSub[VRAM_ZBUFF].addr >> 5, SCE_GS_PSMZ16S & 0xF, 1);
    head->zbuf.ADDR = SCE_GS_ZBUF_1;
    head->test.DATA = SCE_GS_SET_TEST(1, 5, 1, 0, 0, 0, 1, 2);
    head->test.ADDR = SCE_GS_TEST_1;
    head->alpha.DATA = alpha;
    head->alpha.ADDR = SCE_GS_ALPHA_1;
    head->polyTag[0] = SCE_GIF_SET_TAG(groupNum * pieceNum * layerNum, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_POINT, 1, 0, 0, 1, 0, 1, 0, 0), 0, 2);
    head->polyTag[1] = 0x41;
    u32 *vif = buf + 2;
    u64 *p = (u64 *)(head + 1);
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
