/* The USB keyboard. */
#ifndef CKEYBORD_H
#define CKEYBORD_H

#include <new>
#include "types.h"

/* The keys without a character. KEYBD_DATA has an entry for each of them. */
enum KEYBORD_CODE
{
    KEYCODE_ENTER,
    KEYCODE_ESCAPE,
    KEYCODE_BACKSPACE,
    KEYCODE_DELETE,
    KEYCODE_SPACE,
    KEYCODE_TAB,
    KEYCODE_RIGHT,
    KEYCODE_LEFT,
    KEYCODE_DOWN,
    KEYCODE_UP,
    KEYCODE_F1,
    KEYCODE_F2,
    KEYCODE_F3,
    KEYCODE_F4,
    KEYCODE_F5,
    KEYCODE_F6,
    KEYCODE_F7,
    KEYCODE_F8,
    KEYCODE_F9,
    KEYCODE_F10,
    KEYCODE_F11,
    KEYCODE_F12,
    KEYCODE_MAX,
    KEYCODE_NONE = 0xff
};

enum { KEYBORD_KEY_MAX = 3 }; /* number of simultaneously held keys that are evaluated */

/* The state of a key that is used as a button. */
enum
{
    KEYJOY_ON = 1,      /* it is held */
    KEYJOY_TRG = 2,     /* pressed in this frame */
    KEYJOY_REP = 4,     /* repeats while it is held */
    KEYJOY_SLOWREP = 8  /* the same, at half the rate */
};

struct KEYBD_DATA
{
    bool alive;                      /* 0x00 */
    u8 location;                     /* 0x04 */
    u8 no;                           /* 0x05 */
    u8 status;                       /* 0x06 */
    u8 modifier;                     /* 0x07 */
    u8 key[KEYBORD_KEY_MAX];         /* 0x08 */
    s8 ascii[KEYBORD_KEY_MAX];       /* 0x0B */
    u8 keyJoy[KEYBORD_KEY_MAX];      /* 0x0E */
    u8 keyCount[KEYBORD_KEY_MAX];    /* 0x11 */
    bool keyRepeat[KEYBORD_KEY_MAX]; /* 0x14 */
    u8 codeJoy[KEYCODE_MAX];         /* 0x20 */
    u8 codeCount[KEYCODE_MAX];       /* 0x36 */
    bool codeRepeat[KEYCODE_MAX];    /* 0x4C */
};

class cKeyBord
{
public:
    void update(s8 *data, u32 no, u32 location);
    void code_joy_ck(u8 *joy, bool *repeat, u8 *count);

    static KEYBD_DATA keybd_data;
};

#endif
