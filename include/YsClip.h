#ifndef YSCLIP_H
#define YSCLIP_H

#include "types.h"

/* Returns whether the point is on the screen. */
int YsClipCkPoint(const f32 *pos);
/* Returns the rotation of dir around the y axis. */
f32 getWorldDirY(f32 *dir);
f32 getWorldDirY2(f32 *from, f32 *to);

#endif
