/* Not compiled yet, only read from the code: VinfoSub (libgs.h) needs a struct first (0x1BC = the address of the second place, rectAddr
   here), and the two macros of the registers DISPFB1 and DISPLAY1 a header. The order of the statements is a guess. */
void MainSetRect(u32 x, u32 y, u32 w, u32 h)
{
    Main.rectX = x;
    Main.rectY = y;
    Main.rectW = w;
    Main.rectH = h;
    Sys.dbuff.disp[0].pmode |= 1;
    Sys.dbuff.disp[1].pmode |= 1;
    Sys.dbuff.disp[0].dispfb1 = SCE_GS_SET_DISPFB1(VinfoSub.rectAddr >> 5, w >> 6, 0, 0, 0);
    Sys.dbuff.disp[1].dispfb1 = SCE_GS_SET_DISPFB1(VinfoSub.rectAddr >> 5, w >> 6, 0, 0, 0);
    Sys.dbuff.disp[0].display1 = SCE_GS_SET_DISPLAY1(636 + x * 5, 50 + y * 2, 4, 0, w * 5 - 1, h * 2 - 1);
    Sys.dbuff.disp[1].display1 = SCE_GS_SET_DISPLAY1(636 + x * 5, 50 + y * 2, 4, 0, w * 5 - 1, h * 2 - 1);
    Flg_on(Sys.sysFlag, SYS_RECT_OUT);
}
