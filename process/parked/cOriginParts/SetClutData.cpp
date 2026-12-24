/* SetClutData__12cOriginPartsP14PARTS_ENV_TAGSi: 91.55%.
   Stuck: 2 registers: the shifted value is in $v0 and the masked one in $a1; ours has both in $a1 with u64 psm (97%) and extends the
   sign with int or u32 psm. Excluded: switch. Next idea: the field read twice, once for each comparison.
*/
void cOriginParts::SetClutData(PARTS_ENV_TAGS *env, int no)
{
    int texNo = vramNo + textureNo;

    switch (Vinfo[texNo].tex0Field.PSM) {
    case SCE_GS_PSMT8:
        env->tex0Load.DATA = VRAM_TEX0(texNo);
        env->tex0Load.ADDR = SCE_GS_TEX0_1;
        env->tex0.DATA = VRAM_TEX0(texNo);
        env->tex0.ADDR = SCE_GS_TEX0_1;
        break;
    case SCE_GS_PSMT4:
        Vinfo[texNo].tex0Field.PSM = SCE_GS_PSMT8;
        Vinfo[texNo].tex0Field.CSA = 0;
        Vinfo[texNo].tex0Field.CLD = 1;
        env->tex0Load.DATA = VRAM_TEX0(texNo);
        env->tex0Load.ADDR = SCE_GS_TEX0_1;
        Vinfo[texNo].tex0Field.PSM = SCE_GS_PSMT4;
        Vinfo[texNo].tex0Field.CSA = no;
        Vinfo[texNo].tex0Field.CLD = 4;
        env->tex0.DATA = VRAM_TEX0(texNo);
        env->tex0.ADDR = SCE_GS_TEX0_1;
        break;
    }
}
