/* 84%: the loop optimizer takes one address too many out of the loop ("not loaded" here; with bankData[i] written out it is
   Filename), so no saved register is left for the format string: the game has it in $s3 over the call of ftoa().
   Without kb(), Debug.ftoa() written out, it takes the whole address of Debug out as well (70%).
   Excluded: order and place of i and total, u32 or f32 in kb(), more parameters of kb(), a pointer to the bank,
   inline functions for the state (its address becomes a pointer that counts on). Next idea: something more in the loop that leaves
   no code (the more instructions in the loop, the fewer addresses are taken out). */
static inline char *kb(f32 size)
{
    return Debug.ftoa(size / 1024.0f, "0", 8, 2);
}

static inline const char *getBankFileName(u32 fileNo)
{
    return fileNo != cSndSE::FILE_NONE ? Filename[fileNo] : "not loaded";
}

void cSndSE::dispBankLoadInfo()
{
    f32 total = 0.0f;

    scePrintf("SEデータ読込み状況\n");
    for (u32 i = 0; i < BANK_NUM; i++) {
        scePrintf("Bank[%02d][%sKB][%s][%s]\n", i, kb(spuMap.bankSize[i]), getBankFileName(get_bankData(i)->bdFileNo),
                  bankData[i].isLoaded == 1 ? "load OK" : "load NG");
        total += spuMap.bankSize[i];
    }
    scePrintf("total[%sKB]\n", kb(total));
}
