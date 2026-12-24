/* 97.9%. $s0 and $ra are loaded behind the store of loopNum, ours moves them in front of it. Next idea: another end of the function. */
void cDebug::autoLoopStageExitProc()
{
    char message[DEBUG_TEXT_SIZE];

    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "自動ステージ抜け入り[%d]回目\n", loopNum);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "PL[%d]:WEP[%d]:ST[0x%x]:DIF[%d]終了。ステージreleaseへ。\n", playerNo, weaponNo, stageNo, difficulty);
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "//////////////////////////////////////////////////\n");
    autoLoopLog(message);
    sceSnprintf(message, DEBUG_TEXT_SIZE - 1, "\n");
    autoLoopLog(message);

    if (Flg_ck(Sys.debugFlag, DBG_AUTO_LOOP_EZ)) {
        stageNo++;
        if (stageNo >= LOOP_STAGE_NUM) {
            playerNo++;
            autoLoopCharaChk();
            stageNo = 0;
        }
    } else {
        difficulty++;
        if (difficulty >= LOOP_DIFFICULTY_NUM) {
            stageNo++;
            if (stageNo >= LOOP_STAGE_NUM) {
                weaponNo++;
                if (weaponNo >= LOOP_WEAPON_NUM) {
                    playerNo++;
                    autoLoopCharaChk();
                    weaponNo = 0;
                }
                stageNo = 0;
            }
            difficulty = 0;
        }
    }
    loopNum++;
}
