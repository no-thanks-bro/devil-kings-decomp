//@ SetBlurParamCommon__7cFILTERiii ReqBlurEffSpread__7cFILTERiii ReqBlurEffRevSpread__7cFILTERiii
//@ ReqBlurEffRight__7cFILTERiii ReqBlurEffLeft__7cFILTERiii
#include "sample.h"

class cFILTER
{
public:
    void SetBlurDirType(int type);
    void SetBlurParamCommon(int time, int alpha, int size);
    void ReqBlurEffSpread(int time, int alpha, int size);
    void ReqBlurEffRevSpread(int time, int alpha, int size);
    void ReqBlurEffRight(int time, int alpha, int size);
    void ReqBlurEffLeft(int time, int alpha, int size);

    u8 field_0x00[0x28];
    int blurOn;  /* 0x28 */
    int blurReq; /* 0x2C */
    u8 field_0x30[0x24];
    int blurSize;  /* 0x54 */
    int blurAlpha; /* 0x58 */
    int blurTime;  /* 0x5C */
};

void cFILTER::SetBlurParamCommon(int time, int alpha, int size)
{
    blurAlpha = alpha;
    blurSize = size;
    blurTime = time;
}

void cFILTER::ReqBlurEffSpread(int time, int alpha, int size)
{
    blurOn = 1;
    blurReq = 1;
    SetBlurParamCommon(time, alpha, size);
    SetBlurDirType(2);
}

void cFILTER::ReqBlurEffRevSpread(int time, int alpha, int size)
{
    blurOn = 1;
    blurReq = 1;
    SetBlurParamCommon(time, alpha, size);
    SetBlurDirType(1);
}

void cFILTER::ReqBlurEffRight(int time, int alpha, int size)
{
    blurOn = 1;
    blurReq = 1;
    SetBlurParamCommon(time, alpha, size);
    SetBlurDirType(3);
}

void cFILTER::ReqBlurEffLeft(int time, int alpha, int size)
{
    blurOn = 1;
    blurReq = 1;
    SetBlurParamCommon(time, alpha, size);
    SetBlurDirType(4);
}
