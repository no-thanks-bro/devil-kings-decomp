/* The tables of the choice of a character. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cPlayerSelect.h"

/* The parts of the screen: its picture, type, kind, time, PolyData, sheet and SS_FLAG */
SS_W_DATA player_select_poly_data[] = {
    { SS_POLY_4FT, 0, 0, 0, 0, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 1, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 2, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 3, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 4, 0, 0 },
    { SS_POLY_4FT, 2, 255, 0, 6, 0, 0 },
    { SS_POLY_4FT, 2, 0, 0, 7, 0, 0 },
    { SS_POLY_4FT, 2, 1, 0, 8, 0, 0 },
    { SS_POLY_4FT, 2, 2, 0, 9, 0, 0 },
    { SS_POLY_4FT, 2, 3, 0, 10, 0, 0 },
    { SS_POLY_4FT, 2, 4, 0, 11, 0, 0 },
    { SS_POLY_4FT, 2, 5, 0, 12, 0, 0 },
    { SS_POLY_4FT, 2, 6, 0, 13, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 14, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 15, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 16, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 17, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 18, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 19, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 20, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 21, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 22, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 23, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 24, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 25, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 26, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 27, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 28, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 29, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 30, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 31, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 32, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 33, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 34, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 35, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 36, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 37, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 38, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 39, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 40, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 41, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 42, 0, 0 },
    { SS_POLY_4FT, 1, cPlayerSelect::KIND_SHORT, 0, 44, 0, 0 },
    { SS_POLY_4FT, 1, cPlayerSelect::KIND_SHORT, 0, 43, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 45, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 45, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 45, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 48, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 49, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 50, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 51, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 52, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 53, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 61, 0, 0 },
    { SS_POLY_4FT, 5, 0, 0, 55, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 64, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 62, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 63, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 66, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 56, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 65, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 67, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 68, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 54, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 57, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 58, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 59, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 60, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 71, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 72, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 73, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 74, 0, 0 },
    { SS_POLY_MSG, 50, 0, 0, 0, 0, 0 },
    { SS_POLY_MSG, 50, 1, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_LEVEL, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_COMBO, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_LIFE, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_ATTACK, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_DEFENCE, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_COUNTRY, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_COUNTRY_MAX, 0, 0, 0, 0 },
    { SS_POLY_END, 255, 255, 255, 0, 0, 0 }
};

/* The parts of the screen in the free mode */
SS_W_DATA free_mode_select_poly_data[] = {
    { SS_POLY_4FT, 0, 0, 0, 0, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 1, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 2, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 3, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 4, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 5, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 6, 0, 0 },
    { SS_POLY_4FT, 2, 0, 0, 8, 0, 0 },
    { SS_POLY_4FT, 2, 1, 0, 9, 0, 0 },
    { SS_POLY_4FT, 2, 2, 0, 10, 0, 0 },
    { SS_POLY_4FT, 2, 3, 0, 11, 0, 0 },
    { SS_POLY_4FT, 2, 4, 0, 12, 0, 0 },
    { SS_POLY_4FT, 2, 5, 0, 13, 0, 0 },
    { SS_POLY_4FT, 2, 6, 0, 14, 0, 0 },
    { SS_POLY_4FT, 7, 0, 0, 16, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 17, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 18, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 19, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 20, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 21, 0, 0 },
    { SS_POLY_4FT, 1, cPlayerSelect::KIND_SHORT, 0, 95, 0, 0 },
    { SS_POLY_4FT, 1, cPlayerSelect::KIND_SHORT, 0, 96, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 23, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 24, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 25, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 26, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 27, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 28, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 29, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 30, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 31, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 32, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 33, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 34, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 35, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 36, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 37, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 38, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 39, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 40, 0, 0 },
    { SS_POLY_4FT, 6, 0, 0, 41, 0, 0 },
    { SS_POLY_4FT, 6, 1, 0, 42, 0, 0 },
    { SS_POLY_4FT, 6, 2, 0, 43, 0, 0 },
    { SS_POLY_4FT, 6, 3, 0, 44, 0, 0 },
    { SS_POLY_4FT, 6, 4, 0, 45, 0, 0 },
    { SS_POLY_4FT, 6, 5, 0, 46, 0, 0 },
    { SS_POLY_4FT, 6, 6, 0, 47, 0, 0 },
    { SS_POLY_4FT, 6, 7, 0, 48, 0, 0 },
    { SS_POLY_4FT, 6, 8, 0, 49, 0, 0 },
    { SS_POLY_4FT, 6, 9, 0, 50, 0, 0 },
    { SS_POLY_4FT, 6, 10, 0, 51, 0, 0 },
    { SS_POLY_4FT, 6, 11, 0, 52, 0, 0 },
    { SS_POLY_4FT, 6, 12, 0, 53, 0, 0 },
    { SS_POLY_4FT, 6, 13, 0, 54, 0, 0 },
    { SS_POLY_4FT, 6, 14, 0, 55, 0, 0 },
    { SS_POLY_4FT, 6, 15, 0, 56, 0, 0 },
    { SS_POLY_4FT, 6, 16, 0, 57, 0, 0 },
    { SS_POLY_4FT, 6, 17, 0, 97, 0, 0 },
    { SS_POLY_4FT, 9, 0, 0, 58, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 59, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 60, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 61, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 72, 0, 0 },
    { SS_POLY_4FT, 5, 0, 0, 73, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 62, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 63, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 64, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 65, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 66, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 68, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 69, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 70, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 67, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 71, 0, 0 },
    { SS_POLY_4FT, 3, 0, 0, 74, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 80, 0, 0 },
    { SS_POLY_4FT, 1, 1, 0, 81, 0, 0 },
    { SS_POLY_4FT, 1, 2, 0, 82, 0, 0 },
    { SS_POLY_4FT, 1, 4, 0, 83, 0, 0 },
    { SS_POLY_4FT, 1, 5, 0, 84, 0, 0 },
    { SS_POLY_4FT, 1, 6, 0, 85, 0, 0 },
    { SS_POLY_4FT, 1, 7, 0, 86, 0, 0 },
    { SS_POLY_4FT, 1, 9, 0, 87, 0, 0 },
    { SS_POLY_4FT, 1, 10, 0, 88, 0, 0 },
    { SS_POLY_4FT, 1, 13, 0, 89, 0, 0 },
    { SS_POLY_4FT, 1, 14, 0, 90, 0, 0 },
    { SS_POLY_4FT, 1, 15, 0, 91, 0, 0 },
    { SS_POLY_4FT, 1, 16, 0, 92, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 75, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 76, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 77, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 78, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 79, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 93, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 94, 0, 0 },
    { SS_POLY_4FT, 7, 1, 0, 16, 0, 0 },
    { SS_POLY_MSG_2, 51, cPlayerSelect::NUMBER_FREE_LEVEL, 0, 0, 0, 0 },
    { SS_POLY_END, 255, 255, 255, 0, 0, 0 }
};

/* How the parts of the type 3 move: targetX, targetY, speedX, addX, speedY, addY */
SSMoveData ps_type03_speed_data[] = {
    { -206.0f, 56.0f, -2.0f, 0.0f, 0.0f, 0.0f },
    { 438.0f, 276.0f, -4.0f, -2.0f, 0.0f, 0.0f },
    { 439.0f, 294.0f, -4.0f, -2.0f, 0.0f, 0.0f },
    { 428.0f, 254.0f, -4.0f, -2.0f, 0.0f, 0.0f },
    { 124.0f, 360.0f, 4.0f, 2.0f, 0.0f, 0.0f },
    { 125.0f, 378.0f, 4.0f, 2.0f, 0.0f, 0.0f },
    { 114.0f, 335.0f, 4.0f, 2.0f, 0.0f, 0.0f }
};

/* The stages of each character that are free from the start in the free mode: a bit is missing for each one that is not. */
int FreeModeMaskStageData[] = {
    ~(1 << 7),
    ~(1 << 2),
    ~((1 << 4) | (1 << 5)),
    ~(1 << 9),
    ~(1 << 9),
    ~((1 << 4) | (1 << 5)),
    ~((1 << 1) | (1 << 15)),
    ~(1 << 9),
    ~(1 << 0),
    ~((1 << 4) | (1 << 5)),
    ~((1 << 10) | (1 << 16)),
    ~(1 << 13),
    ~(1 << 14),
    ~(1 << 6),
    ~(1 << 7),
    ~((1 << 1) | (1 << 15)),
    ~(1 << 3),
    ~(1 << 11),
    ~(1 << 6),
    ~(1 << 12),
    ~(1 << 8),
    -1,
    -1,
    -1,
    -1
};

/* Where the texts stand: SSWk::kind of the type 50 */
SSLetterData ps_letter_pos_data[] = {
    { 100.0f, 328.0f, 1.0f, 1.0f, 0 },
    { 100.0f, 352.0f, 1.0f, 1.0f, 0 }
};

/* The colours of the texts and numbers */
f32 ps_letter_color_data[][4] = {
    { 150.0f, 150.0f, 150.0f, 127.0f },
    { 96.0f, 96.0f, 196.0f, 128.0f },
    { 196.0f, 96.0f, 96.0f, 128.0f },
    { 150.0f, 110.0f, 20.0f, 127.0f }
};

/* Where the numbers stand: SSWk::kind of the type 51 */
SSNumberData ps_numerical_pos_data[] = {
    { 91.0f, 251.0f, 0.8f, 0.8f, 0, true, 2, 0x20, 6, 2 },
    { 226.0f, 252.0f, 0.8f, 0.8f, 0, true, 1, 0x20, 6, 1 },
    { 280.0f, 263.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 6, 5 },
    { 280.0f, 279.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 6, 5 },
    { 280.0f, 295.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 6, 5 },
    { 122.0f, 372.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 6, 2 },
    { 152.0f, 374.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 6, 4 },
    { 162.0f, 372.0f, 1.0f, 1.0f, 0, true, 0, 0x20, 6, 2 },
    { 180.0f, 71.0f, 1.0f, 1.0f, 3, true, 2, 0x20, 6, 2 }
};

/* The lord of each stage */
int convert_stage_to_EMID_data[] = {
    8, /* Itsuki */
    6, /* Kenshin */
    1, /* Masamune */
    16, /* Houjo */
    5, /* Shingen */
    5, /* Shingen */
    18, /* Tokugawa */
    0, /* Toshiie */
    20, /* Imagawa */
    3, /* Nobunaga */
    10, /* Mitsuhide */
    17, /* Mouri */
    19, /* Chosogabe */
    11, /* Xavier */
    12, /* Shimadsu */
    6, /* Kenshin */
    10, /* Mitsuhide */
    0  /* Toshiie */
};
