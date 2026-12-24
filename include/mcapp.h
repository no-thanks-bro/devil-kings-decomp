/* What the game's memory card menu has in C; it lies in the module ID. */
#ifndef MCAPP_H
#define MCAPP_H

#include "types.h"

/* Why the menu is open (MC_access_type) */
enum {
    MC_ACCESS_OPTION_LOAD = 5 /* GUESS: the load of the options menu */
};

typedef struct APP_WORK {
    void (*exec)(void); /* 0x00 */
    u8 field_0x04[0xC];
    int cursor; /* 0x10: of a question: 0 = yes, 1 = no */
} APP_WORK;

#ifdef __cplusplus
extern "C" {
#endif
extern APP_WORK appWork;
extern int menu_cursor; /* the same as it is shown */
extern int MC_access_type;
#ifdef __cplusplus
}
#endif

#endif
