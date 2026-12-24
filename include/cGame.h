#ifndef CGAME_H
#define CGAME_H

#include "cRoom.h"

/* The whole game: which part of it runs, and the player's data. */
class cGame
{
public:
    cRoom *get_pRoom();
    void ResetIDWork();
    void RecordMovieGalleryData(u32 fileNo);
    void RecordMusicGalleryData(u32 no);
    u16 get_roomNo() { return roomNo; }

    u8 field_0x0000[0x46E8];
    u32 clearStage[26];  /* 0x46E8: a bit for each stage that was won */
    u8 field_0x4750[0x2B18];
    u16 roomNo;          /* 0x7268 */
};

extern cGame Game;

#endif
