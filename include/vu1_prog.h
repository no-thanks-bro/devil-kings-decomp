/* The programs for the vector unit VU1, as cOriginParts::InitDMATag() uses them: from Vu1_x_type0 to its _e the program,
   from Vu1_x_type1 to its _e the commands that start it and divide its memory into two buffers. They follow each other
   without a gap: the end of one is the start of the next.
   lateCTM: models with three joints for a vertex; lateCTMW2: with two; sc: scenery; sc_alpha: with the transparency by
   depth (alphaFogZ); sc_vc: the same with a scrolling texture; sc_vc_w2: the same with wind in place of the scrolling. */
#ifndef VU1_PROG_H
#define VU1_PROG_H

#include "libgs.h"

extern QWORD Vu1_sc_type0[];
extern QWORD Vu1_sc_type0_e[];
extern QWORD Vu1_sc_type1[];
extern QWORD Vu1_sc_type1_e[];
extern QWORD Vu1_sc_alpha_type0[];
extern QWORD Vu1_sc_alpha_type0_e[];
extern QWORD Vu1_sc_alpha_type1[];
extern QWORD Vu1_sc_alpha_type1_e[];
extern QWORD Vu1_sc_vc_type0[];
extern QWORD Vu1_sc_vc_type0_e[];
extern QWORD Vu1_sc_vc_type1[];
extern QWORD Vu1_sc_vc_type1_e[];
extern QWORD Vu1_sc_vc_w2_type0[];
extern QWORD Vu1_sc_vc_w2_type0_e[];
extern QWORD Vu1_sc_vc_w2_type1[];
extern QWORD Vu1_sc_vc_w2_type1_e[];
extern QWORD Vu1_lateCTM_type0[];
extern QWORD Vu1_lateCTM_type0_e[];
extern QWORD Vu1_lateCTM_type1[];
extern QWORD Vu1_lateCTM_type1_e[];
extern QWORD Vu1_lateCTMW2_type0[];
extern QWORD Vu1_lateCTMW2_type0_e[];
extern QWORD Vu1_lateCTMW2_type1[];
extern QWORD Vu1_lateCTMW2_type1_e[];

#endif
