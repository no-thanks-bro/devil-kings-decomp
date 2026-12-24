#ifndef CCOCKPIT_H
#define CCOCKPIT_H

#include "types.h"

/* What is drawn over the picture of the game: gauges, map, messages. */
class cCockpit
{
public:
    int sendMsg(u16 no, u16 unitNo, u16 time);
};

#endif
