#ifndef CEM18_H
#define CEM18_H

#include "types.h"
#include "cEmBase.h"

class cEm18 : public cEmBase
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    void Em18_r1_move_wait();
    void Em18_r1_move_move();
    void Em18_r1_move_atk();
    void Em18_r1_move_atk_wait();
    virtual void check_Seq_Original(u32, u32);
    virtual void em_Tobi_Shot();
    inline cEm18(); /* inline, not written yet */
    virtual ~cEm18() {}

    int field_0x870;     /* 0x870 */
    s8 field_0x874;      /* 0x874 ? */
    u8 field_0x875[0xB]; /* 0x875 */
    /* size 0x880 or more */
};

#endif
