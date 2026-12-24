/* 87.88%, first draft: as many blocks, one `beql` for a `b`. Not tried further. */
void cScrSet::scrMdlSysInitStage()
{
    VEC dir = { 0.0f, 0.0f, 0.0f, 0.0f };
    MTX mat;
    SCR_UV_SCROLL_TBL *file;
    SCR_UV_SCROLL *uv;
    int i;
    int j;

    if (uvMdlNum != 0 && uvsLoadTbl[Game.get_pRoom()->get_scr_no()] != -1) {
        memset(&uvScroll, 0, sizeof(uvScroll));
        file = (SCR_UV_SCROLL_TBL *)FileReadAlloc(uvsLoadTbl[Game.get_pRoom()->get_scr_no()], cMemory::HEAP_ROOM, NULL);
        if (file) {
            uvScroll = *file;
            for (i = 0; i < SCR_UV_SCROLL_TBL::UV_SCROLL_MAX; i++) {
                uv = &uvScroll.data[i];
                dir[0] = 1.0f;
                dir[1] = 0.0f;
                dir[2] = 0.0f;
                dir[3] = 0.0f;
                sceVu0UnitMatrix(mat);
                sceVu0RotMatrixY(mat, mat, RAD(uv->angle));
                sceVu0ApplyMatrix(dir, mat[0], dir);
                if (i == 0) {
                    if (uv->last < uv->first)
                        break;
                    for (j = uv->first; j <= uv->last; j++) {
                        if (uvMdl[j])
                            uvMdl[j]->SetScrollUVParam(dir[0] * uv->speed, dir[2] * uv->speed);
                    }
                } else {
                    if (uv->first == 0 && uv->last == 0)
                        break;
                    if (uv->last < uv->first)
                        break;
                    for (j = uv->first; j <= uv->last; j++) {
                        if (uvMdl[j])
                            uvMdl[j]->SetScrollUVParam(dir[0] * uv->speed, dir[2] * uv->speed);
                    }
                }
            }
        }
    }
    wind.stagePower = windState[Game.get_pRoom()->get_scr_no()][0];
    wind.stageSpeed = windState[Game.get_pRoom()->get_scr_no()][1];
}
