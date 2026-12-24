/* CreateDmaDataScrollBlockTest__12cOriginPartsii: 93.33%.
   Stuck: two copies: the pointer from primStart is copied ($v1 to $t2) before it goes to primInfo->prim and env, and so is the result
   of AddPrim() ($a1 to $t2); ours has one register. Next idea: the variable in which p lives, as in CreateDmaDataW2(), which matches.
   Shared findings: AddPrim() must compute the new place first, then add to useSize, then store it (its result is a copy of the
   stored value). The two empty words behind a tag are written w[2], then w[3].
*/
void cOriginParts::CreateDmaDataScrollBlockTest(int fge, int abe)
{
    PARTS_ENV_NC_TAGS *env;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        this->env = primInfo->primStart[Sys.bufferNo];
        env = (PARTS_ENV_NC_TAGS *)this->env;
        env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
        env->fogcol.ADDR = SCE_GS_FOGCOL;
        return;
    }

    this->env = primInfo->primStart[Sys.bufferNo];
    QWORD *p = this->env;
    primInfo->prim = p;
    if (!mdb)
        return;

    env = (PARTS_ENV_NC_TAGS *)p;
    env->dmaTag.d[0] = DMATAG_CNT | 7;
    env->dmaTag.w[2] = VIF_FLUSH;
    env->dmaTag.w[3] = VIF_DIRECT | 7;
    env->gifTag.d[0] = SCE_GIF_SET_TAG(6, 1, 0, 0, 0, 1);
    env->gifTag.w[2] = SCE_GIF_REG_AD;
    env->gifTag.w[3] = 0;
    env->test.DATA = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    env->test.ADDR = SCE_GS_TEST_1;
    int texNo = vramNo + textureNo;
    env->tex0.DATA = VRAM_TEX0(texNo);
    env->tex0.ADDR = SCE_GS_TEX0_1;
    u32 mxl = VRAM_MXL(texNo);
    env->tex1.DATA = SCE_GS_SET_TEX1(0, mxl, 1, 4, 1, 0, -110);
    env->tex1.ADDR = SCE_GS_TEX1_1;
    env->fogcol.DATA = SCE_GS_SET_FOGCOL(WorldLight.fogColor[0], WorldLight.fogColor[1], WorldLight.fogColor[2]);
    env->fogcol.ADDR = SCE_GS_FOGCOL;
    env->alpha.DATA = SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80);
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;

    p = primInfo->AddPrim(sizeof(*env) / 16);
    env->dmaTag.d[0] = DMA_ADDR(p) | (DMATAG_CALL | 7);
    prim[Sys.bufferNo] = p;
    p = CreateDmaPrimDataScrollBlockTest(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}
