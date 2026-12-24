#ifndef DBTEST_H
#define DBTEST_H

#include "types.h"

/* What the developers' menus stand on. x and y are places on the screen, the size is that of the text. */
class dbTest
{
public:
    void db_back_poly(int x, int y, int h, int w, u32 color); /* a filled field */
    void db_back_line(int x, int y, int h, int w, u32 color); /* the frame around it */
};

#endif
