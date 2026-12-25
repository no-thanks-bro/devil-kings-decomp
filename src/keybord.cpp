/* The keys of the USB keyboard: characters, and buttons that repeat. */
#include "cKeyBord.h"
#include "eprintf.h"

/* Codes of the keys, as the keyboard sends them (USB HID usage numbers). */
enum
{
    USBKEY_ENTER = 0x28,
    USBKEY_ESCAPE = 0x29,
    USBKEY_BACKSPACE = 0x2a,
    USBKEY_TAB = 0x2b,
    USBKEY_SPACE = 0x2c,
    USBKEY_F1 = 0x3a,
    USBKEY_F2 = 0x3b,
    USBKEY_F3 = 0x3c,
    USBKEY_F4 = 0x3d,
    USBKEY_F5 = 0x3e,
    USBKEY_F6 = 0x3f,
    USBKEY_F7 = 0x40,
    USBKEY_F8 = 0x41,
    USBKEY_F9 = 0x42,
    USBKEY_F10 = 0x43,
    USBKEY_F11 = 0x44,
    USBKEY_F12 = 0x45,
    USBKEY_DELETE = 0x4c,
    USBKEY_RIGHT = 0x4f,
    USBKEY_LEFT = 0x50,
    USBKEY_DOWN = 0x51,
    USBKEY_UP = 0x52,
    USBKEY_PAD_ENTER = 0x58,
    USBKEY_PAD_2 = 0x5a,
    USBKEY_PAD_4 = 0x5c,
    USBKEY_PAD_6 = 0x5e,
    USBKEY_PAD_8 = 0x60,
    USBKEY_ASCII_MAX = 100
};

enum { USBKEY_MOD_SHIFT = 0x22 }; /* the left and the right one */
enum { REPEAT_WAIT = 10 };

/* The character of each key, without and with shift. */
static const u8 asciiTable[USBKEY_ASCII_MAX][2] = {
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 'a', 'A' }, { 'b', 'B' }, { 'c', 'C' }, { 'd', 'D' }, { 'e', 'E' }, { 'f', 'F' }, { 'g', 'G' },
    { 'h', 'H' }, { 'i', 'I' }, { 'j', 'J' }, { 'k', 'K' }, { 'l', 'L' }, { 'm', 'M' }, { 'n', 'N' },
    { 'o', 'O' }, { 'p', 'P' }, { 'q', 'Q' }, { 'r', 'R' }, { 's', 'S' }, { 't', 'T' }, { 'u', 'U' },
    { 'v', 'V' }, { 'w', 'W' }, { 'x', 'X' }, { 'y', 'Y' }, { 'z', 'Z' },
    { '1', '!' }, { '2', '"' }, { '3', '#' }, { '4', '$' }, { '5', '%' },
    { '6', '&' }, { '7', '\'' }, { '8', '(' }, { '9', ')' }, { '0', 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { '-', '=' }, { '^', '~' }, { '@', '`' }, { '[', '{' }, { 0, 0 }, { ']', '}' },
    { ';', '+' }, { ':', '*' }, { 0, 0 }, { ',', '<' }, { '.', '>' }, { '/', '?' },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 },
    { '/', 0 }, { '*', 0 }, { '-', 0 }, { '+', 0 }, { 0, 0 },
    { '1', 0 }, { '2', 0 }, { '3', 0 }, { '4', 0 }, { '5', 0 },
    { '6', 0 }, { '7', 0 }, { '8', 0 }, { '9', 0 }, { '0', 0 }, { '.', 0 },
};

/* data: the answer of the USB driver: status, length (0 = nothing), the keys such as shift, a byte that is not used,
   and up to three keys; NULL = no keyboard. A key becomes a character in ascii, or else one of KEYCODE_... */
void cKeyBord::update(s8 *data, u32 no, u32 location)
{
    KEYBD_DATA *kbd = &keybd_data;
    u32 i;
    u8 codeOn[KEYCODE_MAX];
    u8 oldKey[KEYBORD_KEY_MAX];

    for (i = 0; i < KEYBORD_KEY_MAX; i++) {
        code_joy_ck(&kbd->keyJoy[i], &kbd->keyRepeat[i], &kbd->keyCount[i]);
    }
    for (i = 0; i < KEYCODE_MAX; i++) {
        code_joy_ck(&kbd->codeJoy[i], &kbd->codeRepeat[i], &kbd->codeCount[i]);
        codeOn[i] = 0;
    }

    if (data == NULL || data[1] == 0) {
        kbd->alive = false;
    } else {
        kbd->alive = true;
        kbd->no = no;
        kbd->location = location;
        kbd->status = data[0];
        kbd->modifier = data[2];
        oldKey[0] = kbd->key[0];
        oldKey[1] = kbd->key[1];
        oldKey[2] = kbd->key[2];
        kbd->key[0] = data[4];
        kbd->key[1] = data[5];
        kbd->key[2] = data[6];

        for (i = 0; i < KEYBORD_KEY_MAX; i++) {
            if (oldKey[i] != kbd->key[i]) {
                kbd->keyJoy[i] = 0;
                kbd->keyCount[i] = 0;
                kbd->keyRepeat[i] = false;
            }

            u8 key = kbd->key[i];
            if (key < USBKEY_ASCII_MAX && (key != 0 && asciiTable[key][0] != 0)) {
                if (kbd->modifier & USBKEY_MOD_SHIFT) {
                    kbd->ascii[i] = asciiTable[key][1];
                } else {
                    kbd->ascii[i] = asciiTable[key][0];
                }
                kbd->keyJoy[i] = KEYJOY_ON | KEYJOY_TRG;
            } else {
                u32 code = KEYCODE_NONE;

                kbd->ascii[i] = 0;
                switch (kbd->key[i]) {
                case USBKEY_ENTER:
                case USBKEY_PAD_ENTER:
                    code = KEYCODE_ENTER;
                    break;
                case USBKEY_ESCAPE:
                    code = KEYCODE_ESCAPE;
                    break;
                case USBKEY_DELETE:
                    code = KEYCODE_DELETE;
                    break;
                case USBKEY_BACKSPACE:
                    code = KEYCODE_BACKSPACE;
                    break;
                case USBKEY_SPACE:
                    code = KEYCODE_SPACE;
                    break;
                case USBKEY_TAB:
                    code = KEYCODE_TAB;
                    break;
                case USBKEY_RIGHT:
                case USBKEY_PAD_6:
                    code = KEYCODE_RIGHT;
                    break;
                case USBKEY_LEFT:
                case USBKEY_PAD_4:
                    code = KEYCODE_LEFT;
                    break;
                case USBKEY_DOWN:
                case USBKEY_PAD_2:
                    code = KEYCODE_DOWN;
                    break;
                case USBKEY_UP:
                case USBKEY_PAD_8:
                    code = KEYCODE_UP;
                    break;
                case USBKEY_F1:
                    code = KEYCODE_F1;
                    break;
                case USBKEY_F2:
                    code = KEYCODE_F2;
                    break;
                case USBKEY_F3:
                    code = KEYCODE_F3;
                    break;
                case USBKEY_F4:
                    code = KEYCODE_F4;
                    break;
                case USBKEY_F5:
                    code = KEYCODE_F5;
                    break;
                case USBKEY_F6:
                    code = KEYCODE_F6;
                    break;
                case USBKEY_F7:
                    code = KEYCODE_F7;
                    break;
                case USBKEY_F8:
                    code = KEYCODE_F8;
                    break;
                case USBKEY_F9:
                    code = KEYCODE_F9;
                    break;
                case USBKEY_F10:
                    code = KEYCODE_F1; /* a slip: F10 works as F1 */
                    break;
                case USBKEY_F11:
                    code = KEYCODE_F11;
                    break;
                case USBKEY_F12:
                    code = KEYCODE_F12;
                    break;
                }
                if (code != KEYCODE_NONE) {
                    kbd->codeJoy[code] = KEYJOY_ON | KEYJOY_TRG;
                    codeOn[code] = 1;
                }
            }
        }

        for (i = 0; i < KEYCODE_MAX; i++) {
            if ((kbd->codeJoy[i] & KEYJOY_ON) && codeOn[i] == 0) {
                kbd->codeJoy[i] = 0;
                kbd->codeCount[i] = 0;
                kbd->codeRepeat[i] = false;
            }
        }
    }

    for (i = 0; i < KEYBORD_KEY_MAX; i++) {
        eprintf(200 + i * 8, 8, 12, 0, "%c", (u8)kbd->ascii[i]);
    }
}

void cKeyBord::code_joy_ck(u8 *joy, bool *repeat, u8 *count)
{
    *joy &= ~KEYJOY_TRG;
    if (*joy & KEYJOY_ON) {
        if (*repeat == true) {
            if ((*count & 1) == 0) {
                *joy |= KEYJOY_REP;
            } else {
                *joy &= ~KEYJOY_REP;
            }
            if ((*count & 3) == 0) {
                *joy |= KEYJOY_SLOWREP;
            } else {
                *joy &= ~KEYJOY_SLOWREP;
            }
        } else if (*count % REPEAT_WAIT == 0) {
            *joy |= KEYJOY_REP | KEYJOY_SLOWREP;
            if (*count != 0) {
                *repeat = true;
            }
        } else {
            *joy &= ~(KEYJOY_REP | KEYJOY_SLOWREP);
        }
        (*count)++;
    }
}
