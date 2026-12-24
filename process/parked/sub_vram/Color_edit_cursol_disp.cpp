/* Color_edit_cursol_disp__FP9VRAMVIEW2, 376 bytes, 95.7%: one instruction is missing, the rest are registers that follow from it.
   Stuck: in the second arm the game copies colorY * 8 (sll $a1, $a0, 3; daddu $a0, $a1, $zero) and adds 258 to the copy into a third
   register ($a2); here y is made from the first one directly. The first arm matches.
   Excluded: all orders of x, y and colorNo in both arms, the products in locals of their own (in, before and after the arms),
   y += 258 at the end of the arm, u32 for int, shifts for products, the terms of colorNo turned round, permute.py for 100 seconds.
   Next idea: a form in which colorNo keeps colorY * 8 alive behind the sum of y (a macro that names colorY * 8 twice). */
void Color_edit_cursol_disp(VRAMVIEW2 *view)
{
    VRAMVIEW_CONTROL *ctrl = &view->ctrl;
    VRAMVIEW_DISPLAY *disp = &view->disp;
    int x;
    int y;

    if (ctrl->is8bit) {
        x = ctrl->colorX * 8 + 208;
        y = ctrl->colorY * 8 + 258;
        ctrl->colorNo = ctrl->colorX + ctrl->colorY * 16;
    } else {
        x = ctrl->colorX * 8 + 208;
        y = ctrl->colorY * 8;
        ctrl->colorNo = ctrl->colorX + y;
        y += 258;
    }
    disp->colorCursor.pos[0].xy = SCREEN_XY(x - 1, y - 2);
    disp->colorCursor.pos[0].z = 0xFFFC;
    disp->colorCursor.pos[1].xy = SCREEN_XY(x + 8, y - 2);
    disp->colorCursor.pos[1].z = 0xFFFC;
    disp->colorCursor.pos[2].xy = SCREEN_XY(x + 8, y + 8);
    disp->colorCursor.pos[2].z = 0xFFFC;
    disp->colorCursor.pos[3].xy = SCREEN_XY(x - 1, y + 8);
    disp->colorCursor.pos[3].z = 0xFFFC;
    disp->colorCursor.pos[4].xy = SCREEN_XY(x - 1, y - 2);
    disp->colorCursor.pos[4].z = 0xFFFC;
    int rgbaY = (ctrl->rgbaNo * 2 + 10) * 8;
    disp->rgbaCursor.pos[0].xy = SCREEN_XY(343, rgbaY + 244);
    disp->rgbaCursor.pos[0].z = 0xFFFC;
    disp->rgbaCursor.pos[1].xy = SCREEN_XY(384, rgbaY + 244);
    disp->rgbaCursor.pos[1].z = 0xFFFC;
    disp->rgbaCursor.pos[2].xy = SCREEN_XY(384, rgbaY + 254);
    disp->rgbaCursor.pos[2].z = 0xFFFC;
    disp->rgbaCursor.pos[3].xy = SCREEN_XY(343, rgbaY + 254);
    disp->rgbaCursor.pos[3].z = 0xFFFC;
    disp->rgbaCursor.pos[4].xy = SCREEN_XY(343, rgbaY + 244);
    disp->rgbaCursor.pos[4].z = 0xFFFC;
    AddPrim(Sys.ot, &disp->colorCursor.tag);
    AddPrim(Sys.ot, &disp->rgbaCursor.tag);
}
