/* 92.1%. All matches but the end: the game has the four statements of "no item" only once, in case SS_OFF, and jumps back to it.
   Here they stay at the end (item != ITEM_EMPTY first) or case SS_OFF jumps forward to them (item == ITEM_EMPTY first, 60.6%).
   Excluded: return in place of break in one or both. ss_w_prog_type10 of cMissionAccomplishment and cRoomResult may hang on the same thing.
   Next: case SS_ITEM_SET before case SS_OFF with a fall through; permute.py has not run. */
/* One of the items that the character has on. */
void cWeaponSelect::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 item;

    switch (wk->step) {
    case 0:
        if (wk->action == SS_OFF)
            break;
        if (--wk->timer > 0)
            break;
        wk->step++;
        wk->request = 1;
        wk->disp = 1;
        wk->action = SS_ITEM_SET;
        break;
    case 1:
        if (wk->request) {
            wk->request = 0;
            switch (wk->action) {
            case SS_ON:
                break;
            case SS_OFF:
                wk->step = 0;
                wk->disp = 0;
                wk->action = SS_OFF;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            case SS_ITEM_SET:
                wk->action = SS_OFF;
                item = Game.data.player[Game.selectPlayerNo].item[wk->kind];
                if (item != ITEM_EMPTY) {
                    texNo = ws_ItemTexData[item / 4];
                    item %= 4;
                    ss_w_get_UV(wk, uv);
                    h = uv[3] - uv[1];
                    w = uv[2] - uv[0];
                    uv[0] = WS_type10_ItemUVData[item][0] * w;
                    uv[1] = WS_type10_ItemUVData[item][1] * h;
                    uv[2] = uv[0] + w;
                    uv[3] = uv[1] + h;
                    ss_w_set_UV(wk, uv);
                    poly4FT[wk->polyNo]->SetVramInfo(texNo);
                    ss_w_DrawOn(wk->polyKind, wk->polyNo);
                } else {
                    wk->step = 0;
                    wk->disp = 0;
                    wk->action = SS_OFF;
                    ss_w_DrawOff(wk->polyKind, wk->polyNo);
                }
                break;
            }
        }
        break;
    }
}
