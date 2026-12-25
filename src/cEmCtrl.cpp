/* All characters, enemies, weapons and projectiles of a battle (class cEmCtrl): loads their files, makes them from their number
   (CreateEm), moves them every frame and decides who may attack. */
#include "cEnemyHuman.h"
#include "cEmCtrl.h"
#include "TxtReader2.h"
#include "caplib.h"
#include "cCamera.h"
#include "cComboRewardCtrl.h"
#include "cEm35.h"
#include "cEPl00.h"
#include "cEPl01.h"
#include "cEPl02.h"
#include "cEPl03.h"
#include "cEPl04.h"
#include "cEPl05.h"
#include "cEPl06.h"
#include "cEPl07.h"
#include "cEPl08.h"
#include "cEPl09.h"
#include "cEPl10.h"
#include "cEPl11.h"
#include "cEPl12.h"
#include "cEPl13.h"
#include "cEPl14.h"
#include "cEPl15.h"
#include "cEPl16.h"
#include "cEPl17.h"
#include "cEPl18.h"
#include "cEPl19.h"
#include "cEPl20.h"
#include "cEm17.h"
#include "cEm24.h"
#include "cEm25.h"
#include "cEm26.h"
#include "cEmWep000.h"
#include "cEmWep003.h"
#include "cEmWep007.h"
#include "cEmWep010.h"
#include "cEmWep011.h"
#include "cEmWep013.h"
#include "cEmWep015.h"
#include "cPl00.h"
#include "cPl01.h"
#include "cPl02.h"
#include "cPl03.h"
#include "cPl04.h"
#include "cPl05.h"
#include "cPl06.h"
#include "cPl07.h"
#include "cPl08.h"
#include "cPl09.h"
#include "cPl10.h"
#include "cPl11.h"
#include "cPl12.h"
#include "cPl13.h"
#include "cPl14.h"
#include "cPl15.h"
#include "cPl16.h"
#include "cPl17.h"
#include "cPl18.h"
#include "cPl19.h"
#include "cPl20.h"
#include "cPlWep0000.h"
#include "cPlWep0100.h"
#include "cPlWep0105.h"
#include "cPlWep0200.h"
#include "cPlWep0300.h"
#include "cPlWep0301.h"
#include "cPlWep0307.h"
#include "cPlWep0310.h"
#include "cPlWep0311.h"
#include "cPlWep0312.h"
#include "cPlWep0400.h"
#include "cPlWep0405.h"
#include "cPlWep0406.h"
#include "cPlWep0500.h"
#include "cPlWep0600.h"
#include "cPlWep0601.h"
#include "cPlWep0602.h"
#include "cPlWep0700.h"
#include "cPlWep0800.h"
#include "cPlWep0806.h"
#include "cPlWep0900.h"
#include "cPlWep0905.h"
#include "cPlWep0907.h"
#include "cPlWep1000.h"
#include "cPlWep1005.h"
#include "cPlWep1100.h"
#include "cPlWep1107.h"
#include "cPlWep1200.h"
#include "cPlWep1300.h"
#include "cPlWep1400.h"
#include "cPlWep1401.h"
#include "cPlWep1402.h"
#include "cPlWep1500.h"
#include "cPlWep1505.h"
#include "cPlWep1507.h"
#include "cPlWep1600.h"
#include "cTobiBase.h"
#include "cEmBase.h"
#include "cEmGroupInfo.h"
#include "cEmWep.h"
#include "cEffSys.h"
#include "cCockpit.h"
#include "cGame.h"
#include "cMemory.h"
#include "cObjLoad.h"
#include "cPartsMangager.h"
#include "cPl.h"
#include "cPlCtrl.h"
#include "cPlWep.h"
#include "cPlMain.h"
#include "cRoom.h"
#include "cScroll.h"
#include "cSndSE.h"
#include "cTobiCtrl.h"
#include "em_sub.h"
#include "global.h"
#include "hdd.h"
#include "libc.h"
#include "libgs.h"
#include "main.h"
#include "stdio.h"
#include "sub.h"

#define SOURCE_FILE "D:/muhon/prog/cEmCtrl.cpp"

enum
{
    FILE_EM_PARAM = 0x1530,   /* the stats of the enemies */
    FILE_EM_SET_TOP = 0x1531, /* the units of each battle */
    GROUP_FREE_NUM = 25,      /* groups for enemies that appear later */
    EM_WEP_MAX = 0x75,        /* weapons and projectiles that are in memory at the same time */
    PARTS_WORK_SIZE = 0x290,  /* size of one slot in HEAP_PARTS */
    PARTS_WORK_REST = 54,     /* number of slots that always stay free */
    FILE_EMI_MACHINE = 0xFEE, /* the effects of EM_TYPE_MACHINE */
    FILE_EMI_UMA = 0xFEF      /* the effects of EM_TYPE_KIBA and the horses */
};

/* The sounds of cEmCtrl::seBankNo that only this file plays; the others are in cEmCtrl.h */
enum
{
    SE_ATK_SHIELD = 0x19
};

/* The sounds of cEmCtrl::dmSeBankNo */
enum
{
    SE_ATK_SWORD = 0xC8,
    SE_ATK_SPEAR = 0xCB
};

/* A distance that means: nobody found. */
#define DIST_NONE 9999999.0f

/* Removes an object from its slot in one of the heaps for objects of the same size. */
#define DELETE_WORK(work, kind, line)                                \
    {                                                                \
        Memory.set_heapKindCheckFlag(1);                             \
        Memory.freeHeapKindCheck(work, kind, 0, SOURCE_FILE, line);  \
        Memory.set_heapKindCheckFlag(0);                             \
        delete work;                                                 \
    }

/* The case labels of one kind of soldier, for all 14 armies. */
#define CASE_ZAKO(kind)                                 \
    case EM_ID_ZAKO_TOP + (kind):                       \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM + (kind):      \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 2 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 3 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 4 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 5 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 6 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 7 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 8 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 9 + (kind):  \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 10 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 11 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 12 + (kind): \
    case EM_ID_ZAKO_TOP + EM_ID_ZAKO_NUM * 13 + (kind)

cEmCtrl EmCtrl;

/* The weapons of each character, in the order of the eEmId from EM_ID_WEP_PL00 ... on. Pl00 has six; the entries after them
   repeat the first one. What the models are, where the code does not say it:
   Pl01: 637 to 654 and 656 to 659 sheaths, the first two of four empty, the others with the swords in them;
         645 to 648 and 656 to 659 are only a clasp, in which the swords are bare
   Pl02: 666 to 671 arm guards, a pair for each of the weapons 3 to 5
   Pl03: 673 the gun for the left hand, 679 a triangle, 682 to 684 the three forms of the cloak
   Pl06: 708 the empty sheath, 709 and 714 to 717 each sword in it, 718 a rose and 719 a bunch of roses in paper
   Pl07: 720 to 725 bows, 727 an arrow
   Pl08: 731 to 736 hammers, 737 a snowman
   Pl09: 752 the double, 754 a dark bird that carries him; Pl15: 824 the double, 825 a throwing star (the "armour"), 826 a white owl
   Pl10: 757 to 761 scythes, 762 a skull (the "armour"), 763 and 764 a knife and a fork
   Pl11: 768 to 772 cannons, 775 a small angel (the "armour"), 776 an open book, 777 a gun on a stand, 778 a megaphone
   Pl12: 785 a jar on a cord; Pl13: 795 a pack with two nozzles, 797 a shield, 798 a wheel
   Pl14: 802 the sheath, 803 and 808 to 811 each sword in it, 812 a ladle and 813 its pot
   Pl16: 830 a shoulder plate */
PL_WEP_DATA Pl00_wep_data_tbl[11] = {
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE},
    {622, 2753, 3769, FILE_NONE, FILE_NONE, FILE_NONE},
    {623, 2754, 3770, FILE_NONE, FILE_NONE, FILE_NONE},
    {624, 2755, 3771, FILE_NONE, FILE_NONE, FILE_NONE},
    {625, 2756, 3772, FILE_NONE, FILE_NONE, FILE_NONE},
    {626, 2757, 3773, 2510, FILE_NONE, FILE_NONE},
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE},
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE},
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE},
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE},
    {621, 2752, 3768, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl01_wep_data_tbl[28] = {
    {632, 2758, 3774, FILE_NONE, FILE_NONE, FILE_NONE},
    {633, 2759, 3775, FILE_NONE, FILE_NONE, FILE_NONE},
    {634, 2760, 3776, FILE_NONE, FILE_NONE, FILE_NONE},
    {635, 2761, 3777, FILE_NONE, FILE_NONE, FILE_NONE},
    {636, 2762, 3778, FILE_NONE, FILE_NONE, FILE_NONE},
    {637, 2763, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {638, 2764, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {639, 2765, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {640, 2766, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {641, 2767, 3775, FILE_NONE, FILE_NONE, FILE_NONE},
    {642, 2768, 3775, FILE_NONE, FILE_NONE, FILE_NONE},
    {643, 2769, 3775, FILE_NONE, FILE_NONE, FILE_NONE},
    {644, 2770, 3775, FILE_NONE, FILE_NONE, FILE_NONE},
    {645, 2771, 3776, FILE_NONE, FILE_NONE, FILE_NONE},
    {646, 2772, 3776, FILE_NONE, FILE_NONE, FILE_NONE},
    {647, 2773, 3776, FILE_NONE, FILE_NONE, FILE_NONE},
    {648, 2774, 3776, FILE_NONE, FILE_NONE, FILE_NONE},
    {649, 2775, 3777, FILE_NONE, FILE_NONE, FILE_NONE},
    {650, 2776, 3777, FILE_NONE, FILE_NONE, FILE_NONE},
    {651, 2777, 3777, FILE_NONE, FILE_NONE, FILE_NONE},
    {652, 2778, 3777, FILE_NONE, FILE_NONE, FILE_NONE},
    {653, 2779, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {654, 2780, 3779, FILE_NONE, FILE_NONE, FILE_NONE},
    {655, 2781, 3797, FILE_NONE, FILE_NONE, FILE_NONE},
    {656, 2782, 3797, FILE_NONE, FILE_NONE, FILE_NONE},
    {657, 2783, 3797, FILE_NONE, FILE_NONE, FILE_NONE},
    {658, 2784, 3797, FILE_NONE, FILE_NONE, FILE_NONE},
    {659, 2785, 3797, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl02_wep_data_tbl[12] = {
    {660, 2786, 3802, FILE_NONE, FILE_NONE, FILE_NONE},
    {661, 2787, 3803, FILE_NONE, FILE_NONE, FILE_NONE},
    {662, 2788, 3804, FILE_NONE, FILE_NONE, FILE_NONE},
    {663, 2789, 3805, FILE_NONE, FILE_NONE, FILE_NONE},
    {664, 2790, 3806, FILE_NONE, FILE_NONE, FILE_NONE},
    {665, 2791, 3807, FILE_NONE, FILE_NONE, FILE_NONE},
    {666, 2792, 3808, FILE_NONE, FILE_NONE, FILE_NONE},
    {667, 2793, 3808, FILE_NONE, FILE_NONE, FILE_NONE},
    {668, 2794, 3808, FILE_NONE, FILE_NONE, FILE_NONE},
    {669, 2795, 3808, FILE_NONE, FILE_NONE, FILE_NONE},
    {670, 2796, 3808, FILE_NONE, FILE_NONE, FILE_NONE},
    {671, 2797, 3808, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl03_wep_data_tbl[13] = {
    {672, 2798, 3809, FILE_NONE, FILE_NONE, FILE_NONE},
    {673, 2799, 3810, FILE_NONE, FILE_NONE, FILE_NONE},
    {674, 2800, 3811, FILE_NONE, FILE_NONE, FILE_NONE},
    {675, 2801, 3812, FILE_NONE, FILE_NONE, FILE_NONE},
    {676, 2802, 3813, FILE_NONE, FILE_NONE, FILE_NONE},
    {677, 2803, 3814, FILE_NONE, FILE_NONE, FILE_NONE},
    {678, 2804, 3815, FILE_NONE, FILE_NONE, FILE_NONE},
    {679, 2805, 3810, 2511, FILE_NONE, FILE_NONE},
    {680, 2798, 3809, FILE_NONE, FILE_NONE, FILE_NONE},
    {681, 2798, 3809, FILE_NONE, FILE_NONE, FILE_NONE},
    {682, 2806, 3810, 2512, FILE_NONE, FILE_NONE},
    {683, 2807, 3810, 2512, FILE_NONE, FILE_NONE},
    {684, 2808, 3810, 2512, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl04_wep_data_tbl[11] = {
    {685, 2809, 3820, FILE_NONE, FILE_NONE, FILE_NONE},
    {686, 2810, 3821, FILE_NONE, FILE_NONE, FILE_NONE},
    {687, 2811, 3822, FILE_NONE, FILE_NONE, FILE_NONE},
    {688, 2812, 3823, FILE_NONE, FILE_NONE, FILE_NONE},
    {689, 2813, 3824, FILE_NONE, FILE_NONE, FILE_NONE},
    {690, 2814, 3825, 2513, FILE_NONE, FILE_NONE},
    {691, 2815, 3825, FILE_NONE, FILE_NONE, FILE_NONE},
    {692, 2816, 3827, FILE_NONE, FILE_NONE, FILE_NONE},
    {693, 2809, 3820, FILE_NONE, FILE_NONE, FILE_NONE},
    {694, 2809, 3820, FILE_NONE, FILE_NONE, FILE_NONE},
    {695, 2809, 3820, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl05_wep_data_tbl[6] = {
    {696, 2817, 3828, FILE_NONE, FILE_NONE, FILE_NONE},
    {697, 2818, 3829, FILE_NONE, FILE_NONE, FILE_NONE},
    {698, 2819, 3830, FILE_NONE, FILE_NONE, FILE_NONE},
    {699, 2820, 3831, FILE_NONE, FILE_NONE, FILE_NONE},
    {700, 2821, 3832, FILE_NONE, FILE_NONE, FILE_NONE},
    {701, 2822, 3833, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl06_wep_data_tbl[13] = {
    {707, 2823, 3834, FILE_NONE, FILE_NONE, FILE_NONE},
    {708, 2824, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {709, 2825, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {710, 2826, 3837, FILE_NONE, FILE_NONE, FILE_NONE},
    {711, 2827, 3838, FILE_NONE, FILE_NONE, FILE_NONE},
    {712, 2828, 3839, FILE_NONE, FILE_NONE, FILE_NONE},
    {713, 2829, 3840, FILE_NONE, FILE_NONE, FILE_NONE},
    {714, 2830, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {715, 2831, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {716, 2832, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {717, 2833, 3841, FILE_NONE, FILE_NONE, FILE_NONE},
    {718, 2834, 3845, FILE_NONE, FILE_NONE, FILE_NONE},
    {719, 2835, 3845, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl07_wep_data_tbl[8] = {
    {720, 2836, 3847, 2514, FILE_NONE, FILE_NONE},
    {721, 2837, 3848, 2514, FILE_NONE, FILE_NONE},
    {722, 2838, 3849, 2514, FILE_NONE, FILE_NONE},
    {723, 2839, 3850, 2514, FILE_NONE, FILE_NONE},
    {724, 2840, 3851, 2514, FILE_NONE, FILE_NONE},
    {725, 2841, 3852, 2514, FILE_NONE, FILE_NONE},
    {726, 2841, 3852, 2514, FILE_NONE, FILE_NONE},
    {727, 2842, 3853, 2515, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl08_wep_data_tbl[7] = {
    {731, 2843, 3854, FILE_NONE, FILE_NONE, FILE_NONE},
    {732, 2844, 3855, FILE_NONE, FILE_NONE, FILE_NONE},
    {733, 2845, 3856, FILE_NONE, FILE_NONE, FILE_NONE},
    {734, 2846, 3857, FILE_NONE, FILE_NONE, FILE_NONE},
    {735, 2847, 3858, FILE_NONE, FILE_NONE, FILE_NONE},
    {736, 2848, 3859, FILE_NONE, FILE_NONE, FILE_NONE},
    {737, 2849, 3860, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl09_wep_data_tbl[15] = {
    {742, 2850, 3861, 2516, FILE_NONE, FILE_NONE},
    {743, 2850, 3861, 2517, FILE_NONE, FILE_NONE},
    {744, 2851, 3862, 2516, FILE_NONE, FILE_NONE},
    {745, 2851, 3862, 2517, FILE_NONE, FILE_NONE},
    {746, 2852, 3863, 2516, FILE_NONE, FILE_NONE},
    {747, 2852, 3863, 2517, FILE_NONE, FILE_NONE},
    {748, 2853, 3864, 2516, FILE_NONE, FILE_NONE},
    {749, 2853, 3864, 2517, FILE_NONE, FILE_NONE},
    {750, 2854, 3865, 2516, FILE_NONE, FILE_NONE},
    {751, 2854, 3865, 2517, FILE_NONE, FILE_NONE},
    {752, 2855, 3866, 2581, 2625, FILE_NONE},
    {753, 2856, 3861, 2518, FILE_NONE, FILE_NONE},
    {754, 2857, 3866, 2519, FILE_NONE, FILE_NONE},
    {755, 2858, 3869, 2516, FILE_NONE, FILE_NONE},
    {756, 2858, 3869, 2517, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl10_wep_data_tbl[8] = {
    {757, 2859, 3870, FILE_NONE, FILE_NONE, FILE_NONE},
    {758, 2860, 3871, FILE_NONE, FILE_NONE, FILE_NONE},
    {759, 2861, 3872, FILE_NONE, FILE_NONE, FILE_NONE},
    {760, 2862, 3873, FILE_NONE, FILE_NONE, FILE_NONE},
    {761, 2863, 3874, FILE_NONE, FILE_NONE, FILE_NONE},
    {762, 2864, 3875, 2520, FILE_NONE, FILE_NONE},
    {763, 2865, 3876, FILE_NONE, FILE_NONE, FILE_NONE},
    {764, 2866, 3876, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl11_wep_data_tbl[11] = {
    {768, 2867, 3878, FILE_NONE, FILE_NONE, FILE_NONE},
    {769, 2868, 3879, FILE_NONE, FILE_NONE, FILE_NONE},
    {770, 2869, 3880, FILE_NONE, FILE_NONE, FILE_NONE},
    {771, 2870, 3881, FILE_NONE, FILE_NONE, FILE_NONE},
    {772, 2871, 3882, FILE_NONE, FILE_NONE, FILE_NONE},
    {773, 2867, 3878, FILE_NONE, FILE_NONE, FILE_NONE},
    {774, 2867, 3878, FILE_NONE, FILE_NONE, FILE_NONE},
    {775, 2874, 3886, 2522, FILE_NONE, FILE_NONE},
    {776, 2875, 3886, 2523, FILE_NONE, FILE_NONE},
    {777, 2876, 3886, 2524, FILE_NONE, FILE_NONE},
    {778, 2877, 3888, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl12_wep_data_tbl[7] = {
    {779, 2878, 3889, FILE_NONE, FILE_NONE, FILE_NONE},
    {780, 2879, 3890, FILE_NONE, FILE_NONE, FILE_NONE},
    {781, 2880, 3891, FILE_NONE, FILE_NONE, FILE_NONE},
    {782, 2881, 3892, FILE_NONE, FILE_NONE, FILE_NONE},
    {783, 2882, 3893, FILE_NONE, FILE_NONE, FILE_NONE},
    {784, 2883, 3894, FILE_NONE, FILE_NONE, FILE_NONE},
    {785, 2884, 3895, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl13_wep_data_tbl[9] = {
    {790, 2885, 3896, FILE_NONE, FILE_NONE, FILE_NONE},
    {791, 2886, 3897, FILE_NONE, FILE_NONE, FILE_NONE},
    {792, 2887, 3898, FILE_NONE, FILE_NONE, FILE_NONE},
    {793, 2888, 3899, FILE_NONE, FILE_NONE, FILE_NONE},
    {794, 2889, 3900, FILE_NONE, FILE_NONE, FILE_NONE},
    {795, 2890, 3901, 2525, FILE_NONE, FILE_NONE},
    {796, 2891, 3902, FILE_NONE, FILE_NONE, FILE_NONE},
    {797, 2892, 3901, 2526, FILE_NONE, FILE_NONE},
    {798, 2893, 3901, 2527, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl14_wep_data_tbl[13] = {
    {801, 2894, 3905, FILE_NONE, FILE_NONE, FILE_NONE},
    {802, 2895, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {803, 2896, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {804, 2897, 3908, FILE_NONE, FILE_NONE, FILE_NONE},
    {805, 2898, 3909, FILE_NONE, FILE_NONE, FILE_NONE},
    {806, 2899, 3910, FILE_NONE, FILE_NONE, FILE_NONE},
    {807, 2900, 3911, FILE_NONE, FILE_NONE, FILE_NONE},
    {808, 2901, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {809, 2902, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {810, 2903, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {811, 2904, 3912, FILE_NONE, FILE_NONE, FILE_NONE},
    {812, 2905, 3916, FILE_NONE, FILE_NONE, FILE_NONE},
    {813, 2906, 3916, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl15_wep_data_tbl[15] = {
    {814, 2907, 3918, 2528, FILE_NONE, FILE_NONE},
    {815, 2907, 3918, 2529, FILE_NONE, FILE_NONE},
    {816, 2908, 3919, 2528, FILE_NONE, FILE_NONE},
    {817, 2908, 3919, 2529, FILE_NONE, FILE_NONE},
    {818, 2909, 3920, 2528, FILE_NONE, FILE_NONE},
    {819, 2909, 3920, 2529, FILE_NONE, FILE_NONE},
    {820, 2910, 3921, 2528, FILE_NONE, FILE_NONE},
    {821, 2910, 3921, 2529, FILE_NONE, FILE_NONE},
    {822, 2911, 3922, 2528, FILE_NONE, FILE_NONE},
    {823, 2911, 3922, 2529, FILE_NONE, FILE_NONE},
    {824, 2912, 3923, 2530, 2591, FILE_NONE},
    {825, 2913, 3923, 2531, FILE_NONE, FILE_NONE},
    {826, 2914, 3923, 2532, FILE_NONE, FILE_NONE},
    {827, 2915, 3926, 2528, FILE_NONE, FILE_NONE},
    {828, 2915, 3926, 2529, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl16_wep_data_tbl[2] = {
    {829, 2916, 3927, FILE_NONE, FILE_NONE, FILE_NONE},
    {830, 2917, 3928, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl17_wep_data_tbl[1] = {
    {840, 2918, 3929, 2533, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl18_wep_data_tbl[1] = {
    {853, 2919, 3930, FILE_NONE, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl19_wep_data_tbl[1] = {
    {864, 2920, 3931, 2534, FILE_NONE, FILE_NONE}
};
PL_WEP_DATA Pl20_wep_data_tbl[1] = {
    {875, 2921, 3932, 2535, FILE_NONE, FILE_NONE}
};

PL_WEP_DATA *Pl_wep_data_tbl[22] = {
    Pl00_wep_data_tbl, Pl01_wep_data_tbl, Pl02_wep_data_tbl, Pl03_wep_data_tbl, Pl04_wep_data_tbl, Pl05_wep_data_tbl,
    Pl06_wep_data_tbl, Pl07_wep_data_tbl, Pl08_wep_data_tbl, Pl09_wep_data_tbl, Pl10_wep_data_tbl, Pl11_wep_data_tbl,
    Pl12_wep_data_tbl, Pl13_wep_data_tbl, Pl14_wep_data_tbl, Pl15_wep_data_tbl, Pl16_wep_data_tbl, Pl17_wep_data_tbl,
    Pl18_wep_data_tbl, Pl19_wep_data_tbl, Pl20_wep_data_tbl, Pl11_wep_data_tbl
};

/* GUESS: the weapon and its level for the AI characters, by the stage of the battle; nothing reads it. */
u8 EmPlWepSlctTbl[9][22][2] = {
    {
        {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0},
        {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}
    },
    {
        {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10},
        {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}, {0, 10}
    },
    {
        {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20}, {1, 20},
        {1, 20}, {1, 20}, {1, 20}, {0, 20}, {0, 20}, {0, 20}, {0, 20}, {0, 20}, {0, 20}
    },
    {
        {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30}, {1, 30},
        {1, 30}, {1, 30}, {1, 30}, {0, 30}, {0, 30}, {0, 30}, {0, 30}, {0, 30}, {0, 30}
    },
    {
        {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40}, {2, 40},
        {2, 40}, {2, 40}, {2, 40}, {0, 40}, {0, 40}, {0, 40}, {0, 40}, {0, 40}, {0, 40}
    },
    {
        {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50}, {2, 50},
        {2, 50}, {2, 50}, {2, 50}, {0, 50}, {0, 50}, {0, 50}, {0, 50}, {0, 50}, {0, 50}
    },
    {
        {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60}, {3, 60},
        {3, 60}, {3, 60}, {3, 60}, {0, 60}, {0, 60}, {0, 60}, {0, 60}, {0, 60}, {0, 60}
    },
    {
        {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70},
        {4, 70}, {4, 70}, {4, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}
    },
    {
        {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70}, {4, 70},
        {4, 70}, {4, 70}, {4, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}, {0, 70}
    }
};

/* The two special attacks of each character when the AI plays it. */
int EmPlRyuhaSelTbl[22][2] = {
    {1, 3}, {2, 3}, {0, 4}, {5, 2}, {2, 5}, {0, 3}, {0, 1}, {0, 4}, {1, 3}, {2, 1}, {0, 4}, {1, 3}, {0, 4}, {1, 3}, {2, 4},
    {4, 5}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {1, 3}
};

/* The soldiers on foot, EM_TYPE_MACHINE, EM_TYPE_KIBA; EM_TYPE_OBJECT has none. */
EM_MOTION_DATA Em_motion_data_tbl[4] = {
    {2509, 2590}, {2539, 2592}, {2540, 2593}, {FILE_NONE, FILE_NONE}
};

/* By eArmyId, then by EM_TYPE up to EM_TYPE_DENREI; the entries after it are empty. */
EM_LOAD_DATA Em_load_data_tbl[14][42] = {
    {
        {2928, FILE_NONE, 0}, {2930, FILE_NONE, 0}, {2932, FILE_NONE, 0}, {2934, FILE_NONE, 0}, {2936, FILE_NONE, 0},
        {2938, FILE_NONE, 0}, {2940, FILE_NONE, 0}, {2941, FILE_NONE, 0}, {2942, FILE_NONE, 0}, {2942, FILE_NONE, 0},
        {2944, FILE_NONE, 0}, {2944, FILE_NONE, 0}, {2946, FILE_NONE, 0}, {2946, FILE_NONE, 0}, {2948, FILE_NONE, 0},
        {2948, FILE_NONE, 0}, {2928, FILE_NONE, 0}, {2950, FILE_NONE, 0}, {2952, FILE_NONE, 0}, {2953, FILE_NONE, 0},
        {2955, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2957, FILE_NONE, 0}, {2959, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {2962, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {2964, FILE_NONE, 0}, {2966, FILE_NONE, 0}, {2968, FILE_NONE, 0}, {2970, FILE_NONE, 0}, {2972, FILE_NONE, 0},
        {2974, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {2978, FILE_NONE, 0}, {2978, FILE_NONE, 0},
        {2980, FILE_NONE, 0}, {2980, FILE_NONE, 0}, {2982, FILE_NONE, 0}, {2982, FILE_NONE, 0}, {2984, FILE_NONE, 0},
        {2984, FILE_NONE, 0}, {2964, FILE_NONE, 0}, {2986, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2991, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {2993, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {3054, FILE_NONE, 2}, {2995, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {2997, FILE_NONE, 0}, {2999, FILE_NONE, 0}, {3001, FILE_NONE, 0}, {3003, FILE_NONE, 0}, {3005, FILE_NONE, 0},
        {3007, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3009, FILE_NONE, 0}, {3009, FILE_NONE, 0},
        {3011, FILE_NONE, 0}, {3011, FILE_NONE, 0}, {3013, FILE_NONE, 0}, {3013, FILE_NONE, 0}, {3015, FILE_NONE, 0},
        {3015, FILE_NONE, 0}, {2997, FILE_NONE, 0}, {3017, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3019, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {3021, FILE_NONE, 2}, {3022, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3025, FILE_NONE, 0}, {3027, FILE_NONE, 0}, {3029, FILE_NONE, 0}, {3031, FILE_NONE, 0}, {3033, FILE_NONE, 0},
        {3035, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3039, FILE_NONE, 0}, {3039, FILE_NONE, 0},
        {3041, FILE_NONE, 0}, {3041, FILE_NONE, 0}, {3043, FILE_NONE, 0}, {3043, FILE_NONE, 0}, {3045, FILE_NONE, 0},
        {3045, FILE_NONE, 0}, {3025, FILE_NONE, 0}, {3047, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3052, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3055, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3057, FILE_NONE, 0}, {3059, FILE_NONE, 0}, {3061, FILE_NONE, 0}, {3063, FILE_NONE, 0}, {3065, FILE_NONE, 0},
        {3067, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3069, FILE_NONE, 0}, {3069, FILE_NONE, 0},
        {3071, FILE_NONE, 0}, {3071, FILE_NONE, 0}, {3073, FILE_NONE, 0}, {3073, FILE_NONE, 0}, {3075, FILE_NONE, 0},
        {3075, FILE_NONE, 0}, {3057, FILE_NONE, 0}, {3077, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3079, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3081, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3083, FILE_NONE, 0}, {3085, FILE_NONE, 0}, {3087, FILE_NONE, 0}, {3089, FILE_NONE, 0}, {3091, FILE_NONE, 0},
        {3093, FILE_NONE, 0}, {3095, FILE_NONE, 0}, {3097, FILE_NONE, 0}, {3099, FILE_NONE, 0}, {3099, FILE_NONE, 0},
        {3101, FILE_NONE, 0}, {3101, FILE_NONE, 0}, {3103, FILE_NONE, 0}, {3103, FILE_NONE, 0}, {3105, FILE_NONE, 0},
        {3105, FILE_NONE, 0}, {3083, FILE_NONE, 0}, {3107, FILE_NONE, 0}, {3109, FILE_NONE, 0}, {3111, FILE_NONE, 0},
        {3113, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3115, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3118, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3120, FILE_NONE, 0}, {3122, FILE_NONE, 0}, {3124, FILE_NONE, 0}, {3126, FILE_NONE, 0}, {3128, FILE_NONE, 0},
        {3130, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3132, FILE_NONE, 0}, {3132, FILE_NONE, 0},
        {3134, FILE_NONE, 0}, {3134, FILE_NONE, 0}, {3136, FILE_NONE, 0}, {3136, FILE_NONE, 0}, {3138, FILE_NONE, 0},
        {3138, FILE_NONE, 0}, {3120, FILE_NONE, 0}, {3140, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3142, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3144, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3121, FILE_NONE, 0}, {3123, FILE_NONE, 0}, {3125, FILE_NONE, 0}, {3127, FILE_NONE, 0}, {3129, FILE_NONE, 0},
        {3131, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3133, FILE_NONE, 0}, {3133, FILE_NONE, 0},
        {3135, FILE_NONE, 0}, {3135, FILE_NONE, 0}, {3137, FILE_NONE, 0}, {3137, FILE_NONE, 0}, {3139, FILE_NONE, 0},
        {3139, FILE_NONE, 0}, {3121, FILE_NONE, 0}, {3141, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3143, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3144, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3058, FILE_NONE, 0}, {3060, FILE_NONE, 0}, {3062, FILE_NONE, 0}, {3064, FILE_NONE, 0}, {3066, FILE_NONE, 0},
        {3068, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3070, FILE_NONE, 0}, {3070, FILE_NONE, 0},
        {3072, FILE_NONE, 0}, {3072, FILE_NONE, 0}, {3074, FILE_NONE, 0}, {3074, FILE_NONE, 0}, {3076, FILE_NONE, 0},
        {3076, FILE_NONE, 0}, {3058, FILE_NONE, 0}, {3078, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3080, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3081, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3026, FILE_NONE, 0}, {3028, FILE_NONE, 0}, {3030, FILE_NONE, 0}, {3032, FILE_NONE, 0}, {3034, FILE_NONE, 0},
        {3036, FILE_NONE, 0}, {3037, FILE_NONE, 0}, {3038, FILE_NONE, 0}, {3040, FILE_NONE, 0}, {3040, FILE_NONE, 0},
        {3042, FILE_NONE, 0}, {3042, FILE_NONE, 0}, {3044, FILE_NONE, 0}, {3044, FILE_NONE, 0}, {3046, FILE_NONE, 0},
        {3046, FILE_NONE, 0}, {3026, FILE_NONE, 0}, {3048, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {3049, FILE_NONE, 0},
        {3050, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {3051, FILE_NONE, 0}, {3053, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3055, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {3084, FILE_NONE, 0}, {3086, FILE_NONE, 0}, {3088, FILE_NONE, 0}, {3090, FILE_NONE, 0}, {3092, FILE_NONE, 0},
        {3094, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3100, FILE_NONE, 0}, {3100, FILE_NONE, 0},
        {3102, FILE_NONE, 0}, {3102, FILE_NONE, 0}, {3104, FILE_NONE, 0}, {3104, FILE_NONE, 0}, {3106, FILE_NONE, 0},
        {3106, FILE_NONE, 0}, {3084, FILE_NONE, 0}, {3108, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3116, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3118, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {2965, FILE_NONE, 0}, {2967, FILE_NONE, 0}, {2969, FILE_NONE, 0}, {2971, FILE_NONE, 0}, {2973, FILE_NONE, 0},
        {2975, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {2979, FILE_NONE, 0}, {2979, FILE_NONE, 0},
        {2981, FILE_NONE, 0}, {2981, FILE_NONE, 0}, {2983, FILE_NONE, 0}, {2983, FILE_NONE, 0}, {2985, FILE_NONE, 0},
        {2985, FILE_NONE, 0}, {2965, FILE_NONE, 0}, {2987, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {2994, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {3117, FILE_NONE, 2}, {2995, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {2998, FILE_NONE, 0}, {3000, FILE_NONE, 0}, {3002, FILE_NONE, 0}, {3004, FILE_NONE, 0}, {3006, FILE_NONE, 0},
        {3008, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {3010, FILE_NONE, 0}, {3010, FILE_NONE, 0},
        {3012, FILE_NONE, 0}, {3012, FILE_NONE, 0}, {3014, FILE_NONE, 0}, {3014, FILE_NONE, 0}, {3016, FILE_NONE, 0},
        {3016, FILE_NONE, 0}, {2998, FILE_NONE, 0}, {3018, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2989, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2992, FILE_NONE, 0}, {3020, FILE_NONE, 0}, {2712, 3728, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {3022, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    },
    {
        {2929, FILE_NONE, 0}, {2931, FILE_NONE, 0}, {2933, FILE_NONE, 0}, {2935, FILE_NONE, 0}, {2937, FILE_NONE, 0},
        {2939, FILE_NONE, 0}, {2976, FILE_NONE, 0}, {2977, FILE_NONE, 0}, {2943, FILE_NONE, 0}, {2943, FILE_NONE, 0},
        {2945, FILE_NONE, 0}, {2945, FILE_NONE, 0}, {2947, FILE_NONE, 0}, {2947, FILE_NONE, 0}, {2949, FILE_NONE, 0},
        {2949, FILE_NONE, 0}, {2929, FILE_NONE, 0}, {2951, FILE_NONE, 0}, {2988, FILE_NONE, 0}, {2954, FILE_NONE, 0},
        {2990, FILE_NONE, 0}, {2956, FILE_NONE, 0}, {2958, FILE_NONE, 0}, {2960, FILE_NONE, 0}, {2714, 3730, 1},
        {2713, 3936, 3}, {2961, FILE_NONE, 2}, {2962, FILE_NONE, 0}, {3024, FILE_NONE, 0}
    }
};

f32 Fever_damage_rate_tbl[11] = {
    1.2f, 5.0f, 1.2f, 1.2f, 1.2f, 1.2f, 1.2f, 1.2f, 1.2f, 1.2f, 1.2f
};

EM_WEP_TBL EmWepTbl[4] = {
    {0, 0}, {2, 0}, {4, 0}, {0, 0}
};

f32 em_alpha_add_dist[36] = {
    400.0f, 330.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 450.0f, 450.0f, 450.0f, 450.0f, 400.0f, 450.0f, 370.0f,
    350.0f, 380.0f, 400.0f, 350.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f,
    400.0f, 400.0f, 400.0f, 400.0f, 400.0f, 400.0f
};

/* By room: the number of weapon textures of AI characters that go to HEAP_TEXTURE. */
u8 noload_epl_wep_tex_heap_obj_ofs[40] = {
    5, 3, 3, 3, 3, 1, 1, 3, 1, 3, 3, 1, 3, 3, 3, 3, 3, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3, 0, 0, 0
};

u32 g_emDrawMaxTbl[20] = {
    20, 16, 20, 19, 15, 18, 20, 17, 17, 18, 15, 16, 17, 17, 17, 18, 17, 20, 20, 0
};

/* The kinds are the numbers of getEmId(): one soldier, three or five soldiers, one playable character (100 ...), a horse (200 ...),
   an ally that depends on the player (300 ...). */
GROUP_ID_TBL Group_id_tbl[92] = {
    {0, 1, {0, 0, 0, 0, 0}},
    {1, 1, {1, 0, 0, 0, 0}},
    {2, 1, {2, 0, 0, 0, 0}},
    {3, 1, {3, 0, 0, 0, 0}},
    {4, 1, {4, 0, 0, 0, 0}},
    {5, 1, {5, 0, 0, 0, 0}},
    {6, 1, {6, 0, 0, 0, 0}},
    {7, 1, {7, 0, 0, 0, 0}},
    {8, 1, {8, 0, 0, 0, 0}},
    {9, 1, {9, 0, 0, 0, 0}},
    {10, 1, {10, 0, 0, 0, 0}},
    {11, 1, {11, 0, 0, 0, 0}},
    {12, 1, {12, 0, 0, 0, 0}},
    {13, 1, {13, 0, 0, 0, 0}},
    {14, 1, {14, 0, 0, 0, 0}},
    {15, 1, {15, 0, 0, 0, 0}},
    {16, 1, {16, 0, 0, 0, 0}},
    {17, 1, {17, 0, 0, 0, 0}},
    {18, 1, {18, 0, 0, 0, 0}},
    {19, 1, {19, 0, 0, 0, 0}},
    {20, 1, {20, 0, 0, 0, 0}},
    {21, 1, {21, 0, 0, 0, 0}},
    {22, 1, {22, 0, 0, 0, 0}},
    {23, 1, {23, 0, 0, 0, 0}},
    {24, 1, {24, 0, 0, 0, 0}},
    {25, 1, {25, 0, 0, 0, 0}},
    {26, 3, {0, 0, 0, 0, 0}},
    {27, 3, {1, 1, 1, 0, 0}},
    {28, 3, {2, 2, 2, 0, 0}},
    {29, 3, {4, 4, 4, 0, 0}},
    {30, 3, {6, 6, 6, 0, 0}},
    {31, 3, {16, 16, 16, 0, 0}},
    {32, 3, {17, 17, 17, 0, 0}},
    {33, 3, {18, 18, 18, 0, 0}},
    {34, 3, {19, 19, 19, 0, 0}},
    {35, 3, {20, 20, 20, 0, 0}},
    {36, 3, {21, 21, 21, 0, 0}},
    {37, 3, {22, 22, 22, 0, 0}},
    {38, 5, {0, 0, 0, 0, 0}},
    {39, 5, {8, 0, 0, 0, 0}},
    {40, 5, {1, 1, 1, 1, 1}},
    {41, 5, {9, 1, 1, 1, 1}},
    {42, 5, {2, 2, 2, 2, 2}},
    {43, 5, {3, 2, 2, 2, 2}},
    {44, 5, {4, 4, 4, 4, 4}},
    {45, 5, {5, 4, 4, 4, 4}},
    {46, 5, {6, 6, 6, 6, 6}},
    {47, 5, {7, 6, 6, 6, 6}},
    {48, 5, {16, 16, 16, 16, 16}},
    {49, 5, {17, 17, 17, 17, 17}},
    {50, 5, {17, 0, 0, 0, 0}},
    {51, 5, {17, 1, 1, 1, 1}},
    {52, 5, {17, 2, 2, 2, 2}},
    {53, 5, {17, 4, 4, 4, 4}},
    {54, 5, {17, 6, 6, 6, 6}},
    {55, 5, {17, 16, 16, 16, 16}},
    {56, 5, {18, 18, 18, 18, 18}},
    {57, 5, {19, 19, 19, 19, 19}},
    {58, 5, {20, 20, 20, 20, 20}},
    {59, 5, {21, 21, 21, 21, 21}},
    {60, 5, {22, 22, 22, 22, 22}},
    {61, 1, {100, 0, 0, 0, 0}},
    {62, 1, {101, 0, 0, 0, 0}},
    {63, 1, {102, 0, 0, 0, 0}},
    {64, 1, {103, 0, 0, 0, 0}},
    {65, 1, {104, 0, 0, 0, 0}},
    {66, 1, {105, 0, 0, 0, 0}},
    {67, 1, {106, 0, 0, 0, 0}},
    {68, 1, {107, 0, 0, 0, 0}},
    {69, 1, {108, 0, 0, 0, 0}},
    {70, 1, {109, 0, 0, 0, 0}},
    {71, 1, {110, 0, 0, 0, 0}},
    {72, 1, {111, 0, 0, 0, 0}},
    {73, 1, {112, 0, 0, 0, 0}},
    {74, 1, {113, 0, 0, 0, 0}},
    {75, 1, {114, 0, 0, 0, 0}},
    {76, 1, {115, 0, 0, 0, 0}},
    {77, 1, {116, 0, 0, 0, 0}},
    {78, 1, {117, 0, 0, 0, 0}},
    {79, 1, {118, 0, 0, 0, 0}},
    {80, 1, {119, 0, 0, 0, 0}},
    {81, 1, {120, 0, 0, 0, 0}},
    {82, 1, {121, 0, 0, 0, 0}},
    {83, 1, {200, 0, 0, 0, 0}},
    {84, 1, {201, 0, 0, 0, 0}},
    {85, 1, {26, 0, 0, 0, 0}},
    {86, 3, {26, 26, 26, 0, 0}},
    {87, 5, {26, 26, 26, 26, 26}},
    {88, 1, {300, 0, 0, 0, 0}},
    {89, 1, {301, 0, 0, 0, 0}},
    {90, 1, {27, 0, 0, 0, 0}},
    {91, 1, {28, 0, 0, 0, 0}}
};

/* The two allies 300 and 301 of getEmId() for each player in each of the 19 rooms: from 100 on a playable character,
   below 100 a general of his own army. */
u8 pl00MikataIdTbl[20][2] = {
    {15, 11}, {114, 11}, {114, 11}, {114, 11}, {114, 11}, {114, 11}, {114, 11}, {114, 11}, {15, 11}, {114, 11}, {114, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {114, 11}, {114, 11}, {15, 11}, {15, 11}
};
u8 pl01MikataIdTbl[20][2] = {
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}
};
u8 pl02MikataIdTbl[20][2] = {
    {15, 11}, {105, 109}, {105, 109}, {105, 11}, {105, 109}, {105, 109}, {105, 11}, {105, 11}, {15, 11}, {105, 11}, {105, 109},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {105, 109}, {105, 109}, {15, 11}, {15, 11}
};
u8 pl03MikataIdTbl[20][2] = {
    {15, 11}, {104, 107}, {104, 107}, {104, 11}, {104, 107}, {104, 107}, {104, 11}, {104, 11}, {15, 11}, {104, 11}, {104, 107},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {104, 107}, {104, 107}, {15, 11}, {15, 11}
};
u8 pl04MikataIdTbl[20][2] = {
    {15, 11}, {103, 107}, {103, 107}, {103, 11}, {103, 107}, {103, 107}, {103, 11}, {103, 11}, {15, 11}, {103, 11}, {103, 107},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {103, 107}, {103, 107}, {15, 11}, {15, 11}
};
u8 pl05MikataIdTbl[20][2] = {
    {15, 11}, {102, 109}, {102, 109}, {102, 11}, {102, 109}, {102, 109}, {102, 11}, {102, 11}, {15, 11}, {102, 11}, {102, 109},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {102, 109}, {102, 109}, {15, 11}, {15, 11}
};
u8 pl06MikataIdTbl[20][2] = {
    {15, 11}, {115, 11}, {115, 11}, {115, 11}, {115, 11}, {115, 11}, {115, 11}, {115, 11}, {15, 11}, {115, 11}, {115, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {115, 11}, {115, 11}, {15, 11}, {15, 11}
};
u8 pl07MikataIdTbl[20][2] = {
    {15, 11}, {103, 104}, {103, 104}, {103, 11}, {103, 104}, {103, 104}, {103, 11}, {103, 11}, {15, 11}, {103, 11}, {103, 104},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {103, 104}, {103, 104}, {15, 11}, {15, 11}
};
u8 pl08MikataIdTbl[20][2] = {
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}
};
u8 pl09MikataIdTbl[20][2] = {
    {15, 11}, {105, 102}, {105, 102}, {105, 11}, {105, 102}, {105, 102}, {105, 11}, {105, 11}, {15, 11}, {105, 11}, {105, 102},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {105, 102}, {105, 102}, {15, 11}, {15, 11}
};
u8 pl10MikataIdTbl[20][2] = {
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}
};
u8 pl11MikataIdTbl[20][2] = {
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}
};
u8 pl12MikataIdTbl[20][2] = {
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}, {15, 11}
};
u8 pl13MikataIdTbl[20][2] = {
    {15, 11}, {118, 11}, {118, 11}, {118, 11}, {118, 11}, {118, 11}, {118, 11}, {118, 11}, {15, 11}, {118, 11}, {118, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {118, 11}, {118, 11}, {15, 11}, {15, 11}
};
u8 pl14MikataIdTbl[20][2] = {
    {15, 11}, {100, 11}, {100, 11}, {100, 11}, {100, 11}, {100, 11}, {100, 11}, {100, 11}, {15, 11}, {100, 11}, {100, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {100, 11}, {100, 11}, {15, 11}, {15, 11}
};
u8 pl15MikataIdTbl[20][2] = {
    {15, 11}, {106, 11}, {106, 11}, {106, 11}, {106, 11}, {106, 11}, {106, 11}, {106, 11}, {15, 11}, {106, 11}, {106, 11},
    {15, 11}, {15, 11}, {15, 11}, {15, 11}, {106, 11}, {106, 11}, {15, 11}, {15, 11}
};
u8 (*MikataBusyouIdTbl[22])[2] = {
    pl00MikataIdTbl, pl01MikataIdTbl, pl02MikataIdTbl, pl03MikataIdTbl, pl04MikataIdTbl, pl05MikataIdTbl, pl06MikataIdTbl,
    pl07MikataIdTbl, pl08MikataIdTbl, pl09MikataIdTbl, pl10MikataIdTbl, pl11MikataIdTbl, pl12MikataIdTbl, pl13MikataIdTbl,
    pl14MikataIdTbl, pl15MikataIdTbl, pl01MikataIdTbl, pl01MikataIdTbl, pl01MikataIdTbl, pl01MikataIdTbl, pl01MikataIdTbl,
    pl01MikataIdTbl
};

/* Adds an object of the scenery that can be hit. kind: EM_FLAG of its side, whose attacks pass through it. */
SET_YARARE *cEmCtrl::crateSetYarare(int hp, u32 kind)
{
    setYarare[setYarareNum].on = 1;
    setYarare[setYarareNum].kind = kind;
    setYarare[setYarareNum].hp = hp;
    setYarare[setYarareNum].wait = 0;
    setYarare[setYarareNum].hit = 0;
    setYarare[setYarareNum].yarare = NULL;
    return &setYarare[setYarareNum++];
}

/* Adds a sphere in which the object can be hit. */
void SET_YARARE::createYarareAtWork(f32 radius, f32 x, f32 y, f32 z)
{
    cYarare *work = EmCtrl.getYarareWork();

    if (work) {
        work->setYarareParam(0xFF, 0, radius, x, y, z);
        work->setYarareToSetYarare(*this);
    }
}

void SET_YARARE::freeYarareAtWork()
{
    cYarare *next = yarare;

    while (next) {
        cYarare *work = next;
        next = next->next;
        work->next = NULL;
        EmCtrl.freeYarareWork(work);
    }
    yarare = NULL;
}

/* The number of members of a group. */
static inline int getEmNum(int groupId)
{
    return Group_id_tbl[groupId].emNum;
}

/* Finds the characters in the file of this battle and counts its groups. */
void cEmCtrl::getEmPlId(u8, u8 setNo)
{
    int i;
    int j;

    groupNumMax = 0;
    if (Game.GetRealDifficulty() == DIFFICULTY_HARD)
        emTypeConv = EM_TYPE_CONV_HARD;
    else
        emTypeConv = EM_TYPE_CONV_NONE;
    for (i = 0; i < EM_PL_MAX; i++)
        emPl[i].id = -1;
    EM_SET_DATA *data = (EM_SET_DATA *)FileReadAlloc(FILE_EM_SET_TOP + setNo, cMemory::HEAP_DEFAULT, NULL);
    if (data) {
        int unitNum = data->unitNum;
        _EM_GROUP_DATA *set = (_EM_GROUP_DATA *)(data + 1);
        int num = 0;
        int groupNum = 0;
        for (i = 0; i < unitNum; i++) {
            _EM_UNIT_DATA *unit = (_EM_UNIT_DATA *)set;
            set = (_EM_GROUP_DATA *)(unit + 1);
            groupNum += unit->groupNum;
            for (j = 0; j < unit->groupNum; j++) {
                for (int k = 0; k < getEmNum(set->groupId); k++) {
                    int id = getEmSetEmId(set->nameId[k], set->groupId, unit->side, k);
                    id = EmCtrl.getEmId(id, unit->side);
                    if ((u32)(id - EM_ID_PL_TOP) < EM_ID_PL_NUM) {
                        u16 plKind = id - EM_ID_PL_TOP;
                        u8 wepKind = EmWepTbl[Game.GetRealDifficulty()].wepKind;
                        emPl[num].id = id;
                        emPl[num].emId = set->emId[k];
                        emPl[num].plKind = plKind;
                        emPl[num].wepKind = wepKind;
                        emPl[num].wepLevel = EmWepTbl[Game.GetRealDifficulty()].wepLevel;
                        num++;
                    }
                }
                set++;
            }
        }
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1051);
        groupNumMax = groupNum + GROUP_FREE_NUM;
    }
}

/* Replaces the usual soldiers. conv: 1 = stronger ones, in the hard battles. 2 to 10 turn those with swords and spears
   into ninjas, men with bombs, shields, large ones ... or horsemen; 2 also turns the generals into ninjas. Nothing sets
   these. */
int cEmCtrl::convEmType(u32 id, u32 conv)
{
    switch (conv) {
    case EM_TYPE_CONV_NONE:
        return id;
    case EM_TYPE_CONV_HARD:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_BUSYOU;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_BUSYOU_9;
            break;
        case EM_TYPE_BUSYOU_5:
            id = EM_TYPE_BUSYOU_14;
            break;
        case EM_TYPE_SHINOBI:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU:
            id = EM_TYPE_BUSYOU_14;
            break;
        case EM_TYPE_BUSYOU_9:
            id = EM_TYPE_BUSYOU_15;
            break;
        case EM_TYPE_DENREI:
            break;
        }
        return id;
    case 2:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_SHINOBI;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_SHINOBI;
            break;
        case EM_TYPE_BUSYOU_5:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_SHINOBI:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_9:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_10:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_11:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_12:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_13:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_14:
            id = EM_TYPE_SHINOBI_2;
            break;
        case EM_TYPE_BUSYOU_15:
            id = EM_TYPE_SHINOBI_2;
            break;
        }
        return id;
    case 3:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_BOMB;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_BOMB;
            break;
        }
        return id;
    case 4:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_SHIELD;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_SHIELD;
            break;
        }
        return id;
    case 5:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_TOSSHIN;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_TOSSHIN;
            break;
        }
        return id;
    case 6:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_HAMMER;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_HAMMER;
            break;
        }
        return id;
    case 7:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_NIGE;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_NIGE;
            break;
        }
        return id;
    case 8:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_YUMI;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_YUMI;
            break;
        }
        return id;
    case 9:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_OBJECT;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_OBJECT;
            break;
        }
        return id;
    case 10:
        switch (id) {
        case EM_TYPE_SWORD:
            id = EM_TYPE_KIBA;
            break;
        case EM_TYPE_SPEAR:
            id = EM_TYPE_KIBA;
            break;
        }
        return id;
    }
    return id;
}

/* The number of the soldier that is member no of a group, for getEmId(). The names 24 and 25 are allies of the player in this room. */
int cEmCtrl::getEmSetEmId(s16 nameId, u32 groupId, u32 side, u32 no)
{
    int id;

    if (nameId == cEmGroupInfo::NAME_ID_MIKATA_1)
        id = 300;
    else if (nameId == cEmGroupInfo::NAME_ID_MIKATA_2)
        id = 301;
    else
        id = Group_id_tbl[groupId].emId[no];
    if (side == cEmGroupInfo::SIDE_ENEMY)
        id = convEmType(id, emTypeConv);
    return id;
}

/* Makes the units, groups and members of a battle from its file and loads the models they need. Without a file, only
   the player is placed. */
void cEmCtrl::EmSetDataLoad(u8, u8 setNo)
{
    VEC v;
    int i;
    int j;
    cEmGroupInfo::EM_GROUP_INFO *group;

    pEmGroupInfo->groupNum = groupNumMax;
    pEmGroupInfo->createGroupInfoAll(groupNumMax);
    em_param_load();
    initFirstCreate_PlTama();
    EM_SET_DATA *data = (EM_SET_DATA *)FileReadAlloc(FILE_EM_SET_TOP + setNo, cMemory::HEAP_DEFAULT, NULL);
    if (!data) {
        v[0] = 1400.0f;
        v[1] = 0;
        v[2] = 1200.0f;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlPos(v);
        v[0] = 0;
        v[1] = 0;
        v[2] = 0;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlAng(v);
    } else {
        v[0] = data->plPos[0];
        v[1] = data->plPos[1];
        v[2] = data->plPos[2];
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlPos(v);
        v[0] = 0;
        v[1] = data->plAngle;
        v[2] = 0;
        v[3] = 1.0f;
        Game.get_pRoom()->set_startPlAng(v);
    }
    EmCtrl.EmDataLoad(Game.get_playerNo());
    if (Game.get_plWepSet()->id[0] != cPl::WEP_NONE)
        EmCtrl.EmDataLoad(Game.get_plWepSet()->id[0]);
    if (Game.get_plWepSet()->id[1] != cPl::WEP_NONE)
        EmCtrl.EmDataLoad(Game.get_plWepSet()->id[1]);
    PlCtrl.loadExtWep((eEmId)Game.get_playerNo(), Game.get_ryuhaNo(0), Game.get_ryuhaNo(1), Game.get_plWepNo());
    EmDefaultEmWepLoad();
    if (!data) {
        yarareWorkNum = 92;
        yarareWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1423) cYarare[92];
        obaSubWorkNum = 72;
        obaSubWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1428) OBA_SUB[72];
    } else {
        int unitNum = data->unitNum;
        _EM_GROUP_DATA *set = (_EM_GROUP_DATA *)(data + 1);
        pEmGroupInfo->createUnitWork(50);
        initFirstCreate();
        for (i = 0; i < unitNum; i++) {
            _EM_UNIT_DATA *unit = (_EM_UNIT_DATA *)set;
            cEmGroupInfo::EM_UNIT_MOVE *work = pEmGroupInfo->setUnitWork(unit->unitNo, *unit);
            int bossSet = 0;
            int naviDisp = 1;
            set = (_EM_GROUP_DATA *)(unit + 1);
            for (j = 0; j < unit->groupNum; j++) {
                group = pEmGroupInfo->createGroupInfo();
                pEmGroupInfo->addUnit(group, unit->unitNo);
                group->infoNum = Group_id_tbl[set->groupId].emNum;
                group->emflg = set->emflg;
                group->groupId = set->groupId;
                group->formation = set->formation;
                if (unit->side == cEmGroupInfo::SIDE_ENEMY)
                    group->emflg |= EMFLG_ENEMY;
                else
                    group->emflg |= EMFLG_FRIEND;
                for (int k = 0; k < group->infoNum; k++) {
                    f32 rate = 1.0f;
                    group->info[k].nameId = set->nameId[k];
                    int id = getEmSetEmId(group->info[k].nameId, set->groupId, unit->side, k);
                    group->info[k].id = EmCtrl.getEmId(id, unit->side);
                    group->info[k].itemTblNo = set->itemTblNo[k];
                    group->info[k].variant = set->variant[k];
                    group->info[k].emId = set->emId[k];
                    if (group->info[k].nameId != -1) /* a soldier with a name, enemy or ally, has 1.5 times the health */
                        rate = 1.5f;
                    if (group->info[k].nameId != -1)
                        group->info[k].flag |= cEmGroupInfo::EM_INFO_4000; /* a slip: flag is set to 0 below */
                    group->info[k].initHp = (int)(retLife(id) * rate);
                    group->info[k].hp = (int)(retLife(id) * rate);
                    group->info[k].flag = 0;
                    group->info[k].firstSet = 1;
                    group->info[k].keyFlag = 0;
                    if (!bossSet) { /* the first member of the first group leads the unit */
                        group->info[k].unitBoss = 1;
                        group->info[k].flag = cEmGroupInfo::EM_INFO_BOSS;
                        if (group->info[k].nameId == -1)
                            naviDisp = 0;
                        else if (group->info[k].nameId == cEmGroupInfo::NAME_ID_LORD)
                            group->unit->flag |= cEmGroupInfo::UNIT_LORD;
                        else
                            group->unit->flag &= ~cEmGroupInfo::UNIT_LORD;
                        if (pEmGroupInfo->ckNameTekiBusyou(group->info[k].nameId))
                            nameTekiNum++;
                        if (unit->side == cEmGroupInfo::SIDE_ENEMY && group->info[k].nameId != -1)
                            tekiBossNum++;
                        bossSet = 1;
                        work->pos[0] = set->pos[0];
                        work->pos[1] = set->pos[1];
                        work->pos[2] = set->pos[2];
                        work->pos[3] = 1.0f;
                    }
                    if (set->umaOn[k])
                        group->info[k].umaEmId = set->umaEmId[k];
                    else
                        group->info[k].umaEmId = -1;
                    if ((u32)(group->info[k].id - EM_ID_UMA00) < 2) {
                        group->flag |= cEmGroupInfo::GROUP_FORCE;
                        group->info[k].flag |= cEmGroupInfo::EM_INFO_4000;
                        uma[umaNum].emId = group->info[k].emId;
                        uma[umaNum].id = group->info[k].id;
                        uma[umaNum].group = group;
                        uma[umaNum].infoNo = k;
                        umaNum++;
                    }
                    if ((u32)(group->info[k].id - EM_ID_PL_TOP) < EM_ID_PL_NUM) {
                        group->flag |= cEmGroupInfo::GROUP_FORCE;
                        group->info[k].flag |= cEmGroupInfo::EM_INFO_PL;
                        eEmId plId = (eEmId)group->info[k].id;
                        EmCtrl.EmDataLoad(plId);
                        u16 plKind = plId - EM_ID_PL_TOP;
                        u8 wepKind = EmWepTbl[Game.GetRealDifficulty()].wepKind;
                        actGroup[actGroupNum] = group;
                        actGroupNum++;
                        if (PlSelWepTbl[plKind][wepKind][0] != cPl::WEP_NONE)
                            EmCtrl.EmDataLoad(PlSelWepTbl[plKind][wepKind][0]);
                        if (PlSelWepTbl[plKind][wepKind][1] != cPl::WEP_NONE)
                            EmCtrl.EmDataLoad(PlSelWepTbl[plKind][wepKind][1]);
                        PlCtrl.loadExtWep(plId, EmPlRyuhaSelTbl[plKind][0], EmPlRyuhaSelTbl[plKind][1], EmWepTbl[Game.GetRealDifficulty()].wepKind);
                    } else {
                        EmCtrl.EmDataLoad(group->info[k].id);
                        setFirstCreate((eEmId)group->info[k].id);
                    }
                }
                group->leaderNo = 0;
                group->pos[0] = set->pos[0];
                group->pos[1] = set->pos[1];
                group->pos[2] = set->pos[2];
                group->pos[3] = 1.0f;
                group->angle = set->angle;
                group->blockNo = 0;
                set++;
                int blockNo = EmCtrl.getBlockNo(group->pos);
                pEmGroupInfo->setArray(group, blockNo);
                group->blockNo = blockNo + 1;
            }
            if (unit->noDisp == 0 && naviDisp == 1)
                pEmGroupInfo->unitNaviMapDispSet(unit->unitNo, 1, 0);
            else
                pEmGroupInfo->unitNaviMapDispSet(unit->unitNo, 0, 0);
            if (unit->noDisp == 0)
                pEmGroupInfo->unitDispSet(unit->unitNo, 1);
            else
                pEmGroupInfo->unitDispSet(unit->unitNo, 0);
        }
        for (i = 0; i < GROUP_FREE_NUM; i++) {
            group = pEmGroupInfo->createGroupInfo();
            group->blockNo = 0;
            pEmGroupInfo->AddEmGroupInfo_die(group);
        }
        Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1793);
        yarareWorkNum = 87;
        yarareWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1802) cYarare[87];
        obaSubWorkNum = 67;
        obaSubWork = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 1807) OBA_SUB[67];
        seBankNo = Game.get_pRoom()->get_emComBankNo();
        dmSeBankNo = Game.get_pRoom()->get_plComBankNo();
    }
}

/* The number of battles finished in this war, in the current mode. */
static inline u8 getBattleCounter()
{
    return Game.data.player[Game.selectPlayerNo].battleCounter[Game.mode];
}

/* Reads the stats of the enemies; they grow with the difficulty and with each battle of the war. */
void cEmCtrl::em_param_load()
{
    EM_PARAM_FILE *data = (EM_PARAM_FILE *)FileReadAlloc(FILE_EM_PARAM, cMemory::HEAP_DEFAULT, NULL);

    memcpy(emExt, data->emExt, sizeof(emExt));
    EM_DIFFICULTY_RATE *rateFile = data->difficultyRate;
    memcpy(difficultyRate, rateFile, sizeof(difficultyRate));
    u32 level = getBattleCounter();
    if (level > EM_DIFFICULTY_RATE::LEVEL_NUM) /* a slip: LEVEL_NUM itself is already one too many */
        level = EM_DIFFICULTY_RATE::LEVEL_NUM - 1;
    for (int i = 0; i < EM_TYPE_NUM; i++) {
        emExt[i].hp = emExt[i].hp * difficultyRate[Game.GetRealDifficulty()].hp[level];
        emExt[i].atkPower *= difficultyRate[Game.GetRealDifficulty()].atkPower[level];
        u32 freq = (u32)(emExt[i].atkFreq * difficultyRate[Game.GetRealDifficulty()].atkFreq[level]);
        if (freq < 10)
            emExt[i].atkFreq = freq;
        else
            emExt[i].atkFreq = 10;
    }
    if (Game.GetRealDifficulty() == DIFFICULTY_HARD)
        emExt[EM_TYPE_MACHINE].hp = (u32)(emExt[EM_TYPE_MACHINE].hp * 1.5f);
    Memory.freeHeap(data, cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1862);
}

/* Frees everything at the end of a battle. */
void cEmCtrl::Em_release()
{
    Em_work_relase();
    setYarareNum = 0;
    for (int i = 0; i < SET_YARARE_MAX; i++) {
        setYarare[i].freeYarareAtWork();
        setYarare[i].on = 0;
    }
    EmCtrl.emArrayClear();
    EmCtrl.efmArrayClear();
    Memory.set_heapKindCheckFlag(0);
    delete[] yarareWork;
    Memory.set_heapKindCheckFlag(0);
    delete[] obaSubWork;
    /* a slip: epTexDataNum also counts the textures that went to HEAP_TEXTURE because epTexData was full */
    for (int i = 0; i < epTexDataNum - epTexNoFreeNum; i++)
        Memory.freeHeap(epTexData[i], cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 1900);
    if (zakoOrigin) {
        Memory.set_heapKindCheckFlag(0);
        delete[] zakoOrigin;
        zakoOrigin = NULL;
    }
    zakoOriginNum = 0;
    if (wepOrigin) {
        Memory.set_heapKindCheckFlag(0);
        delete[] wepOrigin;
        wepOrigin = NULL;
    }
    wepOriginNum = 0;
}

/* Removes all enemies and allies with their weapons. */
void cEmCtrl::Em_work_relase()
{
    cEnemyHuman *em = EmCtrl.emArrayMoveBegin();

    while (em) {
        cEnemyHuman *next = em->next;
        if (!em->check_EmPl()) {
            em->Release();
            ((cEmBase *)em)->deleteWepWork();
            DELETE_WORK(em, cMemory::HEAP_ENEMY, 1942);
        }
        em = next;
    }
    for (u32 i = 0; i < emPlNum; i++) {
        cPl *pl = emPlPtr[i];
        for (u32 j = 0; j < cPl::WEP_MAX; j++) {
            cPlWep *wep = pl->plWep[j];
            if (wep) {
                wep->Release();
                DELETE_WORK(wep, cMemory::HEAP_EM_PLAYER, 1964);
            }
        }
        pl->releaseClothData();
        pl->Release();
        if (pl->getId() == EM_ID_PL_LAST) {
            DELETE_WORK(pl, cMemory::HEAP_DEFAULT, 1973);
        } else {
            DELETE_WORK(pl, cMemory::HEAP_EM_PLAYER, 1976);
        }
    }
}

static inline void setLifeBarType(cEnemyHuman *em, u8 type)
{
    em->lifeBarType = type;
}

/* Before a battle starts: makes the soldiers in advance, then the horses and the playable characters, which
   stay in memory for the whole battle. */
void cEmCtrl::Em_initialize()
{
    cEmGroupInfo::EM_GROUP_INFO *group;

    emDrawMax = g_emDrawMaxTbl[Game.roomNo];
    emDrawMaxAdd = 0;
    if (PlCtrl.ckPlEquipBit(PL_EQUIP_CRITICAL) == 1)
        criticalRate = 100;
    else
        criticalRate = 50;
    friendAtkNum = 0;
    criticalDmRate = 3.0f;
    moveFirstCreate();
    ComboRewardCtrl.itemFirstCreate();
    move_FirstCreate_PlTama();
    for (u32 i = 0; i < umaNum; i++) {
        cEm35 *em = (cEm35 *)CreateEm((eEmId)uma[i].id, 0);
        group = uma[i].group;
        for (int j = 0; j < cEmGroupInfo::GROUP_EM_MAX; j++) {
            if (uma[i].emId == group->info[j].emId) {
                uma[i].em = em;
                group->info[j].hp = 5;
                group->info[j].em = em;
                group->info[j].initHp = 5;
                group->info[j].flag |= cEmGroupInfo::EM_INFO_NO_DEL;
                copyVec(em->pos, group->pos);
                em->emflg |= EMFLG_ALWAYS_MOVE;
                em->Initialize();
                break;
            }
        }
    }
    emPlNum = 0;
    for (int i = 0; i < EM_PL_MAX; i++) {
        if (emPl[i].id == -1)
            continue;
        cPl *pl = (cPl *)CreateEm((eEmId)emPl[i].id, 0);
        int found = 0;
        pl->plKind = emPl[i].plKind;
        pl->wepKind = emPl[i].wepKind;
        pl->wepLevel = emPl[i].wepLevel;
        emPlPtr[emPlNum] = pl;
        emPlNum++;
        for (u32 j = 0; j < actGroupNum; j++) {
            group = actGroup[j];
            for (int k = 0; k < cEmGroupInfo::GROUP_EM_MAX; k++) {
                if (pl->getId() == group->info[k].id && emPl[i].emId == group->info[k].emId) {
                    found = 1;
                    copyVec(pl->pos, group->pos);
                    if (group->unit->data.side == cEmGroupInfo::SIDE_FRIEND) {
                        setLifeBarType(pl, LIFE_BAR_FRIEND_EMPL);
                        pl->emflg |= EMFLG_FRIEND;
                    } else {
                        setLifeBarType(pl, LIFE_BAR_EMPL);
                        pl->emflg |= EMFLG_ENEMY;
                    }
                    PlCtrl.PlEm_commonInit(pl);
                    for (int no = 0; no < cPl::WEP_MAX; no++) {
                        if (pl->plWep[no])
                            pl->plWep[no]->Release();
                    }
                    pl->Release();
                    group->info[k].em = pl;
                    pl->emflg |= EMFLG_ALWAYS_MOVE;
                    group->info[k].initHp = pl->getInitHp();
                    group->info[k].hp = pl->getInitHp();
                    group->info[k].flag |= cEmGroupInfo::EM_INFO_NO_DEL;
                    if (group->info[k].nameId == -1) { /* a character without a name has half the health */
                        group->info[k].initHp /= 2;
                        group->info[k].hp /= 2;
                    }
                    pl->group = group;
                    if (group->info[k].umaEmId != -1) {
                        for (u32 no = 0; no < umaNum; no++) {
                            if (uma[no].emId == group->info[k].umaEmId) {
                                uma[no].group->pos[0] = group->pos[0];
                                uma[no].group->pos[1] = group->pos[1];
                                uma[no].group->pos[2] = group->pos[2];
                                uma[no].group->pos[3] = 1.0f;
                                uma[no].group->angle = group->angle;
                                pl->uma = uma[no].em;
                                pl->umaQuickStart();
                                break;
                            }
                        }
                    }
                    break;
                }
            }
            if (found)
                break;
        }
    }
    setYarareNum = 0;
    for (s8 i = 0; i < SET_YARARE_MAX; i++)
        setYarare[i].on = 0;
    searchTurn = 0;
    umaList.clear();
    umaWorkNum = 0;
    comboItemNum = 0;
    basaraUpNum = 0;
    comboRank = 0;
    field_0xd8c = 0;
    field_0xd90 = 0;
    attackSeWait[0] = 0;
    attackSeWait[1] = 0;
    attackSeWait[2] = 0;
    dmSeWait = 0;
    guardSeWait = 0;
}

/* Puts the character emId on the horse umaId at once. */
void cEmCtrl::umaRide(u32 emId, u32 umaId)
{
    cPl *pl = (cPl *)pEmGroupInfo->getEmGroup_Unique_em_id(emId)->em;

    if (pl) {
        for (u32 i = 0; i < umaNum; i++) {
            if (uma[i].emId == umaId) {
                pl->uma = uma[i].em;
                pl->umaQuickStart();
                copyVec(pl->get_Group()->unit->pos, pl->getWorldPos());
                pEmGroupInfo->gameWaitDel(pl->get_Group(), 1);
                copyVec(pl->get_Group()->pos, pl->getWorldPos());
                int blockNo = EmCtrl.getBlockNo(pl->get_Group()->pos);
                pEmGroupInfo->setArray(pl->get_Group(), blockNo);
                pl->get_Group()->blockNo = blockNo + 1;
                pl->get_Group()->state = cEmGroupInfo::GROUP_WAIT;
                pEmGroupInfo->ckEmGroupInfo_act_wait(pl->get_Group(), pl->get_Group()->infoNum);
                break;
            }
        }
    }
}

/* Takes the character emId off the horse umaId at once. */
void cEmCtrl::umaOri(u32 emId, u32 umaId)
{
    cPl *pl = (cPl *)pEmGroupInfo->getEmGroup_Unique_em_id(emId)->em;

    if (pl) {
        for (u32 i = 0; i < umaNum; i++) {
            if (uma[i].emId == umaId) {
                pl->umaQuickEnd();
                pl->uma = NULL;
                break;
            }
        }
    }
}

/* Empties all lists and counters, before the file of the battle is read (EmSetDataLoad). */
void cEmCtrl::Em_array_init()
{
    emMoveList.clear();
    moveList.clear();
    emArrayInit();
    actGroupNum = 0;
    emPlNum = 0;
    umaNum = 0;
    for (int i = 0; i < UMA_MAX; i++)
        uma[i].emId = -1;
    epTexDataNum = 0;
    for (int i = 0; i < EP_TEX_MAX; i++)
        epTexData[i] = NULL;
    epTexNoFreeNum = noload_epl_wep_tex_heap_obj_ofs[Game.roomNo];
    if (Game.get_pRoom()->scrNo < STAGE_TEST)
        camFadeDist = em_alpha_add_dist[Game.get_pRoom()->scrNo];
    else
        camFadeDist = 450.0f;
    battleNumMax = 3;
    attackInterval = 30;
    plWaitTime = 0;
    nameTekiNum = 0;
    nameEmDieNum = 0;
    tekiBossNum = 0;
    bossDieNum = 0;
    friendNaviNum = 0;
    field_0xda8 = 0;
    attackWait = 0;
    attackRate = 0;
    devilModeNum = 0;
    devilModeWait = 0;
}

static inline int isYarareFree(cYarare *work)
{
    int isFree = !(work->flag & cYarare::YARARE_USED);

    if (!isFree)
        return 0;
    return 1;
}

/* Gets a free slot, NULL = there is none. */
cYarare *cEmCtrl::getYarareWork()
{
    cYarare *work = NULL;

    for (u32 i = 0; i < yarareWorkNum; i++) {
        if (isYarareFree(&yarareWork[i])) {
            work = &yarareWork[i];
            work->flag |= cYarare::YARARE_USED;
            break;
        }
    }
    return work;
}

void cEmCtrl::freeYarareWork(cYarare *work)
{
    work->flag &= ~cYarare::YARARE_USED;
}

/* Gets a free slot for the space that a body takes up, NULL = there is none. */
OBA_SUB *cEmCtrl::getObaSub()
{
    OBA_SUB *work = NULL;

    for (u32 i = 0; i < obaSubWorkNum; i++) {
        if (obaSubWork[i].used == 0) {
            work = &obaSubWork[i];
            work->used = 1;
            break;
        }
    }
    return work;
}

void cEmCtrl::freeObaSubWork(OBA_SUB *work)
{
    work->used = 0;
}

/* The number of the character that owns the weapon, 0 to 20. */
int cEmCtrl::getPlIdFromWepId(eEmId id)
{
    if (id < EM_ID_WEP_PL01)
        return 0;
    if (id < EM_ID_WEP_PL02)
        return 1;
    if (id < EM_ID_WEP_PL03)
        return 2;
    if (id < EM_ID_WEP_PL04)
        return 3;
    if (id < EM_ID_WEP_PL05)
        return 4;
    if (id < EM_ID_WEP_PL06)
        return 5;
    if (id < EM_ID_WEP_PL07)
        return 6;
    if (id < EM_ID_WEP_PL08)
        return 7;
    if (id < EM_ID_WEP_PL09)
        return 8;
    if (id < EM_ID_WEP_PL10)
        return 9;
    if (id < EM_ID_WEP_PL11)
        return 10;
    if (id < EM_ID_WEP_PL12)
        return 11;
    if (id < EM_ID_WEP_PL13)
        return 12;
    if (id < EM_ID_WEP_PL14)
        return 13;
    if (id < EM_ID_WEP_PL15)
        return 14;
    if (id < EM_ID_WEP_PL16)
        return 15;
    if (id < EM_ID_WEP_PL17)
        return 16;
    if (id < EM_ID_WEP_PL18)
        return 17;
    if (id < EM_ID_WEP_PL19)
        return 18;
    if (id < EM_ID_WEP_PL20)
        return 19;
    if (id < EM_ID_WEP000)
        return 20;
    return 0;
}

/* Makes a character, a soldier, a horse, a weapon or a projectile, and sets the numbers of its files.
   emPl: 1 = a weapon of a character that the AI plays. */
cObj *cEmCtrl::CreateEm(eEmId id, u8 emPl)
{
    enum /* where the numbers of the files come from */
    {
        LOAD_PL,
        LOAD_PL_WEP,
        LOAD_EM_PL,
        LOAD_ZAKO = 4,
        LOAD_5, /* nothing to do; no case sets it */
        LOAD_NONE
    };
    cEnemy *em = NULL;
    int load = LOAD_NONE;
    cMemory::HEAP_KIND wepHeap;
    u32 wepEmflg;
    u8 wepEmType;

    if (emPl == 1) {
        wepHeap = cMemory::HEAP_EM_PLAYER;
        wepEmflg = EMFLG_EMPL_WEP;
        wepEmType = EM_TYPE_EMPL;
    } else {
        wepHeap = cMemory::HEAP_PLAYER;
        wepEmflg = EMFLG_PL_WEP;
        wepEmType = EM_TYPE_PL;
    }
    switch (id) {
    /* the 22 characters as the player */
    case 0:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2527) cPl00;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 1:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2536) cPl01;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 2:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2544) cPl02;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 3:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2552) cPl03;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 4:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2560) cPl04;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 5:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2568) cPl05;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 6:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2576) cPl06;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 7:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2584) cPl07;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 8:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2592) cPl08;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 9:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2600) cPl09;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 10:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2608) cPl10;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 11:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2616) cPl11;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 12:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2624) cPl12;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 13:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2632) cPl13;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 14:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2640) cPl14;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 15:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2648) cPl15;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 16:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2656) cPl16;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 17:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2664) cPl17;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 18:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2672) cPl18;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 19:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2680) cPl19;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case 20:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2688) cPl20;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    case PL_ID_MECHA:
        load = LOAD_PL;
        em = new (cMemory::HEAP_PLAYER, 0, SOURCE_FILE, 2696) cPl11;
        em->setEmType(EM_TYPE_PL);
        em->emflg |= EMFLG_PL_SELF | EMFLG_FRIEND;
        break;
    /* the weapons of the characters */
    case EM_ID_WEP_PL00:
    case EM_ID_WEP_PL00 + 1:
    case EM_ID_WEP_PL00 + 2:
    case EM_ID_WEP_PL00 + 3:
    case EM_ID_WEP_PL00 + 4:
    case EM_ID_WEP_PL00 + 5:
    case EM_ID_WEP_PL00 + 6:
    case EM_ID_WEP_PL00 + 7:
    case EM_ID_WEP_PL00 + 8:
    case EM_ID_WEP_PL00 + 9:
    case EM_ID_WEP_PL00 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2724) cPlWep0000;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL01:
    case EM_ID_WEP_PL01 + 1:
    case EM_ID_WEP_PL01 + 2:
    case EM_ID_WEP_PL01 + 3:
    case EM_ID_WEP_PL01 + 4:
    case EM_ID_WEP_PL01 + 23:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2740) cPlWep0100;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL01 + 5:
    case EM_ID_WEP_PL01 + 6:
    case EM_ID_WEP_PL01 + 7:
    case EM_ID_WEP_PL01 + 8:
    case EM_ID_WEP_PL01 + 9:
    case EM_ID_WEP_PL01 + 10:
    case EM_ID_WEP_PL01 + 11:
    case EM_ID_WEP_PL01 + 12:
    case EM_ID_WEP_PL01 + 13:
    case EM_ID_WEP_PL01 + 14:
    case EM_ID_WEP_PL01 + 15:
    case EM_ID_WEP_PL01 + 16:
    case EM_ID_WEP_PL01 + 17:
    case EM_ID_WEP_PL01 + 18:
    case EM_ID_WEP_PL01 + 19:
    case EM_ID_WEP_PL01 + 20:
    case EM_ID_WEP_PL01 + 21:
    case EM_ID_WEP_PL01 + 22:
    case EM_ID_WEP_PL01 + 24:
    case EM_ID_WEP_PL01 + 25:
    case EM_ID_WEP_PL01 + 26:
    case EM_ID_WEP_PL01 + 27:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2768) cPlWep0105;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL02:
    case EM_ID_WEP_PL02 + 1:
    case EM_ID_WEP_PL02 + 2:
    case EM_ID_WEP_PL02 + 3:
    case EM_ID_WEP_PL02 + 4:
    case EM_ID_WEP_PL02 + 5:
    case EM_ID_WEP_PL02 + 6:
    case EM_ID_WEP_PL02 + 7:
    case EM_ID_WEP_PL02 + 8:
    case EM_ID_WEP_PL02 + 9:
    case EM_ID_WEP_PL02 + 10:
    case EM_ID_WEP_PL02 + 11:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2790) cPlWep0200;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03:
    case EM_ID_WEP_PL03 + 2:
    case EM_ID_WEP_PL03 + 3:
    case EM_ID_WEP_PL03 + 4:
    case EM_ID_WEP_PL03 + 5:
    case EM_ID_WEP_PL03 + 6:
    case EM_ID_WEP_PL03 + 8:
    case EM_ID_WEP_PL03 + 9:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2808) cPlWep0300;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03 + 1:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2814) cPlWep0301;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03_CHAOS:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2820) cPlWep0307;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03_10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2826) cPlWep0310;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03_11:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2832) cPlWep0311;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL03_12:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2839) cPlWep0312;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL04:
    case EM_ID_WEP_PL04 + 1:
    case EM_ID_WEP_PL04 + 2:
    case EM_ID_WEP_PL04 + 3:
    case EM_ID_WEP_PL04 + 4:
    case EM_ID_WEP_PL04 + 7:
    case EM_ID_WEP_PL04 + 8:
    case EM_ID_WEP_PL04 + 9:
    case EM_ID_WEP_PL04 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2858) cPlWep0400;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL04_GATLING:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2865) cPlWep0405;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL04_LONG_GUN:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2873) cPlWep0406;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL05:
    case EM_ID_WEP_PL05 + 1:
    case EM_ID_WEP_PL05 + 2:
    case EM_ID_WEP_PL05 + 3:
    case EM_ID_WEP_PL05 + 4:
    case EM_ID_WEP_PL05 + 5:
    case EM_ID_WEP_PL05 + 6:
    case EM_ID_WEP_PL05 + 7:
    case EM_ID_WEP_PL05 + 8:
    case EM_ID_WEP_PL05 + 9:
    case EM_ID_WEP_PL05 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2896) cPlWep0500;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL06:
    case EM_ID_WEP_PL06 + 3:
    case EM_ID_WEP_PL06 + 4:
    case EM_ID_WEP_PL06 + 5:
    case EM_ID_WEP_PL06 + 6:
    case EM_ID_WEP_PL06 + 11:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2912) cPlWep0600;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL06 + 1:
    case EM_ID_WEP_PL06 + 7:
    case EM_ID_WEP_PL06 + 8:
    case EM_ID_WEP_PL06 + 9:
    case EM_ID_WEP_PL06 + 10:
    case EM_ID_WEP_PL06 + 12:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2925) cPlWep0601;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL06 + 2:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2933) cPlWep0602;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL07:
    case EM_ID_WEP_PL07 + 1:
    case EM_ID_WEP_PL07 + 2:
    case EM_ID_WEP_PL07 + 3:
    case EM_ID_WEP_PL07 + 4:
    case EM_ID_WEP_PL07 + 5:
    case EM_ID_WEP_PL07 + 6:
    case EM_ID_WEP_PL07 + 7:
    case EM_ID_WEP_PL07 + 8:
    case EM_ID_WEP_PL07 + 9:
    case EM_ID_WEP_PL07 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2954) cPlWep0700;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL08:
    case EM_ID_WEP_PL08 + 1:
    case EM_ID_WEP_PL08 + 2:
    case EM_ID_WEP_PL08 + 3:
    case EM_ID_WEP_PL08 + 4:
    case EM_ID_WEP_PL08 + 5:
    case EM_ID_WEP_PL08 + 7:
    case EM_ID_WEP_PL08 + 8:
    case EM_ID_WEP_PL08 + 9:
    case EM_ID_WEP_PL08 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2974) cPlWep0800;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL08 + 6:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 2982) cPlWep0806;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL09:
    case EM_ID_WEP_PL09 + 1:
    case EM_ID_WEP_PL09 + 2:
    case EM_ID_WEP_PL09 + 3:
    case EM_ID_WEP_PL09 + 4:
    case EM_ID_WEP_PL09 + 5:
    case EM_ID_WEP_PL09 + 6:
    case EM_ID_WEP_PL09 + 7:
    case EM_ID_WEP_PL09 + 8:
    case EM_ID_WEP_PL09 + 9:
    case EM_ID_WEP_PL09 + 13:
    case EM_ID_WEP_PL09 + 14:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3004) cPlWep0900;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    /* EM_ID_WEP_PL09 + 11 has files in the table, but no class here; nothing asks for it */
    case EM_ID_WEP_PL09_BUNSHIN:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3012) cPlWep0905;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL09_07:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3029) cPlWep0907;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL10:
    case EM_ID_WEP_PL10 + 1:
    case EM_ID_WEP_PL10 + 2:
    case EM_ID_WEP_PL10 + 3:
    case EM_ID_WEP_PL10 + 4:
    case EM_ID_WEP_PL10 + 6:
    case EM_ID_WEP_PL10 + 7:
    case EM_ID_WEP_PL10 + 8:
    case EM_ID_WEP_PL10 + 9:
    case EM_ID_WEP_PL10 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3049) cPlWep1000;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL10_ARMOR:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3057) cPlWep1005;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL11:
    case EM_ID_WEP_PL11 + 1:
    case EM_ID_WEP_PL11 + 2:
    case EM_ID_WEP_PL11 + 3:
    case EM_ID_WEP_PL11 + 4:
    case EM_ID_WEP_PL11 + 5:
    case EM_ID_WEP_PL11 + 6:
    case EM_ID_WEP_PL11_RYUHA1:
    case EM_ID_WEP_PL11_SP:
    case EM_ID_WEP_PL11 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3077) cPlWep1100;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL11_ARMOR:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3085) cPlWep1107;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL12:
    case EM_ID_WEP_PL12 + 1:
    case EM_ID_WEP_PL12 + 2:
    case EM_ID_WEP_PL12 + 3:
    case EM_ID_WEP_PL12 + 4:
    case EM_ID_WEP_PL12 + 5:
    case EM_ID_WEP_PL12_JAR:
    case EM_ID_WEP_PL12 + 7:
    case EM_ID_WEP_PL12 + 8:
    case EM_ID_WEP_PL12 + 9:
    case EM_ID_WEP_PL12 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3107) cPlWep1200;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL13:
    case EM_ID_WEP_PL13 + 1:
    case EM_ID_WEP_PL13 + 2:
    case EM_ID_WEP_PL13 + 3:
    case EM_ID_WEP_PL13 + 4:
    case EM_ID_WEP_PL13_MODE:
    case EM_ID_WEP_PL13 + 6:
    case EM_ID_WEP_PL13_SHIELD:
    case EM_ID_WEP_PL13_SP:
    case EM_ID_WEP_PL13 + 9:
    case EM_ID_WEP_PL13 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3128) cPlWep1300;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL14:
    case EM_ID_WEP_PL14 + 3:
    case EM_ID_WEP_PL14 + 4:
    case EM_ID_WEP_PL14 + 5:
    case EM_ID_WEP_PL14 + 6:
    case EM_ID_WEP_PL14 + 11:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3144) cPlWep1400;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL14 + 1:
    case EM_ID_WEP_PL14 + 7:
    case EM_ID_WEP_PL14 + 8:
    case EM_ID_WEP_PL14 + 9:
    case EM_ID_WEP_PL14 + 10:
    case EM_ID_WEP_PL14 + 12:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3157) cPlWep1401;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL14 + 2:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3165) cPlWep1402;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL15:
    case EM_ID_WEP_PL15 + 1:
    case EM_ID_WEP_PL15 + 2:
    case EM_ID_WEP_PL15 + 3:
    case EM_ID_WEP_PL15 + 4:
    case EM_ID_WEP_PL15 + 5:
    case EM_ID_WEP_PL15 + 6:
    case EM_ID_WEP_PL15 + 7:
    case EM_ID_WEP_PL15 + 8:
    case EM_ID_WEP_PL15 + 9:
    case EM_ID_WEP_PL15_ARMOR:
    case EM_ID_WEP_PL15 + 13:
    case EM_ID_WEP_PL15 + 14:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3188) cPlWep1500;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL15_KAGE:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3196) cPlWep1505;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL15_07:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3204) cPlWep1507;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL16:
    case EM_ID_WEP_PL16 + 1:
    case EM_ID_WEP_PL16 + 2:
    case EM_ID_WEP_PL16 + 3:
    case EM_ID_WEP_PL16 + 4:
    case EM_ID_WEP_PL16 + 5:
    case EM_ID_WEP_PL16 + 6:
    case EM_ID_WEP_PL16 + 7:
    case EM_ID_WEP_PL16 + 8:
    case EM_ID_WEP_PL16 + 9:
    case EM_ID_WEP_PL16 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3224) cPlWep1600;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL17:
    case EM_ID_WEP_PL17 + 1:
    case EM_ID_WEP_PL17 + 2:
    case EM_ID_WEP_PL17 + 3:
    case EM_ID_WEP_PL17 + 4:
    case EM_ID_WEP_PL17 + 5:
    case EM_ID_WEP_PL17 + 6:
    case EM_ID_WEP_PL17 + 7:
    case EM_ID_WEP_PL17 + 8:
    case EM_ID_WEP_PL17 + 9:
    case EM_ID_WEP_PL17 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3245) cPlWep1600;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL18:
    case EM_ID_WEP_PL18 + 1:
    case EM_ID_WEP_PL18 + 2:
    case EM_ID_WEP_PL18 + 3:
    case EM_ID_WEP_PL18 + 4:
    case EM_ID_WEP_PL18 + 5:
    case EM_ID_WEP_PL18 + 6:
    case EM_ID_WEP_PL18 + 7:
    case EM_ID_WEP_PL18 + 8:
    case EM_ID_WEP_PL18 + 9:
    case EM_ID_WEP_PL18 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3266) cPlWep1600;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL19:
    case EM_ID_WEP_PL19 + 1:
    case EM_ID_WEP_PL19 + 2:
    case EM_ID_WEP_PL19 + 3:
    case EM_ID_WEP_PL19 + 4:
    case EM_ID_WEP_PL19 + 5:
    case EM_ID_WEP_PL19 + 6:
    case EM_ID_WEP_PL19 + 7:
    case EM_ID_WEP_PL19 + 8:
    case EM_ID_WEP_PL19 + 9:
    case EM_ID_WEP_PL19 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3288) cPlWep1600;
        em->setEmType(wepEmType);
        em->emflg |= wepEmflg;
        break;
    case EM_ID_WEP_PL20:
    case EM_ID_WEP_PL20 + 1:
    case EM_ID_WEP_PL20 + 2:
    case EM_ID_WEP_PL20 + 3:
    case EM_ID_WEP_PL20 + 4:
    case EM_ID_WEP_PL20 + 5:
    case EM_ID_WEP_PL20 + 6:
    case EM_ID_WEP_PL20 + 7:
    case EM_ID_WEP_PL20 + 8:
    case EM_ID_WEP_PL20 + 9:
    case EM_ID_WEP_PL20 + 10:
        load = LOAD_PL_WEP;
        em = new (wepHeap, 0, SOURCE_FILE, 3309) cPlWep1600; /* a slip: emType is not set */
        em->emflg |= wepEmflg;
        break;
    /* Every soldier on foot is a cEm17, so CopyEm_Zako() can turn any of them into any other. */
    CASE_ZAKO(EM_TYPE_SWORD):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3335) cEm17;
        em->setEmType(EM_TYPE_SWORD);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_SPEAR):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3358) cEm17;
        em->setEmType(EM_TYPE_SPEAR);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_YUMI):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3380) cEm17;
        em->setEmType(EM_TYPE_YUMI);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_YUMI_RENSYA):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3401) cEm17;
        em->setEmType(EM_TYPE_YUMI_RENSYA);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_TEPPOU):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3422) cEm17;
        em->setEmType(EM_TYPE_TEPPOU);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_5):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3445) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_5);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_SHINOBI):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3466) cEm17;
        em->setEmType(EM_TYPE_SHINOBI);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_SHINOBI_2):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3488) cEm17;
        em->setEmType(EM_TYPE_SHINOBI_2);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3510) cEm17;
        em->setEmType(EM_TYPE_BUSYOU);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_9):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3532) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_9);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_10):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3554) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_10);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_11):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3576) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_11);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_12):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3598) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_12);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_13):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3620) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_13);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_14):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3642) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_14);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_15):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3664) cEm17;
        em->setEmType(EM_TYPE_BUSYOU_15);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_SHIELD):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3686) cEm17;
        em->setEmType(EM_TYPE_SHIELD);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_HORN):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3708) cEm17;
        em->setEmType(EM_TYPE_HORN);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_IWA):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3730) cEm17;
        em->setEmType(EM_TYPE_IWA);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_HAMMER):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3753) cEm17;
        em->setEmType(EM_TYPE_HAMMER);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_TOSSHIN):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3776) cEm17;
        em->setEmType(EM_TYPE_TOSSHIN);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_FIRE):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3799) cEm17;
        em->setEmType(EM_TYPE_FIRE);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_BOMB):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3821) cEm17;
        em->setEmType(EM_TYPE_BOMB);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_NIGE):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3843) cEm17;
        em->setEmType(EM_TYPE_NIGE);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_MACHINE):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3865) cEm24;
        em->setEmType(EM_TYPE_MACHINE);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_OBJECT):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3888) cEm25;
        em->setEmType(EM_TYPE_OBJECT);
        em->emflg |= EMFLG_NO_TARGET;
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_KIBA):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3912) cEm26;
        em->setEmType(EM_TYPE_KIBA);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_DEMOLITION):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3934) cEm17;
        em->setEmType(EM_TYPE_BOMB);
        load = LOAD_ZAKO;
        break;
    CASE_ZAKO(EM_TYPE_DENREI):
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 3956) cEm17;
        em->setEmType(EM_TYPE_HORN);
        load = LOAD_ZAKO;
        break;
    /* the weapons of the enemies; CreateEm_ZakoWep() has the same files, but no motions for some of cEmWep015 */
    case EM_ID_WEP000:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 3962) cEmWep000;
        em->mdbNo = 0xA9B;
        em->t32No = 0xE93;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP001:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 3970) cEmWep000;
        em->mdbNo = 0xA9C;
        em->t32No = 0xE93;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP002:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 3978) cEmWep000;
        em->mdbNo = 0xA9D;
        em->t32No = 0xE93;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP003:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 3986) cEmWep003;
        em->mdbNo = 0xAA3;
        em->t32No = 0xE9B;
        em->pkmNo = 0x9EA;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP004:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 3994) cEmWep000;
        em->mdbNo = 0xA9E;
        em->t32No = 0xE93;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP005:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4002) cEmWep000;
        em->mdbNo = 0xA9F;
        em->t32No = 0xE97;
        em->pkmNo = 0xA0B;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP006:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4010) cEmWep000;
        em->mdbNo = 0xB6B;
        em->t32No = 0xE97;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP007:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4019) cEmWep007;
        em->mdbNo = 0xB6D;
        em->t32No = 0xF60;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP008:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4028) cEmWep000;
        em->mdbNo = 0xA5D;
        em->t32No = 0xE58;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP009:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4037) cEmWep015;
        em->mdbNo = 0xA5E;
        em->t32No = 0xE57;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP010:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4046) cEmWep010;
        em->mdbNo = 0xB6E;
        em->t32No = 0xF61;
        em->pkmNo = 0x9ED;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP011:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4055) cEmWep011;
        em->mdbNo = 0xB6C;
        em->t32No = 0xF5F;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP012:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4064) cEmWep015;
        em->mdbNo = 0xA5F;
        em->t32No = 0xE58;
        em->pkmNo = 0xA04;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP013:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4073) cEmWep013;
        em->mdbNo = 0xA60;
        em->t32No = 0xE59;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP014:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4082) cEmWep000;
        em->mdbNo = 0xA61;
        em->t32No = 0xE58;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP015:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4091) cEmWep015;
        em->mdbNo = 0xA62;
        em->t32No = 0xE57;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP016:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4100) cEmWep000;
        em->mdbNo = 0xA63;
        em->t32No = 0xE5B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP017:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4112) cEmWep000;
        em->mdbNo = 0xA64;
        em->t32No = 0xE5C;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP018:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4120) cEmWep000;
        em->mdbNo = 0xA65;
        em->t32No = 0xE5D;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP019:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4128) cEmWep000;
        em->mdbNo = 0xA66;
        em->t32No = 0xE5E;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP020:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4136) cEmWep000;
        em->mdbNo = 0xA67;
        em->t32No = 0xE5F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP021:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4144) cEmWep000;
        em->mdbNo = 0xA68;
        em->t32No = 0xE60;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP022:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4152) cEmWep000;
        em->mdbNo = 0xA69;
        em->t32No = 0xE61;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP023:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4160) cEmWep015;
        em->mdbNo = 0xA6A;
        em->t32No = 0xE62;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP024:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4168) cEmWep015;
        em->mdbNo = 0xA6B;
        em->t32No = 0xE63;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP025:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4179) cEmWep000;
        em->mdbNo = 0xA6C;
        em->t32No = 0xE64;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP026:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4187) cEmWep000;
        em->mdbNo = 0xA6D;
        em->t32No = 0xE65;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP027:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4195) cEmWep000;
        em->mdbNo = 0xA6E;
        em->t32No = 0xE66;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP028:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4203) cEmWep000;
        em->mdbNo = 0xA6F;
        em->t32No = 0xE67;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP029:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4211) cEmWep000;
        em->mdbNo = 0xA70;
        em->t32No = 0xE68;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP030:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4219) cEmWep000;
        em->mdbNo = 0xA71;
        em->t32No = 0xE69;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP031:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4227) cEmWep015;
        em->mdbNo = 0xA72;
        em->t32No = 0xE6A;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP032:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4235) cEmWep015;
        em->mdbNo = 0xA73;
        em->t32No = 0xE6B;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP033:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4243) cEmWep000;
        em->mdbNo = 0xA74;
        em->t32No = 0xE6C;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP034:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4251) cEmWep011;
        em->mdbNo = 0xA75;
        em->t32No = 0xE6D;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP035:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4259) cEmWep013;
        em->mdbNo = 0xA76;
        em->t32No = 0xE6E;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP036:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4270) cEmWep000;
        em->mdbNo = 0xA77;
        em->t32No = 0xE6F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP037:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4278) cEmWep000;
        em->mdbNo = 0xA78;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP038:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4286) cEmWep000;
        em->mdbNo = 0xA79;
        em->t32No = 0xE71;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP039:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4294) cEmWep000;
        em->mdbNo = 0xA7A;
        em->t32No = 0xE72;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP040: /* uses the texture of EM_ID_WEP037; no weapon uses 0xE73, the next number */
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4302) cEmWep000;
        em->mdbNo = 0xA7B;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP041:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4310) cEmWep000;
        em->mdbNo = 0xA7C;
        em->t32No = 0xE74;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP042:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4318) cEmWep015;
        em->mdbNo = 0xA7D;
        em->t32No = 0xE75;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP043: /* uses the texture of EM_ID_WEP042; no weapon uses 0xE76 */
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4326) cEmWep015;
        em->mdbNo = 0xA7E;
        em->t32No = 0xE75;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP044:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4334) cEmWep000;
        em->mdbNo = 0xA7F;
        em->t32No = 0xE77;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP045:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4342) cEmWep011;
        em->mdbNo = 0xA80;
        em->t32No = 0xE78;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP046:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4350) cEmWep013;
        em->mdbNo = 0xA81;
        em->t32No = 0xE79;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP047:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4361) cEmWep000;
        em->mdbNo = 0xA82;
        em->t32No = 0xE7A;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP048:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4369) cEmWep000;
        em->mdbNo = 0xA83;
        em->t32No = 0xE7B;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP049:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4377) cEmWep000;
        em->mdbNo = 0xA84;
        em->t32No = 0xE7C;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP050:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4385) cEmWep000;
        em->mdbNo = 0xA85;
        em->t32No = 0xE7D;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP051:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4393) cEmWep000;
        em->mdbNo = 0xA86;
        em->t32No = 0xE7E;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP052:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4401) cEmWep015;
        em->mdbNo = 0xA87;
        em->t32No = 0xE7F;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP053:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4409) cEmWep000;
        em->mdbNo = 0xA88;
        em->t32No = 0xE80;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP054:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4417) cEmWep011;
        em->mdbNo = 0xA89;
        em->t32No = 0xE81;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP055:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4425) cEmWep013;
        em->mdbNo = 0xA8A;
        em->t32No = 0xE82;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP056:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4436) cEmWep000;
        em->mdbNo = 0xA8B;
        em->t32No = 0xE83;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP057:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4444) cEmWep000;
        em->mdbNo = 0xA8C;
        em->t32No = 0xE84;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP058:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4452) cEmWep000;
        em->mdbNo = 0xA8D;
        em->t32No = 0xE85;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP059:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4460) cEmWep000;
        em->mdbNo = 0xA8E;
        em->t32No = 0xE86;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP060:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4468) cEmWep000;
        em->mdbNo = 0xA8F;
        em->t32No = 0xE87;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP061:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4476) cEmWep000;
        em->mdbNo = 0xA90;
        em->t32No = 0xE88;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP062:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4484) cEmWep000;
        em->mdbNo = 0xA91;
        em->t32No = 0xE89;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP063:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4492) cEmWep000;
        em->mdbNo = 0xA92;
        em->t32No = 0xE8A;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP064:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4500) cEmWep000;
        em->mdbNo = 0xA93;
        em->t32No = 0xE8B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP065:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4508) cEmWep000;
        em->mdbNo = 0xA94;
        em->t32No = 0xE8C;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    /* the projectiles */
    case EM_ID_TAMA_YUMI: /* also EM_ID_EVENT_ARROW */
    case EM_ID_TAMA_YUMI_FIRE:
    case EM_ID_TAMA_EM24_ARROW:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4578) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_TEPPOU:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4587) cTobiBase;
        em->mdbNo = 0xAA2;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_IWA:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4596) cTobiBase;
        em->mdbNo = 0xAA3;
        em->t32No = 0xE9B;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_BIGARROW:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4605) cTobiBase;
        em->mdbNo = 0xAA4;
        em->t32No = 0xE9C;
        em->pkmNo = 0x9E8;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL08_SNOWMAN:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4614) cTobiBase;
        em->mdbNo = 0xB21;
        em->t32No = 0xF14;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL14_HAWK:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4623) cTobiBase;
        em->mdbNo = 0xAA6;
        em->t32No = 0xE9E;
        em->pkmNo = 0x9E9;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_TAIHO:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4632) cTobiBase;
        em->mdbNo = 0xB38;
        em->t32No = 0xF2B;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_XAVI:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4641) cTobiBase;
        em->mdbNo = 0xB39;
        em->t32No = 0xF2C;
        em->pkmNo = 0x9D9;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL00:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4650) cTobiBase;
        em->mdbNo = 0xAA8;
        em->t32No = 0xEA0;
        em->pkmNo = 0x9E9;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_ARROW:
    case EM_ID_TAMA_SENBON:
    case EM_ID_TAMA_STRAIGHT:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4661) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_SENKO:
    case EM_ID_TAMA_SENKO_2:
    case EM_ID_TAMA_PL01_L2ATK:
    case EM_ID_TAMA_TAIKI_2:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4673) cTobiBase;
        em->mdbNo = 0xAA2;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_LIGHTNING:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4682) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_ARROWRAIN:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4691) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_RYUHA4:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4700) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_ARROW_CHARGE:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4709) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_RYUHA1:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4718) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_KAWARIMI:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4727) cTobiBase;
        em->mdbNo = 0xA5F;
        em->t32No = 0xE58;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_DENJIN:
    case EM_ID_TAMA_TAIKI:
    case EM_ID_TAMA_HADOUKEN:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4738) cTobiBase;
        em->mdbNo = 0xAA2;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_FLY_SHOT:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4748) cTobiBase;
        em->mdbNo = 0xB6E;
        em->t32No = 0xF61;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL07_L_ATTACK:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4757) cTobiBase;
        em->mdbNo = 0xAA1;
        em->t32No = 0xE93;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_PL08_SNOWBALL:
    case EM_ID_TAMA_PL08_JSB:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4767) cTobiBase;
        em->mdbNo = 0xAA5;
        em->t32No = 0xE9D;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_TAMA_OFFENCE:
        em = new (cMemory::HEAP_ENEMY_WEAPON, 0, SOURCE_FILE, 4776) cTobiBase;
        em->mdbNo = 0xAA7;
        em->t32No = 0xE9F;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    /* the 22 characters as enemies or allies */
    case EM_ID_PL_TOP:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4788) cEPl00;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 1:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4796) cEPl01;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 2:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4804) cEPl02;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 3:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4812) cEPl03;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 4:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4820) cEPl04;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 5:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4828) cEPl05;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 6:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4836) cEPl06;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 7:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4844) cEPl07;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 8:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4852) cEPl08;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 9:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4860) cEPl09;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 10:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4868) cEPl10;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 11:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4876) cEPl11;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 12:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4884) cEPl12;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 13:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4892) cEPl13;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 14:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4900) cEPl14;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 15:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4908) cEPl15;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 16:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4916) cEPl16;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 17:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4925) cEPl17;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 18:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4934) cEPl18;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 19:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4943) cEPl19;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_TOP + 20:
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_EM_PLAYER, 0, SOURCE_FILE, 4952) cEPl20;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_PL_LAST: /* PL_ID_MECHA; Em_work_relase() knows its heap */
        load = LOAD_EM_PL;
        em = new (cMemory::HEAP_DEFAULT, 0, SOURCE_FILE, 4962) cEPl11;
        em->setEmType(EM_TYPE_EMPL);
        em->emflg |= EMFLG_EMPL;
        break;
    case EM_ID_UMA00:
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 4970) cEm35;
        em->setEmType(EM_TYPE_UMA);
        em->emflg |= EMFLG_UMA | EMFLG_NO_TARGET;
        em->mdbNo = 0xA95;
        em->t32No = 0xE8D;
        em->pkmNo = 0xA06;
        em->pksNo = 0xA37;
        break;
    case EM_ID_UMA01:
        em = new (cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 4981) cEm35;
        em->setEmType(EM_TYPE_UMA);
        em->emflg |= EMFLG_UMA | EMFLG_NO_TARGET;
        em->mdbNo = 0xA95;
        em->t32No = 0xE8E;
        em->pkmNo = 0xA06;
        em->pksNo = 0xA37;
        break;
    }
    switch (load) {
    case LOAD_PL:
        em->mdbNo = PlayerFixData[id].mdbNo;
        em->t32No = PlayerFixData[id].t32No;
        em->pkmNo = PlayerFixData[id].pkmNo;
        em->pksNo = PlayerFixData[id].pksNo;
        break;
    case LOAD_PL_WEP:
        switch (getPlIdFromWepId(id)) {
        case 0:
            em->mdbNo = Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].mdbNo;
            em->t32No = Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].t32No;
            em->pkmNo = Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].pkmNo;
            em->pksNo = Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].pksNo;
            break;
        case 1:
            em->mdbNo = Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].mdbNo;
            em->t32No = Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].t32No;
            em->pkmNo = Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].pkmNo;
            em->pksNo = Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].pksNo;
            break;
        case 2:
            em->mdbNo = Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].mdbNo;
            em->t32No = Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].t32No;
            em->pkmNo = Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].pkmNo;
            em->pksNo = Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].pksNo;
            break;
        case 3:
            em->mdbNo = Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].mdbNo;
            em->t32No = Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].t32No;
            em->pkmNo = Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].pkmNo;
            em->pksNo = Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].pksNo;
            break;
        case 4:
            em->mdbNo = Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].mdbNo;
            em->t32No = Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].t32No;
            em->pkmNo = Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].pkmNo;
            em->pksNo = Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].pksNo;
            break;
        case 5:
            em->mdbNo = Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].mdbNo;
            em->t32No = Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].t32No;
            em->pkmNo = Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].pkmNo;
            em->pksNo = Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].pksNo;
            break;
        case 6:
            em->mdbNo = Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].mdbNo;
            em->t32No = Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].t32No;
            em->pkmNo = Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].pkmNo;
            em->pksNo = Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].pksNo;
            break;
        case 7:
            em->mdbNo = Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].mdbNo;
            em->t32No = Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].t32No;
            em->pkmNo = Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].pkmNo;
            em->pksNo = Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].pksNo;
            break;
        case 8:
            em->mdbNo = Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].mdbNo;
            em->t32No = Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].t32No;
            em->pkmNo = Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].pkmNo;
            em->pksNo = Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].pksNo;
            break;
        case 9:
            em->mdbNo = Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].mdbNo;
            em->t32No = Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].t32No;
            em->pkmNo = Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].pkmNo;
            em->pksNo = Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].pksNo;
            break;
        case 10:
            em->mdbNo = Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].mdbNo;
            em->t32No = Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].t32No;
            em->pkmNo = Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].pkmNo;
            em->pksNo = Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].pksNo;
            break;
        case 11:
        case 21:
            em->mdbNo = Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].mdbNo;
            em->t32No = Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].t32No;
            em->pkmNo = Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].pkmNo;
            em->pksNo = Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].pksNo;
            break;
        case 12:
            em->mdbNo = Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].mdbNo;
            em->t32No = Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].t32No;
            em->pkmNo = Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].pkmNo;
            em->pksNo = Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].pksNo;
            break;
        case 13:
            em->mdbNo = Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].mdbNo;
            em->t32No = Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].t32No;
            em->pkmNo = Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].pkmNo;
            em->pksNo = Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].pksNo;
            break;
        case 14:
            em->mdbNo = Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].mdbNo;
            em->t32No = Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].t32No;
            em->pkmNo = Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].pkmNo;
            em->pksNo = Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].pksNo;
            break;
        case 15:
            em->mdbNo = Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].mdbNo;
            em->t32No = Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].t32No;
            em->pkmNo = Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].pkmNo;
            em->pksNo = Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].pksNo;
            break;
        case 16:
            em->mdbNo = Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].mdbNo;
            em->t32No = Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].t32No;
            em->pkmNo = Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].pkmNo;
            em->pksNo = Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].pksNo;
            break;
        case 17:
            em->mdbNo = Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].mdbNo;
            em->t32No = Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].t32No;
            em->pkmNo = Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].pkmNo;
            em->pksNo = Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].pksNo;
            break;
        case 18:
            em->mdbNo = Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].mdbNo;
            em->t32No = Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].t32No;
            em->pkmNo = Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].pkmNo;
            em->pksNo = Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].pksNo;
            break;
        case 19:
            em->mdbNo = Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].mdbNo;
            em->t32No = Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].t32No;
            em->pkmNo = Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].pkmNo;
            em->pksNo = Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].pksNo;
            break;
        case 20:
            em->mdbNo = Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].mdbNo;
            em->t32No = Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].t32No;
            em->pkmNo = Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].pkmNo;
            em->pksNo = Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].pksNo;
            break;
        }
        break;
    case LOAD_EM_PL:
        em->mdbNo = EmPlayerFixData[id - EM_ID_PL_TOP].mdbNo;
        em->t32No = EmPlayerFixData[id - EM_ID_PL_TOP].t32No;
        em->pkmNo = EmPlayerFixData[id - EM_ID_PL_TOP].pkmNo;
        em->pksNo = EmPlayerFixData[id - EM_ID_PL_TOP].pksNo;
        break;
    case LOAD_ZAKO: {
        int zakoNo = id - EM_ID_ZAKO_TOP;

        em->mdbNo = Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].mdbNo;
        em->t32No = Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].t32No;
        em->pkmNo = Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pkmNo;
        em->pksNo = Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pksNo;
        break;
    }
    case LOAD_5:
        break;
    }
    em->setId(id);
    em->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    EmDataSetup(em);
    return em;
}

/* cEnemy::workType: war machines, objects and horsemen are created from scratch each time, the memory of all others is reused. */
int cEmCtrl::getEmWorkType(eEmId id)
{
    switch (id) {
    CASE_ZAKO(EM_TYPE_MACHINE):
    CASE_ZAKO(EM_TYPE_OBJECT):
    CASE_ZAKO(EM_TYPE_KIBA):
        return WORK_TYPE_NONE;
    }
    return WORK_TYPE_ZAKO;
}

/* Loads the files of a weapon into em, from which all weapons of this kind are copied. The files are those of CreateEm(), except
   for the motions of seven large weapons; CopyEm_Zako() does not copy these. */
cEmOrigin *cEmCtrl::CreateEm_ZakoWep(eEmId id, cEmOrigin *em)
{
    int partsNum;

    switch (id) {
    case EM_ID_WEP000:
    case EM_ID_WEP001:
    case EM_ID_WEP002:
    case EM_ID_WEP004:
    case EM_ID_WEP005:
    case EM_ID_WEP006:
    case EM_ID_WEP008:
    case EM_ID_WEP014:
    case EM_ID_WEP016:
    case EM_ID_WEP017:
    case EM_ID_WEP018:
    case EM_ID_WEP019:
    case EM_ID_WEP020:
    case EM_ID_WEP021:
    case EM_ID_WEP022:
    case EM_ID_WEP025:
    case EM_ID_WEP026:
    case EM_ID_WEP027:
    case EM_ID_WEP028:
    case EM_ID_WEP029:
    case EM_ID_WEP030:
    case EM_ID_WEP036:
    case EM_ID_WEP037:
    case EM_ID_WEP038:
    case EM_ID_WEP039:
    case EM_ID_WEP040:
    case EM_ID_WEP041:
    case EM_ID_WEP047:
    case EM_ID_WEP048:
    case EM_ID_WEP049:
    case EM_ID_WEP050:
    case EM_ID_WEP051:
    case EM_ID_WEP056:
    case EM_ID_WEP057:
    case EM_ID_WEP058:
    case EM_ID_WEP059:
    case EM_ID_WEP060:
    case EM_ID_WEP061:
    case EM_ID_WEP062:
    case EM_ID_WEP063:
    case EM_ID_WEP064:
    case EM_ID_WEP065:
        partsNum = 2;
        break;
    default:
        partsNum = 0; /* as many as the model has */
        break;
    }
    switch (id) {
    case EM_ID_WEP000:
        em->mdbNo = 0xA9B;
        em->t32No = 0xE93;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP001:
        em->mdbNo = 0xA9C;
        em->t32No = 0xE93;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP002:
        em->mdbNo = 0xA9D;
        em->t32No = 0xE93;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP003:
        em->mdbNo = 0xAA3;
        em->t32No = 0xE9B;
        em->pkmNo = 0x9EA;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP004:
        em->mdbNo = 0xA9E;
        em->t32No = 0xE93;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP005:
        em->mdbNo = 0xA9F;
        em->t32No = 0xE97;
        em->pkmNo = 0xA0B;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP006:
        em->mdbNo = 0xB6B;
        em->t32No = 0xE97;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP007:
        em->mdbNo = 0xB6D;
        em->t32No = 0xF60;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP008:
        em->mdbNo = 0xA5D;
        em->t32No = 0xE58;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP009:
        em->mdbNo = 0xA5E;
        em->t32No = 0xE57;
        em->pkmNo = 0xA03;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP010:
        em->mdbNo = 0xB6E;
        em->t32No = 0xF61;
        em->pkmNo = 0x9ED;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP011:
        em->mdbNo = 0xB6C;
        em->t32No = 0xF5F;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP012:
        em->mdbNo = 0xA5F;
        em->t32No = 0xE58;
        em->pkmNo = 0xA04;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP013:
        em->mdbNo = 0xA60;
        em->t32No = 0xE59;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP014:
        em->mdbNo = 0xA61;
        em->t32No = 0xE58;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP015:
        em->mdbNo = 0xA62;
        em->t32No = 0xE57;
        em->pkmNo = 0xA05;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP016:
        em->mdbNo = 0xA63;
        em->t32No = 0xE5B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP017:
        em->mdbNo = 0xA64;
        em->t32No = 0xE5C;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP018:
        em->mdbNo = 0xA65;
        em->t32No = 0xE5D;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP019:
        em->mdbNo = 0xA66;
        em->t32No = 0xE5E;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP020:
        em->mdbNo = 0xA67;
        em->t32No = 0xE5F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP021:
        em->mdbNo = 0xA68;
        em->t32No = 0xE60;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP022:
        em->mdbNo = 0xA69;
        em->t32No = 0xE61;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP023:
        em->mdbNo = 0xA6A;
        em->t32No = 0xE62;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP024:
        em->mdbNo = 0xA6B;
        em->t32No = 0xE63;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP025:
        em->mdbNo = 0xA6C;
        em->t32No = 0xE64;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP026:
        em->mdbNo = 0xA6D;
        em->t32No = 0xE65;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP027:
        em->mdbNo = 0xA6E;
        em->t32No = 0xE66;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP028:
        em->mdbNo = 0xA6F;
        em->t32No = 0xE67;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP029:
        em->mdbNo = 0xA70;
        em->t32No = 0xE68;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP030:
        em->mdbNo = 0xA71;
        em->t32No = 0xE69;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP031:
        em->mdbNo = 0xA72;
        em->t32No = 0xE6A;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP032:
        em->mdbNo = 0xA73;
        em->t32No = 0xE6B;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP033:
        em->mdbNo = 0xA74;
        em->t32No = 0xE6C;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP034:
        em->mdbNo = 0xA75;
        em->t32No = 0xE6D;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP035:
        em->mdbNo = 0xA76;
        em->t32No = 0xE6E;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP036:
        em->mdbNo = 0xA77;
        em->t32No = 0xE6F;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP037:
        em->mdbNo = 0xA78;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP038:
        em->mdbNo = 0xA79;
        em->t32No = 0xE71;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP039:
        em->mdbNo = 0xA7A;
        em->t32No = 0xE72;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP040:
        em->mdbNo = 0xA7B;
        em->t32No = 0xE70;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP041:
        em->mdbNo = 0xA7C;
        em->t32No = 0xE74;
        em->pkmNo = 0xA0A;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP042:
        em->mdbNo = 0xA7D;
        em->t32No = 0xE75;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP043:
        em->mdbNo = 0xA7E;
        em->t32No = 0xE75;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP044:
        em->mdbNo = 0xA7F;
        em->t32No = 0xE77;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP045:
        em->mdbNo = 0xA80;
        em->t32No = 0xE78;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP046:
        em->mdbNo = 0xA81;
        em->t32No = 0xE79;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP047:
        em->mdbNo = 0xA82;
        em->t32No = 0xE7A;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP048:
        em->mdbNo = 0xA83;
        em->t32No = 0xE7B;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP049:
        em->mdbNo = 0xA84;
        em->t32No = 0xE7C;
        em->pkmNo = 0xA09;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP050:
        em->mdbNo = 0xA85;
        em->t32No = 0xE7D;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP051:
        em->mdbNo = 0xA86;
        em->t32No = 0xE7E;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP052:
        em->mdbNo = 0xA87;
        em->t32No = 0xE7F;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP053:
        em->mdbNo = 0xA88;
        em->t32No = 0xE80;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP054:
        em->mdbNo = 0xA89;
        em->t32No = 0xE81;
        em->pkmNo = 0xA1D;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP055:
        em->mdbNo = 0xA8A;
        em->t32No = 0xE82;
        em->pkmNo = FILE_NONE;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP056:
        em->mdbNo = 0xA8B;
        em->t32No = 0xE83;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP057:
        em->mdbNo = 0xA8C;
        em->t32No = 0xE84;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP058:
        em->mdbNo = 0xA8D;
        em->t32No = 0xE85;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP059:
        em->mdbNo = 0xA8E;
        em->t32No = 0xE86;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP060:
        em->mdbNo = 0xA8F;
        em->t32No = 0xE87;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP061:
        em->mdbNo = 0xA90;
        em->t32No = 0xE88;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP062:
        em->mdbNo = 0xA91;
        em->t32No = 0xE89;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP063:
        em->mdbNo = 0xA92;
        em->t32No = 0xE8A;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP064:
        em->mdbNo = 0xA93;
        em->t32No = 0xE8B;
        em->pkmNo = 0xA07;
        em->pksNo = FILE_NONE;
        break;
    case EM_ID_WEP065:
        em->mdbNo = 0xA94;
        em->t32No = 0xE8C;
        em->pkmNo = 0xA08;
        em->pksNo = FILE_NONE;
        break;
    }
    em->setId(id);
    em->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    EmDataSetup_ZAKO(em, partsNum);
    return em;
}

/* Turns em, which was in use before, into another soldier or weapon. The weapons are those that EnemyInit() gives with
   setStockWep(). */
void cEmCtrl::CopyEm_Zako(eEmId id, cEnemy *em)
{
    cEmOrigin *origin = NULL;
    int isWep = 0;

    em->emflg = 0;
    em->emflgOld = 0;
    switch (id) {
    CASE_ZAKO(EM_TYPE_SWORD):
        em->emType = EM_TYPE_SWORD;
        break;
    CASE_ZAKO(EM_TYPE_SPEAR):
        em->emType = EM_TYPE_SPEAR;
        break;
    CASE_ZAKO(EM_TYPE_YUMI):
        em->emType = EM_TYPE_YUMI;
        break;
    CASE_ZAKO(EM_TYPE_YUMI_RENSYA):
        em->emType = EM_TYPE_YUMI_RENSYA;
        break;
    CASE_ZAKO(EM_TYPE_TEPPOU):
        em->emType = EM_TYPE_TEPPOU;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_5):
        em->emType = EM_TYPE_BUSYOU_5;
        break;
    CASE_ZAKO(EM_TYPE_SHINOBI):
        em->emType = EM_TYPE_SHINOBI;
        break;
    CASE_ZAKO(EM_TYPE_SHINOBI_2):
        em->emType = EM_TYPE_SHINOBI_2;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU):
        em->emType = EM_TYPE_BUSYOU;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_9):
        em->emType = EM_TYPE_BUSYOU_9;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_10):
        em->emType = EM_TYPE_BUSYOU_10;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_11):
        em->emType = EM_TYPE_BUSYOU_11;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_12):
        em->emType = EM_TYPE_BUSYOU_12;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_13):
        em->emType = EM_TYPE_BUSYOU_13;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_14):
        em->emType = EM_TYPE_BUSYOU_14;
        break;
    CASE_ZAKO(EM_TYPE_BUSYOU_15):
        em->emType = EM_TYPE_BUSYOU_15;
        break;
    CASE_ZAKO(EM_TYPE_SHIELD):
        em->emType = EM_TYPE_SHIELD;
        break;
    CASE_ZAKO(EM_TYPE_HORN):
        em->emType = EM_TYPE_HORN;
        break;
    CASE_ZAKO(EM_TYPE_IWA):
        em->emType = EM_TYPE_IWA;
        break;
    CASE_ZAKO(EM_TYPE_HAMMER):
        em->emType = EM_TYPE_HAMMER;
        break;
    CASE_ZAKO(EM_TYPE_TOSSHIN):
        em->emType = EM_TYPE_TOSSHIN;
        break;
    CASE_ZAKO(EM_TYPE_FIRE):
        em->emType = EM_TYPE_FIRE;
        break;
    CASE_ZAKO(EM_TYPE_BOMB):
        em->emType = EM_TYPE_BOMB;
        break;
    CASE_ZAKO(EM_TYPE_NIGE):
        em->emType = EM_TYPE_NIGE;
        break;
    CASE_ZAKO(EM_TYPE_MACHINE):
        em->emType = EM_TYPE_MACHINE;
        break;
    CASE_ZAKO(EM_TYPE_OBJECT):
        em->emType = EM_TYPE_OBJECT;
        break;
    CASE_ZAKO(EM_TYPE_KIBA):
        em->emType = EM_TYPE_KIBA;
        break;
    CASE_ZAKO(EM_TYPE_DEMOLITION):
        em->emType = EM_TYPE_BOMB;
        break;
    CASE_ZAKO(EM_TYPE_DENREI):
        em->emType = EM_TYPE_HORN;
        break;
    case EM_ID_WEP000:
    case EM_ID_WEP001:
    case EM_ID_WEP004:
    case EM_ID_WEP008:
    case EM_ID_WEP014:
    case EM_ID_WEP016:
    case EM_ID_WEP017:
    case EM_ID_WEP018:
    case EM_ID_WEP020:
    case EM_ID_WEP021:
    case EM_ID_WEP022:
    case EM_ID_WEP025:
    case EM_ID_WEP026:
    case EM_ID_WEP028:
    case EM_ID_WEP029:
    case EM_ID_WEP030:
    case EM_ID_WEP036:
    case EM_ID_WEP037:
    case EM_ID_WEP039:
    case EM_ID_WEP040:
    case EM_ID_WEP041:
    case EM_ID_WEP047:
    case EM_ID_WEP048:
    case EM_ID_WEP050:
    case EM_ID_WEP051:
    case EM_ID_WEP056:
    case EM_ID_WEP057:
    case EM_ID_WEP058:
    case EM_ID_WEP059:
    case EM_ID_WEP060:
    case EM_ID_WEP061:
    case EM_ID_WEP062:
    case EM_ID_WEP063:
    case EM_ID_WEP064:
    case EM_ID_WEP065:
        isWep = 1;
        break;
    }
    em->setId(id);
    em->state = cObj::OBJ_ACTIVE | cObj::OBJ_SIGNAL | cObj::OBJ_SHOW;
    if (isWep) {
        for (u32 i = 0; i < wepOriginNum; i++) {
            if (wepOrigin[i].getId() == em->getId()) {
                origin = &wepOrigin[i];
                em->mdbNo = origin->mdbNo;
                em->t32No = origin->t32No;
                em->pkmNo = origin->pkmNo;
                em->pksNo = origin->pksNo;
                break;
            }
        }
    } else {
        for (u32 i = 0; i < zakoOriginNum; i++) {
            if (zakoOrigin[i].getId() == em->getId()) {
                origin = &zakoOrigin[i];
                em->mdbNo = origin->mdbNo;
                em->t32No = origin->t32No;
                em->pkmNo = origin->pkmNo;
                em->pksNo = origin->pksNo;
                break;
            }
        }
    }
    em->alphaType = 0;
    em->clutNo = 0;
    em->useMaterialNo = 0;
    em->clutChange = 0;
    em->setDmCnt(0);
    em->dm.isHit = 0;
    em->setupModel_MdbTCopy(origin, isWep);
    if (em->pkmNo != FILE_NONE)
        em->motionPtr = ObjLoad.getPkmPtr(em->pkmNo);
    if (em->pksNo != FILE_NONE)
        em->sequencePtr = ObjLoad.getPksPtr(em->pksNo);
}

/* 1 = there is a model in memory from which this one can be copied. */
int cEmCtrl::ckCopyMotoWork(eEmId id)
{
    u32 i;

    for (i = 0; i < wepOriginNum; i++) {
        if (wepOrigin[i].getId() == id)
            return 1;
    }
    for (i = 0; i < zakoOriginNum; i++) {
        if (zakoOrigin[i].getId() == id)
            return 1;
    }
    return 0;
}

/* The sword of the generals of an army; the next number is their spear. */
int cEmCtrl::getArmyWeapon(eArmyId army)
{
    switch (army) {
    case ARMY_ODA:
    case ARMY_CHOSOGABE:
    case ARMY_AKECHI:
        return EM_ID_WEP056;
    case ARMY_UESUGI:
    case ARMY_HOUJO:
    case ARMY_MOURI:
        return EM_ID_WEP058;
    case ARMY_TAKEDA:
    case ARMY_TOKUGAWA:
    case ARMY_ITSUKI:
    case ARMY_IMAGAWA:
        return EM_ID_WEP060;
    case ARMY_DATE:
    case ARMY_SHIMADSU:
    case ARMY_MAEDA:
        return EM_ID_WEP062;
    case ARMY_XAVIER:
        return EM_ID_WEP064;
    }
    return EM_ID_NONE;
}

/* -1 = no room for a model of num parts. */
int cEmCtrl::ckPartsWorkNum(u32 num)
{
    if (Memory.getHeapRest(cMemory::HEAP_PARTS) / PARTS_WORK_SIZE <= num + PARTS_WORK_REST)
        return -1;
    return 0;
}

/* Makes a weapon of an enemy or a projectile, NULL = no memory is left. */
cEnemy *cEmCtrl::CreateEmWepE(eEmId id)
{
    if (Memory.getHeapRest(cMemory::HEAP_ENEMY_WEAPON)) {
        pEmGroupInfo->emWepNum++;
        return dynamic_cast<cEnemy *>(EmCtrl.CreateEm(id, 0));
    }
    return NULL;
}

/* Removes a weapon or a projectile. */
void cEmCtrl::EmWepWorkDel(cEnemy *em)
{
    if (em) {
        DELETE_WORK(em, cMemory::HEAP_ENEMY_WEAPON, 6638);
        pEmGroupInfo->emWepNum--;
    }
}

/* Makes room for one more weapon: if there are too many, one that is no longer in use is removed. */
void cEmCtrl::EmWepWorkFree()
{
    if (pEmGroupInfo->emWepNum >= EM_WEP_MAX) {
        cEmWep *wep = pEmGroupInfo->stockWep.getLast();
        if (wep) {
            pEmGroupInfo->stockWep.del(wep);
            EmWepWorkDel(wep);
        }
    }
}

/* Gives em a weapon: one that is no longer in use, or else a new one. */
static inline void setStockWep(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    cEmWep *wep = pEmGroupInfo->stockWep.getLast();

    if (wep == NULL) {
        emCtrl->EmWepWorkFree();
        em->setWep00Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    } else {
        pEmGroupInfo->stockWep.del(wep);
        emCtrl->CopyEm_Zako(id, wep);
        em->setWep00Ptr(wep);
    }
    if (em->getWep00Ptr())
        em->getWep00Ptr()->Initialize();
}

/* Gives em a new weapon in any case. */
static inline void setNewWep00(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    emCtrl->EmWepWorkFree();
    em->setWep00Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    if (em->getWep00Ptr())
        em->getWep00Ptr()->Initialize();
}

/* Gives em a new second weapon (wep01Ptr). */
static inline void setNewWep01(cEmCtrl *emCtrl, cEmBase *em, eEmId id)
{
    emCtrl->EmWepWorkFree();
    em->setWep01Ptr((cEmWep *)EmCtrl.CreateEmWepE(id));
    if (em->getWep01Ptr())
        em->getWep01Ptr()->Initialize();
}

/* Gives a new enemy its weapons. */
void cEmCtrl::EnemyInit(cEmBase *em, u32)
{
    int army = 1;

    if (em->emflg & EMFLG_FRIEND)
        army = Game.get_pRoom()->armyMikata;
    else if (em->emflg & EMFLG_ENEMY)
        army = Game.get_pRoom()->armyTeki;
    switch (em->getEmType()) {
    case EM_TYPE_SWORD:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP000, (eArmyId)army));
        break;
    case EM_TYPE_SPEAR:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP001, (eArmyId)army));
        break;
    case EM_TYPE_YUMI:
    case EM_TYPE_YUMI_RENSYA:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP002, (eArmyId)army));
        break;
    case EM_TYPE_TEPPOU:
        setNewWep00(this, em, EM_ID_WEP005);
        break;
    case EM_TYPE_BUSYOU_5:
        setStockWep(this, em, EM_ID_WEP016);
        break;
    case EM_TYPE_SHINOBI:
    case EM_TYPE_SHINOBI_2:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP004, (eArmyId)army));
        setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case EM_TYPE_BUSYOU:
    case EM_TYPE_BUSYOU_10:
    case EM_TYPE_BUSYOU_12:
    case EM_TYPE_BUSYOU_14:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP056, (eArmyId)army));
        if (army == ARMY_AKECHI && em->getEmType() == EM_TYPE_BUSYOU_14)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case EM_TYPE_BUSYOU_9:
    case EM_TYPE_BUSYOU_11:
    case EM_TYPE_BUSYOU_13:
    case EM_TYPE_BUSYOU_15:
        setStockWep(this, em, (eEmId)get_WepeID(EM_ID_WEP057, (eArmyId)army));
        if (army == ARMY_AKECHI && em->getEmType() == EM_TYPE_BUSYOU_15)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case EM_TYPE_SHIELD:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP001, (eArmyId)army));
        setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP011, (eArmyId)army));
        break;
    case EM_TYPE_HORN:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP006, (eArmyId)army));
        if (army == ARMY_MAEDA)
            setNewWep01(this, em, (eEmId)get_WepeID(EM_ID_WEP013, (eArmyId)army));
        break;
    case EM_TYPE_IWA:
        setNewWep00(this, em, EM_ID_WEP003);
        break;
    case EM_TYPE_HAMMER:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP015, (eArmyId)army));
        break;
    case EM_TYPE_TOSSHIN:
        setNewWep00(this, em, (eEmId)get_WepeID(EM_ID_WEP009, (eArmyId)army));
        break;
    case EM_TYPE_FIRE:
        setNewWep00(this, em, EM_ID_WEP012);
        break;
    case EM_TYPE_BOMB:
        setNewWep00(this, em, EM_ID_WEP010);
        break;
    case EM_TYPE_NIGE:
        setNewWep00(this, em, EM_ID_WEP007);
        break;
    case EM_TYPE_KIBA:
        setStockWep(this, em, EM_ID_WEP001);
        break;
    case EM_TYPE_PL:
        break;
    }
    int blockNo = (int)(em->pos[2] / BLOCK_SIZE) * BLOCK_LINE_NUM + (int)(em->pos[0] / BLOCK_SIZE);
    em->blockNoOld = blockNo;
    em->blockNo = blockNo;
    emSE_Init(em);
}

/* Chooses the voices of a soldier. The kinds that have no case here, as EM_TYPE_KIBA, keep the ones they had. */
void cEmCtrl::emSE_Init(cEmBase *em)
{
    if (em->emflg & EMFLG_FRIEND) {
        em->voiceNo = cEmBase::VOICE_NO_FRIEND;
    } else if (em->nameId != -1) {
        em->voiceNo = cEmBase::VOICE_NO_COMMON;
    } else {
        switch (em->emType) {
        case EM_TYPE_PL:
            scePrintf("VOICE NO ENEMY!!");
            break;
        case EM_TYPE_SWORD:
        case EM_TYPE_SPEAR:
        case EM_TYPE_YUMI:
        case EM_TYPE_YUMI_RENSYA:
        case EM_TYPE_TEPPOU:
        case EM_TYPE_BUSYOU_5:
        case EM_TYPE_BUSYOU:
        case EM_TYPE_BUSYOU_9:
        case EM_TYPE_BUSYOU_10:
        case EM_TYPE_BUSYOU_11:
        case EM_TYPE_BUSYOU_12:
        case EM_TYPE_BUSYOU_13:
        case EM_TYPE_BUSYOU_14:
        case EM_TYPE_BUSYOU_15:
        case EM_TYPE_SHIELD:
        case EM_TYPE_HORN:
        case EM_TYPE_BOMB:
        case EM_TYPE_NIGE:
            switch ((u8)(GameRnd() % 3)) {
            case 0:
                em->voiceNo = cEmBase::VOICE_NO_ZAKO_1;
                break;
            case 1:
                em->voiceNo = cEmBase::VOICE_NO_ZAKO_2;
                break;
            case 2:
                em->voiceNo = cEmBase::VOICE_NO_ZAKO_3;
                break;
            }
            break;
        case EM_TYPE_SHINOBI:
        case EM_TYPE_SHINOBI_2:
            em->voiceNo = cEmBase::VOICE_NO_SHINOBI;
            break;
        case EM_TYPE_IWA:
        case EM_TYPE_HAMMER:
            em->voiceNo = cEmBase::VOICE_NO_LARGE_1;
            break;
        case EM_TYPE_TOSSHIN:
        case EM_TYPE_FIRE:
            em->voiceNo = cEmBase::VOICE_NO_LARGE_2;
            break;
        }
    }
    u16 ofs[27] = { 0 }; /* by EM_TYPE; it is 0 for all of them */
    em->voiceOfs = ofs[em->emType];
}

void cEmCtrl::emArrayInit()
{
    EmCtrl.emArrayClear();
    EmCtrl.efmArrayClear();
}

/* Stores the grid cell that the enemy is in, and the smaller cell: ten by ten of these make a large one. */
void cEmCtrl::emDrawClipCk(cEnemyHuman *em)
{
    int z = (int)(em->pos[2] / BLOCK_SIZE);
    int x = (int)(em->pos[0] / BLOCK_SIZE);

    em->setBlockNo(z * BLOCK_LINE_NUM + x);
    z = (int)(em->pos[2] / (BLOCK_SIZE / 10));
    x = (int)(em->pos[0] / (BLOCK_SIZE / 10));
    int row = z * 10;
    em->setEmBlockNo(row * BLOCK_LINE_NUM + x);
}

/* The horse that the player can get on, NULL = none is near. ok: 0 = the player is not allowed to ride now; the horse is
   returned all the same. */
cEnemyHuman *cEmCtrl::ckPlUma(cPl *pl, u32 *ok)
{
    if (ok)
        *ok = 1;
    if (pl->plFlag & PLFLG_NO_UMA) {
        if (ok)
            *ok = 0;
    }
    for (cEnemyHuman *em = EmCtrl.emArrayMoveBegin(); em; em = em->next) {
        if ((em->emflg & EMFLG_UMA) && ((cEm35 *)em)->ckUmaOri() && !em->isEmDie()) {
            if (capVu0LengthAB(em->getWorldPos(), pl->getWorldPos()) < 25.0f && Dest_ck(pl->pos, pl->ang[1], em->pos, PI)) {
                VEC from;
                VEC to;
                u32 hit;

                copyVec(from, pl->getWorldPos());
                copyVec(to, em->getWorldPos());
                from[1] += 5.0f;
                to[1] += 5.0f;
                cAD.HitCheck(hit, from, to, ATARI_WALL_PL, 0, 0, NULL, NULL);
                if (hit == 0)
                    return em;
            }
        }
    }
    return NULL;
}

/* Fills a new entry of cEmCtrl::moveWork. */
static inline void initMoveWork(EM_MOVEING *work, cEnemyHuman *em)
{
    work->em = em;
    work->prev = NULL;
    work->next = NULL;
}

/* Sorts all enemies into the order in which they are moved and drawn: first the playable characters that always move and
   everybody on a horse, then the others that always move, then those that moved in the last frame, the nearest first, and then the rest. */
void cEmCtrl::emCamSort()
{
    EM_MOVEING *work;

    moveList.clear();
    moveWorkNum = 0;
    cEnemyHuman *em = EmCtrl.emArrayMoveBegin();
    if (em) {
        work = &moveWork[moveWorkNum++];
        initMoveWork(work, em);
        moveList.add(work);
        em = em->next;
        while (em) {
            int inserted = 0;
            EM_MOVEING *pos = moveList.first;

            while (pos) {
                cEnemyHuman *other = pos->em;

                if (((*em->getEmflg() & EMFLG_ALWAYS_MOVE) && (*em->getEmflg() & EMFLG_EMPL)) || em->uma) {
                    work = &moveWork[moveWorkNum++];
                    initMoveWork(work, em);
                    moveList.insert(pos, work);
                    inserted = 1;
                    break;
                }
                if (*em->getEmflg() & EMFLG_ALWAYS_MOVE) {
                    if (*other->getEmflg() & EMFLG_EMPL) {
                        pos = pos->next;
                        continue;
                    }
                    if (*other->getEmflg() & EMFLG_ALWAYS_MOVE) {
                        if (em->camDist < other->camDist) {
                            work = &moveWork[moveWorkNum++];
                            initMoveWork(work, em);
                            moveList.insert(pos, work);
                            inserted = 1;
                            break;
                        }
                    } else {
                        work = &moveWork[moveWorkNum++];
                        initMoveWork(work, em);
                        moveList.insert(pos, work);
                        inserted = 1;
                        break;
                    }
                } else if (*em->getEmflg() & EMFLG_MOVED) {
                    if (em->camDist < other->camDist) {
                        if (!(*other->getEmflg() & EMFLG_ALWAYS_MOVE)) {
                            work = &moveWork[moveWorkNum++];
                            initMoveWork(work, em);
                            moveList.insert(pos, work);
                            inserted = 1;
                            break;
                        }
                    } else {
                        if (!(*other->getEmflg() & EMFLG_MOVED)) {
                            work = &moveWork[moveWorkNum++];
                            initMoveWork(work, em);
                            moveList.insert(pos, work);
                            inserted = 1;
                            break;
                        }
                    }
                }
                pos = pos->next;
            }
            if (!inserted) {
                work = &moveWork[moveWorkNum++];
                initMoveWork(work, em);
                moveList.add(work);
            }
            em = em->next;
        }
    }
}

/* Does not draw an enemy that is far away and out of view. Nothing calls it. */
void cEmCtrl::emClipOutCk(cEnemyHuman *em)
{
    em->state |= cObj::OBJ_ACTIVE;
    if (em->emflg & EMFLG_KAGE) {
        if (em->emType != EM_TYPE_EMPL)
            ((cEmBase *)em)->em_kage_del();
    }
    if (!CamWork.CheckViewVolumeXZEm(em->pos, 1.0f, 0)) {
        if (em->camDist > 200.0f)
            em->state &= ~cObj::OBJ_ACTIVE;
    }
    em->hide = 1;
}

/* An allied playable character takes the place of four soldiers; in three stages an enemy one also takes the place of three or four.
   A slip: the sum of emDrawMax and emDrawMaxAdd is unsigned, so if they take more places than there are, all enemies are drawn. */
void cEmCtrl::EmDrawMaxCtrl()
{
    int num = EmCtrl.friendEmPlNum * 4;

    if (Game.roomNo == STAGE_ANEGAWA) {
        num += EmCtrl.tekiEmPlNum * 4;
        EmCtrl.emDrawMaxAdd = -num;
    } else if (Game.roomNo == STAGE_KAWANAKAJIMA_A) {
        num += EmCtrl.tekiEmPlNum * 4;
        if (num >= 15)
            EmCtrl.emDrawMaxAdd = -5;
        else if (emDrawMax - num < 10)
            EmCtrl.emDrawMaxAdd = -5;
        else
            EmCtrl.emDrawMaxAdd = -num;
    } else if (Game.roomNo == STAGE_TAKAMATSU) {
        num += EmCtrl.tekiEmPlNum * 3;
        EmCtrl.emDrawMaxAdd = -num;
    } else if (emDrawMax - num < 10) {
        if (emDrawMax >= 10)
            EmCtrl.emDrawMaxAdd = 10 - emDrawMax;
    } else {
        EmCtrl.emDrawMaxAdd = -num;
    }
}

/* Moves the enemies, the projectiles and the groups, once per frame. */
void cEmCtrl::EmMove()
{
    EmMdlMove();
    pEmGroupInfo->memCk();
    TobiCtrl.tbMove();
    pEmGroupInfo->move_act();
    pEmGroupInfo->memCk();
    EmDrawMaxCtrl();
    TobiCtrl.Tobi_SetEmArray();
}

/* Moves one enemy with its weapons. 1 = it is drawn. */
int cEmCtrl::EmMoveCore(cEnemyHuman *em)
{
    em->emflg |= EMFLG_MOVED;
    em->state |= cObj::OBJ_ACTIVE;
    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
        if (em->emBaseFlg & EMBASEFLG_OLD_POS) {
            copyVec(em->oldPos, em->pos);
            em->emBaseFlg &= ~EMBASEFLG_OLD_POS;
            copyVec(em->oldAng, em->ang);
        }
        if (em->getEmType() == EM_TYPE_MACHINE)
            em->emBaseFlg &= ~EMBASEFLG_CLIP;
        if (em->emBaseFlg & EMBASEFLG_CLIP)
            em->cameraHitState = cObj::CAMERA_HIT_NONE;
        em->ckBlockNoTblMake();
        em->moveDmCnt();
        em->moveBasaraUpTimer();
        em->umaMaeProc();
        em->Main();
        if (em->check_EmPl()) {
            cPl *pl = (cPl *)em;

            for (int i = 0; i < cPl::WEP_MAX; i++) {
                cPlWep *wep = pl->plWep[i];

                if (wep) {
                    if (!Flg_ck(Sys.stopFlag, STOP_ENEMY)) {
                        if (wep->state & cObj::OBJ_SIGNAL)
                            wep->Main();
                    } else {
                        wep->PauseProcessing();
                    }
                }
            }
        }
        em->umaAtoProc();
    } else {
        u8 alpha = cObj::ALPHA_OPAQUE;

        em->PauseProcessing();
        if (em->emBaseFlg & EMBASEFLG_CLIP)
            alpha = 0;
        em->SetAlpha(alpha);
        if (em->getEmType() == EM_TYPE_EMPL) {
            cPl *pl = (cPl *)em;

            for (int i = 0; i < cPl::WEP_MAX; i++) {
                if (pl->plWep[i])
                    pl->plWep[i]->PauseProcessing();
            }
        } else {
            cEmBase *base = (cEmBase *)em;

            if (base->getWep00Ptr()) {
                base->getWep00Ptr()->SetAlpha(alpha);
                base->getWep00Ptr()->PauseProcessing();
            }
            if (base->getWep01Ptr()) {
                base->getWep01Ptr()->SetAlpha(alpha);
                base->getWep01Ptr()->PauseProcessing();
            }
        }
    }
    EmCtrl.emDrawClipCk(em);
    if (emDrawNum < emDrawMax + emDrawMaxAdd && em->GetAlpha()) {
        if (!em->isEmDie() && !(em->emflg & EMFLG_NO_GAUGE))
            Game.get_pRoom()->get_pCockpit()->get_EnemyGauge()->SetEnemyGauge(em);
        if (em->getNameId() != -1 && !em->isEmDie())
            Game.get_pRoom()->get_pCockpit()->get_EnemyGauge()->SetEnemyName(em);
        return 1;
    }
    return 0;
}

/* The length of the player's combo. */
static inline u32 getComboNum(cPl *pl)
{
    u32 num = pl->comboCounter;

    num += pl->get_addComboCounter();
    return num;
}

/* Everything that happens in a frame before the enemies move. */
void cEmCtrl::EmMovePreparation()
{
    umaList.clear();
    umaWorkNum = 0;
    if (Flg_ck(Sys.sysFlag, SYS_MOT_EVENT))
        return;
    comboItemOn = 0;
    footSeNum = 0;
    countdown_SE_Count();
    pEmGroupInfo->move_EvtRoot();
    pEmGroupInfo->memCk();
    pEmGroupInfo->move_wait();
    pEmGroupInfo->memCk();
    pEmGroupInfo->move_act_wait();
    pEmGroupInfo->memCk();
    EmCtrl.friendEmPlNum = 0;
    EmCtrl.tekiEmPlNum = 0;
    emCamSort();
    friendAtkNum = 0;
    for (cEnemyHuman *em = EmCtrl.emArrayMoveBegin(); em; em = em->next) {
        em->canBattle = 0;
        em->emflgOld = em->emflg;
        em->emflg &= ~EMFLG_MOVED;
        if ((em->emBaseFlg2 & EMBASEFLG2_ATK_STEP) && (em->emBaseFlg & EMBASEFLG_TARGET_PL) && (em->emflgOld & EMFLG_FRIEND)) {
            EM_EXT *ext = em->getEmExt();

            if (ext)
                em->setBattleDist(ext->battleDist + Rand_set_sp0_1() * 10.0f);
            else
                em->setBattleDist(30.0f);
            friendAtkNum++;
            if (friendAtkNum > 20)
                friendAtkNum = 20;
        }
        /* goes after the player from everywhere, until it is near him */
        if (em->emBaseFlg & EMBASEFLG_PL_OKKAKE) {
            em->plFirst = 1;
            em->searchDist = 90000.0f;
            if (em->emBaseFlg & EMBASEFLG_TARGET_PL) {
                if (em->getEmExt()) {
                    if (em->targetDist < em->getEmExt()->searchDist) {
                        em->plFirst = 0;
                        em->emBaseFlg &= ~EMBASEFLG_PL_OKKAKE;
                        em->searchDist = em->getEmExt()->searchDist;
                    }
                } else {
                    if (em->targetDist < 200.0f) {
                        em->plFirst = 0;
                        em->emBaseFlg &= ~EMBASEFLG_PL_OKKAKE;
                        em->searchDist = 200.0f;
                    }
                }
            }
        }
    }
    if (dmEmTime > 0)
        dmEmTime--;
    else
        dmEmId = -1;
    if (Flg_ck(Sys.stopFlag, STOP_ENEMY))
        return;
    /* the longer the combo of the player, the more enemies attack at once, and the more often */
    battleNumMax = 3;
    attackRate = 0;
    attackInterval = 60;
    if (getComboNum(PlCtrl.get_pPl()) >= 100) {
        attackRate = 1;
        battleNumMax = 3;
        attackInterval = 30;
    }
    if (getComboNum(PlCtrl.get_pPl()) >= 200) {
        attackRate = 2;
        battleNumMax = 4;
        attackInterval = 20;
    }
    if (getComboNum(PlCtrl.get_pPl()) >= 300) {
        attackRate = 4;
        battleNumMax = 8;
        attackInterval = 10;
    }
    if (getComboNum(PlCtrl.get_pPl()) >= 400) {
        attackRate = 16;
        battleNumMax = 8;
        attackInterval = 10;
    }
    if (getComboNum(PlCtrl.get_pPl()) >= 100 && basaraUpNum) {
        attackRate -= 2;
        battleNumMax -= 2;
        attackInterval += 15;
    }
    plWaitTime++;
    if (PlCtrl.get_pPl()->plStatusOld & PL_STATUS_ATK_HIT)
        plWaitTime = 0;
    if (PlCtrl.get_pPl()->plStatus & PL_STATUS_ATTACK)
        plWaitTime = 0;
    if (PlCtrl.get_pPl()->dmStatus & PL_DMST_DOWN)
        plWaitTime = 0;
    if (PlCtrl.get_pPl()->ck_Moribund())
        plWaitTime = 0;
    if (EmCtrl.emDrawNumOld < 5)
        plWaitTime = 0;
    if (PlCtrl.get_pPl()->nowDamage) {
        plWaitTime -= 600;
        if (plWaitTime < 0)
            plWaitTime = 0;
    }
    if (plWaitTime > 600) { /* the player does nothing: the enemies stop waiting */
        attackRate = 16;
        battleNumMax = 8;
        attackInterval = 30;
    }
    if (attackWait > 0)
        attackWait--;
    if (devilModeWait > 0)
        devilModeWait--;
}

/* 1 = the grid cell that em is in is not drawn (cScroll::IsDrawPosition); in spite of the name only the position in
   this frame counts. */
int cEmCtrl::isDrawPositionNowAndOld(cEnemyHuman *em)
{
    return g_rScr->IsDrawPosition(em->getWorldPos());
}

/* Allows the enemy to attack in this frame. */
static inline void setBattle(cEnemyHuman *em)
{
    em->canBattle = 1;
    if (em->getEmExt())
        em->setBattleDist(em->getEmExt()->battleDist);
    else
        em->setBattleDist(30.0f);
}

/* Hides the enemy in this frame. */
static inline void hideEm(cEnemyHuman *em)
{
    em->SetAlpha(0);
    em->em_Hide_On();
}

/* Counts down the time until the men of a general attack. */
static inline void moveBukaAtk(cEmCtrl &ctrl)
{
    if (ctrl.bukaAtkTime <= 0) {
        if (ctrl.bukaAtkOn == 1)
            ctrl.bukaAtkStart = 1;
        else
            ctrl.bukaAtkStart = 0;
        ctrl.bukaAtkOn = 0;
    }
    if (ctrl.bukaAtkOn == 1 && ctrl.bukaAtkTime > 0)
        ctrl.bukaAtkTime--;
}

static inline u16 getBukaAtkTime(cEmCtrl &ctrl)
{
    return ctrl.bukaAtkTime;
}

/* Moves all enemies in the order of emCamSort() and decides which ones are drawn. The first battleNumMax enemies may attack,
   the first seven prefer the player to the allies as their target; an ally may attack with a chance of about 30%. */
void cEmCtrl::EmMdlMove()
{
    u32 battleNum = 0;
    u32 tekiNum = 0;

    emDrawNumOld = emDrawNum;
    emDrawNum = 0;
    searchTurn = Game.get_pRoom()->get_gameNonStopCnt() & 7;
    basaraUpNum = 0;
    for (EM_MOVEING *p = moveList.first; p; p = p->next) {
        cEnemyHuman *em = p->em;

        if (!(em->state & cObj::OBJ_SIGNAL))
            continue;
        if (em->emflg & EMFLG_OBJECT) {
            if (em->camDist < EmCtrl.camFadeDist) {
                EmMoveCore(em);
                em->em_Hide_Off();
            } else {
                hideEm(em);
            }
        } else if (!isDrawPositionNowAndOld(em)) {
            u32 clip = em_clip_ck(em);

            if (emDrawNum < emDrawMax + emDrawMaxAdd && clip) {
                if (!(em->emflg & EMFLG_FRIEND)) {
                    if (!(em->emBaseFlg & EMBASEFLG_CLIP)) {
                        if (battleNum < battleNumMax)
                            setBattle(em);
                        battleNum++;
                    }
                } else {
                    if (!(em->emBaseFlg & EMBASEFLG_CLIP)) {
                        if (GameRnd() > 180)
                            setBattle(em);
                    }
                }
                if (!(em->emflg & EMFLG_FRIEND)) {
                    tekiNum++;
                    if (tekiNum < 8)
                        em->plFirst = 1;
                    else
                        em->plFirst = 0;
                } else {
                    em->plFirst = 0;
                }
                if (em->getBasaraUpKeizokuTime())
                    basaraUpNum++;
                if (!(em->emflg & EMFLG_MOVED)) {
                    if (EmMoveCore(em)) {
                        emDrawNum++;
                        em->em_Hide_Off();
                        if (em->emBaseFlg & EMBASEFLG_CLIP) {
                            emDrawNum--;
                            hideEm(em);
                        }
                    } else {
                        hideEm(em);
                    }
                }
            } else {
                em->state |= cObj::OBJ_ACTIVE;
                if (em->emflg & EMFLG_KAGE) {
                    if (em->getEmType() != EM_TYPE_EMPL)
                        ((cEmBase *)em)->em_kage_del();
                }
                if (clip < 2)
                    em->state &= ~cObj::OBJ_ACTIVE;
                hideEm(em);
            }
        } else {
            em->state &= ~cObj::OBJ_ACTIVE;
        }
        em->ckCamDist();
        if (em->state & cObj::OBJ_ACTIVE)
            em->emBaseFlg |= EMBASEFLG_NO_DEL;
        em->state &= ~cObj::OBJ_ACTIVE;
    }
    moveBukaAtk(EmCtrl);
    if (EmCtrl.bukaAtkOn && getBukaAtkTime(EmCtrl) == 20 && pEmGroupInfo->feverTime == 0)
        SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_SIGN, 0);
    comboRankOld = comboRank;
    comboRank = 0;
    if (PlCtrl.get_pPl()->comboCounter >= 100)
        comboRank = 1;
    if (PlCtrl.get_pPl()->comboCounter >= 200)
        comboRank = 2;
    if (PlCtrl.get_pPl()->comboCounter >= 300)
        comboRank = 3;
    if (PlCtrl.get_pPl()->comboCounter >= 400)
        comboRank = 4;
    if (comboRank && comboRank != comboRankOld) {
        switch (comboRank) { /* one more time for each hundred */
        case 4:
            SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
            /* fall through */
        case 3:
            SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
            /* fall through */
        case 2:
            SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
            /* fall through */
        case 1:
            SndSE.seReq2D(EmCtrl.seBankNo, SE_BATTLE_FEAT, 0);
            break;
        }
    }
}

/* The square of the distance on the ground, without the height. */
static inline f32 getDistSq(cEnemyHuman &from, cEnemyHuman &to)
{
    VEC dist;

    sceVu0SubVector(dist, to.getOldWorldPos(), from.getOldWorldPos());
    return dist[0] * dist[0] + dist[2] * dist[2];
}

/* Finds a target for em among those that have one of the bits in side (EM_FLAG), NULL = none: the player, unless he is
   more than 2.5 times as far away as the nearest other one. With plFirst or EMBASEFLG_BUKA_ATK it is the player in any case
   up to a distance of 200. dist: its distance. */
cEnemyHuman *cEmCtrl::EmSearchNear(cEnemyHuman &em, u32 side, f32 &dist)
{
    int compare = 1;
    cEnemyHuman *target = NULL;
    f32 plDist = DIST_NONE;
    f32 nearDist = DIST_NONE;

    if (&em != PlCtrl.get_pPl()) {
        if (em.emSearchBlockCk(PlCtrl.get_pPl()->getWorldPos(), em.getMoveArea())) {
            if (PlCtrl.get_pPl()->getHp() >= 0 && (side & EMFLG_FRIEND) && !(PlCtrl.get_pPl()->paramSkillFlg & PARAM_SKILL_NO_TARGET))
                plDist = getDistSq(em, *PlCtrl.get_pPl());
        }
        if (em.emBaseFlg & EMBASEFLG_BUKA_ATK)
            compare = 0;
    }
    if (em.plFirst == 1)
        compare = 0;
    for (cEnemyHuman *p = EmCtrl.emArrayMoveBegin(); p; p = p->next) {
        if (p == &em)
            continue;
        if (((cEmBase *)p)->get_shinobi_type() == cEmBase::SHINOBI_TYPE_FLY)
            continue;
        if (p->getHp() < 0)
            continue;
        if (!em.emSearchBlockCk(p->getWorldPos(), em.getMoveArea()))
            continue;
        if (!(p->emflg & side))
            continue;
        if (p->emflg & EMFLG_NO_TARGET)
            continue;
        f32 d = getDistSq(em, *p);
        if (d < nearDist) {
            nearDist = d;
            target = p;
        }
    }
    if (plDist == DIST_NONE && nearDist == DIST_NONE)
        return NULL;
    plDist = capVu0Sqrt(plDist);
    nearDist = capVu0Sqrt(nearDist);
    if (!compare) {
        if (plDist > 200.0f) {
            if (!(em.emBaseFlg2 & EMBASEFLG2_ATK_DASH))
                compare = 1;
        }
        if (plDist > 2000.0f)
            plDist = DIST_NONE;
        if (!compare) {
            dist = plDist;
            return PlCtrl.get_pPl();
        }
    }
    if (plDist > nearDist * 2.5f) {
        dist = nearDist;
        return target;
    }
    if (plDist == DIST_NONE) /* a slip: plDist is a square root by now, so a player who is not a target can still be returned */
        return NULL;
    dist = plDist;
    return PlCtrl.get_pPl();
}

f32 cEmCtrl::EmDist(cEnemy &a, cEnemy &b)
{
    return capVu0LengthAB(a.pos, b.pos);
}

int cEmCtrl::getNowEmNum()
{
    return pEmGroupInfo->emNum;
}

/* The eEmId for a number from getEmSetEmId(): up to 41 a soldier of the army of this side, from 100 on the playable
   characters, from 200 on the horses, 300 and 301 the allies of this player in this room. */
int cEmCtrl::getEmId(u32 no, u32 side)
{
    int id = 0;

    if (no < EM_ID_ZAKO_NUM) {
        if (side == cEmGroupInfo::SIDE_FRIEND)
            no += Game.get_pRoom()->armyMikata * 100;
        else
            no += Game.get_pRoom()->armyTeki * 100;
        id = ARMY_EM_ID(no / 100, no % 100);
    } else if (no >= 300) {
        id = getEmId(MikataBusyouIdTbl[Game.playerNo][Game.roomPart.room][no - 300], cEmGroupInfo::SIDE_FRIEND);
    } else if (no >= 200) {
        id = no - 200 + EM_ID_UMA00;
    } else if (no >= 100) {
        id = no - 100 + EM_ID_PL_TOP;
    }
    return id;
}

/* The health of a character or soldier; no as in getEmId(). */
int cEmCtrl::retLife(u32 no)
{
    int hp = 100;

    if (no < EM_TYPE_NUM)
        hp = emExt[no].hp;
    else if (no >= 300)
        hp = retLife(MikataBusyouIdTbl[Game.playerNo][Game.roomPart.room][no - 300]);
    else if (no >= 200)
        hp = emExt[EM_TYPE_UMA].hp;
    else if (no >= 100)
        hp = emExt[EM_TYPE_EMPL].hp;
    return hp;
}

/* Loads the swords and spears of the generals of an army: the models that CreateEm_ZakoWep() asks for. */
void cEmCtrl::EmArmyOnlyEmWepLoad(eArmyId army)
{
    switch (army) {
    case ARMY_ODA:
        ObjLoad.mdbLoad(0xA67);
        ObjLoad.mdbLoad(0xA68);
        break;
    case ARMY_AKECHI:
        ObjLoad.mdbLoad(0xA7A);
        ObjLoad.mdbLoad(0xA7B);
        break;
    case ARMY_CHOSOGABE:
        ObjLoad.mdbLoad(0xA8B);
        ObjLoad.mdbLoad(0xA8C);
        break;
    case ARMY_HOUJO:
        ObjLoad.mdbLoad(0xA6F);
        ObjLoad.mdbLoad(0xA70);
        break;
    case ARMY_UESUGI:
    case ARMY_MOURI:
        ObjLoad.mdbLoad(0xA8D);
        ObjLoad.mdbLoad(0xA8E);
        break;
    case ARMY_TAKEDA:
    case ARMY_TOKUGAWA:
    case ARMY_ITSUKI:
    case ARMY_IMAGAWA:
        ObjLoad.mdbLoad(0xA8F);
        ObjLoad.mdbLoad(0xA90);
        break;
    case ARMY_MAEDA:
        ObjLoad.mdbLoad(0xA85);
        ObjLoad.mdbLoad(0xA86);
        break;
    case ARMY_DATE:
    case ARMY_SHIMADSU:
        ObjLoad.mdbLoad(0xA91);
        ObjLoad.mdbLoad(0xA92);
        break;
    case ARMY_XAVIER:
        ObjLoad.mdbLoad(0xA93);
        ObjLoad.mdbLoad(0xA94);
        break;
    }
}

/* Loads the weapons of the soldiers of both armies in this battle. */
void cEmCtrl::EmDefaultEmWepLoad()
{
    int mikata = Game.get_pRoom()->armyMikata;
    int teki = Game.get_pRoom()->armyTeki;

    if (ck_WepeUse(EM_ID_WEP000, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA9B);
    ObjLoad.pkmLoad(0xA07);
    if (ck_WepeUse(EM_ID_WEP001, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA9C);
    ObjLoad.pkmLoad(0xA08);
    if (ck_WepeUse(EM_ID_WEP002, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA9D);
    ObjLoad.pkmLoad(0xA09);
    if (ck_WepeUse(EM_ID_WEP004, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA9E);
    ObjLoad.pkmLoad(0xA0A);
    ObjLoad.mdbLoad(0xA9F);
    ObjLoad.pkmLoad(0xA0B);
    if (ck_WepeUse(EM_ID_WEP006, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xB6B);
    ObjLoad.mdbLoad(0xB6D);
    if (ck_WepeUse(EM_ID_WEP009, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA5E);
    ObjLoad.pkmLoad(0xA03);
    ObjLoad.mdbLoad(0xB6E);
    ObjLoad.pkmLoad(0x9ED);
    if (ck_WepeUse(EM_ID_WEP011, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xB6C);
    ObjLoad.pkmLoad(0xA1D);
    ObjLoad.mdbLoad(0xA5F);
    ObjLoad.pkmLoad(0xA04);
    if (ck_WepeUse(EM_ID_WEP013, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA60);
    ObjLoad.mdbLoad(0xAA3);
    ObjLoad.pkmLoad(0x9EA);
    if (ck_WepeUse(EM_ID_WEP015, (eArmyId)mikata, (eArmyId)teki))
        ObjLoad.mdbLoad(0xA62);
    ObjLoad.pkmLoad(0xA05);
    ObjLoad.mdbLoad(0xA63);
    ObjLoad.mdbLoad(0xAA1);
    ObjLoad.mdbLoad(0xAA2);
    ObjLoad.mdbLoad(0xAA3);
    EmArmyOnlyEmWepLoad((eArmyId)mikata);
    if (mikata != teki)
        EmArmyOnlyEmWepLoad((eArmyId)teki);
    if (mikata == ARMY_ITSUKI || teki == ARMY_ITSUKI) {
        ObjLoad.mdbLoad(0xA5D);
        ObjLoad.mdbLoad(0xA61);
    }
    if (mikata == ARMY_ODA || teki == ARMY_ODA) {
        ObjLoad.mdbLoad(0xA64);
        ObjLoad.mdbLoad(0xA65);
        ObjLoad.mdbLoad(0xA66);
        ObjLoad.mdbLoad(0xA69);
        ObjLoad.mdbLoad(0xA6A);
        ObjLoad.mdbLoad(0xA6B);
    }
    if (mikata == ARMY_HOUJO || teki == ARMY_HOUJO) {
        ObjLoad.mdbLoad(0xA6C);
        ObjLoad.mdbLoad(0xA6D);
        ObjLoad.mdbLoad(0xA6E);
        ObjLoad.mdbLoad(0xA71);
        ObjLoad.mdbLoad(0xA72);
        ObjLoad.mdbLoad(0xA73);
        ObjLoad.mdbLoad(0xA74);
        ObjLoad.mdbLoad(0xA75);
        ObjLoad.mdbLoad(0xA76);
    }
    if (mikata == ARMY_AKECHI || teki == ARMY_AKECHI) {
        ObjLoad.mdbLoad(0xA77);
        ObjLoad.mdbLoad(0xA78);
        ObjLoad.mdbLoad(0xA79);
        ObjLoad.mdbLoad(0xA7C);
        ObjLoad.mdbLoad(0xA7D);
        ObjLoad.mdbLoad(0xA7E);
        ObjLoad.mdbLoad(0xA7F);
        ObjLoad.mdbLoad(0xA80);
        ObjLoad.mdbLoad(0xA81);
    }
    if (mikata == ARMY_MAEDA || teki == ARMY_MAEDA) {
        ObjLoad.mdbLoad(0xA82);
        ObjLoad.mdbLoad(0xA83);
        ObjLoad.mdbLoad(0xA84);
        ObjLoad.mdbLoad(0xA87);
        ObjLoad.mdbLoad(0xA88);
        ObjLoad.mdbLoad(0xA89);
        ObjLoad.mdbLoad(0xA8A);
    }
}

/* Loads the model and the motions of one eEmId; EmDataSetup() loads the textures. */
void cEmCtrl::EmDataLoad(u32 id)
{
    switch (id) {
    case 0 ... EM_ID_ZAKO_TOP - 1:
        ObjLoad.pkmLoad(PlayerFixData[id].pkmNo);
        ObjLoad.pksLoad(PlayerFixData[id].pksNo);
        ObjLoad.mdbLoad(PlayerFixData[id].mdbNo);
        break;
    case EM_ID_WEP_PL00 ... EM_ID_WEP_PL01 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[0][id - EM_ID_WEP_PL00].pksNo);
        break;
    case EM_ID_WEP_PL01 ... EM_ID_WEP_PL02 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[1][id - EM_ID_WEP_PL01].pksNo);
        break;
    case EM_ID_WEP_PL02 ... EM_ID_WEP_PL03 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[2][id - EM_ID_WEP_PL02].pksNo);
        break;
    case EM_ID_WEP_PL03 ... EM_ID_WEP_PL04 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[3][id - EM_ID_WEP_PL03].pksNo);
        break;
    case EM_ID_WEP_PL04 ... EM_ID_WEP_PL05 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[4][id - EM_ID_WEP_PL04].pksNo);
        break;
    case EM_ID_WEP_PL05 ... EM_ID_WEP_PL06 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[5][id - EM_ID_WEP_PL05].pksNo);
        break;
    case EM_ID_WEP_PL06 ... EM_ID_WEP_PL07 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[6][id - EM_ID_WEP_PL06].pksNo);
        break;
    case EM_ID_WEP_PL07 ... EM_ID_WEP_PL08 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[7][id - EM_ID_WEP_PL07].pksNo);
        break;
    case EM_ID_WEP_PL08 ... EM_ID_WEP_PL09 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[8][id - EM_ID_WEP_PL08].pksNo);
        break;
    case EM_ID_WEP_PL09 ... EM_ID_WEP_PL10 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[9][id - EM_ID_WEP_PL09].pksNo);
        break;
    case EM_ID_WEP_PL10 ... EM_ID_WEP_PL11 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[10][id - EM_ID_WEP_PL10].pksNo);
        break;
    case EM_ID_WEP_PL11 ... EM_ID_WEP_PL12 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[11][id - EM_ID_WEP_PL11].pksNo);
        break;
    case EM_ID_WEP_PL12 ... EM_ID_WEP_PL13 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[12][id - EM_ID_WEP_PL12].pksNo);
        break;
    case EM_ID_WEP_PL13 ... EM_ID_WEP_PL14 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[13][id - EM_ID_WEP_PL13].pksNo);
        break;
    case EM_ID_WEP_PL14 ... EM_ID_WEP_PL15 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[14][id - EM_ID_WEP_PL14].pksNo);
        break;
    case EM_ID_WEP_PL15 ... EM_ID_WEP_PL16 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[15][id - EM_ID_WEP_PL15].pksNo);
        break;
    case EM_ID_WEP_PL16 ... EM_ID_WEP_PL17 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[16][id - EM_ID_WEP_PL16].pksNo);
        break;
    case EM_ID_WEP_PL17 ... EM_ID_WEP_PL18 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[17][id - EM_ID_WEP_PL17].pksNo);
        break;
    case EM_ID_WEP_PL18 ... EM_ID_WEP_PL19 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[18][id - EM_ID_WEP_PL18].pksNo);
        break;
    case EM_ID_WEP_PL19 ... EM_ID_WEP_PL20 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[19][id - EM_ID_WEP_PL19].pksNo);
        break;
    case EM_ID_WEP_PL20 ... EM_ID_WEP000 - 1:
        ObjLoad.mdbLoad(Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].mdbNo);
        ObjLoad.pkmLoad(Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].pkmNo);
        ObjLoad.pksLoad(Pl_wep_data_tbl[20][id - EM_ID_WEP_PL20].pksNo);
        break;
    case EM_ID_PL_TOP ... EM_ID_PL_LAST:
        ObjLoad.pkmLoad(EmPlayerFixData[id - EM_ID_PL_TOP].pkmNo);
        ObjLoad.pksLoad(EmPlayerFixData[id - EM_ID_PL_TOP].pksNo);
        ObjLoad.mdbLoad(EmPlayerFixData[id - EM_ID_PL_TOP].mdbNo);
        break;
    case EM_ID_TAMA_YUMI:
    case EM_ID_TAMA_YUMI_FIRE:
    case EM_ID_TAMA_EM24_ARROW:
        ObjLoad.mdbLoad(0xAA1);
        break;
    case EM_ID_TAMA_TEPPOU:
    case EM_ID_TAMA_SENKO:
    case EM_ID_TAMA_DENJIN:
    case EM_ID_TAMA_TAIKI:
    case EM_ID_TAMA_SENKO_2:
    case EM_ID_TAMA_HADOUKEN:
    case EM_ID_TAMA_PL01_L2ATK:
    case EM_ID_TAMA_TAIKI_2:
        ObjLoad.mdbLoad(0xAA2);
        break;
    case EM_ID_TAMA_IWA:
        ObjLoad.mdbLoad(0xAA3);
        break;
    case EM_ID_TAMA_PL07_BIGARROW:
        ObjLoad.mdbLoad(0xAA4);
        ObjLoad.pkmLoad(0x9E8);
        break;
    case EM_ID_TAMA_PL08_SNOWMAN:
        ObjLoad.mdbLoad(0xB21);
        break;
    case EM_ID_TAMA_PL14_HAWK:
        ObjLoad.mdbLoad(0xAA6);
        ObjLoad.pkmLoad(0x9E9);
        break;
    case EM_ID_TAMA_TAIHO:
        ObjLoad.mdbLoad(0xB38);
        break;
    case EM_ID_TAMA_XAVI:
        ObjLoad.mdbLoad(0xB39);
        ObjLoad.pkmLoad(0x9D9);
        break;
    case EM_ID_TAMA_PL00:
        ObjLoad.mdbLoad(0xAA8);
        ObjLoad.pkmLoad(0x9E9);
        break;
    case EM_ID_TAMA_PL07_ARROW:
    case EM_ID_TAMA_PL07_LIGHTNING:
    case EM_ID_TAMA_ARROWRAIN:
    case EM_ID_TAMA_PL07_RYUHA4:
    case EM_ID_TAMA_PL07_ARROW_CHARGE:
    case EM_ID_TAMA_PL07_RYUHA1:
    case EM_ID_TAMA_PL07_L_ATTACK:
    case EM_ID_TAMA_SENBON:
    case EM_ID_TAMA_STRAIGHT:
        ObjLoad.mdbLoad(0xAA1);
        break;
    case EM_ID_TAMA_PL08_SNOWBALL:
    case EM_ID_TAMA_PL08_JSB:
        ObjLoad.mdbLoad(0xAA5);
        break;
    case EM_ID_TAMA_OFFENCE:
        ObjLoad.mdbLoad(0xAA7);
        break;
    case EM_ID_UMA00:
        ObjLoad.mdbLoad(0xA95);
        ObjLoad.pkmLoad(0xA06);
        ObjLoad.pksLoad(0xA37);
        break;
    case EM_ID_UMA01:
        ObjLoad.mdbLoad(0xA95);
        ObjLoad.pkmLoad(0xA06);
        ObjLoad.pksLoad(0xA37);
        break;
    default: {
        u32 zakoNo = id - EM_ID_ZAKO_TOP;

        ObjLoad.mdbLoad(Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].mdbNo);
        ObjLoad.pkmLoad(Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pkmNo);
        ObjLoad.pksLoad(Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pksNo);
        break;
    }
    }
}

/* Gives em its model, its textures and its motions. */
void cEmCtrl::EmDataSetup(cEnemy *em)
{
    enum
    {
        SETUP_PL,        /* the player: the texture has its own place in video memory */
        SETUP_EM_PL,     /* playable characters as enemies or allies: the texture is sent again every frame */
        SETUP_PL_WEP,
        SETUP_EM_PL_WEP,
        SETUP_EM,
        SETUP_EM_WEP
    };
    int freeT32 = 1;
    u32 mdbData = (u32)ObjLoad.getMdbPtr(em->mdbNo);
    int kind;

    if (em->getId() >= 0 && em->getId() < EM_ID_ZAKO_TOP)
        kind = SETUP_PL;
    else if (em->getId() >= EM_ID_PL_TOP && em->getId() < EM_ID_WEP_PL00)
        kind = SETUP_EM_PL;
    else if (em->getId() >= EM_ID_WEP_PL00 && em->getId() < EM_ID_WEP000)
        kind = em->check_EmPl() ? SETUP_EM_PL_WEP : SETUP_PL_WEP;
    else
        kind = em->getWorkType() == WORK_TYPE_WEP ? SETUP_EM_WEP : SETUP_EM;
    if (em->check_EmPl()) {
        if (em->emflg & EMFLG_EMPL) {
            if (em->getId() - EM_ID_PL_TOP == Game.playerNo) {
                ObjLoad.t32Load(em->t32No, cMemory::HEAP_DEFAULT);
                kind = SETUP_PL;
            } else {
                ObjLoad.t32Load(em->t32No, cMemory::HEAP_TEXTURE);
                Flg_on(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP);
            }
        } else {
            if (epTexDataNum >= epTexNoFreeNum) {
                if (epTexDataNum < EP_TEX_MAX) {
                    if (ObjLoad.t32Load(em->t32No, cMemory::HEAP_DEFAULT) != 1) {
                        if (!Flg_ck(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP)) /* the player uses the same texture */
                            kind = SETUP_PL_WEP;
                    } else {
                        epTexData[epTexDataNum - epTexNoFreeNum] = ObjLoad.getT32Ptr(em->t32No);
                        epTexDataNum++;
                        Flg_on(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP);
                    }
                } else {
                    if (ObjLoad.t32Load(em->t32No, cMemory::HEAP_TEXTURE) != 1) {
                        if (!Flg_ck(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP)) /* the player uses the same texture */
                            kind = SETUP_PL_WEP;
                    } else {
                        epTexDataNum++;
                        Flg_on(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP);
                    }
                }
            } else { /* the first textures go to a heap that is emptied as a whole */
                if (ObjLoad.t32Load(em->t32No, cMemory::HEAP_TEXTURE) != 1) {
                    if (!Flg_ck(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP))
                        kind = SETUP_PL_WEP;
                } else {
                    epTexDataNum++;
                    Flg_on(ObjLoad.t32EmPlFlag, em->t32No - FILE_T32_TOP);
                }
            }
        }
    } else {
        ObjLoad.t32Load(em->t32No, cMemory::HEAP_DEFAULT);
    }
    u32 t32Data = (u32)ObjLoad.getT32Ptr(em->t32No);
    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF))
        grPartsManager->LoadPartsTexture((u32 *)ObjLoad.getMdbPtr(em->mdbNo), cMemory::HEAP_DEFAULT, 0);
    if (mdbData) {
        cMdb mdb(mdbData);

        switch (kind) {
        case SETUP_PL:
        case SETUP_PL_WEP:
            em->setupModel_MdbT(mdbData, 0);
            grPartsManager->SetDrawData(em);
            em->setupModel_T32T(em->t32No, mdbData, t32Data, VinfoSub[VRAM_PL].texAddr, VinfoSub[VRAM_PL].loadClutNo, VRAM_PL);
            break;
        case SETUP_EM_PL:
        case SETUP_EM_PL_WEP:
            freeT32 = 0;
            em->setupModel_MdbT(mdbData, 0);
            grPartsManager->SetDrawData(em);
            em->setupModel_T32T_NoLoad(em->t32No, mdbData, t32Data, VinfoSub[VRAM_RTRANS0].texAddr, VinfoSub[VRAM_RTRANS0].loadClutNo,
                                       VRAM_RTRANS0);
            break;
        case SETUP_EM:
            em->setupModel_MdbT(mdbData, 0);
            grPartsManager->SetDrawData(em);
            if (VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size > VinfoSub[VRAM_EM].texAddr)
                em->setupModel_T32T(em->t32No, mdbData, t32Data, -1, -1, VRAM_EM);
            break;
        case SETUP_EM_WEP:
            em->setupModel_MdbT(mdbData, 2);
            grPartsManager->SetDrawData(em);
            if (VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size > VinfoSub[VRAM_EM].texAddr)
                em->setupModel_T32T(em->t32No, mdbData, t32Data, -1, -1, VRAM_EM);
            break;
        }
        if (freeT32)
            em->FreeT32(mdbData);
        if (em->pkmNo != FILE_NONE)
            em->setMotionPtr(ObjLoad.getPkmPtr(em->pkmNo));
        if (em->pksNo != FILE_NONE)
            em->setSequencePtr(ObjLoad.getPksPtr(em->pksNo));
    }
}

/* Gives an entry of zakoOrigin or wepOrigin, from which soldiers and weapons are copied, its model and its textures.
   partsNum: number of joints, 0 = as many as its model has. */
void cEmCtrl::EmDataSetup_ZAKO(cEmOrigin *em, int partsNum)
{
    u32 mdbData = (u32)ObjLoad.getMdbPtr(em->mdbNo);

    if (Flg_ck(Sys.debugFlag, DBG_EM_PACK_OFF))
        grPartsManager->LoadPartsTexture((u32 *)ObjLoad.getMdbPtr(em->mdbNo), cMemory::HEAP_DEFAULT, 0);
    ObjLoad.t32Load(em->t32No, cMemory::HEAP_DEFAULT);
    u32 t32Data = (u32)ObjLoad.getT32Ptr(em->t32No);
    if (mdbData) {
        cMdb mdb(mdbData);

        em->setupModel_MdbT(mdbData, partsNum);
        grPartsManager->SetDrawData(em);
        if (VinfoSub[VRAM_EM].addr + VinfoSub[VRAM_EM].size > VinfoSub[VRAM_EM].texAddr)
            em->setupModel_T32T(em->t32No, mdbData, t32Data, -1, -1, VRAM_EM);
        em->FreeT32(mdbData);
    }
}

/* Finds the nearest target for a projectile of em, NULL = none; all = 1: among allies and enemies. partsNo: for a large target
   the joint to aim at. */
cEnemyHuman *cEmCtrl::SearchTobiTarget(cEnemy &em, SEARCH_TOBI_TARGET_DATA &data, u16 &partsNo, u8 all)
{
    enum
    {
        TARGET_ENEMY = 1,
        TARGET_FRIEND = 2
    };
    u8 side = 0;
    cEnemyHuman *target = NULL;
    f32 nearDist = DIST_NONE;
    f32 dist;
    int targetPartsNo;
    VEC to;
    VEC from;

    if (all == 1) {
        side = TARGET_ENEMY | TARGET_FRIEND;
    } else {
        if ((*em.getEmflg() & EMFLG_PL_SELF) || (*em.getEmflg() & EMFLG_FRIEND))
            side = TARGET_ENEMY;
        else if ((*em.getEmflg() & EMFLG_EMPL) || (*em.getEmflg() & EMFLG_ENEMY))
            side = TARGET_FRIEND;
    }
    if (side & TARGET_FRIEND) {
        cPl *pl = PlCtrl.get_pPl();

        if (&em != pl && !pl->isEmDie()) {
            copyVec(to, pl->getWorldPos());
            copyVec(from, em.pos);
            to[1] = 0.0f;
            from[1] = 0.0f;
            dist = capVu0LengthAB(to, from);
            if (dist < data.dist) {
                if (Dest_ck(em.pos, em.ang[1], pl->pos, data.range)) {
                    if (dist < nearDist) {
                        nearDist = dist;
                        target = pl;
                    }
                }
            }
        }
    }
    targetPartsNo = 0xFFFF;
    cEnemyHuman *p = EmCtrl.emArrayMoveBegin();

    while (p) {
        if (p->isEmDie()) {
            p = p->next;
            continue;
        }
        if (!(side & TARGET_FRIEND)) {
            if (p->emflg & EMFLG_PL_SELF) {
                p = p->next;
                continue;
            }
            if (p->emflg & EMFLG_FRIEND) {
                p = p->next;
                continue;
            }
        }
        if (!(side & TARGET_ENEMY)) {
            if (p->emflg & EMFLG_EMPL) {
                p = p->next;
                continue;
            }
            if (p->emflg & EMFLG_ENEMY) {
                p = p->next;
                continue;
            }
        }
        copyVec(from, em.pos);
        from[1] = 0.0f;
        if (p->getEmType() == EM_TYPE_MACHINE) {
            for (cYarare *yarare = p->yarare; yarare; yarare = yarare->next) {
                u16 no = yarare->partsNo;
                cParts *parts = p->getPartsPtr(no);

                copyVec(to, parts->get_oldWMat()[3]);
                to[1] = 0.0f;
                dist = capVu0LengthAB(to, from);
                if (dist < data.dist) {
                    if (Dest_ck(em.pos, em.ang[1], parts->get_oldWMat()[3], data.range)) {
                        if (dist < nearDist) {
                            nearDist = dist;
                            target = p;
                            targetPartsNo = no;
                        }
                    }
                }
            }
        } else {
            copyVec(to, p->pos);
            copyVec(from, em.pos);
            to[1] = 0.0f;
            from[1] = 0.0f;
            dist = capVu0LengthAB(to, from);
            if (dist < data.dist) {
                if (Dest_ck(em.pos, em.ang[1], p->pos, data.range)) {
                    if (dist < nearDist) {
                        nearDist = dist;
                        target = p;
                    }
                }
            }
        }
        p = p->next;
    }
    if (target) {
        if (target->getEmType() == EM_TYPE_MACHINE)
            partsNo = targetPartsNo;
        if (target->getId() > EM_ID_TAMA_END)
            return NULL;
        if (target->getCkId() != cEnemy::CK_ID)
            return NULL;
    }
    return target;
}

/* The grid cell that pos is in. */
int cEmCtrl::getBlockNo(f32 *pos)
{
    return (int)(pos[2] / BLOCK_SIZE) * BLOCK_LINE_NUM + (int)(pos[0] / BLOCK_SIZE);
}

/* 2 = the camera sees the enemy, 1 = it moves although it is out of view or too far away, 0 = neither. */
int cEmCtrl::em_clip_ck(cEnemyHuman *em)
{
    em->emBaseFlg &= ~EMBASEFLG_CLIP;
    if (em->camDist > EmCtrl.camFadeDist) {
        em->emBaseFlg |= EMBASEFLG_CLIP;
        if (em->emflg & EMFLG_ALWAYS_MOVE)
            return 1;
        if (em->emflgOld & EMFLG_MOVED)
            return 1;
        return 0;
    }
    if (CamWork.CheckViewVolumeXZEm(em->pos, 1.0f, 0) == 1)
        return 2;
    em->emBaseFlg |= EMBASEFLG_CLIP;
    if (em->emflg & EMFLG_ALWAYS_MOVE)
        return 1;
    if (em->camDist < 50.0f)
        return 1;
    em->emBaseFlg |= EMBASEFLG_CLIP;
    return 0;
}

/* The sound of a weapon that is swung; two sounds of the same kind never start together. */
void cEmCtrl::call_Attack_SE(f32 *pos, eEmId wepId)
{
    switch (wepId) {
    case EM_ID_WEP000:
    case EM_ID_WEP017:
    case EM_ID_WEP020:
    case EM_ID_WEP025:
    case EM_ID_WEP028:
    case EM_ID_WEP036:
    case EM_ID_WEP039:
    case EM_ID_WEP047:
    case EM_ID_WEP050:
    case EM_ID_WEP056:
    case EM_ID_WEP058:
    case EM_ID_WEP060:
    case EM_ID_WEP062:
    case EM_ID_WEP064:
        if (attackSeWait[0] == 0) {
            SndSE.seReq3D(dmSeBankNo, SE_ATK_SWORD, pos, 0, 0, 0, 0);
            attackSeWait[0] = 5;
        }
        break;
    case EM_ID_WEP001:
    case EM_ID_WEP018:
    case EM_ID_WEP021:
    case EM_ID_WEP026:
    case EM_ID_WEP029:
    case EM_ID_WEP037:
    case EM_ID_WEP040:
    case EM_ID_WEP048:
    case EM_ID_WEP051:
    case EM_ID_WEP057:
    case EM_ID_WEP059:
    case EM_ID_WEP061:
    case EM_ID_WEP063:
    case EM_ID_WEP065:
        if (attackSeWait[1] == 0) {
            SndSE.seReq3D(dmSeBankNo, SE_ATK_SPEAR, pos, 0, 0, 0, 0);
            attackSeWait[1] = 5;
        }
        break;
    case EM_ID_WEP011:
    case EM_ID_WEP034:
    case EM_ID_WEP045:
    case EM_ID_WEP054:
        if (attackSeWait[2] == 0) {
            SndSE.seReq3D(seBankNo, SE_ATK_SHIELD, pos, 0, 0, 0, 0);
            attackSeWait[2] = 6;
        }
        break;
    }
}

/* The sound of a hit. often = 1: also if the last sound was a short time ago. 0 = too soon after the last one, nothing is played. */
int cEmCtrl::call_DmCheck_SE(f32 *pos, u32 bankNo, u32 no, u8 often)
{
    int ok = 1;
    int wait;
    s8 min = 4;

    if (often == 1)
        wait = dmSeWait > min;
    else
        wait = dmSeWait;
    if (wait)
        ok = 0;
    if (ok) {
        SndSE.seReq3D(bankNo, no, pos, 0, 0, 0, 0);
        dmSeWait = 10;
        return 1;
    }
    return 0;
}

/* The sound of an attack that is guarded, never two at the same time. */
void cEmCtrl::call_Guard_SE(f32 *pos, u32 bankNo, u32 no)
{
    if (guardSeWait == 0) {
        SndSE.seReq3D(bankNo, no, pos, 0, 0, 0, 0);
        guardSeWait = 10;
    }
}

void cEmCtrl::countdown_SE_Count()
{
    if (attackSeWait[0] > 0)
        attackSeWait[0]--;
    if (attackSeWait[1] > 0)
        attackSeWait[1]--;
    if (attackSeWait[2] > 0)
        attackSeWait[2]--;
    if (dmSeWait > 0)
        dmSeWait--;
    if (guardSeWait > 0)
        guardSeWait--;
}

/* Does nothing: cRoom gets an empty list of weapons from it. */
int cEmCtrl::setWepIdData(u16 *wepId, u32 id, u8 ryuha0, u8 ryuha1, u8 wepKind)
{
    u16 work[8]; /* not used */

    return 0;
}

/* Adds a weapon to a list of num weapons and returns the new number. Nothing calls this function and the next two. */
int cEmCtrl::setBuffWepId(u16 *wepId, int num, u16 id)
{
    wepId[num] = id;
    return num + 1;
}

/* 1 = the weapon is already in the list. */
int cEmCtrl::checkSameWepId(u16 *wepId, int num, u16 id)
{
    for (u16 i = 0; i < num; i++) {
        if (wepId[i] == id)
            return 1;
    }
    return 0;
}

void cEmCtrl::setEmMoveBlock()
{
}

/* Makes each kind of projectile once and removes it again, so that its files are loaded. */
void cEmCtrl::move_FirstCreate_PlTama()
{
    for (u16 i = 0; i < firstTamaNum; i++) {
        cEnemy *em = CreateEmWepE((eEmId)firstTama[i]);

        if (em)
            EmCtrl.EmWepWorkDel(em);
    }
    endFirstCreate_PlTama();
}

/* Notes a projectile that the player or another character can shoot. */
void cEmCtrl::set_FirstCreate_PlTama(eEmId id)
{
    firstTama[firstTamaNum] = id;
    firstTamaNum++;
}

void cEmCtrl::initFirstCreate_PlTama()
{
    firstTamaNum = 0;
    firstTama = (int *)Memory.allocHeap(FIRST_TAMA_MAX * sizeof(int), cMemory::HEAP_ENEMY, 0, 0x80, SOURCE_FILE, 10840);
}

void cEmCtrl::endFirstCreate_PlTama()
{
    if (firstTama) {
        Memory.freeHeap(firstTama, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 10856);
        firstTama = NULL;
    }
}

void cEmCtrl::initFirstCreate()
{
    firstZakoOn = (u8 *)Memory.allocHeap(FIRST_ZAKO_MAX + 1, cMemory::HEAP_ENEMY, 0, 0x80, SOURCE_FILE, 10869);
    if (firstZakoOn) {
        for (u16 i = 0; i < FIRST_ZAKO_MAX + 1; i++)
            firstZakoOn[i] = 0;
    }
}

void cEmCtrl::endFirstCreate()
{
    if (firstZakoOn) {
        Memory.freeHeap(firstZakoOn, cMemory::HEAP_ENEMY, 0, SOURCE_FILE, 10888);
        firstZakoOn = NULL;
    }
}

/* Notes that the battle has soldiers of this kind. */
void cEmCtrl::setFirstCreate(eEmId id)
{
    if (firstZakoOn) {
        u16 no = id - EM_ID_ZAKO_TOP;

        if (!firstZakoOn[no])
            firstZakoOn[no] = 1;
    }
}

/* Makes the models from which the soldiers and their weapons are copied, and all the soldiers that a battle can have at once. */
void cEmCtrl::moveFirstCreate()
{
    int wepId[64];
    int hasZako;
    u16 i;
    int id;

    if (!firstZakoOn)
        return;
    zakoOriginNum = 0;
    hasZako = 0;
    for (i = 0; i < FIRST_ZAKO_MAX; i++) {
        if (firstZakoOn[i])
            zakoOriginNum++;
    }
    zakoOrigin = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 10945) cEmOrigin[zakoOriginNum];
    u16 num = 0;
    for (i = 0; i < FIRST_ZAKO_MAX; i++) {
        if (firstZakoOn[i]) {
            id = i + EM_ID_ZAKO_TOP;

            if (id < EM_ID_UMA00) {
                switch (id) {
                CASE_ZAKO(EM_TYPE_MACHINE):
                    effect_sys.loadEmiData(FILE_EMI_MACHINE);
                    break;
                CASE_ZAKO(EM_TYPE_KIBA):
                    effect_sys.loadEmiData(FILE_EMI_UMA);
                    break;
                }
                int zakoNo = id - EM_ID_ZAKO_TOP;
                zakoOrigin[num].mdbNo = Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].mdbNo;
                zakoOrigin[num].t32No = Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].t32No;
                zakoOrigin[num].pkmNo =
                    Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pkmNo;
                zakoOrigin[num].pksNo =
                    Em_motion_data_tbl[Em_load_data_tbl[zakoNo / EM_ID_ZAKO_NUM][zakoNo % EM_ID_ZAKO_NUM].motionKind].pksNo;
            } else {
                effect_sys.loadEmiData(FILE_EMI_UMA);
                zakoOrigin[num].mdbNo = 0xA95;
                zakoOrigin[num].t32No = 0xE8D;
                zakoOrigin[num].pkmNo = 0xA06;
                zakoOrigin[num].pksNo = 0xA37;
            }
            zakoOrigin[num].setId((eEmId)id);
            EmDataSetup_ZAKO(&zakoOrigin[num], 0);
            if (getEmWorkType((eEmId)id) == WORK_TYPE_NONE) {
                cParts *next = zakoOrigin[num].child;

                while (next) {
                    cParts *parts = next;
                    next = next->child;
                    DELETE_WORK(parts, cMemory::HEAP_PARTS, 11022);
                }
                zakoOrigin[num].child = NULL;
            }
            num++;
            hasZako = 1;
        }
    }
    /* the weapons of the soldiers of both armies */
    wepOriginNum = 0;
    if (hasZako == 1) {
        int mikata = Game.get_pRoom()->armyMikata;
        int teki = Game.get_pRoom()->armyTeki;

        for (i = 0; i < 17; i++) {
            id = i + EM_ID_WEP000;

            if (id == EM_ID_WEP008 || id == EM_ID_WEP014)
                continue;
            if (ck_WepeUse((eEmId)id, (eArmyId)mikata, (eArmyId)teki)) {
                wepId[wepOriginNum] = id;
                wepOriginNum++;
            }
        }
        if (mikata == ARMY_ODA || teki == ARMY_ODA) {
            for (u32 j = 0; j < 8; j++) {
                wepId[wepOriginNum] = EM_ID_WEP017 + j;
                wepOriginNum++;
            }
        }
        if (mikata == ARMY_HOUJO || teki == ARMY_HOUJO) {
            for (u32 j = 0; j < 11; j++) {
                wepId[wepOriginNum] = EM_ID_WEP025 + j;
                wepOriginNum++;
            }
        }
        if (mikata == ARMY_AKECHI || teki == ARMY_AKECHI) {
            for (u32 j = 0; j < 11; j++) {
                wepId[wepOriginNum] = EM_ID_WEP036 + j;
                wepOriginNum++;
            }
        }
        if (mikata == ARMY_MAEDA || teki == ARMY_MAEDA) {
            for (u32 j = 0; j < 9; j++) {
                wepId[wepOriginNum] = EM_ID_WEP047 + j;
                wepOriginNum++;
            }
        }
        if (mikata == ARMY_ITSUKI || teki == ARMY_ITSUKI) {
            wepId[wepOriginNum] = EM_ID_WEP008;
            wepOriginNum++;
            wepId[wepOriginNum] = EM_ID_WEP014;
            wepOriginNum++;
        }
        int mikataWep = get_WepeID(EM_ID_WEP056, (eArmyId)mikata);
        int tekiWep = get_WepeID(EM_ID_WEP056, (eArmyId)teki);
        wepId[wepOriginNum] = mikataWep;
        wepOriginNum++;
        wepId[wepOriginNum] = mikataWep + 1;
        wepOriginNum++;
        if (mikataWep != tekiWep) {
            wepId[wepOriginNum] = tekiWep;
            wepOriginNum++;
            wepId[wepOriginNum] = tekiWep + 1;
            wepOriginNum++;
        }
    }
    int no = 0;

    wepOrigin = new (cMemory::HEAP_DEFAULT, 1, SOURCE_FILE, 11175) cEmOrigin[wepOriginNum];
    if (hasZako == 1) {
        int mikata = Game.get_pRoom()->armyMikata;
        int teki = Game.get_pRoom()->armyTeki;

        for (i = 0; i < wepOriginNum; i++) {
            CreateEm_ZakoWep((eEmId)wepId[i], &wepOrigin[no]);
            no++;
        }
        for (i = 0; i < 3; i++) { /* an arrow, a bullet and a stone, so that their files are loaded */
            cEnemy *em = CreateEmWepE((eEmId)(EM_ID_TAMA_TOP + i));

            if (em)
                EmCtrl.EmWepWorkDel(em);
        }
    }
    /* The soldiers that can be turned into any other (CopyEm_Zako). type is only ever 0, WORK_TYPE_ZAKO: the loop ends after it. */
    u8 type = 0;
    for (i = 0; i < FIRST_ZAKO_MAX; i++) {
        if (firstZakoOn[i]) {
            id = i + EM_ID_ZAKO_TOP;

            if (type == getEmWorkType((eEmId)id)) {
                if (type == 0) {
                    for (u32 j = 0; j < cEmGroupInfo::EM_NUM_MAX; j++) {
                        cEnemyHuman *em = (cEnemyHuman *)CreateEm((eEmId)id, 0);

                        pEmGroupInfo->stock[0].add(em);
                    }
                }
                type++;
                if (type)
                    break;
            }
        }
    }
    endFirstCreate();
}

/* 1 = one of the two armies uses this weapon. */
int cEmCtrl::ck_WepeUse(eEmId id, eArmyId mikata, eArmyId teki)
{
    if (id == get_WepeID(id, mikata))
        return 1;
    if (mikata != teki) {
        if (id == get_WepeID(id, teki))
            return 1;
    }
    return 0;
}

/* The factor for the damage of an enemy with EMBASEFLG_FEVER. */
f32 cEmCtrl::getFeverDamageRate()
{
    return Fever_damage_rate_tbl[emTypeConv];
}

void cEmCtrl::emArrayPushBack(cObj *obj)
{
    if (emArrayNum != EM_ARRAY_MAX - 2) {
        emArray[emArrayNum] = obj;
        emArrayNum++;
    }
}

cObj **cEmCtrl::emArrayBegin()
{
    return emArray;
}

cObj **cEmCtrl::emArrayEnd()
{
    return &emArray[emArrayNum];
}

int cEmCtrl::emArraySize()
{
    return emArrayNum;
}

void cEmCtrl::emArrayClear()
{
    emArrayNum = 0;
}

void cEmCtrl::emArrayMovePushBack(cEnemyHuman *em)
{
    emMoveList.add(em);
}

cEnemyHuman *cEmCtrl::emArrayMoveBegin()
{
    return emMoveList.first;
}

cEnemyHuman *cEmCtrl::emArrayMoveEnd()
{
    return emMoveList.last;
}

int cEmCtrl::emArrayMoveSize()
{
    return emMoveList.num;
}

void cEmCtrl::emArrayMoveClear()
{
}

void cEmCtrl::emArrayMoveErase(cEnemyHuman *em)
{
    emMoveList.del(em);
}

void cEmCtrl::efmArrayPushBack(cObj *obj)
{
    if (efmArrayNum != EFM_ARRAY_MAX - 2) {
        efmArray[efmArrayNum] = obj;
        efmArrayNum++;
    }
}

cObj **cEmCtrl::efmArrayBegin()
{
    return efmArray;
}

cObj **cEmCtrl::efmArrayEnd()
{
    return &efmArray[efmArrayNum];
}

int cEmCtrl::efmArraySize()
{
    return efmArrayNum;
}

void cEmCtrl::efmArrayClear()
{
    efmArrayNum = 0;
}

/* The factor for the experience of the player: it grows with the combo. */
int cEmCtrl::getExpRate()
{
    switch (comboRank) {
    case 0:
        return 1;
    case 1:
        return 2;
    case 2:
        return 3;
    case 3:
        return 4;
    case 4:
        return 5;
    }
    return 5;
}

/* The weapon that an army carries in place of the usual weapon id. */
int cEmCtrl::get_WepeID(eEmId id, eArmyId army)
{
    switch (army) {
    case ARMY_ODA:
        switch (id) {
        case EM_ID_WEP000:
            return EM_ID_WEP017;
        case EM_ID_WEP001:
            return EM_ID_WEP018;
        case EM_ID_WEP002:
            return EM_ID_WEP019;
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP020;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP021;
        case EM_ID_WEP004:
            return EM_ID_WEP022;
        case EM_ID_WEP009:
            return EM_ID_WEP023;
        case EM_ID_WEP015:
            return EM_ID_WEP024;
        }
        break;
    case ARMY_HOUJO:
        switch (id) {
        case EM_ID_WEP000:
            return EM_ID_WEP025;
        case EM_ID_WEP001:
            return EM_ID_WEP026;
        case EM_ID_WEP002:
            return EM_ID_WEP027;
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP028;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP029;
        case EM_ID_WEP004:
            return EM_ID_WEP030;
        case EM_ID_WEP009:
            return EM_ID_WEP031;
        case EM_ID_WEP015:
            return EM_ID_WEP032;
        case EM_ID_WEP006:
            return EM_ID_WEP033;
        case EM_ID_WEP011:
            return EM_ID_WEP034;
        case EM_ID_WEP013:
            return EM_ID_WEP035;
        }
        break;
    case ARMY_AKECHI:
        switch (id) {
        case EM_ID_WEP000:
            return EM_ID_WEP036;
        case EM_ID_WEP001:
            return EM_ID_WEP037;
        case EM_ID_WEP002:
            return EM_ID_WEP038;
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP039;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP040;
        case EM_ID_WEP004:
            return EM_ID_WEP041;
        case EM_ID_WEP009:
            return EM_ID_WEP042;
        case EM_ID_WEP015:
            return EM_ID_WEP043;
        case EM_ID_WEP006:
            return EM_ID_WEP044;
        case EM_ID_WEP011:
            return EM_ID_WEP045;
        case EM_ID_WEP013:
            return EM_ID_WEP046;
        }
        break;
    case ARMY_MAEDA:
        switch (id) {
        case EM_ID_WEP000:
            return EM_ID_WEP047;
        case EM_ID_WEP001:
            return EM_ID_WEP048;
        case EM_ID_WEP002:
            return EM_ID_WEP049;
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP050;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP051;
        case EM_ID_WEP015:
            return EM_ID_WEP052;
        case EM_ID_WEP006:
            return EM_ID_WEP053;
        case EM_ID_WEP011:
            return EM_ID_WEP054;
        case EM_ID_WEP013:
            return EM_ID_WEP055;
        }
        break;
    case ARMY_ITSUKI:
        switch (id) {
        case EM_ID_WEP000:
            return EM_ID_WEP008;
        case EM_ID_WEP001:
            return EM_ID_WEP014;
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP060;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP061;
        }
        break;
    case ARMY_CHOSOGABE:
        switch (id) {
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP056;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP057;
        }
        break;
    case ARMY_UESUGI:
    case ARMY_MOURI:
        switch (id) {
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP058;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP059;
        }
        break;
    case ARMY_TAKEDA:
    case ARMY_TOKUGAWA:
    case ARMY_IMAGAWA:
        switch (id) {
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP060;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP061;
        }
        break;
    case ARMY_DATE:
    case ARMY_SHIMADSU:
        switch (id) {
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP062;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP063;
        }
        break;
    case ARMY_XAVIER:
        switch (id) {
        case EM_ID_WEP056:
        case EM_ID_WEP058:
        case EM_ID_WEP060:
        case EM_ID_WEP062:
        case EM_ID_WEP064:
            return EM_ID_WEP064;
        case EM_ID_WEP057:
        case EM_ID_WEP059:
        case EM_ID_WEP061:
        case EM_ID_WEP063:
        case EM_ID_WEP065:
            return EM_ID_WEP065;
        }
        break;
    }
    return id;
}

/* Drops num items no around em; the very first item lands exactly at the position of em. */
#define SET_EXP_ITEM(num, no)                                                \
    for (int i = 0; i < num; i++) {                                          \
        VEC pos;                                                             \
                                                                             \
        copyVec(pos, em->getWorldPos());                                     \
        pos[0] += GameRand_set_sp1_1() * 10.0f;                              \
        pos[2] += GameRand_set_sp1_1() * 10.0f;                              \
        if (!notFirst) {                                                     \
            notFirst = 1;                                                    \
            ComboRewardCtrl.set_NewItem(no, em->getWorldPos(), 1);           \
        } else {                                                             \
            ComboRewardCtrl.set_NewItem(no, pos, 1);                         \
        }                                                                    \
    }

/* Drops the experience for the player, as items of 500, 100, 50 and 10. */
void cEmCtrl::setExpItem(cEnemyHuman *em, int exp)
{
    int num500 = exp / 500;
    int num100 = exp % 500 / 100;
    int num50 = exp % 500 % 100 / 50;
    int num10 = exp % 500 % 100 % 50 / 10;
    int notFirst;

    if (em->itemTblNo)
        notFirst = 1;
    else
        notFirst = 0;
    if (em->emflg & EMFLG_DROP_ITEM)
        notFirst = 1;
    SET_EXP_ITEM(num500, cComboRewardCtrl::TABLE_EXP_500)
    SET_EXP_ITEM(num100, cComboRewardCtrl::TABLE_EXP_100)
    SET_EXP_ITEM(num50, cComboRewardCtrl::TABLE_EXP_50)
    SET_EXP_ITEM(num10, cComboRewardCtrl::TABLE_EXP_10)
}

/* 1 = the army of this side (cEmGroupInfo::UNIT_SIDE) consists of demons: its ninjas have wings (cEm06), and it never
   panics (cEmGroupInfo::kyoukouEnemyCk). */
int cEmCtrl::ck_DemonArmy(s16 side)
{
    int army;

    if (side == cEmGroupInfo::SIDE_ENEMY)
        army = Game.get_pRoom()->armyTeki;
    else if (side == cEmGroupInfo::SIDE_FRIEND)
        army = Game.get_pRoom()->armyMikata;
    else
        return 0;
    if (army == ARMY_ODA || army == ARMY_HOUJO || army == ARMY_AKECHI)
        return 1;
    return 0;
}

/* Which sounds of the enemies (cRoom::emComBankNo, mostly their voices) STAGE_DEFENCE loads: 0 = the usual ones, when the
   player's own army is that of Oda; 1 = those of the stages with demons. */
int cEmCtrl::ckR010EmComData()
{
    return Game.get_pRoom()->armyMikata != ARMY_ODA;
}

/* A general orders his men to attack in time frames. */
void cEmCtrl::setBukaAtk(u16 time)
{
    if (bukaAtkOn == 0) {
        bukaAtkTime = time;
        bukaAtkOn = 1;
        bukaAtkKind = GameRnd() & 1;
    }
}

void cEmCtrl::addDevilModeNum()
{
    devilModeNum++;
    devilModeWait = 1200;
}

void cEmCtrl::subDevilModeNum()
{
    if (devilModeNum)
        devilModeNum--;
}
