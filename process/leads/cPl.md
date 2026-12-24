# cPl

Complete from the constructor to `r1_flyBoundDamage`; the rest starts at `r1_huttobiDamage`. The steps have names for every value of `rno1` (`PL_RNO1_...`), taken from the jump table of `r0_move`.
Each step begins alike: `resetWepMove(); motion.setMotion(motionPtr, no, NULL, 0, sequencePtr, no, 0.0f, blend, flag); resetWepMove(); resetAttackStep(); plPadInputClear();`; a step hit out of a blow asks `plStatusOld & PL_STATUS_08`.
A random voice: `u32 seNo;`, set in both arms of the `if`, one `plSeReq3D` behind it, written out in each `case` (`r1_lDamage`). An empty loop that starts at n - 1 is `getPartsPtr(n)`; one that starts at a member and tests first is `getPartsPtr(jntNo[..])`.
