/* 94.74%: only the first three stores. The constant 6 (groupNum, pieceNum) gets $a1 and 2 (layerNum) $v0, the game has 6 in $v0 and 2 in $a1,
   and stores pieceNum, groupNum, layerNum in this order.
   Why (.sched, .lreg): the first scheduling takes a store first when its value dies there. So layerNum = 2 moves up and is dealt out before the 6.
   In the game it stays the last store. Proof: with the three stores through a volatile pointer the order and the 6 in $v0 are the game's (the pointer costs a register).
   The members are not volatile: fire_main_move and fire_draw_sprite then no longer match, and ame_init knows the value of layerNum in its loop.
   Excluded: every order of the three statements, chains (a = b = 6), locals of every type for the numbers, setters (by value and by reference), one variable for 6 and 2
   (95.6%, but both in $v0), do { } while (0) at eight places (two nop more), switch or a u8 local for the room, permute.py.
   Next idea: what still uses the 2 behind its store and leaves no code. */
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
