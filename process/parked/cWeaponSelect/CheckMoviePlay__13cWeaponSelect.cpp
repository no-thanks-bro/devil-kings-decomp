/* 93.0%, 43 instructions as in the game. Stuck: the way with battleNum != 0 stands first in the game (beqz; andi; b; sw), ours is bnel with the andi at the end.
   Excluded: both orders of the if, one variable for the result, return of the assignment, the type of anime; permute.py (4 minutes) finds nothing.
   Next: the return type int with a cast (needs the header too). */
/* The movies in front of the battle: the opening of the character before his first one, and that of the stage. */
u8 cWeaponSelect::CheckMoviePlay()
{
    int anime;

    movieFileNo = 0;
    movieFileNo2 = 0;
    if (Game.gameMode == cGame::GAME_MODE_FREE)
        return 0;
    anime = CheckAnimePlay();
    if (Game.data.player[Game.selectPlayerNo].battleNum[Game.mode]) {
        movieFileNo = anime;
        return anime;
    }
    movieFileNo = ws_opening_movie_data[Game.selectPlayerNo];
    movieFileNo2 = anime;
    return 1;
}
