#ifndef PS2_H
#define PS2_H

#include "pad.h"

/* The console: its initialisation, and the controllers. */
class classPS2
{
public:
    virtual ~classPS2() {}
    void initialize();
    void execute();
    void terminate();

    classPAD_WORK pad; /* 0x000 */
};

extern classPS2 c_ps2;

#endif
