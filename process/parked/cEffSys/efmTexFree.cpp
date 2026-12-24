/* 98.75%: only registers, at 4 places, all in the first loop at `effect_sys.efmMdlTbl[i].t32No == 1`:
   the table's address gets $v1 and the number $v0, needed the other way round. The second loop is right.
   Excluded: a local for the entry or the number, one inline function for both loops or for the texture part,
   switch in place of if, u32 i, one shared i; permute.py, 4,269 versions in 4 minutes, nothing better.
   Next: tools/lreg.py on the two pseudos; what else is alive there in the first loop (the counter, efmMdl). */
void cEFF_SYSTEM::efmTexFree()
{
    efmObjFree.clear();
    for (int i = 0; i < EFM_MDL_MAX; i++)
        efmMdl[i] = NULL;

    switch (Game.get_pRoom()->armyTeki) {
    case 5:
        efm_mdl_tbl[1].t32No = 3657;
        efm_mdl_tbl[2].t32No = 3657;
        efm_mdl_tbl[3].t32No = 3657;
        efm_mdl_tbl[12].t32No = 3657;
        efm_mdl_tbl[13].t32No = 3657;
        efm_mdl_tbl[14].t32No = 3657;
        efm_mdl_tbl[15].t32No = 3657;
        efm_mdl_tbl[16].t32No = 3657;
        efm_mdl_tbl[17].t32No = 3657;
        efm_mdl_tbl[18].t32No = 3657;
        efm_mdl_tbl[19].t32No = 3657;
        efm_mdl_tbl[20].t32No = 3657;
        efm_mdl_tbl[21].t32No = 3657;
        break;
    case 9:
        efm_mdl_tbl[1].t32No = 3660;
        efm_mdl_tbl[2].t32No = 3660;
        efm_mdl_tbl[3].t32No = 3660;
        efm_mdl_tbl[12].t32No = 3660;
        efm_mdl_tbl[13].t32No = 3660;
        efm_mdl_tbl[14].t32No = 3660;
        efm_mdl_tbl[15].t32No = 3660;
        efm_mdl_tbl[16].t32No = 3660;
        efm_mdl_tbl[17].t32No = 3660;
        efm_mdl_tbl[18].t32No = 3660;
        efm_mdl_tbl[19].t32No = 3660;
        efm_mdl_tbl[20].t32No = 3660;
        efm_mdl_tbl[21].t32No = 3660;
        break;
    case 13:
        efm_mdl_tbl[1].t32No = 3654;
        efm_mdl_tbl[2].t32No = 3654;
        efm_mdl_tbl[3].t32No = 3654;
        efm_mdl_tbl[12].t32No = 3654;
        efm_mdl_tbl[13].t32No = 3654;
        efm_mdl_tbl[14].t32No = 3654;
        efm_mdl_tbl[15].t32No = 3654;
        efm_mdl_tbl[16].t32No = 3654;
        efm_mdl_tbl[17].t32No = 3654;
        efm_mdl_tbl[18].t32No = 3654;
        efm_mdl_tbl[19].t32No = 3654;
        efm_mdl_tbl[20].t32No = 3654;
        efm_mdl_tbl[21].t32No = 3654;
        break;
    default:
        efm_mdl_tbl[12].t32No = 3935;
        efm_mdl_tbl[13].t32No = 3935;
        efm_mdl_tbl[14].t32No = 3935;
        efm_mdl_tbl[15].t32No = 3935;
        efm_mdl_tbl[16].t32No = 3935;
        efm_mdl_tbl[17].t32No = 3935;
        efm_mdl_tbl[18].t32No = 3935;
        efm_mdl_tbl[19].t32No = 3935;
        efm_mdl_tbl[20].t32No = 3935;
        efm_mdl_tbl[21].t32No = 3935;
        break;
    }

    for (int i = 0; i < efmMdlNum; i++) {
        cEfm *obj = new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 439) cEfm;
        ObjLoad.t32Load(effect_sys.efmMdlTbl[i].t32No, cMemory::HEAP_DEFAULT);
        u32 mdb = (u32)ObjLoad.getMdbPtr(effect_sys.efmMdlTbl[i].mdbNo);
        void *t32 = ObjLoad.getT32Ptr(effect_sys.efmMdlTbl[i].t32No);
        obj->setupModel_MdbT(mdb, 0);
        grPartsManager->SetDrawData(obj);
        if (effect_sys.efmMdlTbl[i].t32No == 1) {
            if (VinfoSub[VRAM_EFF].texAddr < VinfoSub[VRAM_EFF].addr + VinfoSub[VRAM_EFF].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[i].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EFF);
        } else {
            if (VinfoSub[VRAM_EM].texAddr < VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[i].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EM);
        }
        cVram_work.FreeTexture(t32, effect_sys.efmMdlTbl[i].t32No);
        efmMdl[i] = obj;
    }

    for (int i = 0; i < EFM_MAX; i++) {
        cEfm *obj = new (cMemory::HEAP_EFFECT, 0, SOURCE_FILE, 479) cEfm;
        u32 mdb = (u32)ObjLoad.getMdbPtr(effect_sys.efmMdlTbl[0].mdbNo);
        void *t32 = ObjLoad.getT32Ptr(effect_sys.efmMdlTbl[0].t32No);
        obj->setupModel_MdbT(mdb, 0);
        grPartsManager->SetDrawData(obj);
        if (effect_sys.efmMdlTbl[0].t32No == 1) {
            if (VinfoSub[VRAM_EFF].texAddr < VinfoSub[VRAM_EFF].addr + VinfoSub[VRAM_EFF].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[0].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EFF);
        } else {
            if (VinfoSub[VRAM_EM].texAddr < VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size)
                obj->setupModel_T32T(effect_sys.efmMdlTbl[0].t32No, mdb, (u32)t32, 0xFFFFFFFF, 0xFFFFFFFF, VRAM_EM);
        }
        cVram_work.FreeTexture(t32, effect_sys.efmMdlTbl[0].t32No);
        efmObjFree.add(obj);
    }
}
