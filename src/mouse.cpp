/* The state of the USB mouse: its movement, and buttons with double click and repeat. */
#include "cMouse.h"

enum
{
    DBLCLICK_TIME = 20,
    REPEAT_WAIT = 10
};

/* Works out the state of the buttons from the data of the USB driver; NULL = no mouse. dblClick: pressed twice within
   DBLCLICK_TIME frames. rep and slowRep: a held button counts again every second or every fourth frame. */
void cMouse::update(s8 *data, u32 no, u32 location)
{
    MOUSE_DATA *mouse = &mouse_data;
    u32 i;

    if (data == NULL || data[0] == 0) {
        mouse->alive = false;
        mouse->x = 0;
        mouse->y = 0;
        mouse->wheel = 0;
    } else {
        mouse->alive = true;
        u8 on = data[1];
        mouse->x = data[2];
        mouse->y = data[3];
        mouse->wheel = data[4];
        mouse->no = no;
        mouse->location = location;
        mouse->on = on;
    }

    mouse->trg = mouse->on & (mouse->on ^ mouse->old);
    mouse->rel = (mouse->on ^ mouse->old) & ~mouse->on;
    mouse->old = mouse->on;
    mouse->dblClick = 0;
    for (i = 0; i < MOUSE_BUTTON_MAX; i++) {
        if ((mouse->trg >> i) & 1) {
            if (mouse->clickTime[i] != 0) {
                mouse->dblClick |= 1 << i;
                mouse->clickTime[i] = 0;
            } else {
                mouse->clickTime[i] = 1;
            }
        } else if (mouse->clickTime[i] != 0) {
            if (mouse->clickTime[i] > DBLCLICK_TIME) {
                mouse->clickTime[i] = 0;
            } else {
                mouse->clickTime[i]++;
            }
        }
    }

    mouse->rep = 0;
    mouse->slowRep = 0;
    for (i = 0; i < MOUSE_BUTTON_MAX; i++) {
        if ((mouse->on >> i) & 1) {
            if ((mouse->repeat >> i) & 1) {
                if ((mouse->count[i] & 1) == 0) {
                    mouse->rep |= 1 << i;
                }
                if ((mouse->count[i] & 3) == 0) {
                    mouse->slowRep |= 1 << i;
                }
            } else if (mouse->count[i] % REPEAT_WAIT == 0) {
                if (mouse->count[i] != 0) {
                    mouse->repeat |= 1 << i;
                } else {
                    mouse->rep |= 1 << i;
                    mouse->slowRep |= 1 << i;
                }
            }
            mouse->count[i]++;
        }
        if ((mouse->rel >> i) & 1) {
            mouse->repeat &= ~(1 << i);
            mouse->count[i] = 0;
        }
    }
}
