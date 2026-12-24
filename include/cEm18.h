#ifndef CEM18_H
#define CEM18_H

#include "types.h"
#include "cEmBase.h"

class cEm18 : public cEmBase
{
public:
    enum /* rno1 of r0_move(), besides those of cEmBase */
    {
        R1_ATK = R1_B_ATK01,
        R1_ATK_WAIT = R1_B_ATK02
    };

    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void Em18_r1_move_wait();
    void Em18_r1_move_move();
    void Em18_r1_move_atk();
    void Em18_r1_move_atk_wait();
    virtual void check_Seq_Original(u32 seqFlag, u32 group);
    virtual void em_Tobi_Shot();
    cEm18() {}
    virtual ~cEm18() {}

    int wepEff;    /* 0x870: the weapon that comes back into its hand has an effect */
    s8 wepEffWait; /* 0x874: frames until the next one */
    /* size 0x880 */
};

#endif
