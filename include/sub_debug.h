#ifndef SUB_DEBUG_H
#define SUB_DEBUG_H

#include "types.h"

/* Files on the developers' PC; -1 = failed */
int Load_file(const char *name, u8 *data);
/* Rounded up to whole sectors. */
int Check_file_size(const char *name);
int Save_file(const char *name, u8 *data, u32 size);
bool Delete_file(const char *name);
bool Check_file_exist(const char *name);

/* What the two controllers send, as text on the screen. */
void Disp_keypad(u32 x, u32 y);
void Disp_mem(u32 *data, u32 lines);

#endif
