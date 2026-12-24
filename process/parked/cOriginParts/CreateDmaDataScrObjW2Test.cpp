/* CreateDmaDataScrObjW2Test__12cOriginPartsUlP17PARTS_ENV_NC_TAGSii: 72.84%.
   Stuck: ours loads more from memory at the end (primInfo, primStart). Next idea: a local for the first primStart that goes to
   primInfo->prim and prim[]; only the tag reads primStart again.
   Shared findings: AddPrim() must compute the new place first, then add to useSize, then store it (its result is a copy of the
   stored value). The two empty words behind a tag are written w[2], then w[3].
*/
void cOriginParts::CreateDmaDataScrObjW2Test(u64 alpha, PARTS_ENV_NC_TAGS *env, int fge, int abe)
{
    if (!mdb)
        return;

    this->env = (QWORD *)env;
    cMdb file((u32)mdb);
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
    env->alpha.DATA = alpha;
    env->alpha.ADDR = SCE_GS_ALPHA_1;
    env->clamp.DATA = 0;
    env->clamp.ADDR = SCE_GS_CLAMP_1;
    env->retTag.d[0] = DMATAG_RET;
    env->retTag.w[2] = 0;
    env->retTag.w[3] = 0;

    if (primInfo->isCreated[Sys.bufferNo] == 1) {
        env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
        return;
    }

    primInfo->prim = primInfo->primStart[Sys.bufferNo];
    prim[Sys.bufferNo] = primInfo->prim;
    env->dmaTag.d[0] = DMA_ADDR(primInfo->primStart[Sys.bufferNo]) | (DMATAG_CALL | 7);
    QWORD *p = CreateDmaPrimDataScrObjW2Test(stripNo, fge, abe);
    clearQword(&p[-1]);
    p[-1].d[0] = DMATAG_RET;
    p[-1].w[2] = 0;
    p[-1].w[3] = 0;
    primInfo->isCreated[Sys.bufferNo] = 1;
}
