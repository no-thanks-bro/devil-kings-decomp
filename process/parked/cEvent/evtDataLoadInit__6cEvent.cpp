/* 87.5%, order only: "moveState = 0" must fill the slot of jr $ra, the scheduler puts it behind the store of cameraNo.
   Excluded: every place of that statement, 60 random orders of all statements. Next: a statement that is another type (volatile, a chain a = b = 0). */
void cEvent::evtDataLoadInit()
{
    channel = cADX::CHANNEL_NUM;
    cameraNo = CAMERA_NONE;
    streamWait = 0;
    ending = 0;
    loadErrorCnt = 0;
    loadSubId = 0;
    loadSubState = 0;
    camLoadState = 0;
    camLoadId = 0;
    loadState = 0;
    loadId = 0;
    loadCnt = 0;
    field_0x92c = 0;
    motFileNum = 0;
    useCockpit = 0;
    useDoor = 0;
    useCinemaScope = 0;
    endState = 0;
    field_0x954 = 0;
    moveState = 0;
}
