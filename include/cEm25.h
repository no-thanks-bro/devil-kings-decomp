#ifndef CEM25_H
#define CEM25_H

#include "types.h"
#include "cEmBase.h"

class cEm25 : public cEmBase
{
public:
    virtual void Initialize();
    virtual void r0_init();
    virtual void r0_move();
    virtual void Dm_ck();
    virtual void em_kage_set();
    virtual void em_kage_del();
    inline cEm25(); /* inline, not written yet */
    virtual ~cEm25() {}
    inline virtual void em_Yarare_set(); /* inline, not written yet, return type ? */
    /* size 0x870 */
};

#endif
