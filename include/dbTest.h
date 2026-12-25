#ifndef DBTEST_H
#define DBTEST_H

#include "types.h"

/* The base class of the developers' menus. x and y are screen positions, size is the text size. */
class dbTest
{
public:
    void db_back_poly(int x, int y, int h, int w, u32 color); /* a filled rectangle */
    void db_back_line(int x, int y, int h, int w, u32 color); /* the frame around it */
};

#endif
