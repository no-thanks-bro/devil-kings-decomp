/* 48.7%, 147 instructions, 150 in the game; most rows differ only by registers that follow from the start: this gets copied to $a3 there, on is $a2.
   The game tests the buttons with a load of 8 bytes (ld; and 0xF000 << 24: pad.trg & 0xF0). Not tried: the inside of default as its own if,
   the switch as if / else, permute.py. The rest is the text of cPlayerSelect. */
enum
{
    PAD_BUTTONS = SCE_PADRup | SCE_PADRright | SCE_PADRdown | SCE_PADRleft,
    PAD_ARROWS = SCE_PADLup | SCE_PADLright | SCE_PADLdown | SCE_PADLleft
};

/* The buttons, with those that are held again and again. While the screen is dark only one works. */
void cWeaponSelect::ss_auto_repeat()
{
    enum
    {
        STICK_MIN = 100,
        TIME_FIRST = 40,
        TIME_NEXT = 8
    };
    u32 on = 0;
    u32 stick = 0;

    pad = Sys.pad[PAD_1];
    switch (pauseAction) {
    case SS_PAUSE_NONE:
        break;
    case SS_PAUSE_DARK:
    case SS_PAUSE_BRIGHT_NO_PAD:
        padRepeat = 0;
        pad.trg = 0;
        pad.on = 0;
        return;
    default:
        if (pad.trg & PAD_BUTTONS)
            pad.trg = SCE_PADRright;
        pad.trg = padRepeat = pad.trg & SCE_PADRright;
        return;
    }
    if (Sys.pad[PAD_1].leftY > STICK_MIN) {
        stick = SCE_PADLup;
        on = SCE_PADLup;
    } else if (Sys.pad[PAD_1].leftY < -STICK_MIN) {
        stick = SCE_PADLdown;
        on = SCE_PADLdown;
    }
    if (Sys.pad[PAD_1].leftX > STICK_MIN) {
        stick = SCE_PADLright;
        on = SCE_PADLright;
    } else if (Sys.pad[PAD_1].leftX < -STICK_MIN) {
        stick = SCE_PADLleft;
        on = SCE_PADLleft;
    }
    on |= pad.on & PAD_ARROWS;
    if (!(on & PAD_ARROWS)) {
        padRepeatTimer = 0;
        padRepeat = pad.trg;
        padRepeatStep = 0;
    } else {
        switch (padRepeatStep) {
        case 0:
            padRepeatStep++;
            padRepeatTimer = TIME_FIRST;
            padRepeat = on;
            break;
        case 1:
            padRepeatTimer--;
            if (padRepeatTimer <= 0) {
                padRepeatTimer = TIME_NEXT;
                padRepeat = stick;
                padRepeat |= pad.on;
            } else {
                padRepeat = pad.trg;
            }
            break;
        }
    }
}
