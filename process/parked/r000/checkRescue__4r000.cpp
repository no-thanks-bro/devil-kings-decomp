/* 99.02%, 205 instructions, the original 204: one `daddu $v0, $a0` too many in front of the `bnel` after isMsgPlay.
   Stuck: loop.c. The original takes the 1 of isMsgPlay out of the last loop (`$fp`) and leaves the low half of &Game and
   0x1F3 inside. With the plain MSG_BEGUN(499) (77.94%) our loop has a few instructions less at that moment, so &Game and
   the unit's number move out and the 1 stays. The variable `play` makes the loop long enough, but its copy remains.
   Excluded: int/u8/s16/u16/bool for i, play and call; continue, nested ifs, both arms written out, == 1 / != 0, locals for unit,
   flag and cockpit, ten forms of the inline isMsgPlay (the others break r00c, r00f, r003), 5 minutes of permute.py.
   Also excluded: MSG_BEGUN as an inline function (int, bool, the opposite test), `? 1 : 0`, `play` from the call itself (66 to 78%), `play = 0; if (..) play = 1;` (93.7%).
   Next idea: something in the body that costs instructions before loop.c and none after it (another inline for the flags or units). */
/* With each of its three flags some friends may come, three times out of four. */
void r000::checkRescue()
{
    int call = 0;

    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_0)) {
        for (u32 i = 0; i < 2; i++) {
            if (GameRnd() % 100 < 75) {
                Flg_on(Sys.roomFlag, FLAG_RESCUE_UNIT + i);
                call = 1;
            }
        }
        Flg_off(Sys.roomFlag, FLAG_RESCUE_0);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_1)) {
        for (u32 i = 0; i < 2; i++) {
            if (GameRnd() % 100 < 75) {
                Flg_on(Sys.roomFlag, FLAG_RESCUE_UNIT + 2 + i);
                call = 1;
            }
        }
        Flg_off(Sys.roomFlag, FLAG_RESCUE_1);
    }
    if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_2)) {
        for (u32 i = 0; i < 4; i++) {
            if (GameRnd() % 100 < 75) {
                Flg_on(Sys.roomFlag, FLAG_RESCUE_UNIT + 4 + i);
                call = 1;
            }
        }
        Flg_off(Sys.roomFlag, FLAG_RESCUE_2);
    }
    if (call && !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU))
        call_EngunToutyaku();
    for (u32 i = 0; i < UNIT_RESCUE_NUM; i++) {
        if (Flg_ck(Sys.roomFlag, FLAG_RESCUE_UNIT + i)) {
            int play;

            if (!Game.get_pRoom()->get_pCockpit()->isMsgPlay(MSG_ENGUN_TOUTYAKU))
                play = 0;
            else
                play = 1;
            if (play || !Game.get_pRoom()->get_pCockpit()->isMsgStacked(MSG_ENGUN_TOUTYAKU)) {
                pEmGroupInfo->unitDispSet(UNIT_RESCUE + i, 1);
                pEmGroupInfo->unitNaviMapDispSet(UNIT_RESCUE + i, 1, 1);
                Flg_off(Sys.roomFlag, FLAG_RESCUE_UNIT + i);
                Flg_on(Sys.roomFlag, FLAG_RESCUE_ARRIVED + i);
            }
        }
    }
}
