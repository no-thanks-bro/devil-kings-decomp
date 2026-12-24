//@ ck_ck3_exp__7cPlCtrl
#include "sample.h"

class cPlCtrl
{
public:
    struct COMBO_EXP
    {
        u8 field_0x00[3];
        u8 open; /* 0x03 */
        u32 exp; /* 0x04 */
    };
    int ckPlEquipBit(u32 itemNo);
    int ck_ck3_exp();

    u8 field_0x00[0x88];
    COMBO_EXP comboExp[3]; /* 0x88 */
};
extern cPlCtrl PlCtrl;

struct EXP_ITEM
{
    u32 itemNo;
    u32 exp;
};

int cPlCtrl::ck_ck3_exp()
{
    EXP_ITEM item[1] = {{41, 30000}};
    for (u16 i = 0; i < 1; i++) {
        if (PlCtrl.ckPlEquipBit(item[i].itemNo)) {
            for (u16 j = 0; j < 3; j++) {
                if (j == 1)
                    comboExp[j].exp = item[i].exp;
                else
                    comboExp[j].exp = 0;
                comboExp[j].open = 1;
            }
            return 1;
        }
    }
    return 0;
}
