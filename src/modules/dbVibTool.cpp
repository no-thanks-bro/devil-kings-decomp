/* To judge by its name, the developers' tool for the motors of the controller: only this function of it is in the game. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "dbVibTool.h"
#include "sub_draw.h"

/* y counts the lines of both fields of the frame. */
void dbVibTool::line(int x0, int y0, int x1, int y1, u32 color)
{
    Draw_Line(x0, y0 / 2, x1, y1 / 2, color);
}
