#ifndef CFILTER_H
#define CFILTER_H

/* Effects over the whole picture. */
class cFILTER
{
public:
    void init_loop();
    void main();
    void BlurEffEnd();
};

extern cFILTER filter_sys;

#endif
