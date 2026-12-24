/* ss_w_prog_type10__22cMissionAccomplishmentP4SSWk, 688 bytes, 99.4%: one instruction stands elsewhere.
   The game has `andi s0,s0,3` (item % 4) in front of the arguments of ss_w_get_UV in the case SS_ITEM_SET, ours behind `daddu a1`.
   Its registers say: `u` and the number of the weapon are variables of the whole function (each used in both cases), the number of the
   item in $s0 is one variable that is set twice (item = wk->arg; item %= 4; then the andi stands right) and belongs to its block. With all three at
   once `no` is used in one case only and `sll v1,s0,1` becomes `sll s0,s0,1`. Excluded: order of the four statements, types of the
   numbers, one variable for all, `u` as the number of the weapon, `u` and `v` as in type07, the tables used directly; permute.py 6 minutes from both forms. Next: what else uses `no` in another case. Sister: cRoomResult has the same function. */
/* The picture of an item or a weapon. */
void cMissionAccomplishment::ss_w_prog_type10(SSWk *wk)
{
    static u32 texNo;
    VEC uv;
    f32 w, h;
    u8 no;
    u8 u;

    switch (wk->step) {
    case 0:
        if (wk->action != SS_OFF) {
            if (--wk->timer <= 0) {
                wk->step++;
                wk->request = 1;
                wk->disp = 1;
            }
        }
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
            case SS_ITEM_SET: {
                u8 col;

                wk->action = SS_OFF;
                no = wk->arg;
                col = no % 4;
                texNo = ma_ItemTexData[no / 4];
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                u = MA_type10_ItemUVData[col][0];
                uv[0] = u * w;
                uv[1] = MA_type10_ItemUVData[col][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                poly4FT[wk->polyNo]->SetVramInfo(texNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            }
            case SS_WEAPON_SET:
                wk->action = SS_OFF;
                no = wk->arg;
                ss_w_get_UV(wk, uv);
                h = uv[3] - uv[1];
                w = uv[2] - uv[0];
                u = MA_type10_WeaponUVData[no][0];
                uv[0] = u * w;
                uv[1] = MA_type10_WeaponUVData[no][1] * h;
                uv[2] = uv[0] + w;
                uv[3] = uv[1] + h;
                ss_w_set_UV(wk, uv);
                ss_w_update(wk->polyKind, wk->polyNo);
                ss_w_DrawOn(wk->polyKind, wk->polyNo);
                break;
            case SS_RELEASE:
                wk->use = 0;
                ss_w_Release(wk->polyKind, wk->polyNo);
                wk->disp = 0;
                ss_w_DrawOff(wk->polyKind, wk->polyNo);
                break;
            }
        }
        break;
    }
}
