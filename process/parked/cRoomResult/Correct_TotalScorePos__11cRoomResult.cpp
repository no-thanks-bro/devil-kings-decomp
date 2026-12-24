/* Correct_TotalScorePos__11cRoomResult, first draft, 58.62%: ours 55, original 58  [flow] +bnel -bnez; 8 blocks, the original 7.
   Next: the counter of the loop is an s16, and so is the number of figures (`lh`): `s16 figures = 0; for (s16 i = 0; ...)`; set figures behind the conversion. */
/* The words around the sum make room for its figures. */
void cRoomResult::Correct_TotalScorePos()
{
    u32 value = addExp;
    int figures = 0;
    f32 w;

    for (int i = 0; i < 9; i++) {
        if (value >= FigureSearchData[i].value) {
            figures = FigureSearchData[i].figures;
            break;
        }
    }
    w = figures * (24.0f * 0.6f);
    work[WORK_TOTAL_PLUS].pos.x -= w;
    work[WORK_TOTAL].speed.x = -w;
    work[WORK_TOTAL + 1].speed.x = -(w + 10.0f);
}
