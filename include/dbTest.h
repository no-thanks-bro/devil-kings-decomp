#ifndef DBTEST_H
#define DBTEST_H

#include "types.h"

/* The background and the frame for the texts of the developers' menus, to judge by the names; nothing calls them. */
class dbTest
{
public:
    void db_back_poly(int x, int y, int h, int w, u32 color); /* a filled rectangle */
    void db_back_line(int x, int y, int h, int w, u32 color); /* the frame around it */
};

#endif
