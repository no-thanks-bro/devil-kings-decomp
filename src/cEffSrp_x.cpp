/* The ways in which an effect is mixed with the picture behind it. */
#include "cObj.h"
#include "cEffCom.h"
#include "libgraph.h"

/* EMI_DATA::alphaNo */
u64 alpha_tbl[19] = {
    SCE_GS_SET_ALPHA(0, 2, 0, 1, 0),
    SCE_GS_SET_ALPHA(1, 0, 2, 2, 128),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 64),
    SCE_GS_SET_ALPHA(0, 1, 0, 1, 0),
    SCE_GS_SET_ALPHA(1, 2, 0, 0, 0),
    SCE_GS_SET_ALPHA(2, 0, 0, 1, 128),
    SCE_GS_SET_ALPHA(1, 0, 0, 1, 0),
    SCE_GS_SET_ALPHA(1, 2, 0, 1, 0),
    SCE_GS_SET_ALPHA(2, 1, 0, 1, 0),
    SCE_GS_SET_ALPHA(0, 2, 0, 2, 0),
    SCE_GS_SET_ALPHA(0, 1, 0, 2, 0),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 128),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 112),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 96),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 80),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 64),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 48),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 32),
    SCE_GS_SET_ALPHA(0, 1, 2, 1, 16)
};
