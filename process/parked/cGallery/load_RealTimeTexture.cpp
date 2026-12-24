/* load_RealTimeTexture__8cGalleryUiUiUii: 95.45% (66 of 66 instructions). `loadStep++` behind registTexture() gets $v0, needs $v1 (3 places); the same in load_RealTimeTexture_2.
   Excluded: `+= 1`, `= 1`, default first, a result variable, break in place of return 0.
   Next idea: $v0 is taken there, as if registTexture() returned a value: try `int registTexture()` in cIdStrManager.h. */
int cGallery::load_RealTimeTexture(u32 fileNo, u32 polyId, u32 no, int priority)
{
    switch (loadStep) {
    case 0:
        loadManager.init();
        loadManager.registTexture(fileNo, no, priority);
        loadStep++;
    case 1:
        loadManager.loading();
        if (loadManager.isLoadEnd(no) == 1) {
            stagePoly = loadId.getPolyDataID(polyId)->poly;
            loadStep = 0;
            return 1;
        }
        return 0;
    }
    return 0;
}
