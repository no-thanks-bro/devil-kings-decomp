/* 92.11%, one instruction too many; the address of Sys.stopFlag is in $s5, the original has it in $s4. Its twin scrMdlTagSetTest matches.
   Next: how `x`, `z` and envNo follow each other. */
void cScrSet::scrMdlTagSet()
{
    VEC pos;
    cScrSetMdl *mdl;
    int x;
    int z;
    f32 rotSpeed;

    if (!Flg_ck(Sys.stopFlag, STOP_BG))
        MoveWind();
    copyVec(pos, CamWork.get_pos());
    x = (int)(pos[0] / 200.0f);
    z = (int)(pos[2] / 200.0f);
    CalcUvScroll();
    envNo = 0;
    for (int i = 0; i < DRAW_BLOCK_MAX; i++) {
        int no = g_rScr->GetDrawBlockIndexByIndex(i, x, z);
        if (no >= 0) {
            for (mdl = block.first[no]; mdl; mdl = mdl->next) {
                if (!mdl->forcedHide && mdl->CheckClipViewVolume(mdl->pos, 20.0f))
                    mdl->inSight = 1;
                else
                    mdl->inSight = 0;
                if (mdl->inSight) {
                    if (mdl->flag & cScrSetMdl::FLAG_JOINTS) {
                        if (!Flg_ck(Sys.stopFlag, STOP_SCENARIO)) {
                            if (mdl->state & cObj::OBJ_SIGNAL)
                                mdl->PartsWorldCalc();
                        } else {
                            if (mdl->state & cObj::OBJ_SIGNAL)
                                mdl->PauseProcessing();
                        }
                        mdl->CameraHitAlphaMove();
                        EmCtrl.emArrayPushBack(mdl);
                    } else {
                        mdl->CameraHitAlphaMove();
                        mdl->scrMdlTagSetMdl(this, mdl, 1, uvU, uvV);
                        mdl->CalcOtZ();
                    }
                } else {
                    mdl->Hide();
                    mdl->CameraHitAlphaReset();
                }
            }
        }
    }

    /* how fast the sky turns in each stage */
    f32 skySpeed[20] = {
        0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f,
        0.0003f, 0.0003f, 0.0003f, 0.00015f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f, 0.0003f,
    };
    if (Game.get_pRoom()->get_scr_no() >= 20)
        rotSpeed = 0.0003f;
    else
        rotSpeed = skySpeed[Game.get_pRoom()->get_scr_no()];
    mdl = farMdl[FAR_MDL_VIEW];
    if (mdl) {
        if (!Flg_ck(Sys.stopFlag, STOP_BG)) {
            mdl->pos[0] = pos[0];
            mdl->pos[2] = pos[2];
            mdl->pos[3] = pos[3];
            f32 (*mat)[4] = mdl->getWMat2();
            mat[3][0] = pos[0];
            mat[3][2] = pos[2];
            mat[3][3] = pos[3];
        }
        mdl->CalcOtZ();
        mdl->scrMdlTagSetMdl(this, mdl, 0, 0.0f, 0.0f);
    }
    mdl = farMdl[FAR_MDL_SKY];
    if (mdl) {
        if (!Flg_ck(Sys.stopFlag, STOP_BG)) {
            mdl->pos[0] = pos[0];
            mdl->pos[2] = pos[2];
            mdl->pos[3] = pos[3];
            f32 (*mat)[4] = mdl->getWMat2();
            mat[3][0] = pos[0];
            mat[3][2] = pos[2];
            mat[3][3] = pos[3];
            mdl->ang[1] += rotSpeed;
            mdl->ang[1] = Adjust_theta(mdl->ang[1]);
            if (mdl->ang[1] >= PI * 2.0f)
                mdl->ang[1] = 0.0f;
        }
        mdl->PartsWorldCalc();
        mdl->CalcOtZ();
        mdl->scrMdlTagSetMdl(this, mdl, 0, 0.0f, 0.0f);
    }
}
