#ifndef CCOMBOREWARDCTRL_H
#define CCOMBOREWARDCTRL_H

#include "types.h"

/* The items that lie on the ground after many blows in a row. */
class cComboRewardCtrl
{
public:
    void set_NewItem(u8 no, f32 *pos, u8 a);
};

extern cComboRewardCtrl ComboRewardCtrl;

#endif
