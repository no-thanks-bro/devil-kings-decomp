/* 89.3%, same number of instructions. The place in WS_type09_ItemUVData: the game makes kind % 4 * 2 once in $v1 and copies it
   (sll v1,v0,1; daddu v0,v1), here one sll stays in $v0; the first row that differs is before it: no / 4 * 4 of ws_ItemTexData goes to $v1, here to $v0.
   Excluded: a local for kind % 4 in every type, & 3, u and v in locals, no as int / s16 / u16.
   Next: a local for no / 4, the table row as a pointer; lreg.py and permute.py have not run. */
/* A picture in the list of the items, dark for one that the player does not have. */
void cWeaponSelect::ss_w_prog_type09(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    VEC rgba;
    f32 w, h;
    s16 no;
    u8 cell;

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
        /* fall through */
    case 1:
        if (wk->request) {
            wk->request = 0;
            ss_w_get_UV(wk, uv);
            h = uv[3] - uv[1];
            w = uv[2] - uv[0];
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
                no = wk->kind + itemTop;
                texNo = ws_ItemTexData[no / 4];
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                cell = wk->kind % 4;
                uv[0] = WS_type09_ItemUVData[cell][0] * w;
                uv[1] = WS_type09_ItemUVData[cell][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                if (Game.data.itemLevel[no] == 0) {
                    rgba = wk->rgba;
                    for (int i = 0; i < 3; i++)
                        rgba[i] = 0.0f;
                    rgba[3] = 32.0f;
                    poly4FT[wk->polyNo]->SetRgba(rgba);
                } else {
                    poly4FT[wk->polyNo]->SetRgba(wk->rgba);
                }
                break;
            }
        }
        break;
    }
}
