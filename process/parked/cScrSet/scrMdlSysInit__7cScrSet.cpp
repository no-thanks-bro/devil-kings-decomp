/* 91.04%, only the order of the stores behind the loops: 0x5328, clipDist, field_0xaf8, field_0xaf0, field_0xae8, field_0xaec, uvU, uvV in the
   original. Tried: three orders of the first three. Next: variants.py with a permutation of all. */
void cScrSet::scrMdlSysInit()
{
    for (int i = 0; i < ORIGIN_PARTS_MAX; i++) {
        originParts[i] = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1660) cOriginParts;
        memset(originParts[i], 0, sizeof(cOriginParts));
    }
    for (int i = 0; i < PARTS_TAGS_MAX; i++) {
        partsTags[i] = new (cMemory::HEAP_ROOM, 0, SOURCE_FILE, 1667) PARTS_TAGS;
        memset(partsTags[i], 0, sizeof(PARTS_TAGS));
    }
    field_0xaf8 = 1.4f;
    farMdlDisp = 1;
    clipDist = 350.0f;
    field_0xaf0 = 0;
    field_0xae8 = 0;
    field_0xaec = 0;
    uvU = 0.0f;
    uvV = 0.0f;
}
