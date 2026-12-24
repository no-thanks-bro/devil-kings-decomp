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
    cEm25() {}
    virtual ~cEm25() {}
    virtual void em_Yarare_set() { createYarareAtWork(0, 0, scale * 20.0f, 0.0f, 6.0f, 0.0f); }
    /* size 0x870 */
};

#endif
