/* SetupItemStatus__11cRoomResult, first draft, 48.62%: ours 215, original 218  [flow] +bnel x4 +bnez -beql x4 -b x3; 36 blocks, the original 41.
   Next: the order of the cases: item first, then weapon; jumps to the common `SAME` test are shared (3 instructions too few). */
/* Gives him the treasures and finds out what each one is worth. */
void cRoomResult::SetupItemStatus()
{
    u8 itemBox[ITEM_MAX];         /* the box with the best one of this battle */
    u8 weaponBox[PL_WEAPON_MAX];
    s16 i;
    u8 no;

    memset(itemBox, 0xFF, sizeof(itemBox));
    memset(weaponBox, 0xFF, sizeof(weaponBox));
    for (i = 0; i < ITEM_MAX; i++)
        oldItemLevel[i] = Game.data.itemLevel[i];
    for (i = 0; i < PL_WEAPON_MAX; i++)
        oldWeaponLevel[i] = Game.data.player[Game.selectPlayerNo].weaponLevel[i];
    for (i = 0; i < allBoxNum; i++) {
        no = tresure[i].no;
        switch (tresure[i].kind) {
        case TRESURE_ITEM:
            if (Game.data.itemLevel[no] == 0) {
                Game.data.itemLevel[no] = tresure[i].level;
                tresureState[i] = TRESURE_NEW;
                Game.itemNew[no] = 1;
                if (itemBox[no] != 0xFF)
                    tresureState[itemBox[no]] = TRESURE_LOWER;
                itemBox[no] = i;
                Game.data.itemLevel[no] = tresure[i].level;
            } else if (Game.data.itemLevel[no] < tresure[i].level) {
                if (oldItemLevel[no] == 0)
                    tresureState[i] = TRESURE_NEW;
                else
                    tresureState[i] = TRESURE_LEVEL_UP;
                if (itemBox[no] != 0xFF)
                    tresureState[itemBox[no]] = TRESURE_LOWER;
                itemBox[no] = i;
                Game.data.itemLevel[no] = tresure[i].level;
            } else if (Game.data.itemLevel[no] > tresure[i].level) {
                tresureState[i] = TRESURE_LOWER;
            } else if (Game.data.itemLevel[no] == tresure[i].level) {
                tresureState[i] = TRESURE_SAME;
            }
            break;
        case TRESURE_WEAPON:
            if (Game.data.player[Game.selectPlayerNo].weaponLevel[no] == 0) {
                Game.data.player[Game.selectPlayerNo].weaponLevel[no] = tresure[i].level;
                tresureState[i] = TRESURE_NEW;
                Game.itemNew[no] = 1;
                if (weaponBox[no] != 0xFF)
                    tresureState[weaponBox[no]] = TRESURE_LOWER;
                weaponBox[no] = i;
                Game.data.player[Game.selectPlayerNo].weaponLevel[no] = tresure[i].level;
            } else if (Game.data.player[Game.selectPlayerNo].weaponLevel[no] < tresure[i].level) {
                if (oldWeaponLevel[no] == 0)
                    tresureState[i] = TRESURE_NEW;
                else
                    tresureState[i] = TRESURE_LEVEL_UP;
                if (weaponBox[no] != 0xFF)
                    tresureState[weaponBox[no]] = TRESURE_LOWER;
                weaponBox[no] = i;
                Game.data.player[Game.selectPlayerNo].weaponLevel[no] = tresure[i].level;
            } else if (Game.data.player[Game.selectPlayerNo].weaponLevel[no] > tresure[i].level) {
                tresureState[i] = TRESURE_LOWER;
            } else if (Game.data.player[Game.selectPlayerNo].weaponLevel[no] == tresure[i].level) {
                tresureState[i] = TRESURE_SAME;
            }
            break;
        }
    }
}
