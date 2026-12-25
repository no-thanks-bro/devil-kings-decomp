#ifndef KDEBUG_H
#define KDEBUG_H

/* GUESS: only the size is known, nothing uses it. */
struct KDEBUG
{
    int field_0x00;
    int field_0x04;
};

extern KDEBUG kdeb;     /* 0x62F4C8 */
extern KDEBUG *g_rkdeb; /* 0x2B9A90 */

void KDB_Init();
void KDB_Move();

#endif
