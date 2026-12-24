/* 96.44%, registers only: the two loop addresses kept on the stack (difficultyRate[0].atkPower and .atkFreq) have each
   other's place, and the address of .hp is computed one instruction later in the game.
   Excluded: u8 / u16 / int / u32 for level and freq, operands turned round, *= against = *, the counter outside of the loop,
   inline helpers for the product and for the limit, permute.py for 5 minutes.
   Next idea: `u32 level` used as [(s8)level] gives 98.22% with every register right, only one sra instead of a nop is wrong: a
   conversion of level before the loop that leaves no instruction behind. */
void cEmCtrl::em_param_load()
{
    EM_PARAM_FILE *data = (EM_PARAM_FILE *)FileReadAlloc(FILE_EM_PARAM, cMemory::HEAP_DEFAULT, NULL);

    memcpy(emExt, data->emExt, sizeof(emExt));
    memcpy(difficultyRate, data->difficultyRate, sizeof(difficultyRate));
    u32 level = Game.data.player[Game.selectPlayerNo].warNum[Game.mode];
    if (level > 9)
        level = 8;
    for (int i = 0; i < EM_TYPE_NUM; i++) {
        emExt[i].hp = emExt[i].hp * difficultyRate[Game.GetRealDifficulty()].hp[level];
        emExt[i].atkPower *= difficultyRate[Game.GetRealDifficulty()].atkPower[level];
        u32 freq = (u32)(emExt[i].atkFreq * difficultyRate[Game.GetRealDifficulty()].atkFreq[level]);
        if (freq < 10)
            emExt[i].atkFreq = freq;
        else
            emExt[i].atkFreq = 10;
    }
    if (Game.GetRealDifficulty() == 2)
        emExt[EM_TYPE_24].hp = (u32)(emExt[EM_TYPE_24].hp * 1.5f);
    Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1862);
}
