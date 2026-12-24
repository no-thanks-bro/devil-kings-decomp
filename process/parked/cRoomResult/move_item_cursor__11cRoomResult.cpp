/* move_item_cursor__11cRoomResult, first draft, 39.13%: ours 137, original 138  [flow] -b; 36 blocks, the original 37.
   Next: one jump too few: the four directions share `return old != cursor[0];` behind the switch. */
/* Moves the cursor to the next box that is there; 1 = it has moved */
int cRoomResult::move_item_cursor()
{
    int button = PickupPadData();
    int old;
    s16 line;
    s16 i;

    if (button == 0)
        return 0;
    old = cursor[0];
    line = old / TRESURE_LINE;
    switch (button) {
    case SCE_PADLup:
        for (i = 0; i < 5; i++) {
            cursor[0] -= TRESURE_LINE;
            if (cursor[0] < 0)
                cursor[0] += TRESURE_MAX;
            if (tresureUse[cursor[0]])
                break;
        }
        return old != cursor[0];
    case SCE_PADLdown:
        for (i = 0; i < 5; i++) {
            cursor[0] += TRESURE_LINE;
            if (cursor[0] >= TRESURE_MAX)
                cursor[0] -= TRESURE_MAX;
            if (tresureUse[cursor[0]])
                break;
        }
        return old != cursor[0];
    case SCE_PADLleft:
        for (i = 0; i < 6; i++) {
            cursor[0]--;
            if (cursor[0] < TC_side_L_data[line])
                cursor[0] += TRESURE_LINE;
            if (tresureUse[cursor[0]])
                break;
        }
        return old != cursor[0];
    case SCE_PADLright:
        for (i = 0; i < 6; i++) {
            cursor[0]++;
            if (cursor[0] > TC_side_R_data[line])
                cursor[0] -= TRESURE_LINE;
            if (tresureUse[cursor[0]])
                break;
        }
        return old != cursor[0];
    }
    return 0;
}
