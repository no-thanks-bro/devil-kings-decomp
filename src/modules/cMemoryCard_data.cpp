/* The tables of the screen that saves and loads. */
#include "cMemoryCard.h"
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"

/* The parts of the screen that saves and loads: cursor, cursor of "Next", background, message, "Yes No", "Next" */
SSPolyData memory_card_poly_data[] = {
    { SS_POLY_4FT, 3, 0, 0, 0, { 0, 0 }, 9, 0, 0x0B },
    { SS_POLY_4FT, 3, 1, 0, 0, { 0, 0 }, 9, 0, 0x0B },
    { SS_POLY_4FT, 1, 0, 0, 0, { 0, 0 }, 11, 0, 0x0B },
    { SS_POLY_MSG, 52, 0, 0, 0, { 0, 0 }, 0, 0, 0 },
    { SS_POLY_MSG, 52, 1, 0, 0, { 0, 0 }, 0, 0, 0 },
    { SS_POLY_MSG, 52, 2, 0, 0, { 0, 0 }, 0, 0, 0 },
    { SS_POLY_END, 255, 255, 0, 255, { 0, 0 }, 0, 11, 0 }
};

/* targetX, targetY, speedX, addX, speedY, addY */
SSBgSpeedData mc_type03_speed_data[] = {
    { -16.0f, -40.0f, 0.0f, 0.0f, -2.0f, -0.2f },
    { -16.0f, 385.0f, 0.0f, 0.0f, 2.0f, 0.2f }
};

SSBgSpeedData mc_BG_speed_data[] = {
    { -300.0f, 0.0f, -36.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 36.0f, 4.0f, -0.0f, -0.0f },
    { -67.0f, 0.0f, -12.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 12.0f, 4.0f, -0.0f, -0.0f },
    { -90.0f, 0.0f, -12.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 12.0f, 4.0f, -0.0f, -0.0f }
};

/* Where the texts stand: SSWk::kind of type 52 */
SSLetterPosData mc_letter_pos_data[] = {
    { 55.0f, 130.0f, 1.0f, 1.0f, 0 },
    { 188.0f, 300.0f, 1.0f, 1.0f, 0 },
    { 370.0f, 360.0f, 1.0f, 1.0f, 0 }
};

/* Where the numbers stand: SSWk::kind of type 51 */
SSNumericalPosData mc_numerical_pos_data[] = {
    { 226.0f, 385.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 260.0f, 385.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 224.0f, 385.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 224.0f, 385.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 264.0f, 385.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 324.0f, 80.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 446.0f, 80.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 6, 0 },
    { 324.0f, 104.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 2, 0 },
    { 446.0f, 104.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 324.0f, 130.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 2, 0 },
    { 446.0f, 130.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 4, 0 },
    { 446.0f, 154.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 220.0f, 184.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 2, 0 },
    { 326.0f, 184.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 2, 0 },
    { 446.0f, 184.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 446.0f, 248.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 446.0f, 278.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 446.0f, 308.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 5, 0 },
    { 446.0f, 336.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 7, 0 },
    { 466.0f, 360.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 1, 0x20, 2, 0 },
    { 345.0f, 382.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 7, 0 },
    { 415.0f, 382.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 1, 0x20, 2, 0 },
    { 448.0f, 382.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 0, 0x20, 7, 0 },
    { 256.0f, 412.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 },
    { 320.0f, 410.0f, 1.0f, 1.0f, 0, { 0, 0, 0 }, true, 2, 0x20, 2, 0 }
};

/* The colours of the texts and numbers */
f32 mc_letter_color_data[][4] = {
    { 150.0f, 150.0f, 150.0f, 127.0f },
    { 96.0f, 96.0f, 196.0f, 128.0f },
    { 196.0f, 96.0f, 96.0f, 128.0f }
};
