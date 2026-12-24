/* check_LockProfile__8cGallerySc: 81.36% (50 of 59 instructions). The game keeps the two calls of case 9 apart from the common call at the end,
   and `return 0` of the default stands in front of that call.
   Next idea: case 9 as `if (Gallery_CheckClearStage(15)) return 1; return Gallery_CheckClearStage(10) != 0;`, not compiled yet. */
int cGallery::check_LockProfile(s8 no)
{
    int stage;

    switch (no) {
    case 21:
        return CheckClearEveryone();
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 12:
    case 14:
        return CheckClearPL(get_VoiceId(no));
    case 11:
        stage = 5;
        break;
    case 13:
    case 15:
        stage = 13;
        break;
    case 16:
        stage = 2;
        break;
    case 17:
        stage = 4;
        break;
    case 18:
        stage = 6;
        break;
    case 19:
        stage = 7;
        break;
    case 20:
        stage = 12;
        break;
    case 9:
        stage = 15 || Gallery_CheckClearStage(10);
        break;
    default:
        return 0;
    }
    return Gallery_CheckClearStage(stage);
}
