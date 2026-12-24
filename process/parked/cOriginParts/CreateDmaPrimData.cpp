/* CreateDmaPrimData__12cOriginPartsiii: 72.88%. The seven other forms match: write it like CreateDmaPrimDataW2().
   Stuck: the original takes the UNPACK word of the first tag (0x6C028000) out of the loop; ours does it only with the word in a
   variable (cycle, unpack: GUESS). What is left: prim is loaded from the stack twice and the address of m_pstPrimObjEnd once more (2 too many).
   The second GIF tag has no EOP here, the variables are read behind AddPrimObj().
   Excluded: place of n, pitch, the tags in variables, cycle / unpack in front of the loop, order of the three words.
   Hint: the permuter reaches 90.10% when the first tag does not use the register of STCYCL(4, 4) (its form is wrong code).
   Next idea: the number of instructions in the loop decides what goes out of it (see CalcUsePrimMemorySizeTest).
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

    int num = vertexNum;
    u32 vertex = vertexPtr;
    u32 normal = normalPtr;
    u32 st = stPtr;
    u32 weight = weightPtr;
    u32 color = colorPtr;

    do {
        u32 cycle = VIF_SET_STCYCL(4, 4);
        u32 unpack = VIF_SET_UNPACK_V4_32(VIF_UNPACK_TOPS, 2);        u32 n;
        if (num >= VERTEX_MAX)
            n = VERTEX_MAX;
        else
            n = num;
        int pitch = color ? 6 : 5;
        p->d[0] = DMATAG_CNT | 2;
        p->w[2] = cycle;
        p->w[3] = unpack;
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n | SCE_GIF_EOP, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);
        p->d[0] = SCE_GIF_SET_TAG(n, 0, 1, SCE_GS_SET_PRIM(SCE_GS_PRIM_TRISTRIP, 1, 1, fge, abe, 0, 0, 0, 0), 0, 3);
        p->w[2] = SCE_GIF_REG_ST | SCE_GIF_REG_RGBAQ << 4 | SCE_GIF_REG_XYZF2 << 8;
        p->w[3] = 0;
        p = AddPrimObj(1);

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
    p = AddPrimObj(1);
    return p;
}
