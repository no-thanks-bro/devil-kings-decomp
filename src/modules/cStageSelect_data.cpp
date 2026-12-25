/* The tables of the map screen (cStageSelect): its parts, the territories and lords at the start of each story, the
   course of the war, and the positions and colours on the map. */
#include "cObj.h"
#include "cScrSet.h"
#include "AtariCtrl.h"
#include "cStageSelect.h"

/* The parts of the screen: image type, type, kind, timer, PolyData, layer and SS_FLAG */
SS_W_DATA stage_select_poly_data[] = {
    { SS_POLY_4FT, 0, 0, 0, 0, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 2, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 3, 2, 0 },
    { SS_POLY_4FT, 1, 0, 0, 4, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 5, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 6, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 7, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 8, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 9, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 10, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 11, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 12, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 13, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 14, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 15, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 16, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 17, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 18, 1, 0 },
    { SS_POLY_4FT, 6, 0, 0, 20, 1, 0 },
    { SS_POLY_4FT, 6, 1, 0, 21, 1, 0 },
    { SS_POLY_4FT, 6, 2, 0, 22, 1, 0 },
    { SS_POLY_4FT, 6, 3, 0, 23, 1, 0 },
    { SS_POLY_4FT, 6, 4, 0, 24, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 25, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 26, 0, 0 },
    { SS_POLY_4FT, 1, cStageSelect::KIND_ARROW, 0, 89, 1, 0 },
    { SS_POLY_4FT, 1, cStageSelect::KIND_ARROW, 0, 90, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 54, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 55, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 56, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 57, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 58, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 59, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 60, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 61, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 62, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 63, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 64, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 65, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 66, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 67, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 68, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 69, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 75, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 76, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 77, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 78, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 79, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 80, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 81, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 82, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 83, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 84, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 85, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 86, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 87, 1, 0 },
    { SS_POLY_4FT, 1, 0, 0, 88, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 27, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 28, 1, 0 },
    { SS_POLY_4FT, 2, 0, 0, 91, 0, 0 },
    { SS_POLY_4FT, 2, 1, 0, 92, 0, 0 },
    { SS_POLY_4FT, 2, 2, 0, 93, 0, 0 },
    { SS_POLY_4FT, 2, 3, 0, 94, 0, 0 },
    { SS_POLY_4FT, 2, 4, 0, 95, 0, 0 },
    { SS_POLY_4FT, 2, 5, 0, 96, 0, 0 },
    { SS_POLY_4FT, 2, 6, 0, 97, 0, 0 },
    { SS_POLY_4FT, 2, 7, 0, 98, 0, 0 },
    { SS_POLY_4FT, 2, 8, 0, 99, 0, 0 },
    { SS_POLY_4FT, 2, 9, 0, 100, 0, 0 },
    { SS_POLY_4FT, 2, 10, 0, 101, 0, 0 },
    { SS_POLY_4FT, 2, 11, 0, 102, 0, 0 },
    { SS_POLY_4FT, 2, 12, 0, 103, 0, 0 },
    { SS_POLY_4FT, 2, 13, 0, 104, 0, 0 },
    { SS_POLY_4FT, 2, 14, 0, 105, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 108, 0, 0 },
    { SS_POLY_4FT, 0, 1, 0, 109, 0, 0 },
    { SS_POLY_4FT, 0, 2, 0, 110, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 112, 0, 0 },
    { SS_POLY_4FT, 5, 0, 0, 113, 0, 0 },
    { SS_POLY_4FT, 8, 0, 0, 114, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 115, 1, 0 },
    { SS_POLY_4FT, 1, 1, 0, 116, 1, 0 },
    { SS_POLY_4FT, 1, 2, 0, 117, 1, 0 },
    { SS_POLY_4FT, 1, 3, 0, 118, 1, 0 },
    { SS_POLY_4FT, 1, 4, 0, 119, 1, 0 },
    { SS_POLY_4FT, 1, 5, 0, 120, 1, 0 },
    { SS_POLY_4FT, 1, 6, 0, 121, 1, 0 },
    { SS_POLY_4FT, 1, 7, 0, 122, 1, 0 },
    { SS_POLY_4FT, 1, 8, 0, 123, 1, 0 },
    { SS_POLY_4FT, 1, 9, 0, 124, 1, 0 },
    { SS_POLY_4FT, 1, 10, 0, 125, 1, 0 },
    { SS_POLY_4FT, 1, 11, 0, 126, 1, 0 },
    { SS_POLY_4FT, 1, 12, 0, 127, 1, 0 },
    { SS_POLY_4FT, 1, 13, 0, 128, 1, 0 },
    { SS_POLY_4FT, 1, 14, 0, 129, 1, 0 },
    { SS_POLY_4FT, 1, 15, 0, 130, 1, 0 },
    { SS_POLY_4FT, 1, 16, 0, 131, 1, 0 },
    { SS_POLY_4FT, 1, 17, 0, 135, 1, 0 },
    { SS_POLY_4FT, 7, 0, 0, 302, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 303, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 304, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 305, 0, 0 },
    { SS_POLY_4FT, 9, 0, 0, 151, 0, 0 },
    { SS_POLY_4FT, 9, 1, 0, 152, 0, 0 },
    { SS_POLY_4FT, 9, 2, 0, 153, 0, 0 },
    { SS_POLY_4FT, 9, 3, 0, 154, 0, 0 },
    { SS_POLY_4FT, 9, 4, 0, 155, 0, 0 },
    { SS_POLY_4FT, 9, 5, 0, 156, 0, 0 },
    { SS_POLY_4FT, 9, 6, 0, 157, 0, 0 },
    { SS_POLY_4FT, 9, 7, 0, 158, 0, 0 },
    { SS_POLY_4FT, 9, 8, 0, 159, 0, 0 },
    { SS_POLY_4FT, 9, 9, 0, 160, 0, 0 },
    { SS_POLY_4FT, 9, 10, 0, 161, 0, 0 },
    { SS_POLY_4FT, 9, 11, 0, 162, 0, 0 },
    { SS_POLY_4FT, 9, 12, 0, 163, 0, 0 },
    { SS_POLY_4FT, 9, 13, 0, 164, 0, 0 },
    { SS_POLY_4FT, 9, 14, 0, 165, 0, 0 },
    { SS_POLY_4FT, 1, cStageSelect::KIND_HOMELAND, 0, 166, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 133, 2, 0 },
    { SS_POLY_4FT, 4, 0, 0, 134, 0, 0 },
    { SS_POLY_4FT, 1, 0, 0, 132, 1, 0 },
    { SS_POLY_4FT, 0, 0, 0, 169, 3, 0 },
    { SS_POLY_4FT, 10, 0, 0, 136, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 137, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 138, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 139, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 140, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 141, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 142, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 143, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 144, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 145, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 146, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 147, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 148, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 149, 0, 0 },
    { SS_POLY_4FT, 10, 0, 0, 150, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 307, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 308, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 309, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 310, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 311, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 312, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 313, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 314, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 315, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 316, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 317, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 318, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 319, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 320, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 321, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 322, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 323, 0, 0 },
    { SS_POLY_4FT, 0, 0, 0, 324, 0, 0 },
    { SS_POLY_MSG_2, 51, 0, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, 1, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, 2, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, 3, 0, 0, 0, 0 },
    { SS_POLY_MSG_2, 51, 4, 0, 0, 0, 0 },
    { SS_POLY_END, 255, 255, 255, 0, 0, 0 }
};

/* The territories at the start: owner, 0xFF, the neighbours as bits */
COUNTRY_INIT_DATA country_init_data[COUNTRY_MAX] = {
    { LORD_ITSUKI, 0xFF, 0x6 },
    { LORD_KENSHIN, 0xFF, 0x15 },
    { LORD_MASAMUNE, 0xFF, 0x4B },
    { LORD_HOUJO, 0xFF, 0x44 },
    { LORD_SHINGEN, 0xFF, 0x62 },
    { LORD_SHINGEN, 0xFF, 0xD0 },
    { LORD_TOKUGAWA, 0xFF, 0x13C },
    { LORD_TOSHIIE, 0xFF, 0x620 },
    { LORD_IMAGAWA, 0xFF, 0x640 },
    { LORD_NOBUNAGA, 0xFF, 0x580 },
    { LORD_MITSUHIDE, 0xFF, 0x1B80 },
    { LORD_MOURI, 0xFF, 0x3400 },
    { LORD_CHOSOGABE, 0xFF, 0x6C00 },
    { LORD_XAVIER, 0xFF, 0x5800 },
    { LORD_SHIMADSU, 0xFF, 0x3000 }
};

/* The lords at the start, for each playable character: isAlive, master, battleRate, the territories as bits */
GENERAL_INIT_DATA general_init_data[][GENERAL_MAX] = {
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_NONE, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, LORD_NOBUNAGA, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_NONE, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NONE, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 0, LORD_TOSHIIE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 0, LORD_NOBUNAGA, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 1, LORD_NONE, 11, 0x80 },
        { 1, LORD_NONE, 11, 0x4 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x200 },
        { 0, LORD_NOBUNAGA, 11, 0x200 },
        { 1, LORD_NONE, 11, 0x30 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 0, LORD_NOBUNAGA, 11, 0x600 },
        { 1, LORD_NONE, 11, 0x1 },
        { 0, LORD_SHINGEN, 11, 0x30 },
        { 1, LORD_NONE, 11, 0x400 },
        { 1, LORD_NONE, 11, 0x2000 },
        { 1, LORD_NONE, 11, 0x4000 },
        { 0, LORD_TOKUGAWA, 11, 0x40 },
        { 0, LORD_TOSHIIE, 11, 0x80 },
        { 0, LORD_KENSHIN, 11, 0x2 },
        { 1, LORD_NONE, 11, 0x8 },
        { 1, LORD_NONE, 11, 0x800 },
        { 1, LORD_NONE, 11, 0x40 },
        { 1, LORD_NONE, 11, 0x1000 },
        { 1, LORD_NONE, 11, 0x100 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    },
    {
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 },
        { 0, 0, 0, 0 }
    }
};

/* A territory of each lord at the start, as a bit; Shingen holds two. Nothing reads it. */
int ConvertOriginalStageData[] = {
    0x80, 0x4, 0x10, 0x200, 0x200, 0x10, 0x2, 0x200, 0x1, 0x10, 0x400,
    0x2000, 0x4000, 0x40, 0x80, 0x2, 0x8, 0x800, 0x40, 0x1000, 0x100, 0x0
};

/* The STAGE_PLACE whose image is on the panel of each lord; the last two are PANEL_LORD_HONNOUJI_A and _B */
u8 convert_stage_photo_data[] = {
    7, 2, 0, 9, 0, 4, 1, 0, 0, 0, 10,
    13, 14, 0, 0, 0, 3, 11, 6, 12, 8, 9,
    16
};

/* The STAGE_PLACE of each lord: his territory, and the name of its stage */
u8 convert_stage_name_data[] = {
    7, 2, 5, 9, 9, 4, 1, 9, 0, 4, 10,
    13, 14, 6, 7, 1, 3, 11, 6, 12, 8, 0
};

/* The same as a STAGE, but with other stages for LORD_YUKIMURA and LORD_MATSU */
int convert_stage_number_data[] = {
    13, 9, 0, 8, 8, 0, 3, 8, 1, 0, 15,
    14, 5, 6, 8, 3, 2, 4, 6, 7, 12, 0
};

/* The STAGE of each STAGE_PLACE */
int convert_stage_to_stage_data[] = {
    1, 3, 9, 2, 0, 11, 6, 13, 12,
    8, 15, 4, 7, 14, 5, 17, 10, 16
};

/* The reverse: the bit of the STAGE_PLACE of each STAGE */
int convert_stage_to_stage_data2[] = {
    0x10, 0x1, 0x8, 0x2, 0x800, 0x4000,
    0x40, 0x1000, 0x200, 0x4, 0x10000, 0x20,
    0x100, 0x80, 0x2000, 0x400, 0x20000, 0x8000
};

/* Nearly the same as convert_stage_to_stage_data; nothing reads it, so its purpose is not known. */
int convert_last_result_stage_data[] = {
    1, 3, 9, 2, 0, 11, 6, 13, 12,
    8, 15, 4, 7, 14, 5, 17, 16, 0
};

/* The index of the image and of the name of each lord, counted from cStageSelect::WORK_LORD and WORK_LORD_NAME */
u8 convert_EMID_to_name_data[] = {
    6, 2, 0, 8, 0, 4, 1, 0, 0, 0, 9,
    12, 13, 0, 0, 0, 3, 10, 5, 11, 7, 0
};

/* The master of each lord, or the lord himself. Nothing reads it. */
u8 convert_boss_number_data[] = {
    LORD_NOBUNAGA, LORD_MASAMUNE, LORD_SHINGEN, LORD_NOBUNAGA, LORD_NOBUNAGA,
    LORD_SHINGEN, LORD_KENSHIN, LORD_NOBUNAGA, LORD_ITSUKI, LORD_SHINGEN,
    LORD_NOBUNAGA, LORD_XAVIER, LORD_SHIMADSU, LORD_TADAKATSU, LORD_NOBUNAGA,
    LORD_KENSHIN, LORD_HOUJO, LORD_MOURI, LORD_TOKUGAWA, LORD_CHOSOGABE,
    LORD_IMAGAWA, 0
};

/* The index of each lord in all groups of messages that name lords */
u8 convert_after_result_msg_data[] = {
    0, 1, 2, 3, 3, 2, 4, 3, 5, 2, 6,
    7, 8, 9, 0, 4, 10, 11, 9, 12, 13, 0
};

/* The colour of each lord on the map */
f32 stage_map_color_data[][3] = {
    { 87.0f, 135.0f, 57.0f },
    { 127.0f, 127.0f, 47.0f },
    { 97.0f, 27.0f, 17.0f },
    { 45.0f, 13.0f, 0.0f },
    { 45.0f, 13.0f, 0.0f },
    { 97.0f, 27.0f, 17.0f },
    { 117.0f, 117.0f, 170.0f },
    { 45.0f, 13.0f, 0.0f },
    { 127.0f, 57.0f, 107.0f },
    { 97.0f, 27.0f, 17.0f },
    { 41.0f, 23.0f, 43.0f },
    { 48.0f, 51.0f, 33.0f },
    { 4.0f, 65.0f, 44.0f },
    { 88.0f, 78.0f, 36.0f },
    { 87.0f, 135.0f, 57.0f },
    { 117.0f, 117.0f, 170.0f },
    { 40.0f, 84.0f, 107.0f },
    { 117.0f, 83.0f, 40.0f },
    { 88.0f, 78.0f, 36.0f },
    { 60.0f, 23.0f, 116.0f },
    { 90.0f, 75.0f, 57.0f }
};

/* How a territory flashes that changes hands; only setup_MAP_flash_color() reads it */
SSMapFlashData map_flash_color_data[] = {
    { { 0.0f, 0.0f, 0.0f, 127.0f }, 30 },
    { { 888.0f, 888.0f, 888.0f, 127.0f }, 40 },
    { { 0.0f, 0.0f, 0.0f, 127.0f }, 30 },
    { { 888.0f, 888.0f, 888.0f, 127.0f }, 40 },
    { { 0.0f, 0.0f, 0.0f, 127.0f }, 30 },
    { { 888.0f, 888.0f, 888.0f, 127.0f }, 40 },
    { { 0.0f, 0.0f, 0.0f, 127.0f }, 30 },
    { { 999.0f, 999.0f, 999.0f, 999.0f }, 255 }
};

/* How many lords the battles between AI lords leave, with the player, by the number of battles that the player has
   fought; for each course of the war */
u8 CPU_battle_judge_data[][BATTLE_MAX] = {
    { 14, 10, 9, 7, 4, 2, 2, 1 },
    { 14, 11, 9, 6, 3, 2, 2, 1 },
    { 14, 10, 8, 5, 3, 2, 2, 1 },
    { 14, 10, 8, 6, 4, 2, 2, 1 },
    { 12, 9, 6, 3, 2, 2, 1, 1 },
    { 12, 10, 7, 4, 2, 2, 1, 1 },
    { 12, 8, 6, 5, 3, 2, 2, 1 },
    { 12, 9, 6, 5, 3, 2, 2, 1 },
    { 12, 10, 8, 5, 3, 2, 2, 1 },
    { 12, 9, 6, 3, 2, 2, 1, 1 },
    { 14, 9, 7, 5, 3, 2, 2, 1 },
    { 14, 10, 8, 5, 3, 2, 2, 1 }
};

/* The courses of the war for each character; one is taken at random */
u8 CPUProgressData[][4] = {
    { 6, 7, 6, 7 },
    { 0, 1, 2, 3 },
    { 10, 10, 11, 11 },
    { 4, 5, 4, 5 },
    { 8, 9, 8, 9 },
    { 10, 10, 11, 11 },
    { 0, 1, 2, 3 },
    { 8, 9, 8, 9 },
    { 0, 1, 2, 3 },
    { 10, 10, 11, 11 },
    { 4, 5, 4, 5 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 6, 7, 6, 7 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 1, 2, 3 },
    { 0, 0, 0, 0 }
};

/* The number of battles after which the player is attacked, for each course of the war; 254 = never */
u8 CPU_battle_defence_data[] = {
    254, 254, 4, 3, 254, 3, 4,
    254, 3, 254, 254, 4
};

/* The rank of each lord in the first war, for each playable character: a lord attacks only those with a larger number;
   255 = no rank */
u8 CPU_power_rank_data[][GENERAL_MAX] = {
    { 14, 9, 255, 11, 255, 7, 8, 255, 10, 255, 12, 2, 1, 255, 255, 255, 6, 3, 5, 4, 13 },
    { 13, 14, 255, 1, 255, 2, 3, 255, 4, 255, 6, 10, 5, 255, 255, 255, 8, 9, 7, 11, 12 },
    { 13, 1, 255, 5, 255, 14, 2, 255, 10, 255, 8, 12, 7, 255, 255, 255, 4, 9, 3, 11, 6 },
    { 13, 2, 255, 14, 255, 1, 4, 255, 7, 255, 12, 8, 5, 255, 255, 255, 6, 11, 10, 9, 3 },
    { 13, 8, 255, 14, 255, 4, 1, 255, 2, 255, 12, 6, 7, 255, 255, 255, 5, 10, 3, 9, 11 },
    { 5, 12, 255, 4, 255, 14, 1, 255, 13, 255, 9, 8, 10, 255, 255, 255, 3, 6, 2, 11, 7 },
    { 7, 2, 255, 4, 255, 1, 14, 255, 9, 255, 3, 11, 5, 255, 255, 255, 8, 12, 10, 6, 13 },
    { 13, 11, 255, 14, 255, 9, 10, 255, 2, 255, 12, 3, 5, 255, 255, 255, 7, 8, 4, 6, 1 },
    { 12, 6, 255, 2, 255, 3, 7, 255, 14, 255, 8, 1, 9, 255, 255, 255, 10, 4, 5, 11, 13 },
    { 13, 1, 255, 2, 255, 14, 4, 255, 5, 255, 6, 7, 8, 255, 255, 255, 3, 10, 11, 9, 12 },
    { 13, 12, 255, 11, 255, 7, 1, 255, 5, 255, 14, 9, 6, 255, 255, 255, 8, 2, 3, 10, 4 },
    { 13, 11, 255, 12, 255, 7, 8, 255, 1, 255, 9, 14, 10, 255, 255, 255, 6, 4, 5, 3, 2 },
    { 13, 6, 255, 5, 255, 3, 2, 255, 10, 255, 9, 11, 14, 255, 255, 255, 4, 7, 1, 8, 12 },
    { 13, 6, 255, 7, 255, 3, 8, 255, 5, 255, 10, 12, 1, 255, 255, 255, 11, 9, 14, 4, 2 },
    { 14, 2, 255, 11, 255, 4, 3, 255, 1, 255, 12, 9, 10, 255, 255, 255, 5, 7, 6, 8, 13 },
    { 13, 3, 255, 2, 255, 1, 14, 255, 9, 255, 8, 11, 4, 255, 255, 255, 12, 7, 6, 10, 5 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 }
};

/* How the parts of type 3 move: targetX, targetY, speedX, addX, speedY, addY; no part has this type */
SSMoveData ss_type03_speed_data[] = {
    { 0.0f, 0.0f, 0.0f, 0.0f, 6.0f, 0.4f },
    { 0.0f, 337.0f, 0.0f, 0.0f, -6.0f, -0.4f },
    { 128.0f, 0.0f, -6.0f, -0.8f, 0.0f, 0.0f },
    { 384.0f, 344.0f, 6.0f, 0.8f, 0.0f, 0.0f },
    { 320.0f, 65.0f, -8.0f, -1.0f, 0.0f, 0.0f },
    { 512.0f, 384.0f, -8.0f, -1.0f, 0.0f, 0.0f },
    { 510.0f, 357.0f, -8.0f, -1.0f, 0.0f, 0.0f }
};

/* The positions of the texts of type 50; no part has this type */
SSLetterData ss_letter_pos_data[] = {
    { 120.0f, 320.0f, 1.0f, 1.0f, 0 },
    { 320.0f, 434.0f, 1.0f, 1.0f, 0 }
};

/* The colours of the texts and numbers */
f32 ss_letter_color_data[][4] = {
    { 150.0f, 150.0f, 150.0f, 127.0f },
    { 96.0f, 96.0f, 196.0f, 128.0f },
    { 196.0f, 96.0f, 96.0f, 128.0f },
    { 150.0f, 85.0f, 20.0f, 127.0f }
};

/* The positions of the numbers, by cStageSelect::NUMBER_KIND */
SSNumberData ss_numerical_pos_data[] = {
    { 65.0f, 246.0f, 0.8f, 0.8f, 0, true, 2, 0x20, 10, 2 },
    { 196.0f, 246.0f, 0.8f, 0.8f, 0, true, 1, 0x20, 10, 1 },
    { 251.0f, 258.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 10, 5 },
    { 251.0f, 273.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 10, 5 },
    { 251.0f, 289.0f, 0.8f, 0.8f, 0, true, 0, 0x20, 10, 5 },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0, false, 0, 0x0, 0, 0 },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0, false, 0, 0x0, 0, 0 },
    { 0.0f, 0.0f, 0.0f, 0.0f, 0, false, 0, 0x0, 0, 0 }
};

/* The positions of the messages */
SSLetterData ss_msg_pos_data[] = {
    { 18.0f, 350.0f, 1.0f, 1.0f, 0 }
};

/* How the panels move to the right, for each number of panels */
SSPanelMoveData photo_panel_Rdata[][cStageSelect::PANEL_MAX] = {
    {
        { 12.0f, -4.0f, 2.0f, 0.0f, 400.0f, 400.0f, 1.0f, 1.0f, 8 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 12.0f, -6.0f, 2.0f, 0.0f, 30.0f, 10.0f, 1.0f, 1.0f, 8 },
        { -400.0f, 400.0f, -2.0f, 0.0f, 20.0f, 4.0f, 1.0f, 5.0f, 9 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 12.0f, -6.0f, 2.0f, 0.0f, 30.0f, 10.0f, 1.0f, 1.0f, 8 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 9 },
        { -400.0f, 400.0f, -2.0f, 0.0f, 20.0f, 4.0f, 1.0f, 5.0f, 10 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 12.0f, -6.0f, 2.0f, 0.0f, 30.0f, 10.0f, 1.0f, 1.0f, 8 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 9 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 10 },
        { -400.0f, 400.0f, -2.0f, 0.0f, 20.0f, 4.0f, 1.0f, 5.0f, 11 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 12.0f, -6.0f, 2.0f, 0.0f, 30.0f, 10.0f, 1.0f, 1.0f, 8 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 9 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 10 },
        { 6.0f, 0.0f, 2.0f, 0.0f, 10.0f, 10.0f, 1.0f, 1.0f, 11 },
        { -400.0f, 400.0f, -2.0f, 0.0f, 20.0f, 4.0f, 1.0f, 5.0f, 12 }
    }
};

/* The same to the left */
SSPanelMoveData photo_panel_Ldata[][cStageSelect::PANEL_MAX] = {
    {
        { 12.0f, -4.0f, 2.0f, 0.0f, 400.0f, 400.0f, 1.0f, 1.0f, 8 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 400.0f, 1.0f, 4.0f, -0.0f, 100.0f, 100.0f, 1.0f, 30.0f, 8 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -400.0f, -400.0f, -1.0f, -1.0f, 9 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 400.0f, 1.0f, 4.0f, -0.0f, 100.0f, 100.0f, 1.0f, 30.0f, 8 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -400.0f, -400.0f, -1.0f, -1.0f, 9 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 10 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 400.0f, 1.0f, 4.0f, -0.0f, 100.0f, 100.0f, 1.0f, 30.0f, 8 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -400.0f, -400.0f, -1.0f, -1.0f, 9 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 10 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 11 },
        { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0 }
    },
    {
        { 400.0f, 1.0f, 4.0f, -0.0f, 100.0f, 100.0f, 1.0f, 30.0f, 8 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -400.0f, -400.0f, -1.0f, -1.0f, 9 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 10 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 11 },
        { -6.0f, 0.0f, -2.0f, 0.0f, -10.0f, -10.0f, -1.0f, -1.0f, 12 }
    }
};

/* How the layers slide, by cStageSelect::SLIDE_KIND: targetX, targetY, speedX, addX, speedY, addY */
SSMoveData ss_BG_speed_data[] = {
    { -512.0f, 0.0f, -512.0f, -4.0f, 0.0f, 0.0f },
    { -512.0f, 0.0f, -36.0f, -4.0f, 0.0f, 0.0f },
    { -300.0f, 0.0f, -36.0f, -4.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 36.0f, 4.0f, -0.0f, -0.0f }
};

/* The frames of the animations. Nothing reads it. */
SSUVData ss_uv_anime_data[][4] = {
    {
        { 3, 0, 0, 6 },
        { 3, 1, 0, 6 },
        { 3, 0, 1, 6 },
        { 3, 1, 1, 6 }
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

/* The flashing colours: a row for each of FLASH_SELECT to FLASH_3, then one for each lord: from his colour to white and back */
SSFlashData FlashColorData[] = {
    { { { { 127.0f, 0.0f, 0.0f, 128.0f }, 128.0f, 0.0f, 10, 0 },
        { { 127.0f, 90.0f, 0.0f, 128.0f }, 1.0f, 0.1f, 10, 32767 } } },
    { { { { 127.0f, 127.0f, 127.0f, 128.0f }, -1.0f, -0.1f, 0, 0 },
        { { 64.0f, 64.0f, 64.0f, 128.0f }, 1.0f, 0.1f, 0, 32767 } } },
    { { { { 127.0f, 0.0f, 0.0f, 128.0f }, -128.0f, -0.0f, 6, 0 },
        { { 48.0f, 0.0f, 0.0f, 128.0f }, 128.0f, 0.0f, 2, 12 } } },
    { { { { 127.0f, 127.0f, 127.0f, 128.0f }, -1.0f, -0.1f, 0, 0 },
        { { 64.0f, 64.0f, 64.0f, 128.0f }, 1.0f, 0.1f, 0, 32767 } } },
    { { { { 87.0f, 135.0f, 57.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 127.0f, 127.0f, 47.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 97.0f, 27.0f, 17.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 45.0f, 13.0f, 0.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 45.0f, 13.0f, 0.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 97.0f, 27.0f, 17.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 117.0f, 117.0f, 170.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 45.0f, 13.0f, 0.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 127.0f, 57.0f, 107.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 97.0f, 27.0f, 17.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 41.0f, 23.0f, 43.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 48.0f, 51.0f, 33.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 4.0f, 65.0f, 44.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 88.0f, 78.0f, 36.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 87.0f, 135.0f, 57.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 117.0f, 117.0f, 170.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 40.0f, 84.0f, 107.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 117.0f, 83.0f, 40.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 88.0f, 78.0f, 36.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 60.0f, 23.0f, 116.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } },
    { { { { 90.0f, 75.0f, 57.0f, 128.0f }, 2.5f, 0.2f, 0, 0 },
        { { 127.0f, 127.0f, 127.0f, 128.0f }, -2.0f, -0.4f, 10, 2 } } }
};

/* The position of the fire in each territory; the purpose of the last two values is not known. Nothing reads it:
   SetupFireEffect() takes MapPointPosData. */
f32 FirePosData[COUNTRY_MAX][4] = {
    { 412.0f, 44.0f, -1.0f, -1.0f },
    { 376.0f, 106.0f, -1.0f, -1.0f },
    { 395.0f, 118.0f, -1.0f, -1.0f },
    { 352.0f, 195.0f, -1.0f, -1.0f },
    { 330.0f, 168.0f, -1.0f, -1.0f },
    { 310.0f, 166.0f, -1.0f, -1.0f },
    { 295.0f, 208.0f, -1.0f, -1.0f },
    { 264.0f, 164.0f, -1.0f, -1.0f },
    { 261.0f, 200.0f, -1.0f, -1.0f },
    { 249.0f, 189.0f, -1.0f, -1.0f },
    { 227.0f, 206.0f, -1.0f, -1.0f },
    { 158.0f, 190.0f, -1.0f, -1.0f },
    { 158.0f, 227.0f, -1.0f, -1.0f },
    { 81.0f, 230.0f, -1.0f, -1.0f },
    { 71.0f, 273.0f, -1.0f, -1.0f }
};

/* The ranks for a later war: one row is taken at random */
u8 CPU_power_rank_data2[][GENERAL_MAX] = {
    { 1, 4, 255, 14, 255, 6, 9, 255, 13, 255, 2, 11, 12, 255, 255, 255, 5, 3, 7, 9, 8 },
    { 8, 11, 255, 1, 255, 13, 3, 255, 7, 255, 9, 5, 6, 255, 255, 255, 12, 9, 14, 4, 2 },
    { 2, 5, 255, 8, 255, 7, 9, 255, 14, 255, 3, 12, 13, 255, 255, 255, 6, 4, 1, 11, 9 },
    { 9, 12, 255, 2, 255, 14, 4, 255, 1, 255, 9, 6, 7, 255, 255, 255, 13, 11, 8, 5, 3 },
    { 3, 6, 255, 9, 255, 1, 11, 255, 8, 255, 4, 13, 14, 255, 255, 255, 7, 5, 2, 12, 10 },
    { 10, 13, 255, 3, 255, 8, 5, 255, 2, 255, 11, 7, 1, 255, 255, 255, 14, 12, 9, 6, 4 },
    { 4, 7, 255, 10, 255, 2, 12, 255, 9, 255, 5, 14, 8, 255, 255, 255, 1, 6, 3, 13, 11 },
    { 11, 14, 255, 4, 255, 9, 6, 255, 3, 255, 12, 1, 2, 255, 255, 255, 8, 13, 10, 7, 5 },
    { 5, 1, 255, 11, 255, 3, 13, 255, 10, 255, 6, 8, 9, 255, 255, 255, 2, 7, 4, 14, 12 },
    { 12, 8, 255, 5, 255, 10, 7, 255, 4, 255, 13, 2, 3, 255, 255, 255, 9, 14, 11, 1, 6 },
    { 6, 2, 255, 12, 255, 4, 14, 255, 11, 255, 7, 9, 10, 255, 255, 255, 3, 1, 5, 8, 13 },
    { 13, 9, 255, 6, 255, 11, 1, 255, 5, 255, 14, 3, 4, 255, 255, 255, 10, 8, 12, 2, 7 },
    { 7, 3, 255, 13, 255, 5, 8, 255, 12, 255, 1, 10, 11, 255, 255, 255, 4, 2, 6, 9, 14 },
    { 14, 10, 255, 7, 255, 12, 2, 255, 6, 255, 8, 4, 5, 255, 255, 255, 11, 9, 13, 3, 1 },
    { 1, 4, 255, 14, 255, 6, 9, 255, 13, 255, 2, 11, 12, 255, 255, 255, 5, 3, 7, 9, 8 },
    { 8, 11, 255, 1, 255, 13, 3, 255, 7, 255, 9, 5, 6, 255, 255, 255, 12, 9, 14, 4, 2 },
    { 2, 5, 255, 8, 255, 7, 9, 255, 14, 255, 3, 12, 13, 255, 255, 255, 6, 4, 1, 11, 9 },
    { 9, 12, 255, 2, 255, 14, 4, 255, 1, 255, 9, 6, 7, 255, 255, 255, 13, 11, 8, 5, 3 },
    { 3, 6, 255, 9, 255, 1, 11, 255, 8, 255, 4, 13, 14, 255, 255, 255, 7, 5, 2, 12, 10 },
    { 10, 13, 255, 3, 255, 8, 5, 255, 2, 255, 11, 7, 1, 255, 255, 255, 14, 12, 9, 6, 4 },
    { 4, 7, 255, 10, 255, 2, 12, 255, 9, 255, 5, 14, 8, 255, 255, 255, 1, 6, 3, 13, 11 },
    { 11, 14, 255, 4, 255, 9, 6, 255, 3, 255, 12, 1, 2, 255, 255, 255, 8, 13, 10, 7, 5 },
    { 5, 1, 255, 11, 255, 3, 13, 255, 10, 255, 6, 8, 9, 255, 255, 255, 2, 7, 4, 14, 12 },
    { 12, 8, 255, 5, 255, 10, 7, 255, 4, 255, 13, 2, 3, 255, 255, 255, 9, 14, 11, 1, 6 },
    { 6, 2, 255, 12, 255, 4, 14, 255, 11, 255, 7, 9, 10, 255, 255, 255, 3, 1, 5, 8, 13 },
    { 13, 9, 255, 6, 255, 11, 1, 255, 5, 255, 14, 3, 4, 255, 255, 255, 10, 8, 12, 2, 7 },
    { 7, 3, 255, 13, 255, 5, 8, 255, 12, 255, 1, 10, 11, 255, 255, 255, 4, 2, 6, 9, 14 },
    { 14, 10, 255, 7, 255, 12, 2, 255, 6, 255, 8, 4, 5, 255, 255, 255, 11, 9, 13, 3, 1 },
    { 1, 4, 255, 14, 255, 6, 9, 255, 13, 255, 2, 11, 12, 255, 255, 255, 5, 3, 7, 9, 8 },
    { 8, 11, 255, 1, 255, 13, 3, 255, 7, 255, 9, 5, 6, 255, 255, 255, 12, 9, 14, 4, 2 },
    { 2, 5, 255, 8, 255, 7, 9, 255, 14, 255, 3, 12, 13, 255, 255, 255, 6, 4, 1, 11, 9 },
    { 9, 12, 255, 2, 255, 14, 4, 255, 1, 255, 9, 6, 7, 255, 255, 255, 13, 11, 8, 5, 3 }
};

/* The position of each territory on the map */
f32 MapPointPosData[COUNTRY_MAX][2] = {
    { 427.0f, 57.0f },
    { 384.0f, 62.0f },
    { 397.0f, 132.0f },
    { 409.0f, 177.0f },
    { 347.0f, 97.0f },
    { 285.0f, 83.0f },
    { 347.0f, 190.0f },
    { 244.0f, 76.0f },
    { 241.0f, 188.0f },
    { 216.0f, 122.0f },
    { 174.0f, 122.0f },
    { 127.0f, 68.0f },
    { 128.0f, 143.0f },
    { 82.0f, 110.0f },
    { 82.0f, 174.0f }
};
