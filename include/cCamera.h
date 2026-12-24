#ifndef CCAMERA_H
#define CCAMERA_H

#include "types.h"

class cCamera
{
public:
    int IsEvCamPlaying();
    void ReqEventCamera(u8 *data);
    void InterpolationDefaultCamera(int time);
    void ResetCameraPosByFastForwarding(int time);
};

extern cCamera CamWork;

#endif
