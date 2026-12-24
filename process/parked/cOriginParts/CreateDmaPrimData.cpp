/* CreateDmaPrimData__12cOriginPartsiii: 13.99%.
   Stuck: which pseudo gets the pointers and constants of the loop. The original keeps the zero-extended num | REF once, computes all
   addresses and unpack words before the first store, and has n|0x8000 before the two gif tags.
   Next idea: locals for the unpack words / addresses in the order of the assembly; pitch and the running number as in the draft.
   Shared findings: AddPrim() must compute the new place first, then add to useSize, then store it (its result is a copy of the
   stored value). The two empty words behind a tag are written w[2], then w[3].
*/
/* The strips of a part, VERTEX_MAX vertices at once, from the memory of the model straight to the vector unit. */
QWORD *cOriginParts::CreateDmaPrimData(int, int abe, int fge)
{
    PARTS_PRIM_HEAD *head = (PARTS_PRIM_HEAD *)m_pstPrimObj;
    QWORD *p;

    head->dmaTag.d[0] = DMATAG_CNT | 3;
    head->dmaTag.w[2] = VIF_SET_STCYCL(4, 4);
    head->dmaTag.w[3] = VIF_SET_UNPACK_V4_32(VU1_ADDR_HEAD, 3);
    head->field_0x10 = 1;
    head->id = Obj_id;
    Obj_id++;
    p = AddPrimObj(sizeof(*head) / 16);

    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 weight = weightPtr;
    u32 color = colorPtr;
    int num = vertexNum;

    do {
        int n = num < VERTEX_MAX ? num : VERTEX_MAX;

        p->d[0] = DMATAG_CNT | 2;
        p->w[2] = VIF_SET_STCYCL(4, 4);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n, 1, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);

        int pitch = color ? 6 : 5;
        int no = 0;
        p->d[0] = DMA_REF(vertex, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(normal, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        if (color) {
            p->d[0] = DMA_REF(color, n);
            p->w[2] = VIF_SET_STCYCL(1, pitch);
            p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
            p = AddPrimObj(1);
        }
        p->d[0] = DMA_REF(st, n);
        p->w[2] = VIF_SET_STCYCL(1, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n);
        p = AddPrimObj(1);
        p->d[0] = DMA_REF(weight, n * 2);
        p->w[2] = VIF_SET_STCYCL(2, pitch);
        p->w[3] = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS | (no++ + 2), n * 2);
        p = AddPrimObj(1);

        num -= VERTEX_STEP;
        vertex += VERTEX_STEP * sizeof(VEC);
        normal += VERTEX_STEP * sizeof(VEC);
        st += VERTEX_STEP * sizeof(VEC);
        weight += VERTEX_STEP * 2 * sizeof(VEC);
        if (color)
            color += VERTEX_STEP * sizeof(VEC);

        p->d[0] = DMATAG_REF;
        p->w[2] = VIF_MSCNT;
        p->w[3] = VIF_SET_STCYCL(4, 4);
        p = AddPrimObj(1);
    } while (num > 0);

    clearQword(p);
    p->d[0] = DMATAG_END;
    p->w[2] = 0;
    p->w[3] = 0;
    return AddPrimObj(1);
}
