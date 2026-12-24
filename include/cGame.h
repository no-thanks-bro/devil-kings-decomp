#ifndef CGAME_H
#define CGAME_H

#include "cRoom.h"

/* The whole game: which part of it runs, and the player's data. */
class cGame
{
public:
    cRoom *get_pRoom();
    void RecordMovieGalleryData(u32 fileNo);
};

extern cGame Game;

#endif
