/* What the memory card menu (cMemoryCard.cpp, in the module ID) shares with mc.c. */
#ifndef MCAPP_H
#define MCAPP_H

#include "types.h"

/* The reason why the menu is open (MC_access_type), see cMemoryCard::MODE */
enum
{
    MC_ACCESS_AUTO_LOAD = 5 /* at the start of the game */
};

typedef struct APP_WORK
{
    void (*exec)(void); /* 0x00: called every frame, 0 = none */
    void *buf;          /* 0x04: memory for the save file */
    int field_0x08;     /* 0x08: only set to 0 */
    int step;           /* 0x0C: state of exec */
    int cursor;         /* 0x10: cursor of a question: 0 = yes, 1 = no */
    int port;           /* 0x14 */
    int data_no;        /* 0x18 */
    int status;         /* 0x1C: mcGetStatus() */
    int status_old;     /* 0x20: in the previous frame */
    int field_0x24;     /* 0x24: only set to 0 */
} APP_WORK;

#ifdef __cplusplus
extern "C" {
#endif
#ifndef __cplusplus /* the menu defines them itself, together with its other variables */
extern APP_WORK appWork;
extern int menu_cursor[2]; /* the cursor of the menu: current and displayed position */
#endif
extern int MC_access_type;
void appInitialize(void);
void appExecute(void);
#ifdef __cplusplus
}
#endif

#endif
