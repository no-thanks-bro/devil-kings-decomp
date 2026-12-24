/* 94.74%: only the first three stores. The constant 6 (groupNum, pieceNum) gets $a1 and 2 (layerNum) $v0, the game has 6 in $v0 and 2 in $a1,
   and stores pieceNum, groupNum, layerNum in this order; ours stores layerNum between the two.
   Excluded: every order of the three statements, chains (a = b = 6), locals for the numbers, switch or a u8 local for the room,
   if/else, 5 minutes of permute.py.
   Next idea: something that keeps the scheduler from moving layerNum up (a statement or a block between them). */
/* cGame::get_room() */
enum
{
    ROOM_FEW_SPARKS = 13
};

#define SCREEN_X (512.0f / 640.0f) /* the picture of the GS against the 640 dots of the television */

void cEFF_PAR::fire_init()
{
    pieceNum = 6;
    groupNum = 6;
    layerNum = 2;
    if (Game.get_room() == ROOM_FEW_SPARKS) {
        groupNum = 4;
        pieceNum = 3;
    }
    for (int i = 0; i < layerNum; i++) {
        for (int j = 0; j < groupNum; j++) {
            for (int k = 0; k < pieceNum; k++) {
                wk.fire[j][k][i].flag = 0;
                wk.fire[j][k][i].spd[0] = data->spd[0];
                wk.fire[j][k][i].spd[1] = data->spd[1];
                wk.fire[j][k][i].spd[2] = data->spd[2];
                wk.fire[j][k][i].spd[0] += data->spdRand[0] * Rand_set_sp1_1();
                wk.fire[j][k][i].spd[1] += data->spdRand[1] * Rand_set_sp1_1();
                wk.fire[j][k][i].spd[2] += data->spdRand[2] * Rand_set_sp1_1();
            }
        }
    }
    parFlag |= PAR_READY;
    field_0x2f60[0] = 0;
    field_0x2f60[1] = 0;
    field_0x2f60[2] = 0;
    init_spd();
    scale *= SCREEN_X;
    splashNo = 0;
    field_0x2f80 = 0;
}
