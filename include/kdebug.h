#ifndef KDEBUG_H
#define KDEBUG_H

/* GUESS: only the size is known, nothing uses it. */
struct KDEBUG
{
    int field_0x00[2]; /* 0x00: not used */
};

extern KDEBUG kdeb;
extern KDEBUG *g_rkdeb;

void KDB_Init();
void KDB_Move();

#endif
