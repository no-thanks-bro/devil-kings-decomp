//@ loadingDispRelease__5cGame
#include "sample.h"

class cGame
{
public:
    void loadingDispRelease();

    u8 field_0x0000[0x7280];
    cIdObject *loadingObj; /* 0x7280 */
};

void cGame::loadingDispRelease()
{
    Flg_off(Sys.flag, 9);
    Flg_off(Sys.stopFlag, 24);
    grIdDrawManager->ReturnIdObject(loadingObj);
}
