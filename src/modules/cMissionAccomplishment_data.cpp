/* The tables of the screen at the end of a story (cMissionAccomplishment): its parts, and the positions and colours of its texts and numbers. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cMissionAccomplishment.h"

/* The parts of the screen: image type, type, kind, timer, PolyData (for a text its number), layer and SS_FLAG */
SS_W_DATA mission_accomplishment_poly_data[] = {
    { SS_POLY_4FT, 0, 0, 0, 0, 3, 0 },
    { SS_POLY_4FT, 0, 0, 0, 2, 3, 0xB },
    { SS_POLY_4FT, 0, 1, 0, 3, 3, 0xB },
    { SS_POLY_4FT, 9, 0, 0, 7, 3, 0xB },
    { SS_POLY_4FT, 9, 1, 4, 8, 3, 0xB },
    { SS_POLY_4FT, 9, 2, 8, 9, 3, 0xB },
    { SS_POLY_4FT, 9, 3, 12, 10, 3, 0xB },
    { SS_POLY_4FT, 9, 4, 16, 11, 3, 0xB },
    { SS_POLY_4FT, 9, 5, 20, 12, 3, 0xB },
    { SS_POLY_4FT, 9, 6, 24, 13, 3, 0xB },
    { SS_POLY_4FT, 9, 7, 28, 14, 3, 0xB },
    { SS_POLY_4FT, 0, 0, 0, 15, 3, 0xB },
    { SS_POLY_4FT, 1, 0, 0, 16, 3, 0xB },
    { SS_POLY_4FT, 0, 0, 0, 124, 3, 0xB },
    { SS_POLY_4FT, 0, 0, 0, 125, 3, 0xB },
    { SS_POLY_4FT, 0, 0, 0, 129, 3, 0xB },
    { SS_POLY_4FT, 0, 0, 0, 148, 3, 0xB },
    { SS_POLY_MSG, 50, 0, 0, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 1, 0, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 2, 4, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 3, 4, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 4, 8, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 5, 8, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 6, 12, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 7, 12, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 8, 16, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 9, 16, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 10, 20, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 11, 20, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 12, 24, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 13, 24, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 14, 28, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 15, 28, 46, 1, 0xB },
    { SS_POLY_MSG, 50, 16, 0, 45, 1, 0xB },
    { SS_POLY_MSG, 50, 17, 0, 46, 1, 0xB },
    { SS_POLY_4FT, 0, 98, 0, 252, 2, 0 },
    { SS_POLY_4FT, 2, 0, 0, 253, 2, 0 },
    { SS_POLY_4FT, 2, 1, 0, 254, 2, 0 },
    { SS_POLY_4FT, 2, 2, 0, 255, 2, 0 },
    { SS_POLY_4FT, 2, 3, 0, 256, 2, 0 },
    { SS_POLY_4FT, 2, 4, 0, 257, 2, 0 },
    { SS_POLY_4FT, 2, 5, 0, 258, 2, 0 },
    { SS_POLY_4FT, 2, 6, 0, 259, 2, 0 },
    { SS_POLY_4FT, 2, 7, 0, 260, 2, 0 },
    { SS_POLY_4FT, 2, 8, 0, 261, 2, 0 },
    { SS_POLY_4FT, 2, 9, 0, 262, 2, 0 },
    { SS_POLY_4FT, 2, 10, 0, 263, 2, 0 },
    { SS_POLY_4FT, 2, 11, 0, 264, 2, 0 },
    { SS_POLY_4FT, 2, 12, 0, 265, 2, 0 },
    { SS_POLY_4FT, 2, 13, 0, 266, 2, 0 },
    { SS_POLY_4FT, 2, 14, 0, 267, 2, 0 },
    { SS_POLY_4FT, 0, 0, 0, 283, 2, 0 },
    { SS_POLY_4FT, 0, 1, 0, 284, 2, 0 },
    { SS_POLY_4FT, 0, 2, 0, 285, 2, 0 },
    { SS_POLY_4FT, 0, 3, 0, 286, 2, 0 },
    { SS_POLY_4FT, 0, 4, 0, 287, 2, 0 },
    { SS_POLY_4FT, 0, 5, 0, 288, 2, 0 },
    { SS_POLY_4FT, 0, 6, 0, 289, 2, 0 },
    { SS_POLY_4FT, 0, 7, 0, 290, 2, 0 },
    { SS_POLY_4FT, 0, 8, 0, 291, 2, 0 },
    { SS_POLY_4FT, 0, 9, 0, 292, 2, 0 },
    { SS_POLY_4FT, 0, 10, 0, 293, 2, 0 },
    { SS_POLY_4FT, 0, 11, 0, 294, 2, 0 },
    { SS_POLY_4FT, 0, 12, 0, 295, 2, 0 },
    { SS_POLY_4FT, 0, 13, 0, 296, 2, 0 },
    { SS_POLY_4FT, 0, 14, 0, 297, 2, 0 },
    { SS_POLY_4FT, 0, 0, 0, 250, 4, 0 },
    { SS_POLY_4FT, 1, 2, 0, 251, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 272, 0, 0 },
    { SS_POLY_4FT, 8, 0, 60, 268, 0, 0 },
    { SS_POLY_4FT, 8, 1, 80, 269, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 275, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 276, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 277, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 273, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 124, 4, 0 },
    { SS_POLY_4FT, 1, 0, 0, 279, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 280, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 281, 4, 0 },
    { SS_POLY_4FT, 0, 0, 0, 282, 4, 0 },
    { SS_POLY_MSG_2, 51, 36, 0, 0, 4, 0 },
    { SS_POLY_MSG_2, 51, 37, 0, 0, 4, 0 },
    { SS_POLY_MSG_2, 51, 38, 0, 0, 4, 0 },
    { SS_POLY_MSG_2, 51, 39, 0, 0, 4, 0 },
    { SS_POLY_MSG_2, 51, 40, 0, 0, 4, 0 },
    { SS_POLY_MSG_2, 51, 0, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 1, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 2, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 3, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 4, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 5, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 6, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 7, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 8, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 9, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 10, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 11, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 12, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 13, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 14, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 15, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 16, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 17, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 18, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 19, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 20, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 21, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 22, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 23, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 24, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 25, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 26, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 27, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 28, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 29, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 30, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 31, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 32, 0, 0, 1, 0xB },
    { SS_POLY_MSG_2, 51, 33, 0, 1, 1, 0xB },
    { SS_POLY_MSG_2, 51, 34, 0, 2, 1, 0xB },
    { SS_POLY_MSG_2, 51, 35, 0, 3, 1, 0xB },
    { SS_POLY_MSG_2, 51, 41, 0, 0, 3, 0xB },
    { SS_POLY_END, 255, 255, 255, 0, 0, 0 }
};

/* targetX, targetY, speedX, addX, speedY, addY */
SSMoveData ma_type03_speed_data[] = {
    { 256.0f, 209.0f, 4.0f, 0.5f, 0.0f, 0.0f },
    { 256.0f, 250.0f, -4.0f, -0.5f, 0.0f, 0.0f }
};

SSMoveData ma_BG_speed_data[] = {
    { 0.0f, 70.0f, 0.0f, 0.0f, 1.0f, 0.0f },
    { 0.0f, 0.0f, 36.0f, 4.0f, -0.0f, -0.0f },
    { -67.0f, 0.0f, -12.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 12.0f, 4.0f, -0.0f, -0.0f },
    { -90.0f, 0.0f, -12.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 12.0f, 4.0f, -0.0f, -0.0f }
};

/* The positions of the texts, by SSWk::kind of type 50 */
SSLetterData ma_letter_pos_data[] = {
    { 299.0f, 100.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 100.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 130.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 130.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 160.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 160.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 190.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 190.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 220.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 220.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 250.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 250.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 280.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 280.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 310.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 310.0f, 1.0f, 1.0f, 0 },
    { 299.0f, 355.0f, 1.0f, 1.0f, 0 },
    { 442.0f, 355.0f, 1.0f, 1.0f, 0 }
};

/* The positions of the messages. Nothing reads it: this screen has none; nearly the same as rr_msg_pos_data */
SSLetterData ma_msg_pos_data[] = {
    { 30.0f, 392.0f, 1.0f, 1.0f, 0 },
    { 140.0f, 412.0f, 1.0f, 1.0f, 0 },
    { 24.0f, 389.0f, 1.0f, 1.0f, 0 },
    { 50.0f, 410.0f, 1.0f, 1.0f, 0 },
    { 50.0f, 410.0f, 1.0f, 1.0f, 0 },
    { 50.0f, 410.0f, 1.0f, 1.0f, 0 },
    { 50.0f, 410.0f, 1.0f, 1.0f, 0 }
};

/* The positions of the numbers, by cMissionAccomplishment::NUMBER_KIND */
SSNumberData ma_numerical_pos_data[] = {
    { 310.0f, 99.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 99.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 99.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 99.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 129.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 129.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 129.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 129.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 159.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 159.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 159.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 159.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 189.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 189.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 189.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 189.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 219.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 219.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 219.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 219.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 249.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 249.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 249.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 249.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 279.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 279.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 279.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 279.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 309.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 3 },
    { 338.0f, 309.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 309.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 309.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 310.0f, 354.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 4 },
    { 338.0f, 354.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 371.0f, 354.0f, 1.0f, 1.0f, 0, true, 2, 0x20, 7, 2 },
    { 440.0f, 354.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 7, 6 },
    { 65.0f, 246.0f, 0.8f, 0.8f, 0, true, 2, 0x20, 20, 2 },
    { 196.0f, 246.0f, 0.8f, 0.8f, 0, true, 1, 0x20, 20, 1 },
    { 251.0f, 258.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 20, 5 },
    { 251.0f, 273.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 20, 5 },
    { 251.0f, 289.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 20, 5 },
    { 265.0f, 412.0f, 1.5f, 1.5f, 3, true, 2, 0x20, 24, 5 }
};

/* The colours of the texts and numbers */
f32 ma_letter_color_data[][4] = {
    { 150.0f, 150.0f, 150.0f, 127.0f },
    { 96.0f, 96.0f, 196.0f, 128.0f },
    { 196.0f, 96.0f, 96.0f, 128.0f },
    { 150.0f, 85.0f, 20.0f, 127.0f }
};

SSBarData MA_BarData[] = {
    { { 1956.0f, 1974.0f, 65535.0f }, 0x7FDFE083 },
    { { 1956.0f, 1981.0f, 65535.0f }, 0x7F8AE392 },
    { { 1956.0f, 1988.0f, 65535.0f }, 0x7F8A88DB },
    { { 1956.0f, 1974.0f, 65534.0f }, 0x7FD2D35E },
    { { 1956.0f, 1981.0f, 65534.0f }, 0x7F73C07A },
    { { 1956.0f, 1988.0f, 65534.0f }, 0x7F666595 }
};

/* The texture of every four items */
u32 ma_ItemTexData[] = {
    7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 4, 0
};

/* The experience for wearing each item, by its number in a battle (66: "Medal of Valor", 67 to 69: the pieces of the lottery ticket),
   with other values than cPlCtrl::calcEqExp() has; nothing reads it */
int ma_ItemScoreData[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 3000, 20000, 20000, 20000,
    0, 0, 0, 0, 0, 10000, 0, 0, 0, 0
};

/* The experience for the special bonus, with other values than rr_SpcialBonusData; nothing reads it */
int ma_SpcialBonusData[] = {
    3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000,
    3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 3000, 0
};

/* The frames of the animations, the same as rr_uv_anime_data; nothing reads it */
SSUVData ma_uv_anime_data[][4] = {
    {
        { 3, 0, 0, 6 },
        { 3, 1, 0, 6 },
        { 3, 2, 0, 6 },
        { 3, 3, 0, 6 }
    },
    {
        { 3, 0, 1, 6 },
        { 3, 1, 1, 6 },
        { 3, 2, 1, 6 },
        { 3, 3, 1, 6 }
    },
    {
        { 3, 0, 2, 6 },
        { 3, 1, 2, 6 },
        { 3, 2, 2, 6 },
        { 3, 3, 2, 6 }
    }
};
