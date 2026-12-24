/* CreateDmaPrimDataScrObjW2Test__12cOriginPartsiii: 26.40%.
   Stuck: which pseudo gets the pointers and constants of the loop. The original keeps the zero-extended num | REF once, computes all
   addresses and unpack words before the first store, and has n|0x8000 before the two gif tags.
   Next idea: locals for the unpack words / addresses in the order of the assembly; pitch and the running number as in the draft.
   Shared findings: AddPrim() must compute the new place first, then add to useSize, then store it (its result is a copy of the
   stored value). The two empty words behind a tag are written w[2], then w[3].
*/
QWORD *cOriginParts::CreateDmaPrimDataScrObjW2Test(int, int fge, int abe)
{
    cMdb file((u32)mdb);
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)primInfo->prim;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD_SCR, 3);
    p = primInfo->AddPrim(sizeof(*head) / 16);

    for (u32 i = file.getStripNum(); i-- > 0;) {
        cMdbStrip data(strip[i]);
        int texNo = vramNo + data.getTextureNo();

        p->d[0] = DMATAG_CNT | 3;
        p->w[2] = VIF_FLUSH;
        p->w[3] = VIF_DIRECT | 3;
        p = primInfo->AddPrim(1);
        p->d[0] = SCE_GIF_SET_TAG(2, 1, 0, 0, 0, 1);
        p->w[2] = SCE_GIF_REG_AD;
        p->w[3] = 0;
        p = primInfo->AddPrim(1);
        p->d[0] = VRAM_TEX0(texNo);
        p->d[1] = SCE_GS_TEX0_1;
        p = primInfo->AddPrim(1);
        u32 mxl = VRAM_MXL(texNo);
        p->d[0] = SCE_GS_SET_TEX1(0, mxl, 1, 4, 1, 0, -110);
        p->d[1] = SCE_GS_TEX1_1;
        p = primInfo->AddPrim(1);

        u32 vertex = data.getVertexPtr();
        u32 normal = data.getNormalPtr();
        u32 st = data.getStPtr();
        u32 weight = data.getWeightPtr();
        u32 color = data.getColorPtr();
        int num = data.getVertexNum();

        do {
            int n = num < VERTEX_MAX_SCR ? num : VERTEX_MAX_SCR;

            p->d[0] = DMATAG_CNT | 2;
            p->w[2] = VIF_SET_STCYCL(4, 4);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);
            p->d[0] = SCE_GIF_SET_TAG(n, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRIFAN, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
            p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
            p->w[3] = 0;
            p = primInfo->AddPrim(1);

            p->d[0] = DMA_REF(vertex, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 2, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(normal, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 3, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 4, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(st, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 5, n);
            p = primInfo->AddPrim(1);
            p->d[0] = DMA_REF(weight, n);
            p->w[2] = VIF_SET_STCYCL(1, 5);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | 6, n);
            p = primInfo->AddPrim(1);

            num -= VERTEX_STEP_SCR;
            vertex += VERTEX_STEP_SCR * sizeof(VEC);
            normal += VERTEX_STEP_SCR * sizeof(VEC);
            st += VERTEX_STEP_SCR * sizeof(VEC);
            weight += VERTEX_STEP_SCR * sizeof(VEC);
            color += VERTEX_STEP_SCR * sizeof(VEC);

            p->d[0] = DMATAG_REF;
            p->w[2] = VIF_MSCNT;
            p->w[3] = VIF_SET_STCYCL(4, 4);
            p = primInfo->AddPrim(1);
        } while (num > 0);
    }

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    p = primInfo->AddPrim(1);
    return p;
}
