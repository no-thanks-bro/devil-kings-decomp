#ifndef CCAMERA_H
#define CCAMERA_H

#include <new>
#include "vec.h"

class cCamera
{
public:
    int IsEvCamPlaying();
    int CheckViewVolumeXZEm(f32 *pos, f32 size, u8 kind);
    void ReqEventCamera(u8 *data);
    void InterpolationDefaultCamera(int time);
    void ResetCameraPosByFastForwarding(int time);
    f32 *get_pos() { return pos; }
    f32 (*get_worldScreen())[4] { return worldScreen; }
    f32 *get_dir() { return dir; }

    u8 field_0x000[0x130];
    MTX worldScreen;     /* 0x130: from the world to the screen */
    u8 field_0x170[0x90];
    int reverseY;        /* 0x200: GUESS: the options set both the same */
    int reverseX;        /* 0x204 */
    u8 field_0x208[0x418];
    VEC target;          /* 0x620: where it looks */
    u8 field_0x630[0x10];
    VEC pos;             /* 0x640 */
    u8 field_0x650[0x84];
    f32 stickAngle;      /* 0x6D4: GUESS: taken from the direction of the stick */
    u8 field_0x6d8[0xC8];
    VEC dir;             /* 0x7A0: GUESS: the direction in which it looks */
};

extern cCamera CamWork;

#endif
