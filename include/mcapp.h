/* What the game's memory card menu has in C; it lies in the module ID. */
#ifndef MCAPP_H
#define MCAPP_H

#include "types.h"

/* Why the menu is open (MC_access_type), see cMemoryCard::MODE */
enum
{
    MC_ACCESS_AUTO_LOAD = 5 /* when the game is started */
};

typedef struct APP_WORK
{
    void (*exec)(void); /* 0x00: runs in each frame, 0 = nothing */
    void *buf;          /* 0x04: memory for the save file */
    int field_0x08;     /* 0x08: only set to 0 */
    int step;           /* 0x0C: of exec */
    int cursor;         /* 0x10: of a question: 0 = yes, 1 = no */
    int port;           /* 0x14 */
    int data_no;        /* 0x18 */
    int status;         /* 0x1C: mcGetStatus() */
    int status_old;     /* 0x20: in the last frame */
    int field_0x24;     /* 0x24: only set to 0 */
} APP_WORK;

#ifdef __cplusplus
extern "C" {
#endif
#ifndef __cplusplus /* the menu defines them itself, among its other variables */
extern APP_WORK appWork;
extern int menu_cursor[2]; /* the same: now, and as it is shown */
#endif
extern int MC_access_type;
void appInitialize(void);
void appExecute(void);
#ifdef __cplusplus
}
#endif

#endif
