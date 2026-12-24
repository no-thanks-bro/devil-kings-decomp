/* load_RealTimeTexture_2__8cGallery: 96.47% (85 of 85 instructions). The second `loadStep++`, behind registTexture(), gets $v0, needs $v1 (3 places); see load_RealTimeTexture.
   faceNum is a `static s8` of the file, in front of MPoly in .bss. */
void cGallery::load_RealTimeTexture_2()
{
    switch (loadStep) {
    case 0:
        Flg_on(Sys.sysFlag, SYS_SOFT_RESET_NG);
        get_Realtime_TexNumber(loadOrder);
        faceNum = 0;
        loadManager.init();
        loadStep++;
    case 1:
        loadNo = loadOrder[faceNum];
        loadManager.registTexture(RealTime_Tex_tbl[loadNo], loadNo + TEXTURE_FACE, 5);
        loadStep++;
    case 2:
        loadManager.loading();
        if (loadManager.isLoadEnd(loadNo + TEXTURE_FACE) == 1) {
            faceNum++;
            if (faceNum < CHARA_MAX) {
                loadStep = 1;
            } else {
                loadStep++;
                Flg_off(Sys.sysFlag, SYS_SOFT_RESET_NG);
            }
        }
        break;
    }
}
