/* Initialize__7cScrollUiUii, 1804 bytes, 99.1%: only two stack slots are exchanged (4 places).
   Stuck: the saved address of block lies at 0x44 and that of clipTable at 0x40 in the game, here the other way round.
   InitializeTest, the same text without the loop over the strips, matches.
   Excluded: every way to share the loop variables, pointers to block or clipTable, the strip count without a variable
   of its own, other places of partsNo.
   Also excluded: small inline functions or a template that clear block and clipTable.
   Next idea: a getter or one more instruction in front of the first loop changes the order of the table of gcse (tools/gcse.py). */
int cScroll::Initialize(u32 scrFile, u32 texFile, int texNo)
{
    SYSTEM_WORK *sys = &Sys;
    int i;

    InitOriginPartsList();
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart;
    else
        cOriginParts::m_pstPrimScrollStart = cOriginParts::m_pstPrimStart + 0x2000;
    RESET_PRIM(cOriginParts::m_pstPrimScroll, cOriginParts::m_pstPrimScrollStart, cOriginParts::m_pstPrimScrollEnd,
               cOriginParts::m_usePrimScrollMemorySize);
    if (sys->bufferNo)
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + 0x4000;
    else
        cOriginParts::m_pstPrimScrollObjStart = cOriginParts::m_pstPrimStart + 0x6260;
    RESET_PRIM(cOriginParts::m_pstPrimScrollObj, cOriginParts::m_pstPrimScrollObjStart,
               cOriginParts::m_pstPrimScrollObjEnd, cOriginParts::m_usePrimScrollObjMemorySize);
    resetPrimScrollObjTest(sys);
    cOriginParts::PreparePrimMemory(sys->work);
    for (int i = 0; i < BLOCK_NUM_Z * BLOCK_NUM_X; i++)
        block[i] = NULL;
    memset(gScrOriginParts, 0, sizeof(gScrOriginParts));
    SCR_FILE *file = (SCR_FILE *)scrFile;
    if (!file)
        return 0;

    int partsNo = 0;
    for (i = 0; i < file->modelNum; i++) {
        cObjScroll *obj = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 257) cObjScroll;
        obj->inBlock = 0;
        obj->Initialize();
        objList.push_back(obj);

        SCR_FILE_GROUND *ground = (SCR_FILE_GROUND *)(file->modelOfs + scrFile) + i;
        u32 mdbFile = ground->mdbOfs + scrFile;
        obj->variant = i;
        obj->mdbData = mdbFile;
        obj->scale[0] = ground->scale[0];
        obj->scale[1] = ground->scale[0];
        obj->scale[2] = ground->scale[0];
        obj->scale[3] = 1.0f;
        obj->ang[0] = ground->ang[0];
        obj->ang[1] = ground->ang[1];
        obj->ang[2] = ground->ang[2];
        obj->ang[3] = 1.0f;
        obj->pos[0] = ground->pos[0];
        obj->pos[1] = ground->pos[1];
        obj->pos[2] = ground->pos[2];
        obj->pos[3] = 1.0f;

        cMdb mdb(obj->mdbData);
        int num = mdb.getStripNum();
        for (int j = 0; j < num; j++) {
            pgScrOriginParts[partsNo].SetData(j, (u32 *)obj->mdbData, NULL);
            obj->SetOriginParts(&pgScrOriginParts[partsNo]);
            obj->SetPartsTag(&pgScrPartsTags[partsNo]);
            pgScrOriginParts[partsNo].CalcUsePrimMemorySize();
            partsNo++;
        }
        obj->setupModel_MdbT(mdbFile, 0);
        obj->setupModel_T32T(texNo, mdbFile, texFile, VinfoSub[VRAM_SCR].texAddr,
                             VinfoSub[VRAM_SCR].loadClutNo, VRAM_SCR);
    }
    g_rScr->InitScrArray();

    for (int z = 0; z < BLOCK_NUM_Z; z++) {
        for (int x = 0; x < BLOCK_NUM_X; x++) {
            for (vector<cObjScroll *>::iterator it = objList.begin(); it != objList.end(); it++) {
                cObjScroll *obj = *it;
                int objX = (int)(obj->pos[0] / BLOCK_SIZE);
                int objZ = (int)(obj->pos[2] / BLOCK_SIZE);
                if (x == objX && z == objZ) {
                    if (block[z * BLOCK_NUM_X + x] == NULL) {
                        block[z * BLOCK_NUM_X + x] = obj;
                        obj->inBlock = 1;
                    }
                    break;
                }
            }
        }
    }

    QWORD *prim = cOriginParts::m_pstPrim;
    cOriginParts::m_usePrimMemorySize += 0x84C0;
    cOriginParts::m_pstPrim = prim + 0x84C0;
    cOriginParts::m_pstPrimEnd = cOriginParts::m_pstPrim;
    pScrSetWork->farMdlDisp = 1;
    clipGame = 1;
    fogRate = 1.4f;
    fogDist = 250.0f;
    field_0x08 = 0;
    field_0x0c = 0;
    field_0x14 = 0;
    field_0x18 = 0;
    field_0x10 = 0;
    fogOfs = 0.0f;
    for (int i = 0; i < CLIP_TABLE_MAX; i++)
        clipTable[i] = NULL;
    clipNo = -1;
    SetClipDistGame();
    return file->modelNum;
}
