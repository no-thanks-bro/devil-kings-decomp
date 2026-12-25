#ifndef STAGEGRID_H
#define STAGEGRID_H

/* The grid of a stage. The ground, the scenery, its hit data, the effects, the generators and the characters are
   all found by the number of their cell: z * BLOCK_LINE_NUM + x. */

/* The side length of a cell. */
#define BLOCK_SIZE 200.0f

enum
{
    BLOCK_LINE_NUM = 60, /* cells in one row */
    BLOCK_NUM = BLOCK_LINE_NUM * BLOCK_LINE_NUM,
    DRAW_BLOCK_MAX = 27  /* cells near the camera that are drawn */
};

#endif
