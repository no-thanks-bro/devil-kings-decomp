//@ sude_end_check__5cPl08
#include "sample.h"

class cPl
{
public:
    u8 field_0x000[0x555];
    u8 step;    /* 0x555 */
    u8 subStep; /* 0x556 */
    u8 field_0x557[0x6FC - 0x557];
    void *uma; /* 0x6FC */
    u8 field_0x700[0x7B8 - 0x700];
    u32 flag; /* 0x7B8 */
};

class cPlWep
{
public:
    u8 field_0x000[0x64D];
    u8 hide; /* 0x64D */
};

class cPl08 : public cPl
{
public:
    void sude_end_check();

    u8 field_0x7BC[0xC84 - 0x7BC];
    cPlWep *wep; /* 0xC84 */
    u8 field_0xC88[0x16F3 - 0xC88];
    u8 bareHand;       /* 0x16F3 */
    int bareHandCount; /* 0x16F4 */
};

void cPl08::sude_end_check()
{
    wep->hide = 1;
    if (bareHand && --bareHandCount == 0) {
        bareHandCount = 1;
        if (step < 5 || step == 10 || step == 15 || step == 16) {
            bareHandCount = 0;
            step = 20;
            subStep = 0;
        }
    }
}
